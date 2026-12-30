#include "game.h"
#include "online.h"

typedef struct
{
    uint8 opponents[3];
    sint8 boss;
    uint32 track_offset;
} TOURNAMENT_STAGE;

/* stage rules from SCUS_942.49 at 0x8007ea18 */
static const TOURNAMENT_STAGE stages[8] = {
    {{2, 2, 2}, -1, 0},
    {{3, 3, 3}, 14, 3},
    {{3, 3, 3}, -1, 0},
    {{5, 5, 5}, -1, 0},
    {{6, 6, 6}, 7,  2},
    {{6, 6, 6}, -1, 0},
    {{6, 6, 6}, -1, 0},
    {{5, 5, 5}, 15, 1},
};

uint32 match_iteration;
static uint32 random_state;

uint32 match_get_iteration(void)
{
    FUNCTION_MARKER(0x80039FC8, "SCUS_942.49");
    return match_iteration;
}

uint32 match_random(void)
{
    FUNCTION_MARKER(0x80039FD4, "SCUS_942.49");
    random_state = random_state * 1103515245 + 12345;
    return random_state >> 16 & 0x7FFF;
}

void match_seed_random(uint32 seed)
{
    FUNCTION_MARKER(0x80039FFC, "SCUS_942.49");
    random_state = seed;
}

uint32 match_random_state(void)
{
    FUNCTION_MARKER(0x8003A008, "SCUS_942.49");
    return random_state;
}

void match_request_mode(uint32 value)
{
    FUNCTION_MARKER(0x800443D0, "SCUS_942.49");
    match_settings.flow.requested_mode = value;
}

uint32 match_needs_reset(void)
{
    FUNCTION_MARKER(0x800447A0, "SCUS_942.49");
    return match_settings.game_type == 1 ? match_settings.battle.reset_display : 1;
}

sint32 match_choose_random_opponent(void)
{
    FUNCTION_MARKER(0x80044AE0, "SCUS_942.49");
    for (;;)
    {
        sint32 candidate = (sint32)match_random() % 16;
        uint32 index = 0;
        while (index < 8 && candidate != stages[index].boss)
        {
            ++index;
        }
        if (index == 8)
            return candidate;
    }
}

void match_prepare_tournament(void)
{
    FUNCTION_MARKER(0x800447D4, "SCUS_942.49");
    uint32 index;
    uint32 sum;
    uint32 players;
    uint32 extra;
    if (match_settings.tournament.new_game)
    {
        index = 0;
        sint32 count = match_settings.human_players;
        if (count > 0)
        {
            do
            {
                match_settings.players[index].lives = 2;
                match_settings.players[index].eliminated = 0;
                count = match_settings.human_players;
                ++index;
            } while ((sint32)index < count);
        }
        index = match_settings.human_players;
        sum = index + match_settings.tournament.allies;
        while ((sint32)index < (sint32)sum)
        {
            match_settings.players[index].lives = 2;
            match_settings.players[index].eliminated = 1;
            players = match_settings.human_players;
            extra = match_settings.tournament.allies;
            ++index;
            sum = players + extra;
        }
        if (match_settings.tournament.password_entered)
        {
            match_settings.tournament.password_entered = 0;
            menu_settings.tournament.password_entered = 0;
        }
        else
            match_settings.stage = 0;
        match_settings.tournament.ending_movie = 0xFFFFFFFF;
    }
    else
    {
        match_settings.stage += 1;
    }
    uint32 stage = match_settings.stage;
    uint32 difficulty = match_settings.difficulty;
    players = match_settings.human_players;
    extra = match_settings.tournament.allies;
    XASSERT(stage < 8 && difficulty < 3);
    const TOURNAMENT_STAGE *row = &stages[stage];
    sint32 special;
    uint32 requested = row->opponents[difficulty];
    uint32 limit = (row->boss == -1 ? 8 : 7) - (players + extra);
    uint32 difference = requested - limit;
    uint32 opponents;
    match_settings.opponents = limit + (difference & (sint32)difference >> 31);
    opponents = match_settings.opponents;
    match_settings.participant_count = match_settings.human_players + match_settings.tournament.allies + opponents;
    uint32 selected = 0;
    if ((sint32)opponents > 0)
    {
        for (;;)
        {
            sint32 random = match_random();
            uint32 candidate = random % 16;
            uint32 scan = 0;
            for (; scan < 8; ++scan)
            {
                if (candidate == stages[scan].boss)
                    break;
            }
            if (scan < 8)
                continue;
            sum = match_settings.human_players + match_settings.tournament.allies + selected;
            uint32 duplicate = 0;
            for (scan = 0; (sint32)scan < (sint32)sum; ++scan)
            {
                if (candidate == match_settings.vehicle_types[scan])
                    duplicate = 1;
            }
            if (duplicate)
                continue;
            sum = match_settings.human_players + match_settings.tournament.allies + selected;
            match_settings.vehicle_types[sum] = candidate;
            opponents = match_settings.opponents;
            ++selected;
            if ((sint32)selected >= (sint32)opponents)
                break;
        }
    }
    sum = match_settings.participant_count;
    if ((sint32)sum < 16)
    {
        special = stages[match_settings.stage].boss;
        match_settings.vehicle_types[sum] = special == -1 ? 16 : special;
    }
    match_settings.tournament.wave_spawned = 0;
    match_settings.tournament.new_game = 0;
    match_settings.tournament.boss_pending = 0;
    match_settings.tournament.boss_active = 0;
    match_settings.tournament.completed = 0;
    match_settings.tournament.stage_cleared = 0;
    match_settings.tournament.regeneration_notice = 0;
}

void match_prepare_battle(void)
{
    FUNCTION_MARKER(0x80044B5C, "SCUS_942.49");
    sint32 count = match_settings.human_players;
    match_settings.tournament.password_entered = 0;
    menu_settings.tournament.password_entered = 0;
    uint32 index = 0;
    if (count > 0)
    {
        do
        {
            match_settings.players[index].lives = 0;
            count = match_settings.human_players;
            ++index;
        } while ((sint32)index < count);
    }
    if (match_settings.battle.first_round)
    {
        count = match_settings.human_players;
        match_settings.battle.reset_display = 1;
        index = 0;
        if (count > 0)
        {
            do
            {
                match_settings.players[index].wins = 0;
                match_settings.players[index].losses = 0;
                count = match_settings.human_players;
                ++index;
            } while ((sint32)index < count);
        }
        match_settings.battle.rounds = 0;
    }
    else
    {
        uint32 enabled = 1;
        if (!match_settings.battle.rotate_stages)
        {
            enabled = match_settings.battle.opponent_selection && match_settings.battle.opponent_selection != 2;
        }
        match_settings.battle.reset_display = enabled;
        if (match_settings.battle.rotate_stages == 1)
        {
            uint32 stage = match_settings.stage + 1;
            match_settings.stage = stage;
            if (stage >= 8)
                match_settings.stage = 0;
        }
    }
    if (match_settings.battle.opponent_selection == 1 || !match_settings.battle.opponent_selection && match_settings.battle.first_round)
    {
        uint32 selected = 0;
        count = match_settings.opponents;
        if (count > 0)
        {
            for (;;)
            {
                uint32 candidate = match_choose_random_opponent();
                uint32 total = match_settings.human_players + selected;
                uint32 duplicate = 0;
                for (index = 0; (sint32)index < (sint32)total; ++index)
                {
                    if (candidate == match_settings.vehicle_types[index])
                        duplicate = 1;
                }
                if (duplicate)
                    continue;
                total = match_settings.human_players + selected;
                match_settings.vehicle_types[total] = candidate;
                count = match_settings.opponents;
                ++selected;
                if ((sint32)selected >= count)
                    break;
            }
        }
    }
    match_settings.battle.first_round = 0;
    match_settings.battle.winner = 0xFFFFFFFF;
    match_settings.battle.results_visible = 0;
    match_settings.battle.next_mode = 0;
    match_settings.battle.can_continue = 0;
}

void vehicle_register(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80046944, "SCUS_942.49");
    VEHICLE_REGISTRY *registry = &match_settings.registry;
    uint32 count = registry->count;
    if (count >= VEHICLE_CAPACITY)
        game_fail("Vehicle registry overflow");
    registry->vehicles[count] = vehicle;
    sint32 threshold = match_settings.human_players;
    registry->count += 1;
    if (((sint32)vehicle->vehicle.actor) < threshold)
    {
        registry->players += 1;
    }
    else
    {
        registry->opponents += 1;
    }
    uint32 player = vehicle->vehicle.player;
    if ((sint32)player >= ((sint32)match_settings.local_players))
        return;
    XASSERT(player < 4);
    uint32 mode = match_settings.flow.display_mode;
    GAME_CAMERA *camera = &frame_render.cameras[player];
    if (mode == 2)
    {
        camera->vehicle = 0;
        camera->position[0] = 0;
        camera->position[1] = 0;
        camera->position[2] = 0;
    }
    else
    {
        camera->reset = 1;
        camera->vehicle = vehicle;
        uint32 y = vehicle->vehicle.body_center[1];
        uint32 z = vehicle->vehicle.body_center[2];
        camera->position[0] = vehicle->vehicle.body_center[0];
        camera->position[1] = y;
        camera->position[2] = z;
    }
    uint32 y = camera->position[1];
    uint32 z = camera->position[2];
    camera->previous[0] = camera->position[0];
    camera->previous[1] = y;
    camera->previous[2] = z;
}

void vehicle_unregister(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80046F1C, "SCUS_942.49");
    VEHICLE_REGISTRY *registry = &match_settings.registry;
    sint32 count = registry->count;
    uint32 index = 0;
    if (count > 0)
    {
        do
        {
            GAME_OBJECT *entry = registry->vehicles[index];
            if (entry == vehicle)
                goto found;
            ++index;
        } while ((sint32)index < count);
    }
    /* the original also compares the first inactive slot */
    if (index >= VEHICLE_CAPACITY)
        game_fail("Unregistered vehicle");
    GAME_OBJECT *entry = registry->vehicles[index];
    if (entry != vehicle)
        return;
found:
    for (uint32 i = 0; i < 5; ++i)
    {
        if (frame_render.cameras[i].vehicle == vehicle)
            frame_render.cameras[i].vehicle = 0;
    }
#if USE_NET
    if (online_match && match_settings.in_progress)
        online_removed(vehicle);
    else
#endif
        if (match_settings.in_progress)
    {
        if (match_settings.game_type == 0)
        {
            match_schedule_respawn(vehicle->vehicle.actor, vehicle->vehicle.player);
        }
        else if (match_settings.game_type == 1)
        {
            hud_notify_match_loss(vehicle->vehicle.actor, vehicle->vehicle.player);
        }
    }
    sint32 last = registry->count - 1;
    if ((sint32)index < last)
    {
        do
        {
            uint32 next_index = index + 1;
            GAME_OBJECT *next = registry->vehicles[next_index];
            registry->vehicles[index] = next;
            last = registry->count - 1;
            index = next_index;
        } while ((sint32)index < last);
    }
    sint32 threshold = match_settings.human_players;
    registry->count -= 1;
    if (((sint32)vehicle->vehicle.actor) < threshold)
    {
        registry->players -= 1;
    }
    else
    {
        registry->opponents -= 1;
    }
}

uint32 match_spawn_initial_wave(void)
{
    FUNCTION_MARKER(0x800451B0, "SCUS_942.49");
    uint32 difference = terrain.environment.wave_capacity + match_settings.human_players + match_settings.tournament.allies - match_settings.participant_count;
    uint32 adjustment = difference & ((sint32)difference >> 31);
    sint32 count = adjustment + match_settings.participant_count;
    if (count <= 0)
        return adjustment;
    uint32 index = 0;
    do
    {
        match_spawn_vehicle(index, 0, 0, 0, 0, 0, 0, 0);
        ++index;
    } while ((sint32)index < count);
    return 0;
}

uint32 match_spawn_all(void)
{
    FUNCTION_MARKER(0x8004524C, "SCUS_942.49");
    uint32 total = match_settings.participant_count;
    if ((sint32)total <= 0)
        return total;
    uint32 index = 0;
    do
    {
        match_spawn_vehicle(index, 0, 0, 0, 0, 0, 0, 0);
        total = match_settings.participant_count;
        ++index;
    } while ((sint32)index < (sint32)total);
    return 0;
}

GAME_OBJECT *match_spawn_vehicle(uint32 id, uint32 explicit_spawn, uint32 x, uint32 y, uint32 z, uint32 axis_x, uint32 axis_y, uint32 axis_z)
{
    FUNCTION_MARKER(0x800443DC, "SCUS_942.49");
    uint32 role = 2;
    uint32 selected = 0;
    uint32 slot = id;
    sint16 position[3];
    sint16 direction[3];
    if (match_settings.flow.current_mode != 1)
    {
        uint32 eligible;
        if (!match_settings.game_type)
        {
            eligible = (sint32)id < (sint32)(match_settings.human_players + match_settings.tournament.allies);
        }
        else
            eligible = (sint32)id < (sint32)match_settings.human_players;
        if (eligible)
            role = (sint32)id < (sint32)match_settings.human_players;
    }
    if (explicit_spawn)
    {
        position[0] = x;
        position[1] = y;
        position[2] = z;
        direction[0] = axis_x;
        direction[1] = axis_y;
        direction[2] = axis_z;
    }
    else
    {
        if (match_settings.registry.count)
        {
            sint32 farthest = 0;
            for (uint32 index = 0; index < 64; ++index)
            {
                const WORLD_SPAWN *spawn = &terrain.spawns[index];
                if (!spawn->position.vx && !spawn->position.vz)
                    continue;
                sint32 nearest = 0x7FFFFFFF;
                uint32 other = 0;
                sint32 count = match_settings.registry.count;
                if (count > 0)
                {
                    do
                    {
                        GAME_OBJECT *vehicle = match_settings.registry.vehicles[other];
                        sint32 vx = vehicle->position[0];
                        sint32 vy = vehicle->position[1];
                        sint32 vz = vehicle->position[2];
                        spawn = &terrain.spawns[index];
                        sint32 distance = approximate_length_3d((sint16)(vx - spawn->position.vx), (sint16)(vy - spawn->position.vy), (sint16)(vz - spawn->position.vz));
                        if (distance < nearest)
                            nearest = distance;
                        count = match_settings.registry.count;
                        ++other;
                    } while ((sint32)other < count);
                }
                if (farthest < nearest)
                {
                    farthest = nearest;
                    selected = index;
                }
            }
        }
        else
        {
            const WORLD_SPAWN *spawn;
            do
            {
                selected = (sint32)match_random() % 64;
                spawn = &terrain.spawns[selected];
            } while (!spawn->position.vx && !spawn->position.vz);
        }
        const WORLD_SPAWN *spawn = &terrain.spawns[selected];
        position[0] = spawn->position.vx;
        position[2] = spawn->position.vz;
        uint32 ground = world_ground_height(position[0], position[2]);
        spawn = &terrain.spawns[selected];
        position[1] = ground - 96;
        direction[0] = spawn->direction.vx;
        direction[2] = spawn->direction.vz;
        direction[1] = 0;
    }
    if (match_settings.remote_players && serial_get_role() == 1)
    {
        if ((sint32)id < (sint32)match_settings.human_players)
        {
            slot = id + match_settings.local_players;
            if ((sint32)slot >= (sint32)match_settings.human_players)
                slot = id - match_settings.remote_players;
        }
    }
#if USE_NET
    if (online_match)
        slot = online_index(id);
#endif
    uint32 type = match_settings.vehicle_types[online_match ? id : slot];
    return object_create(0, &(const VEHICLE_SPAWN){type, id, slot, role, position, direction});
}

void match_schedule_respawn(uint32 id, uint32 player)
{
    FUNCTION_MARKER(0x80046AA8, "SCUS_942.49");
    sint32 total;
    uint32 index;
    uint32 lives;
    PLAYER_SETTINGS *record;
    uint32 donor = 0xFFFFFFFF;

    if (id == match_settings.participant_count)
        return;
    if ((sint32)id >= (sint32)(match_settings.human_players + match_settings.tournament.allies))
    {
        for (index = 0; index < 128; ++index)
        {
            const WORLD_MARKER *marker = &terrain.markers[index];
            uint32 sector_index;
            SVECTOR axis;
            uint32 x;
            uint32 y;
            uint32 z;
            if (marker->kind != 4)
                continue;
            sector_index = marker->sector;
            if (sector_index >= terrain.sector_count)
                game_fail("Invalid vehicle spawn sector");
            const WORLD_SECTOR *sector = &terrain.sectors[sector_index];
            if (sector->current >= sector->stage_count - 1)
                continue;
            axis.vx = (sint32)match_random() % 128 - 64;
            axis.vy = (sint32)match_random() % 128 - 64;
            axis.vz = (sint32)match_random() % 128 - 64;
            VectorNormalSS(&axis, &axis);
            x = marker->x;
            y = marker->y;
            z = marker->z;
            object_create(12, (const uint32[]){150, TIMER_SPAWN_VEHICLE, 8, id, 1, x, y, z, (uint32)axis.vx, (uint32)axis.vy, (uint32)axis.vz});
        }
        return;
    }
    if ((sint32)id >= (sint32)match_settings.human_players)
    {
        sint32 count = match_settings.local_players;
        index = 0;
        while ((sint32)index < count)
        {
            hud_message(index, "CPU ALLY WAS KILLED");
            count = match_settings.local_players;
            ++index;
        }
    }
    if (match_settings.tournament.shared_lives == 0)
    {
        record = &match_settings.players[player];
        lives = record->lives;
        if ((sint32)lives <= 0)
        {
            hud_message(player, "NO LIVES LEFT");
            record->eliminated = 1;
            return;
        }
        if ((sint32)lives >= 2)
            hud_message(player, "%d LIVES LEFT", lives);
        else
            hud_message(player, "1 LIFE LEFT", lives);
        record = &match_settings.players[player];
        record->lives -= 1;
    }
    else
    {
        lives = 0;
        total = match_settings.human_players + match_settings.tournament.allies;
        for (index = 0; (sint32)index < total; ++index)
        {
            uint32 available = match_settings.players[index].lives;
            lives += available;
            if ((sint32)available > 0 && index != player && donor == 0xFFFFFFFF)
                donor = index;
        }
        if ((sint32)lives <= 0)
        {
            hud_message(player, "NO LIVES LEFT");
            record = &match_settings.players[player];
            record->eliminated = 1;
            return;
        }
        if ((sint32)lives >= 2)
            hud_message(player, "%d LIVES LEFT", lives);
        else
            hud_message(player, "1 LIFE LEFT", lives);
        record = &match_settings.players[player];
        lives = record->lives;
        if ((sint32)lives > 0)
            record->lives = lives - 1;
        else
        {
            record = &match_settings.players[donor];
            record->lives -= 1;
        }
    }
    object_create(12, (const uint32[]){150, TIMER_SPAWN_VEHICLE, 8, id, 0, 0, 0, 0, 0, 0, 0});
}

void match_set_timed_flag(MATCH_TIMED_FLAG flag, uint32 value)
{
    FUNCTION_MARKER(0x80045314, "SCUS_942.49");
    switch (flag)
    {
        case MATCH_REGENERATION_NOTICE:
            match_settings.tournament.regeneration_notice = value;
            break;
        case MATCH_CAN_CONTINUE:
            match_settings.battle.can_continue = value;
            break;
        default:
            game_fail("Unknown timed match flag");
    }
}

static void match_update_tournament(void)
{
    FUNCTION_MARKER(0x8004531C, "SCUS_942.49");
    sint32 living = match_count_cpu_opponents();
    if (terrain.environment.wave_threshold >= living && !match_settings.tournament.wave_spawned)
    {
        sint32 total = match_settings.participant_count;
        if ((sint32)(terrain.environment.wave_capacity + match_settings.human_players + match_settings.tournament.allies) < total)
        {
            match_settings.tournament.regeneration_notice = 1;
            object_create(12, (const uint32[]){90, TIMER_SET_FLAG, 2, (uint32)MATCH_REGENERATION_NOTICE, 0});
            match_settings.tournament.wave_spawned = 1;
            total = match_settings.participant_count;
            uint32 index = terrain.environment.wave_capacity + match_settings.human_players + match_settings.tournament.allies;
            if ((sint32)index < total)
            {
                do
                {
                    match_spawn_vehicle(index, 0, 0, 0, 0, 0, 0, 0);
                    total = match_settings.participant_count;
                    ++index;
                } while ((sint32)index < total);
            }
            living = match_count_cpu_opponents();
        }
    }
    if (match_settings.registry.players && living)
    {
        if (!match_settings.tournament.boss_pending)
            return;
        if (living > 0)
        {
            match_settings.tournament.boss_pending = 0;
            match_settings.tournament.boss_active = 1;
        }
        return;
    }
    uint32 next_mode;
    if (!living)
    {
        uint32 total = match_settings.participant_count;
        if ((sint32)total < 16 && match_settings.vehicle_types[total] < 16)
        {
            if (match_settings.tournament.boss_pending)
                return;
            if (!match_settings.tournament.boss_active)
            {
                match_settings.tournament.boss_pending = 1;
                object_create(12, (const uint32[]){240, TIMER_SPAWN_VEHICLE, 8, total, 0, 0, 0, 0, 0, 0, 0});
                uint32 tracks = music_track_count();
                uint32 stage = match_settings.stage;
                XASSERT(stage < 8);
                uint32 offset = stages[stage].track_offset;
                object_create(12, (const uint32[]){120, TIMER_PLAY_MUSIC, 4, 2, MUSIC_WITH_INTRO, tracks - (offset + 24), stage});
                return;
            }
            match_settings.tournament.boss_active = 0;
        }
        next_mode = 3;
        if (match_settings.stage == 7)
        {
            next_mode = match_settings.options.in_game_menu ? 1 : 4;
            if (match_settings.human_players + match_settings.tournament.allies == 1 && match_settings.difficulty)
                match_settings.tournament.ending_movie = match_settings.vehicle_types[0] + 2;
            match_settings.tournament.completed = 1;
        }
        else
            match_settings.tournament.stage_cleared = 1;
    }
    else
    {
        sint32 total = match_settings.human_players + match_settings.tournament.allies;
        uint32 finished = 1;
        for (uint32 index = 0; (sint32)index < total; ++index)
        {
            if (!match_settings.players[index].eliminated)
                finished = 0;
        }
        if (!finished)
            return;
        next_mode = match_settings.options.in_game_menu ? 1 : 4;
    }
    object_create(12, (const uint32[]){120, TIMER_REQUEST_MODE, 1, next_mode});
    match_settings.in_progress = 0;
}

static void match_update_battle(void)
{
    FUNCTION_MARKER(0x80045684, "SCUS_942.49");
    if (match_settings.battle.next_mode)
    {
        if (!match_settings.battle.can_continue)
            return;
        sint32 count = match_settings.human_players;
        uint32 pressed = 0;
        for (uint32 index = 0; (sint32)index < count; ++index)
        {
            if (pad_inputs[index].pressed & 64)
                pressed = 1;
        }
        if (pressed)
        {
            uint32 next = match_settings.battle.next_mode;
            object_create(12, (const uint32[]){60, TIMER_REQUEST_MODE, 1, next});
            object_create(22, &(const SOUND_SPAWN){.sample = 17, .flags = 0});
            match_settings.battle.results_visible = 0;
            match_settings.in_progress = 0;
        }
        return;
    }
    if (match_settings.registry.players)
    {
        if (match_settings.registry.players != 1 || match_settings.registry.opponents)
            return;
    }
    if (match_settings.registry.players == 1 && match_settings.human_players == 1 && !match_settings.opponents)
        return;
    uint32 winner = 0xFFFFFFFF;
    sint32 count = match_settings.registry.count;
    for (uint32 index = 0; (sint32)index < count; ++index)
    {
        GAME_OBJECT *vehicle = match_settings.registry.vehicles[index];
        if (vehicle->vehicle.role == 1)
            winner = vehicle->vehicle.player;
    }
    if (match_settings.registry.players == 1)
    {
        XASSERT(winner < 8);
        match_settings.battle.winner = winner;
        ++match_settings.players[winner].wins;
    }
    uint32 index = 0;
    count = match_settings.human_players;
    if (count > 0)
    {
        do
        {
            if (index != winner)
            {
                ++match_settings.players[index].losses;
            }
            count = match_settings.human_players;
            ++index;
        } while ((sint32)index < count);
    }
    uint32 rounds = match_settings.battle.rounds;
    match_settings.battle.results_visible = 1;
    match_settings.battle.rounds = rounds + 1;
    object_create(12, (const uint32[]){150, TIMER_SET_FLAG, 2, (uint32)MATCH_CAN_CONTINUE, 1});
    if (match_settings.flow.current_mode == 1)
    {
        uint32 next = match_settings.options.in_game_menu ? 1 : 4;
        object_create(12, (const uint32[]){120, TIMER_REQUEST_MODE, 1, next});
        match_settings.in_progress = 0;
        return;
    }
    uint32 win_limit = match_settings.battle.count_wins;
    match_settings.battle.next_mode = 3;
    if (!win_limit)
    {
        if (!match_settings.battle.limit)
            return;
        if (match_settings.battle.rounds == match_settings.battle.limit)
        {
            match_settings.battle.next_mode = (match_settings.options.in_game_menu ? 1 : 4);
        }
        return;
    }
    count = match_settings.human_players;
    if (count > 0)
    {
        uint32 limit = match_settings.battle.limit;
        for (index = 0; (sint32)index < count; ++index)
        {
            if (match_settings.players[index].wins == limit)
            {
                match_settings.battle.next_mode = (match_settings.options.in_game_menu ? 1 : 4);
            }
        }
    }
}

void match_update_outcome(void)
{
    FUNCTION_MARKER(0x800459B8, "SCUS_942.49");
    if (!match_settings.in_progress)
        return;
    if (!match_settings.game_type)
        match_update_tournament();
    else if (match_settings.game_type == 1)
        match_update_battle();
}

void match_handle_link_error(uint32 value)
{
    FUNCTION_MARKER(0x8004664C, "SCUS_942.49");
    match_settings.link_error = value;
    match_settings.in_progress = 0;
    object_create(12, (const uint32[]){120, TIMER_REQUEST_MODE, 1, 1});
}
