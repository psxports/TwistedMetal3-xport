#include "batch.h"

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
    {{6, 6, 6}, 7, 2},
    {{6, 6, 6}, -1, 0},
    {{6, 6, 6}, -1, 0},
    {{5, 5, 5}, 15, 1},
};

uint32 match_iteration;
static uint32 random_state;

void match_reset_timing_and_rng(void)
{
    match_iteration = 0;
    random_state = 0;
}

uint32 match_get_iteration(void)
{
    FUNCTION_MARKER(0x80039FC8, "SCUS_942.49");
    return match_iteration;
}

uint32 match_random(void)
{
    FUNCTION_MARKER(0x80039FD4, "SCUS_942.49");
    random_state = random_state * 1103515245u + 12345u;
    return (random_state >> 16) & 0x7FFF;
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

uint32 match_request_mode(uint32 value)
{
    FUNCTION_MARKER(0x800443D0, "SCUS_942.49");
    match_settings.flow.requested_mode = value;
    return 0x800D0000;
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
        sint32 count = (sint32)match_settings.human_players;
        if (count > 0)
        {
            do
            {
                match_settings.players[index].lives = 2;
                match_settings.players[index].eliminated = 0;
                count = (sint32)match_settings.human_players;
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
        uint32 stage = match_settings.stage;
        match_settings.stage = stage + 1;
    }
    uint32 stage = match_settings.stage;
    uint32 difficulty = match_settings.difficulty;
    players = match_settings.human_players;
    extra = match_settings.tournament.allies;
    XASSERT(stage < 8 && difficulty < 3);
    const TOURNAMENT_STAGE *row = &stages[stage];
    sint32 special = row->boss;
    uint32 requested = row->opponents[difficulty];
    uint32 limit = (special == -1 ? 8 : 7) - (players + extra);
    uint32 difference = requested - limit;
    uint32 opponents = limit + (difference & ((sint32)difference >> 31));
    match_settings.opponents = opponents;
    players = match_settings.human_players;
    extra = match_settings.tournament.allies;
    opponents = match_settings.opponents;
    match_settings.participant_count = players + extra + opponents;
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
            players = match_settings.human_players;
            extra = match_settings.tournament.allies;
            sum = players + extra + selected;
            uint32 duplicate = 0;
            for (scan = 0; (sint32)scan < (sint32)sum; ++scan)
            {
                if (candidate == match_settings.vehicle_types[scan])
                    duplicate = 1;
            }
            if (duplicate)
                continue;
            players = match_settings.human_players;
            extra = match_settings.tournament.allies;
            sum = players + extra + selected;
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
        stage = match_settings.stage;
        special = stages[stage].boss;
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
    sint32 count = (sint32)match_settings.human_players;
    match_settings.tournament.password_entered = 0;
    menu_settings.tournament.password_entered = 0;
    uint32 index = 0;
    if (count > 0)
    {
        do
        {
            match_settings.players[index].lives = 0;
            count = (sint32)match_settings.human_players;
            ++index;
        } while ((sint32)index < count);
    }
    if (match_settings.battle.first_round)
    {
        count = (sint32)match_settings.human_players;
        match_settings.battle.reset_display = 1;
        index = 0;
        if (count > 0)
        {
            do
            {
                match_settings.players[index].wins = 0;
                match_settings.players[index].losses = 0;
                count = (sint32)match_settings.human_players;
                ++index;
            } while ((sint32)index < count);
        }
        match_settings.battle.rounds = 0;
    }
    else
    {
        uint32 reset = match_settings.battle.rotate_stages;
        uint32 enabled = 1;
        if (!reset)
        {
            uint32 mode = match_settings.battle.opponent_selection;
            enabled = mode && mode != 2;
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
    uint32 mode = match_settings.battle.opponent_selection;
    if (mode == 1 || (!mode && match_settings.battle.first_round))
    {
        uint32 selected = 0;
        count = (sint32)match_settings.opponents;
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
                count = (sint32)match_settings.opponents;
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
        draft_unimplemented("Vehicle registry overflow");
    registry->vehicles[count] = vehicle;
    count = registry->count;
    sint32 threshold = (sint32)match_settings.human_players;
    registry->count = count + 1;
    sint32 actor_id = (sint32)vehicle->vehicle.actor;
    if (actor_id < threshold)
    {
        uint32 classified = registry->players;
        registry->players = classified + 1;
    }
    else
    {
        uint32 classified = registry->opponents;
        registry->opponents = classified + 1;
    }
    uint32 player = vehicle->vehicle.player;
    sint32 player_count = (sint32)match_settings.local_players;
    if ((sint32)player >= player_count)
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
        uint32 x = r_u32(vehicle + 1580);
        uint32 y = r_u32(vehicle + 1584);
        uint32 z = r_u32(vehicle + 1588);
        camera->position[0] = x;
        camera->position[1] = y;
        camera->position[2] = z;
    }
    uint32 x = camera->position[0];
    uint32 y = camera->position[1];
    uint32 z = camera->position[2];
    camera->previous[0] = x;
    camera->previous[1] = y;
    camera->previous[2] = z;
}

void vehicle_unregister(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80046F1C, "SCUS_942.49");
    VEHICLE_REGISTRY *registry = &match_settings.registry;
    sint32 count = (sint32)registry->count;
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
        draft_unimplemented("Unregistered vehicle");
    GAME_OBJECT *entry = registry->vehicles[index];
    if (entry != vehicle)
        return;
found:
    for (uint32 i = 0; i < 5; ++i)
    {
        if (frame_render.cameras[i].vehicle == vehicle)
            frame_render.cameras[i].vehicle = 0;
    }
    if (match_settings.in_progress)
    {
        uint32 mode = match_settings.game_type;
        if (mode == 0)
        {
            uint32 actor_id = vehicle->vehicle.actor;
            uint32 player = vehicle->vehicle.player;
            match_schedule_respawn(actor_id, player);
        }
        else if (mode == 1)
        {
            uint32 actor_id = vehicle->vehicle.actor;
            uint32 player = vehicle->vehicle.player;
            sub_80046ECC(actor_id, player);
        }
    }
    uint32 last = registry->count - 1;
    if ((sint32)index < (sint32)last)
    {
        do
        {
            uint32 next_index = index + 1;
            GAME_OBJECT *next = registry->vehicles[next_index];
            registry->vehicles[index] = next;
            last = registry->count - 1;
            index = next_index;
        } while ((sint32)index < (sint32)last);
    }
    uint32 current_count = registry->count;
    sint32 threshold = (sint32)match_settings.human_players;
    registry->count = current_count - 1;
    sint32 actor_id = (sint32)vehicle->vehicle.actor;
    uint32 result;
    if (actor_id < threshold)
    {
        result = registry->players - 1;
        registry->players = result;
    }
    else
    {
        result = registry->opponents - 1;
        registry->opponents = result;
    }
}

uint32 match_spawn_initial_wave(void)
{
    FUNCTION_MARKER(0x800451B0, "SCUS_942.49");
    uint32 players = match_settings.human_players;
    uint32 capacity = terrain.environment.wave_capacity;
    uint32 others = match_settings.tournament.allies;
    uint32 total = match_settings.participant_count;
    uint32 difference = capacity + players + others - total;
    uint32 result = difference & ((sint32)difference >> 31);
    uint32 count = result + total;
    if ((sint32)count > 0)
    {
        uint32 index = 0;
        do
        {
            match_spawn_vehicle(index, 0, 0, 0, 0, 0, 0, 0);
            ++index;
        } while ((sint32)index < (sint32)count);
        return 0;
    }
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

uint32 match_spawn_vehicle(uint32 id, uint32 explicit_spawn, uint32 x, uint32 y, uint32 z, uint32 axis_x, uint32 axis_y, uint32 axis_z)
{
    FUNCTION_MARKER(0x800443DC, "SCUS_942.49");
    uint32 role = 2;
    uint32 selected = 0;
    uint32 slot = id;
    sint16 position[3];
    sint16 direction[3];
    if (match_settings.flow.current_mode != 1)
    {
        uint32 setting = match_settings.game_type;
        uint32 players = match_settings.human_players;
        uint32 eligible;
        if (!setting)
        {
            uint32 maximum = players + match_settings.tournament.allies;
            eligible = (sint32)id < (sint32)maximum;
        }
        else
            eligible = (sint32)id < (sint32)players;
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
                sint32 count = (sint32)match_settings.registry.count;
                if (count > 0)
                {
                    do
                    {
                        GAME_OBJECT *vehicle = match_settings.registry.vehicles[other];
                        sint32 vx = r_s16(vehicle - 20);
                        sint32 vy = r_s16(vehicle - 18);
                        sint32 vz = r_s16(vehicle - 16);
                        spawn = &terrain.spawns[index];
                        sint32 sx = spawn->position.vx;
                        sint32 sy = spawn->position.vy;
                        sint32 sz = spawn->position.vz;
                        sint16 dx = vx - sx;
                        sint16 dy = vy - sy;
                        sint16 dz = vz - sz;
                        sint32 distance = sub_80015764(dx, dy, dz);
                        if (distance < nearest)
                            nearest = distance;
                        count = (sint32)match_settings.registry.count;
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
                sint32 random = match_random();
                selected = random % 64;
                spawn = &terrain.spawns[selected];
            } while (!spawn->position.vx && !spawn->position.vz);
        }
        const WORLD_SPAWN *spawn = &terrain.spawns[selected];
        position[0] = (uint16)spawn->position.vx;
        position[2] = (uint16)spawn->position.vz;
        uint32 ground = sub_800133FC(position[0], position[2]);
        spawn = &terrain.spawns[selected];
        position[1] = ground - 96;
        direction[0] = spawn->direction.vx;
        direction[2] = spawn->direction.vz;
        direction[1] = 0;
    }
    if (match_settings.remote_players && serial_get_role() == 1)
    {
        sint32 players = (sint32)match_settings.human_players;
        if ((sint32)id < players)
        {
            slot = id + match_settings.local_players;
            if ((sint32)slot >= players)
                slot = id - match_settings.remote_players;
        }
    }
    uint32 type = match_settings.vehicle_types[slot];
    return object_create(0, &(const VEHICLE_SPAWN){type, id, slot, role, position, direction});
}

void match_schedule_respawn(uint32 id, uint32 player)
{
    FUNCTION_MARKER(0x80046AA8, "SCUS_942.49");
    uint32 players, extra, total, index, lives;
    PLAYER_SETTINGS *record;
    uint32 donor = 0xFFFFFFFF;

    if (id == match_settings.participant_count)
        return;
    players = match_settings.human_players;
    extra = match_settings.tournament.allies;
    total = players + extra;
    if ((sint32)id >= (sint32)total)
    {
        for (index = 0; index < 128; ++index)
        {
            const WORLD_MARKER *marker = &terrain.markers[index];
            uint32 sector_index;
            SVECTOR axis;
            sint32 x, y, z;
            if (marker->kind != 4)
                continue;
            sector_index = marker->sector;
            if (sector_index >= terrain.sector_count)
                draft_unimplemented("Invalid vehicle spawn sector");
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
            object_create(12, (const uint32[]){150, TIMER_SPAWN_VEHICLE, 8, id, 1, (uint32)x, (uint32)y, (uint32)z, (uint32)(sint32)axis.vx, (uint32)(sint32)axis.vy, (uint32)(sint32)axis.vz});
        }
        return;
    }
    if ((sint32)id >= (sint32)players)
    {
        uint32 count = match_settings.local_players;
        index = 0;
        while ((sint32)index < (sint32)count)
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
        lives = record->lives;
        record->lives = lives - 1;
    }
    else
    {
        lives = 0;
        players = match_settings.human_players;
        extra = match_settings.tournament.allies;
        total = players + extra;
        for (index = 0; (sint32)index < (sint32)total; ++index)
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
            lives = record->lives;
            record->lives = lives - 1;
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
            draft_unimplemented("Unknown timed match flag");
    }
}

static void match_update_tournament(void)
{
    FUNCTION_MARKER(0x8004531C, "SCUS_942.49");
    sint32 living = sub_80046840();
    sint32 threshold = terrain.environment.wave_threshold;
    if (threshold >= living && !match_settings.tournament.wave_spawned)
    {
        uint32 capacity = terrain.environment.wave_capacity;
        uint32 players = match_settings.human_players;
        uint32 others = match_settings.tournament.allies;
        uint32 total = match_settings.participant_count;
        if ((sint32)(capacity + players + others) < (sint32)total)
        {
            match_settings.tournament.regeneration_notice = 1;
            object_create(12, (const uint32[]){90, TIMER_SET_FLAG, 2, (uint32)MATCH_REGENERATION_NOTICE, 0});
            match_settings.tournament.wave_spawned = 1;
            capacity = terrain.environment.wave_capacity;
            players = match_settings.human_players;
            others = match_settings.tournament.allies;
            total = match_settings.participant_count;
            uint32 index = capacity + players + others;
            if ((sint32)index < (sint32)total)
            {
                do
                {
                    match_spawn_vehicle(index, 0, 0, 0, 0, 0, 0, 0);
                    total = match_settings.participant_count;
                    ++index;
                } while ((sint32)index < (sint32)total);
            }
            living = sub_80046840();
        }
    }
    uint32 active = match_settings.registry.players;
    if (active && living)
    {
        uint32 pending = match_settings.tournament.boss_pending;
        if (!pending)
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
            uint32 pending = match_settings.tournament.boss_pending;
            if (pending)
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
            uint32 players = match_settings.human_players;
            uint32 others = match_settings.tournament.allies;
            if (players + others == 1 && match_settings.difficulty)
                match_settings.tournament.ending_movie = match_settings.vehicle_types[0] + 2;
            match_settings.tournament.completed = 1;
        }
        else
            match_settings.tournament.stage_cleared = 1;
    }
    else
    {
        uint32 players = match_settings.human_players;
        uint32 others = match_settings.tournament.allies;
        uint32 total = players + others;
        uint32 finished = 1;
        for (uint32 index = 0; (sint32)index < (sint32)total; ++index)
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
        sint32 count = (sint32)match_settings.human_players;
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
    uint32 active = match_settings.registry.players;
    if (active)
    {
        if (active != 1 || match_settings.registry.opponents)
            return;
    }
    if (active == 1 && match_settings.human_players == 1 && !match_settings.opponents)
        return;
    uint32 winner = 0xFFFFFFFF;
    sint32 count = (sint32)match_settings.registry.count;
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
    count = (sint32)match_settings.human_players;
    if (count > 0)
    {
        do
        {
            if (index != winner)
            {
                ++match_settings.players[index].losses;
            }
            count = (sint32)match_settings.human_players;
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
        uint32 limit = match_settings.battle.limit;
        if (!limit)
            return;
        rounds = match_settings.battle.rounds;
        if (rounds == limit)
        {
            uint32 next = match_settings.options.in_game_menu ? 1 : 4;
            match_settings.battle.next_mode = next;
        }
        return;
    }
    count = (sint32)match_settings.human_players;
    if (count > 0)
    {
        uint32 limit = match_settings.battle.limit;
        for (index = 0; (sint32)index < count; ++index)
        {
            if (match_settings.players[index].wins == limit)
            {
                uint32 next = match_settings.options.in_game_menu ? 1 : 4;
                match_settings.battle.next_mode = next;
            }
        }
    }
}

void match_update_outcome(void)
{
    FUNCTION_MARKER(0x800459B8, "SCUS_942.49");
    if (!match_settings.in_progress)
        return;
    uint32 selection = match_settings.game_type;
    if (!selection)
        match_update_tournament();
    else if (selection == 1)
        match_update_battle();
}

void match_handle_link_error(uint32 value)
{
    FUNCTION_MARKER(0x8004664C, "SCUS_942.49");
    match_settings.link_error = value;
    match_settings.in_progress = 0;
    object_create(12, (const uint32[]){120, TIMER_REQUEST_MODE, 1, 1});
}
