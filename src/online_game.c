#include <stdio.h>
#include <stddef.h>
#include "online.h"
#include "hd.h"
#if USE_NET

/* the packet has a fixed upper bound independent of match duration */
enum
{
    SIMULATION_HZ = 30,
    AXIS_INTERVAL = SIMULATION_HZ / 10,
    VERIFY_INTERVAL = SIMULATION_HZ / 2,
    PICKUPS = 62,
    SHOTS = 64,
    MAGIC = 0x35574d54
};

typedef struct
{
    uint16 buttons[8];
    uint8 axes[8][4], analog, humans, active, reserved;
} STEP;

typedef struct
{
    uint32 magic, match, tick, count, stage, random, origin;
    uint32 choices[8], tokens[8], generations[8], deaths[8], removed[8], crown;
    sint32 scores[8];
    sint16 centers[8][3], health[8];
    uint32 present;
    STEP step;
    uint16 pickups, shots;
    uint16 sector_damage[22];
    uint8 sector_stage[22];

    struct
    {
        uint16 elapsed, units, angle, delay;
        uint8 kind, state;
    } items[PICKUPS];
    uint16 reserved;

    struct
    {
        sint16 position[3], velocity[3], rotation[3][3];
        uint16 health, present;
        uint32 age;
    } props[PICKUPS];

    struct
    {
        SVECTOR position, velocity;
        sint16 rotation[3][3];
        uint16 hit_damage, impact_force, spread_period;
        uint8 full_homing, collide_world;
        uint8 owner, target, variant, weapon;
        uint8 kind, active, damage, frame;
        uint16 speed, fade, homing, timer;
        uint32 age, lifetime;
    } missiles[SHOTS];

    struct
    {
        uint32 fixed[8][3], velocity[8][3];
        sint16 ammo[16], cooldown[16];
        sint16 rotation[3][3], translation[3], previous[3], center[3];
        uint32 turbo, energy, freeze, burning, invisibility, travel, wheel_speed;
        sint16 gun_side, gun_cooldown, reverse_timer, recharge_timer;
        uint16 reset_cooldown, impact_cooldown;
        uint32 steering, throttle, brake, reverse;
        uint32 force[8][3], external[8][3];
        uint16 weapon, gear, wheels[4];
    } cars[8];
} HEADER;

sint32 online_applying;
static HEADER state, predictions[2];
static uint32 urgent, last_members, last_prediction;

/* use fixed record boundaries so unrelated objects can match a prediction */
static uint32 world_record(const uint8 *data, uint32 size, uint32 offset, uint32 ordinal, uint32 *key)
{
    (void)data;
    if (size != sizeof(HEADER) || offset >= size)
        return 0;
    /* keep each car out of prediction groups containing unrelated pickups or shots */
    *key = ordinal * 16 + (ordinal & 7);
    if (offset >= offsetof(HEADER, cars))
    {
        uint32 slot = (offset - offsetof(HEADER, cars)) / sizeof(state.cars[0]);
        *key = ordinal * 16 + 8 + slot;
        return sizeof(state.cars[0]);
    }
    if (offset >= offsetof(HEADER, missiles))
        return sizeof(state.missiles[0]);
    if (offset >= offsetof(HEADER, props))
        return sizeof(state.props[0]);
    if (offset >= offsetof(HEADER, items))
    {
        uint32 remaining = offsetof(HEADER, props) - offset;
        return remaining < sizeof(state.items[0]) ? remaining : sizeof(state.items[0]);
    }
    if (offset < offsetof(HEADER, tokens))
        return offsetof(HEADER, tokens) - offset;
    if (offset < offsetof(HEADER, deaths))
        return offsetof(HEADER, deaths) - offset;
    return offsetof(HEADER, items) - offset;
}
static NET_SESSION_INPUT last_wire;
static uint32 admitted_slots;
static uint32 command, confirmed, target, epoch, rule, occupied, starting, ending, watching;
static uint32 connections[8], controls[8], campaign_stage, last_packet;
static uint32 goal, previous_keys, pause_choice;
static sint32 paused, board, assigned, recovering, promoted;
static char names[8][17];
static uint32 sent_at[128], last_ack, roundtrip;
static sint32 restoring;

static sint32 host(void)
{
    return lobby->token == lobby->room.directory.host;
}

uint32 online_index(uint32 slot)
{
    if (online_slot >= 8)
        return slot;
    return slot == 0 ? online_slot : slot == online_slot ? 0 : slot;
}

static GAME_OBJECT *actor(uint32 slot)
{
    for (uint32 i = 0; i < match_settings.registry.count; i++)
    {
        GAME_OBJECT *car = match_settings.registry.vehicles[i];
        if (car->vehicle.actor == slot)
            return car;
    }
    return NULL;
}

void online_reset(void)
{
    restoring = online_applying = 0;
    admitted_slots = 0;
}

static void bind_players(void)
{
    occupied = 0;
    for (uint32 i = 0; i < lobby->player_count; i++)
    {
        const NET_SESSION_PLAYER *p = &lobby->players[i];
        uint32 slot = p->slot;
        if (slot >= state.count)
            continue;
        if (p->token == lobby->token)
            online_slot = slot;
        if (state.tokens[slot] && state.tokens[slot] != p->token)
        {
            state.scores[slot] = 0;
            state.deaths[slot] = 0;
        }
        state.tokens[slot] = p->token;
        uint32 generation = net_session_connection(room, p->token);
        if (connections[slot] != generation)
        {
            urgent = 1;
            connections[slot] = generation;
        }
        if (connections[slot])
            occupied |= 1u << slot;
        snprintf(names[slot], sizeof(names[slot]), "%s", p->name);
    }
}

void online_setup(void)
{
    const NET_SESSION_SETTINGS *r = &lobby->room.settings;
    if (!restoring)
    {
        online_reset();
        rule = r->stage / 8;
        state = (HEADER){.magic = MAGIC, .match = online_match, .stage = r->stage % 8, .count = rule == CAMPAIGN ? 5 : r->maximum};
        goal = r->score_limit ? r->score_limit : 5;
        campaign_stage = state.stage;
        for (uint32 i = 0; i < 8; i++)
        {
            state.choices[i] = (i + 3) % 14;
            snprintf(names[i], sizeof(names[i]), "CPU %u", i + 1);
        }
        for (uint32 i = 0; i < lobby->player_count; i++)
        {
            const NET_SESSION_PLAYER *p = &lobby->players[i];
            if (p->slot < 8 && p->choice < 14)
                state.choices[p->slot] = p->choice;
        }
        bind_players();
        /* give unclaimed slots distinct models when a driver chose a bot's car */
        uint32 used = 0;
        for (uint32 i = 0; i < state.count; ++i)
        {
            if (state.tokens[i])
                used |= 1u << state.choices[i];
        }
        for (uint32 i = 0; i < state.count; ++i)
        {
            if (state.tokens[i])
                continue;
            while (used & (1u << state.choices[i]))
            {
                state.choices[i] = (state.choices[i] + 1) % 14;
            }
            used |= 1u << state.choices[i];
        }
        epoch = lobby->room.directory.epoch;
        command = last_ack = roundtrip = target = 0;
        promoted = 0;
        memset(connections, 0, sizeof(connections));
        memset(sent_at, 0, sizeof(sent_at));
    }
    restoring = 0;
    paused = board = 0;
    previous_keys = pause_choice = watching = confirmed = ending = 0;
    memset(controls, 0, sizeof(controls));
    last_wire = (NET_SESSION_INPUT){0};
    net_session_events(room, world_record);
    urgent = 1;
    last_prediction = last_members = 0;
    predictions[0].tick = predictions[1].tick = 0;
    confirmed = state.origin;
    assigned = host() && online_slot < state.count;
    starting = 1;
    recovering = !host();
    last_packet = (uint32)xport_frame();
    MATCH_SETTINGS *m = &match_settings;
    GAME_OPTIONS options = m->options;
    *m = (MATCH_SETTINGS){.local_players = 1, .human_players = state.count, .participant_count = state.count, .stage = campaign_stage, .game_type = 1, .difficulty = 1, .in_progress = 1, .random_seed = lobby->seed, .options = options};
    m->flow.current_mode = 3;
    m->flow.reset_display = 1;
    m->battle.first_round = 1;
    m->tournament.ending_movie = 0xffffffff;
    m->options.skip_display_frames = 0;
    memset(cheat_flags, 0, sizeof(cheat_flags));
    for (uint32 i = 0; i < 8; i++)
    {
        m->vehicle_types[i] = state.choices[i];
        PLAYER_CONTROLS *c = &m->players[i].controls;
        c->camera = 3;
        c->vibration = 1;
        for (uint32 j = 0; j < 3; j++)
        {
            controls_set_defaults(c, j);
        }
    }
    m->vehicle_types[state.count] = 16;
    match_seed_random(lobby->seed + campaign_stage);
    match_prepare_battle();
    online_trace("load stage %u count %u mode %u", m->stage, m->participant_count, rule);
}

void online_loaded(void)
{
    if (net_session_loaded(room, online_match) != NET_OK)
    {
        online_leave();
        return;
    }
    if (!assigned)
        frame_render.cameras[0].vehicle = NULL;
    online_trace("loaded %u slot %u", online_match, online_slot);
}

/* actor ids select resources, local controller indices only select inputs */
static void set_model(uint32 id, uint32 kind)
{
    uint32 i = 0;
    while (i < assets.vehicle_count && assets.vehicles[i].kind != kind)
    {
        ++i;
    }
    if (i == assets.vehicle_count)
    {
        uint32 file = ASSET_CARS + kind;
        uint32 bytes = asset_files[file].bytes;
        uint32 capacity = (bytes + 2048) & ~2047;
        uint8 *buffer = malloc(capacity);
        if (!buffer || i >= 16)
            game_fail("Cannot load driver");
        assets_load_file(file, buffer, capacity, NULL);
        assets.vehicles[i].kind = kind;
        assets_load_vehicle(buffer, bytes);
    }
    state.choices[id] = match_settings.vehicle_types[id] = kind;
    GAME_OBJECT *car = actor(id);
    if (car && car->vehicle.type != kind)
    {
        object_request_removal(car);
        objects_refresh_cells();
        state.removed[id] = 0;
    }
}

static void admit(void)
{
    for (uint32 i = 0; i < lobby->player_count; i++)
    {
        const NET_SESSION_PLAYER *p = &lobby->players[i];
        if (!p->token || !net_session_connection(room, p->token) || p->slot < 8 || p->choice >= 14 || !p->ready || !net_session_player_loaded(room, p->token))
            continue;
        uint32 slot = 8;
        for (uint32 j = 0; j < lobby->room.settings.maximum; j++)
        {
            if (state.tokens[j] == p->token)
            {
                slot = j;
                break;
            }
            if (slot == 8 && !(occupied & (1u << j)))
                slot = j;
        }
        if (slot >= 8)
            continue;
        net_session_resume_decision(room, p->token, state.tokens[slot] == p->token);
        if (net_session_assign_slot(room, p->token, slot) == NET_OK)
        {
            if (state.tokens[slot] != p->token)
            {
                state.scores[slot] = state.deaths[slot] = state.removed[slot] = 0;
                set_model(slot, p->choice);
            }
            state.tokens[slot] = p->token;
            connections[slot] = net_session_connection(room, p->token);
            controls[slot] = 0;
            admitted_slots |= 1u << slot;
            occupied |= 1u << slot;
            online_trace("assigned %u model %u", slot, state.choices[slot]);
        }
    }
}

static uint32 team(uint32 slot)
{
    if (rule == TEAMS)
        return slot & 1;
    if (rule == CAMPAIGN)
        return slot >= 2;
    return slot;
}

uint32 online_damage(GAME_OBJECT *car, GAME_OBJECT *attacker, uint32 damage)
{
    uint32 id = car->vehicle.actor;
    if ((sint32)damage <= 0)
        return damage;
    if (attacker && !attacker->kind && attacker != car && team(attacker->vehicle.actor) == team(id))
        return 0;
    if (rule == JUGGERNAUT && state.crown == id)
        damage = (damage + 1) / 2;
    return damage;
}

void online_kill(GAME_OBJECT *car, GAME_OBJECT *attacker)
{
    uint32 dead = car->vehicle.actor;
    if (dead >= state.count)
        return;
    urgent = 1;
    ++state.deaths[dead];
    if (!attacker || attacker->kind || attacker == car || attacker->vehicle.actor >= state.count)
        return;
    uint32 killer = attacker->vehicle.actor;
    if (rule == JUGGERNAUT)
    {
        if (dead == state.crown)
            state.crown = killer;
        if (killer != state.crown)
            return;
    }
    if (team(dead) != team(killer))
        ++state.scores[killer];
}

void online_removed(GAME_OBJECT *car)
{
    uint32 id = car->vehicle.actor;
    if (id < state.count)
        state.removed[id] = confirmed + 1;
}

static void apply(const STEP *step)
{
    for (uint32 i = 0; i < state.count; i++)
    {
        uint32 bit = 1u << i;
        uint32 slot = online_index(i);
        PAD_INPUT *p = &pad_inputs[slot];
        p->port = i == online_slot ? 0 : 255;
        p->previous = (uint16)controls[i];
        controls[i] = p->buttons = step->buttons[i];
        p->pressed = p->buttons & ~p->previous;
        p->released = p->previous & ~p->buttons;
        p->profile = (step->analog & bit) ? 2 : 0;
        p->type = p->profile ? 0x73 : 0x41;
        memcpy(p->axes, step->axes[i], 4);
        GAME_OBJECT *car = actor(i);
        if (!car && (step->active & bit) && (!state.removed[i] || ((rule != SURVIVAL && rule != CAMPAIGN) && confirmed >= state.removed[i] + 60)))
        {
            car = match_spawn_vehicle(i, 0, 0, 0, 0, 0, 0, 0);
            state.removed[i] = 0;
        }
        if (!car)
            continue;
        VEHICLE_STATE *v = &car->vehicle;
        if (!(step->active & bit))
        {
            object_request_removal(car);
            continue;
        }
        v->controller = (step->humans & bit) ? CONTROL_PLAYER : CONTROL_AI;
        v->role = (step->humans & bit) ? 1 : 2;
        if (rule == RANDOM_ARMS && !(confirmed % 180))
        {
            uint32 weapon = 1 + match_random() % 8;
            v->weapons[weapon].ammo = 8;
            v->input.weapon = weapon;
        }
    }
}

static void observe(void)
{
    GAME_CAMERA *camera = &frame_render.cameras[0];
    GAME_OBJECT *own = actor(online_slot);
    if (own && !own->removed)
        watching = online_slot;
    for (uint32 i = 0; i < state.count && !actor(watching); i++)
    {
        watching = (watching + 1) % state.count;
    }
    GAME_OBJECT *car = actor(watching);
    if (car && car != camera->vehicle)
    {
        camera->vehicle = car;
        camera->reset = 1;
    }
}

static uint8 owner_id(const GAME_OBJECT *object)
{
    for (uint32 i = 0; i < match_settings.registry.count; ++i)
    {
        if (object && match_settings.registry.vehicles[i] == object)
            return (uint8)object->vehicle.actor;
    }
    return 255;
}

static void capture(void)
{
    state.tick = confirmed;
    state.random = match_random_state();
    state.present = 0;
    memset(state.items, 0, sizeof(state.items));
    memset(state.cars, 0, sizeof(state.cars));
    memset(state.health, 0, sizeof(state.health));
    memset(state.centers, 0, sizeof(state.centers));
    state.pickups = state.shots = 0;
    for (uint32 i = 0; i < state.count; ++i)
    {
        state.generations[i] = (occupied & (1u << i)) ? connections[i] : 0;
    }
    memset(state.props, 0, sizeof(state.props));
    memset(state.missiles, 0, sizeof(state.missiles));
    for (uint32 i = 0; i < terrain.sector_count; ++i)
    {
        state.sector_damage[i] = terrain.sectors[i].damage;
        state.sector_stage[i] = terrain.sectors[i].current;
    }
    for (GAME_OBJECT *o = object_lists.active; o; o = o->next)
    {
        if (o->removed)
            continue;
        if (o->kind == 2 && state.pickups < PICKUPS)
        {
            uint32 n = state.pickups++;
            state.items[n].elapsed = o->pickup.elapsed;
            state.items[n].units = o->pickup.units;
            state.items[n].angle = o->pickup.angle;
            state.items[n].delay = o->pickup.delay;
            state.items[n].state = o->pickup.state;
            state.items[n].kind = o->pickup.kind;
        }
        else if (o->kind == 23)
        {
            for (uint32 n = 0; n < terrain.object_count; ++n)
            {
                if (&terrain.objects[n].prop != o->prop.record)
                    continue;
                state.props[n].present = 1;
                state.props[n].health = o->prop.health;
                state.props[n].age = o->prop.age;
                memcpy(state.props[n].position, o->position, sizeof(o->position));
                memcpy(state.props[n].velocity, o->prop.velocity, sizeof(o->prop.velocity));
                memcpy(state.props[n].rotation, o->prop.transform.m, sizeof(state.props[n].rotation));
                break;
            }
        }
        else if (o->kind == 10 && state.shots < SHOTS)
        {
            uint32 owner = owner_id(o->charge.owner);
            if (owner >= state.count)
                continue;
            uint32 n = state.shots++;
            state.missiles[n].kind = 10;
            state.missiles[n].owner = (uint8)owner;
            state.missiles[n].weapon = o->charge.mode ? 11 : 5;
            memcpy(&state.missiles[n].position, o->position, sizeof(o->position));
            memcpy(state.missiles[n].rotation, o->charge.transform.m, sizeof(o->charge.transform.m));
        }
        else if ((o->kind == 8 || o->kind == 1) && state.shots < SHOTS)
        {
            uint32 owner = owner_id(o->projectile.owner);
            if (owner >= state.count)
                continue;
            uint32 n = state.shots++;
            state.missiles[n].kind = (uint8)o->kind;
            state.missiles[n].owner = (uint8)owner;
            state.missiles[n].position = o->projectile.current;
            state.missiles[n].velocity = o->projectile.velocity;
            if (o->kind == 1)
                continue;
            state.missiles[n].active = o->projectile.weapon < 16 && o->projectile.owner->vehicle.weapons[o->projectile.weapon].active == o;
            memcpy(state.missiles[n].rotation, o->projectile.transform.m, sizeof(o->projectile.transform.m));
            state.missiles[n].hit_damage = o->projectile.hit_damage;
            state.missiles[n].impact_force = o->projectile.impact_force;
            state.missiles[n].spread_period = o->projectile.spread_period;
            state.missiles[n].full_homing = o->projectile.full_homing;
            state.missiles[n].collide_world = o->projectile.collide_world != 0;
            state.missiles[n].damage = o->projectile.damage_count;
            state.missiles[n].frame = o->projectile.frame;
            state.missiles[n].speed = o->projectile.speed;
            state.missiles[n].fade = o->projectile.fade_timer;
            state.missiles[n].homing = o->projectile.homing_strength;
            state.missiles[n].timer = o->projectile.frame_timer;
            state.missiles[n].target = owner_id(o->projectile.target);
            state.missiles[n].weapon = o->projectile.weapon;
            state.missiles[n].variant = o->projectile.variant;
            state.missiles[n].age = o->projectile.age;
            state.missiles[n].lifetime = o->projectile.lifetime;
        }
    }
    for (uint32 i = 0; i < state.count; i++)
    {
        GAME_OBJECT *car = actor(i);
        if (!car)
            continue;
        state.present |= 1u << i;
        memcpy(state.centers[i], car->position, sizeof(car->position));
        const VEHICLE_STATE *v = &car->vehicle;
        state.health[i] = (sint16)v->health;
        state.cars[i].freeze = v->freeze_timer;
        state.cars[i].burning = v->burning;
        state.cars[i].invisibility = v->invisibility;
        state.cars[i].travel = v->travel;
        state.cars[i].wheel_speed = v->wheel_speed;
        state.cars[i].gun_side = v->gun_side;
        state.cars[i].gun_cooldown = v->gun_cooldown;
        state.cars[i].reverse_timer = v->reverse_timer;
        state.cars[i].recharge_timer = v->recharge_timer;
        state.cars[i].reset_cooldown = v->reset_cooldown;
        state.cars[i].impact_cooldown = v->impact_cooldown;
        state.cars[i].steering = v->input.steering;
        state.cars[i].throttle = v->input.throttle;
        state.cars[i].brake = v->input.brake;
        state.cars[i].reverse = v->input.reverse;
        state.cars[i].weapon = (uint16)v->input.weapon;
        state.cars[i].gear = (uint16)v->input.gear;
        memcpy(state.cars[i].rotation, v->pose.m, sizeof(state.cars[i].rotation));
        for (uint32 k = 0; k < 3; ++k)
        {
            state.cars[i].translation[k] = (sint16)v->pose.t[k];
            state.cars[i].previous[k] = (sint16)v->previous_origin[k];
            state.cars[i].center[k] = (sint16)v->body_center[k];
        }
        for (uint32 j = 0; j < 4; ++j)
        {
            state.cars[i].wheels[j] = v->wheels[j].phase;
        }
        state.cars[i].turbo = v->turbo_energy;
        state.cars[i].energy = v->command_energy;
        for (uint32 j = 0; j < 16; j++)
        {
            state.cars[i].ammo[j] = v->weapons[j].ammo;
            state.cars[i].cooldown[j] = v->weapons[j].cooldown;
        }
        for (uint32 j = 0; j < 8; j++)
        {
            memcpy(state.cars[i].force[j], v->particles[j].force, 12);
            memcpy(state.cars[i].external[j], v->particles[j].external_force, 12);
            memcpy(state.cars[i].fixed[j], v->particles[j].fixed_position, 12);
            memcpy(state.cars[i].velocity[j], v->particles[j].velocity, 12);
        }
    }
}

static uint32 priority(void)
{
    uint32 value = state.present ^ (state.crown << 8);
    for (uint32 i = 0; i < state.count; ++i)
    {
        value = value * 31 + state.scores[i];
        value = value * 31 + state.deaths[i];
        value = value * 31 + state.health[i];
    }
    return value;
}

static uint32 write_prediction(uint8 *data, uint32 size)
{
    if (size != sizeof(state))
        return 0;
    memcpy(data, &state, size);
    return size;
}

static void publish(void)
{
    if (!urgent && !ending && !admitted_slots && last_members == occupied && confirmed % VERIFY_INTERVAL)
        return;
    capture();
    if (!urgent && !ending && !admitted_slots && last_members == occupied)
        net_session_verify(room, confirmed, priority(), 2 * VERIFY_INTERVAL);
    sint32 result = net_session_state_publish(room, online_match, confirmed, (const uint8 *)&state, sizeof(state));
    if (result != NET_OK)
        online_trace("publish failed %d", result);
    else
    {
        urgent = 0;
        last_members = occupied;
    }
    if (result == NET_OK && admitted_slots)
    {
        online_trace("published admission tick %u slots %u", confirmed, admitted_slots);
        admitted_slots = 0;
    }
}

static sint32 restore_objects(const HEADER *h)
{
    for (GAME_OBJECT *object = object_lists.active; object; object = object->next)
    {
        uint32 kind = object->kind;
        if (kind == 8 || kind == 1 || kind == 10)
            object_request_removal(object);
        else if ((recovering || starting) && (kind == 4 || kind == 5 || kind == 13 || kind == 14 || kind == 26 || kind == 27 || kind == 28 || (kind == 12 && object->timer.action == TIMER_SPAWN_EFFECTS)))
            object_request_removal(object);
    }
    for (uint32 i = 0; i < terrain.object_count; ++i)
    {
        const WORLD_OBJECT *record = &terrain.objects[i];
        if (record->kind != 23)
            continue;
        GAME_OBJECT *o = object_lists.active;
        while (o && (o->removed || o->kind != 23 || o->prop.record != &record->prop))
            o = o->next;
        if (!h->props[i].present)
        {
            if (o)
                object_request_removal(o);
            continue;
        }
        if (!o)
            o = object_create(23, record);
        if (!o)
            return 0;
        o->prop.health = h->props[i].health;
        o->prop.age = h->props[i].age;
        memcpy(o->prop.velocity, h->props[i].velocity, sizeof(o->prop.velocity));
        memcpy(o->prop.transform.m, h->props[i].rotation, sizeof(o->prop.transform.m));
        for (uint32 k = 0; k < 3; ++k)
            o->prop.transform.t[k] = o->position[k] = h->props[i].position[k];
    }
    objects_refresh_cells();
    for (uint32 i = 0; i < h->shots; ++i)
    {
        GAME_OBJECT *owner = actor(h->missiles[i].owner);
        if (!owner)
            return 0;
        const SVECTOR *pos = &h->missiles[i].position;
        if (h->missiles[i].kind == 10)
        {
            uint32 weapon = h->missiles[i].weapon;
            GAME_OBJECT *charge = object_create(10, &(const CHARGE_SPAWN){weapon == 11, owner, &pos->vx});
            if (!charge)
                return 0;
            memcpy(charge->charge.transform.m, h->missiles[i].rotation, sizeof(charge->charge.transform.m));
            charge->charge.transform.t[1] = charge->position[1] = pos->vy;
            owner->vehicle.weapons[weapon].active = charge;
            continue;
        }
        if (h->missiles[i].kind == 1)
        {
            GAME_OBJECT *bullet = object_create(1, &(const BULLET_SPAWN){owner, pos, &h->missiles[i].velocity.vx, 0});
            if (!bullet)
                return 0;
            bullet->projectile.current = bullet->projectile.previous = *pos;
            bullet->projectile.velocity = h->missiles[i].velocity;
            memcpy(bullet->position, pos, sizeof(bullet->position));
            continue;
        }
        MATRIX aim = owner->vehicle.pose;
        GAME_OBJECT *shot = object_create(8, &(const PROJECTILE_SPAWN){h->missiles[i].weapon, h->missiles[i].variant, owner, actor(h->missiles[i].target), pos, &aim, 1});
        if (!shot)
            return 0;
        memcpy(shot->projectile.transform.m, h->missiles[i].rotation, sizeof(shot->projectile.transform.m));
        shot->projectile.hit_damage = h->missiles[i].hit_damage;
        shot->projectile.impact_force = h->missiles[i].impact_force;
        shot->projectile.spread_period = h->missiles[i].spread_period;
        shot->projectile.full_homing = h->missiles[i].full_homing;
        shot->projectile.collide_world = h->missiles[i].collide_world;
        shot->projectile.speed = h->missiles[i].speed;
        shot->projectile.fade_timer = h->missiles[i].fade;
        shot->projectile.homing_strength = h->missiles[i].homing;
        shot->projectile.damage_count = h->missiles[i].damage;
        shot->projectile.frame_timer = h->missiles[i].timer;
        if (h->missiles[i].frame < terrain.effect_animations[3].count)
            shot->projectile.frame = h->missiles[i].frame;
        if (h->missiles[i].active)
            owner->vehicle.weapons[h->missiles[i].weapon].active = shot;
        shot->projectile.current = shot->projectile.previous = *pos;
        shot->projectile.velocity = h->missiles[i].velocity;
        shot->projectile.age = h->missiles[i].age;
        shot->projectile.lifetime = h->missiles[i].lifetime;
    }
    return 1;
}

static sint32 correct(const HEADER *h, sint32 jump)
{
    for (uint32 i = 0; i < terrain.sector_count; ++i)
    {
        WORLD_SECTOR *sector = &terrain.sectors[i];
        uint32 next = h->sector_stage[i];
        if (next >= sector->stage_count || sector->moving)
            continue;
        sector->damage = h->sector_damage[i];
        if (sector->current == next)
            continue;
        world_set_stage_visibility(sector, sector->current, 0);
        world_set_sector_collision(sector, 0);
        sector->current = (uint8)next;
        world_set_stage_visibility(sector, next, 1);
        world_set_sector_collision(sector, 1);
        world_set_navigation_frame(sector->resource, (sint16)next);
    }
    uint32 item = 0;
    for (GAME_OBJECT *o = object_lists.active; o && item < h->pickups; o = o->next)
    {
        if (o->kind != 2 || o->removed)
            continue;
        o->pickup.state = h->items[item].state;
        o->pickup.elapsed = h->items[item].elapsed;
        o->pickup.units = h->items[item].units;
        o->pickup.delay = h->items[item].delay;
        o->pickup.angle = h->items[item].angle;
        o->pickup.kind = h->items[item++].kind;
        o->pickup.geometry = &terrain.pickup_meshes[o->pickup.kind];
    }
    const STEP *last = &h->step;
    for (uint32 i = 0; i < state.count; i++)
    {
        if (match_settings.vehicle_types[i] != h->choices[i])
            set_model(i, h->choices[i]);
        GAME_OBJECT *car = actor(i);
        if (!(h->present & (1u << i)))
        {
            if (car)
                object_request_removal(car);
            continue;
        }
        if (!car)
            car = match_spawn_vehicle(i, 0, 0, 0, 0, 0, 0, 0);
        if (!car)
            return 0;
        VEHICLE_STATE *v = &car->vehicle;
        v->player = online_index(i);
        v->controller = last->humans & (1u << i) ? CONTROL_PLAYER : CONTROL_AI;
        v->role = v->controller == CONTROL_PLAYER ? 1 : 2;
        controls[i] = last->buttons[i];
        if (h->health[i] >= 0 && h->health[i] <= v->max_health)
            v->health = h->health[i];
        v->freeze_timer = h->cars[i].freeze;
        if (jump)
        {
            hd_forget_object(car);
            memset(&v->input, 0, sizeof(v->input));
        }
        v->burning = h->cars[i].burning;
        v->invisibility = h->cars[i].invisibility;
        v->travel = h->cars[i].travel;
        v->wheel_speed = h->cars[i].wheel_speed;
        v->gun_side = h->cars[i].gun_side;
        v->gun_cooldown = h->cars[i].gun_cooldown;
        v->reverse_timer = h->cars[i].reverse_timer;
        v->recharge_timer = h->cars[i].recharge_timer;
        v->reset_cooldown = h->cars[i].reset_cooldown;
        v->impact_cooldown = h->cars[i].impact_cooldown;
        v->input.steering = h->cars[i].steering;
        v->input.throttle = h->cars[i].throttle;
        v->input.brake = h->cars[i].brake;
        v->input.reverse = h->cars[i].reverse;

        if (h->cars[i].weapon < 16)
            v->input.weapon = h->cars[i].weapon;
        if (h->cars[i].gear < 6)
            v->input.gear = h->cars[i].gear;
        memcpy(v->pose.m, h->cars[i].rotation, sizeof(h->cars[i].rotation));
        for (uint32 j = 0; j < 4; ++j)
        {
            v->wheels[j].phase = h->cars[i].wheels[j];
        }
        if (h->cars[i].turbo <= v->turbo_capacity)
            v->turbo_energy = h->cars[i].turbo;
        if (h->cars[i].energy <= v->command_capacity)
            v->command_energy = h->cars[i].energy;
        for (uint32 j = 0; j < 16; j++)
        {
            v->weapons[j].cooldown = h->cars[i].cooldown[j];
            sint16 ammo = h->cars[i].ammo[j];
            if (ammo >= -1 && ammo <= 999)
                v->weapons[j].ammo = ammo;
        }
        for (uint32 k = 0; k < 3; k++)
        {
            car->position[k] = h->centers[i][k];
            v->pose.t[k] = h->cars[i].translation[k];
            v->body_center[k] = h->cars[i].center[k];
            v->previous_origin[k] = h->cars[i].previous[k];
            for (uint32 j = 0; j < 8; j++)
            {
                VEHICLE_PARTICLE *p = &v->particles[j];
                uint32 fixed = h->cars[i].fixed[j][k];
                uint32 velocity = h->cars[i].velocity[j][k];
                sint32 next = (sint32)(fixed + 2048) >> 12;
                if (next >= -32768 && next <= 32767 && (sint32)velocity >= -0x1000000 && (sint32)velocity <= 0x1000000)
                {
                    p->force[k] = h->cars[i].force[j][k];
                    p->external_force[k] = h->cars[i].external[j][k];
                    p->previous[k] = jump ? (sint16)next : (sint16)(p->previous[k] + next - p->position[k]);
                    p->position[k] = (sint16)next;
                    p->fixed_position[k] = fixed;
                    p->velocity[k] = velocity;
                }
            }
        }
    }
    if (!restore_objects(h))
        return 0;
    objects_refresh_cells();
    state = *h;
    match_seed_random(h->random);
    return 1;
}

static HEADER incoming;

static sint32 receive(void)
{
    NET_SESSION_STATE wire;
    if (net_session_state_read(room, online_match, &wire) != NET_OK || wire.tick <= target || wire.size != sizeof(HEADER))
        return 0;
    HEADER h;
    memcpy(&h, wire.data, sizeof(h));
    if (h.reserved || h.magic != MAGIC || h.match != online_match || h.count != state.count || h.stage >= 8 || !h.tick || h.tick != wire.tick || h.origin >= h.tick || (h.present >> h.count) || h.crown >= h.count || h.pickups > PICKUPS || h.shots > SHOTS)
        return 0;
    if (online_slot >= h.count || h.tokens[online_slot] != lobby->token || !h.generations[online_slot] || h.generations[online_slot] != net_session_connection(room, lobby->token))
        return 0;
    for (uint32 i = 0; i < h.shots; ++i)
    {
        if (h.missiles[i].kind == 10 && h.missiles[i].weapon != 5 && h.missiles[i].weapon != 11)
            return 0;
        if ((h.missiles[i].kind != 1 && h.missiles[i].kind != 8 && h.missiles[i].kind != 10) || h.missiles[i].owner >= h.count || !(h.present & (1u << h.missiles[i].owner)) || h.missiles[i].variant >= 24 || h.missiles[i].weapon >= 16 || (h.missiles[i].target != 255 && h.missiles[i].target >= h.count))
            return 0;
    }
    for (uint32 i = 0; i < 8; i++)
    {
        if ((uint16)h.cars[i].gun_side > 1 || h.choices[i] >= 14 || h.deaths[i] > h.tick || h.scores[i] < 0 || (uint64)h.scores[i] > (uint64)h.tick * 8 || h.removed[i] > h.tick)
            return 0;
    }
    for (uint32 i = 0; i < h.pickups; ++i)
    {
        if (h.items[i].kind >= 17 || h.items[i].state > PICKUP_ACTIVE)
            return 0;
    }
    {
        const STEP *step = &h.step;
        if (step->reserved || ((step->active | step->analog) >> h.count) || (step->humans & ~step->active))
            return 0;
    }
    last_packet = (uint32)xport_frame();
    target = h.tick;
    incoming = h;
    uint32 ack = online_slot < 8 ? wire.source[online_slot] : 0;
    if (ack > last_ack && ack <= command && command - ack < 128)
    {
        roundtrip = ((uint32)xport_frame() - sent_at[ack % 128]) * 1000 / 60;
        last_ack = ack;
    }
    if (campaign_stage != h.stage)
    {
        if (online_slot >= 8)
            return 0;
        memcpy(state.choices, h.choices, sizeof(h.choices));
        state.origin = h.origin;
        memset(state.removed, 0, sizeof(state.removed));
        campaign_stage = h.stage;
        restoring = 1;
        match_settings.flow.requested_mode = 3;
        return 0;
    }
    return 1;
}
#endif

#if USE_NET
static void finish(uint32 winner)
{
    NET_SESSION_STANDINGS end = {.elapsed = confirmed, .winner = winner};
    for (uint32 i = 0; i < 8; i++)
    {
        end.choices[i] = i < state.count ? state.choices[i] : 255;
        end.scores[i] = state.scores[i];
        if (i < state.count)
            snprintf(end.names[i], 17, "%.16s", names[i]);
    }
    if (net_session_finish(room, online_match, confirmed, state.tokens, &end) == NET_OK)
        online_trace("finish %u %u", winner, confirmed);
}

static uint32 outcome(void)
{
    uint32 winner = 0, alive = 0, last = 0;
    sint32 best = -1;
    for (uint32 i = 0; i < state.count; i++)
    {
        if (actor(i))
        {
            alive |= 1u << i;
            last = i;
        }
        sint32 score = 0;
        for (uint32 j = 0; j < state.count; j++)
        {
            if (team(i) == team(j))
                score += state.scores[j];
        }
        if (score > best)
        {
            best = score;
            winner = i;
        }
    }
    if (rule == SURVIVAL && confirmed > 30 && !(alive & (alive - 1)))
        return last + 1;
    if (rule == CAMPAIGN)
    {
        if (!(alive & 3))
            return 3;
        if (!(alive & ~3u))
        {
            if (campaign_stage == 7)
                return last + 1;
            ++campaign_stage;
            state.stage = campaign_stage;
            state.origin = confirmed;
            memset(state.removed, 0, sizeof(state.removed));
            restoring = 1;
            match_settings.flow.requested_mode = 3;
        }
    }
    else if (rule != SURVIVAL && best >= (sint32)goal)
        return winner + 1;
    return 0;
}

static void record(const NET_SESSION_FRAME *frame)
{
    STEP *step = &state.step;
    memset(step, 0, sizeof(*step));
    step->humans = (uint8)occupied;
    step->active = (uint8)((lobby->room.settings.fill_bots || rule == CAMPAIGN) ? (1u << state.count) - 1 : occupied);
    for (uint32 i = 0; i < state.count; i++)
    {
        const NET_SESSION_INPUT *c = &frame->commands[i];
        step->buttons[i] = c->buttons & ~PADstart;
        memcpy(step->axes[i], &c->axes, 4);
        if (c->type == 3)
            step->analog |= 1u << i;
    }
    apply(step);
}

static void commit(void)
{
    const HEADER *predicted = &predictions[(target / VERIFY_INTERVAL) & 1];
    if (!recovering && !starting && predicted->tick == target && !memcmp(predicted, &incoming, sizeof(incoming)))
    {
        net_session_state_applied(room, target);
        return;
    }
    predictions[0].tick = predictions[1].tick = 0;
    uint32 local_buttons = controls[online_slot];
    confirmed = target;
    online_applying = 1;
    sint32 restored = correct(&incoming, recovering || starting);
    online_applying = 0;
    if (!restored)
    {
        online_trace("world restore failed at %u", confirmed);
        online_leave();
        return;
    }
    assigned = 1;
    if (!recovering && !starting)
        controls[online_slot] = local_buttons;
    match_iteration = confirmed - state.origin;
    if (recovering || starting)
    {
        frame_render.cameras[0].reset = 1;
        hud_reset_messages();
        memset(sent_at, 0, sizeof(sent_at));
        last_ack = command;
        roundtrip = 0;
        for (uint32 i = 0; i < state.count; ++i)
        {
            PAD_INPUT *pad = &pad_inputs[online_index(i)];
            pad->previous = pad->buttons = (uint16)controls[i];
            pad->pressed = pad->released = 0;
        }
        online_trace("checkpoint tick %u size %u generation %u shots %u", confirmed, (uint32)sizeof(incoming), state.generations[online_slot], state.shots);
    }
    net_session_state_applied(room, confirmed);
    recovering = 0;
    if (promoted)
    {
        command = confirmed;
        promoted = 0;
    }
}

static void local_input(NET_SESSION_INPUT *input)
{
    const PAD_INPUT *pad = &pad_inputs[0];
    uint32 key = pad->buttons & ~previous_keys;
    previous_keys = pad->buttons;
    /* consume the lobby start press while the first world is loading */
    if (!starting && (key & PADstart))
    {
        online_trace("local pause %d at %u", !paused, confirmed);
        paused = !paused;
        pause_choice = 0;
    }
    board = (pad->buttons & (PADL1 | PADR1)) == (PADL1 | PADR1);
    if (paused)
    {
        if (key & (PADLup | PADLdown))
            pause_choice ^= 1;
        if (key & PADRup)
            paused = 0;
        if (key & PADRdown)
        {
            if (pause_choice)
                online_leave();
            paused = 0;
        }
    }
    else if (!starting && !recovering)
    {
        input->buttons = board ? 0 : pad->buttons & ~PADstart;
        if (key & PADselect)
        {
            GAME_CAMERA *cam = &frame_render.cameras[0];
            cam->mode = (cam->mode + 1) % 4;
            cam->reset = 1;
        }
        input->raw_buttons = input->buttons;
        if (pad->type == 0x73)
        {
            input->type = 3;
            memcpy(&input->axes, pad->axes, 4);
        }
        if (!actor(online_slot) && (key & PADRdown))
            watching = (watching + 1) % state.count;
    }
}

sint32 online_begin(void)
{
    NET_SESSION_INPUT input = {0, 0, 0x80808080, 2};
    local_input(&input);
    if (!online_match)
        return 0;
    if (lobby->finished && (host() || target >= lobby->finished))
    {
        online_result();
        return 0;
    }
    if (!lobby->prepared)
        return 0;
    if (!host() && (uint32)xport_frame() - last_packet > 180)
        recovering = 1;
    bind_players();
    if (epoch != lobby->room.directory.epoch)
    {
        epoch = lobby->room.directory.epoch;
        command = last_ack = 0;
        last_wire = (NET_SESSION_INPUT){0};
        target = last_prediction = 0;
        predictions[0].tick = predictions[1].tick = 0;
        urgent = 1;
        admitted_slots = 0;
        promoted = host();
        recovering = 1;
        online_trace("epoch %u host %d", epoch, host());
    }
    if (online_slot >= state.count || !(lobby->loaded & (1u << online_slot)))
        return 0;
    if (!host() || promoted)
    {
        sint32 fresh = receive();
        if (match_settings.flow.requested_mode)
            return 0;
        if (fresh)
        {
            sint32 resuming = recovering || starting;
            commit();
            if (!online_match)
                return 0;
            if (resuming || lobby->finished)
            {
                starting = 0;
                observe();
                return 2;
            }
        }
        else if (promoted && !confirmed)
            promoted = recovering = 0;
        else if (recovering || !assigned)
            return 0;
    }
    if (host())
    {
        if (net_session_handoff_wait(room, xport_frame()))
            return 0;
        admit();
    }
    starting = 0;
    if (host() && !promoted && ending)
    {
        publish();
        finish(ending - 1);
        return 0;
    }
    NET_SESSION_FRAME frame;
    /* sample replaceable axes on the fixed step clock, never delay a button edge */
    NET_SESSION_INPUT wire = input;
    if (command && (command + 1) % AXIS_INTERVAL && input.type == last_wire.type &&
        input.buttons == last_wire.buttons && input.raw_buttons == last_wire.raw_buttons)
        wire.axes = last_wire.axes;
    if (lobby->finished || net_session_step(room, online_match, command + 1, &wire, &frame) != NET_OK)
        return 0;
    last_wire = wire;
    frame.commands[online_slot] = input;
    ++command;
    sent_at[command % 128] = (uint32)xport_frame();
    record(&frame);
    return 1;
}

void online_end(void)
{
    ++confirmed;
    if (host())
    {
        ending = outcome();
        publish();
        if (ending)
            finish(ending - 1);
    }
    else if (!last_prediction || (!(confirmed % VERIFY_INTERVAL) && confirmed > last_prediction))
    {
        capture();
        net_session_verify(room, confirmed, priority(), 0);
        if (net_session_predict(room, online_match, confirmed, sizeof(state), write_prediction) == NET_OK)
        {
            predictions[(confirmed / VERIFY_INTERVAL) & 1] = state;
            last_prediction = confirmed;
        }
    }
    net_session_flush(room);
    observe();
    #ifndef AP_WEB
    if (confirmed % 15 == 0 && getenv("TM3_ONLINE_TRACE"))
    {
        for (uint32 i = 0; i < state.count; ++i)
        {
            NET_STATS stats;
            if (i != online_slot && state.tokens[i] && net_session_peer_stats(room, state.tokens[i], &stats) == NET_OK)
                online_trace("meter %u %u %u %d %u", confirmed, (uint32)stats.sent_bytes, (uint32)stats.sent_messages, stats.relay, controls[i]);
        }
    }
    #endif
    if (confirmed == 1 || confirmed % 60 == 0)
    {
        for (uint32 i = 0; i < state.count && i < 2; ++i)
        {
            GAME_OBJECT *car = actor(i);
            if (car)
                online_trace("actor %u model %u pad %u camera %d", i, car->vehicle.type, car->vehicle.player, car == frame_render.cameras[0].vehicle);
        }
        online_trace("tick %u owner %d slot %u cars %u camera %u cmd %u ack %u rng %u", confirmed, host(), online_slot, match_settings.registry.count, watching, command, last_ack, match_random_state());
    }
}

static void labels(void)
{
    GAME_CAMERA *cam = &frame_render.cameras[0];
    for (uint32 i = 0; i < state.count; i++)
    {
        GAME_OBJECT *car = actor(i);
        if (!car || car == cam->vehicle || !(occupied & (1u << i)))
            continue;
        sint32 pos[3];
        for (uint32 a = 0; a < 3; a++)
        {
            sint64 value = 0;
            for (uint32 b = 0; b < 3; b++)
            {
                value += (sint64)cam->view.m[a][b] * car->position[b];
            }
            pos[a] = (sint32)(value >> 12) + cam->view.t[a];
        }
        if (pos[2] < 160 || pos[2] > 5000)
            continue;
        sint32 x = 160 + pos[0] * 256 / pos[2];
        sint32 y = 120 + (pos[1] - 160) * 256 / pos[2];
        if (x > 48 && x < 272 && y > 20 && y < 210)
            online_label(names[i], x, y, 0);
    }
}

void online_hud(void)
{
    if (paused)
    {
        online_line(76, 0, "MATCH IN PROGRESS");
        online_line(102, !pause_choice, "RESUME");
        online_line(122, pause_choice, "LEAVE MATCH");
    }
    else if (recovering && !starting)
        online_line(108, 1, "CONNECTION INTERRUPTED");
    else if (board)
    {
        online_line(26, 1, "%s  K  D", rules[rule]);
        for (uint32 i = 0; i < state.count; i++)
        {
            online_line(48 + i * 16, i == online_slot, "%s%.12s  %d  %u", rule == JUGGERNAUT && state.crown == i ? "*" : "", names[i], state.scores[i], state.deaths[i]);
        }
        if (!host() && roundtrip)
            online_line(193, 0, "INPUT ACK  %u MS", roundtrip);
    }
    else
    {
        labels();
        if (watching != online_slot && watching < state.count)
            online_line(195, 1, "WATCHING %s", names[watching]);
        if (rule == TEAMS)
            online_line(10, 0, "TEAM %u", team(online_slot) + 1);
        else if (rule == JUGGERNAUT)
            online_line(10, 1, "JUGGERNAUT %s", names[state.crown]);
        else if (online_slot < 8)
            online_line(10, 0, "%d", state.scores[online_slot]);
    }
}
#endif
