#include "game.h"
#include "psx_spu.h"

AI_STATE vehicle_check_health_route(GAME_OBJECT *vehicle);
AI_STATE vehicle_check_route_loss(GAME_OBJECT *vehicle);
AI_STATE vehicle_drive_close_range(GAME_OBJECT *vehicle);
AI_STATE vehicle_follow_route(GAME_OBJECT *vehicle);
AI_STATE vehicle_pursue_target(GAME_OBJECT *vehicle);
AI_STATE vehicle_try_random_route(GAME_OBJECT *vehicle);
GAME_OBJECT *vehicle_choose_opponent(void);
uint32 vehicle_adjust_route_speed(GAME_OBJECT *vehicle, uint32 distance);
void vehicle_choose_attack(GAME_OBJECT *vehicle);
uint32 vehicle_choose_route(GAME_OBJECT *vehicle);
uint32 vehicle_drive_ai(GAME_OBJECT *vehicle);
uint32 vehicle_drive_without_ai(GAME_OBJECT *object);
uint32 vehicle_find_route_point(GAME_OBJECT *vehicle, uint32 fallback);
uint32 vehicle_limit_acceleration_at_barrier(GAME_OBJECT *vehicle);
uint32 vehicle_near_opponent(GAME_OBJECT *vehicle, const NAV_LAYER *model, const sint16 *point, sint32 radius);
uint32 vehicle_plan_route_speed(GAME_OBJECT *vehicle);
uint32 vehicle_reassign_phases(GAME_OBJECT *excluded_vehicle);
uint32 vehicle_route_randomly(GAME_OBJECT *object, uint32 max_length);
uint32 vehicle_route_to_health(GAME_OBJECT *vehicle);
uint32 vehicle_route_to_point(GAME_OBJECT *vehicle, uint32 target);
uint32 vehicle_set_target(GAME_OBJECT *vehicle, GAME_OBJECT *target, TARGET_RECORD *metadata);
uint32 vehicle_tick_turbo_delay(GAME_OBJECT *vehicle);
void vehicle_trigger_route_action(GAME_OBJECT *vehicle);
uint32 vehicle_update_navigation(GAME_OBJECT *vehicle);
void vehicle_rank_targets(GAME_OBJECT *vehicle);
void vehicle_refresh_target_route(GAME_OBJECT *vehicle);

uint32 vehicle_initialize_ai(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x8001978C, "SCUS_942.49");
    VEHICLE_STATE *state = &vehicle->vehicle;
    if (mode == 1)
        state->controller = CONTROL_PLAYER;
    else if (mode == 0 || mode == 2)
        state->controller = terrain.ai_enabled ? CONTROL_AI : CONTROL_COAST;
    uint32 count = match_settings.participant_count;
    if (count > VEHICLE_CAPACITY)
        game_fail("Invalid participant count");
    state->capacity = count;
    state->damage = heap_allocate(count * 4, count * sizeof(*state->damage));
    state->records = heap_allocate(count * 16, count * sizeof(*state->records));
    if (count && (!state->damage || !state->records))
        game_fail("Vehicle target allocation failed");
    sint32 actor_id = vehicle->vehicle.actor;
    vehicle->vehicle.role = (sint8)mode;
    sint32 phase = actor_id % 4;
    uint32 x = (uint16)vehicle->vehicle.pose.t[0];
    uint32 z = (uint16)vehicle->vehicle.pose.t[2];
    vehicle->vehicle.assigned_phase = (sint16)phase;
    vehicle->vehicle.current_phase = (sint16)phase;
    vehicle->vehicle.recovery_timer = 40;
    vehicle->vehicle.recovery_phase = 0;
    vehicle->vehicle.predicted_location[0] = 0;
    vehicle->vehicle.predicted_location[1] = 0;
    vehicle->vehicle.predicted_speed = 0;
    vehicle->vehicle.route_speed = 1000;
    vehicle->vehicle.lookahead_distance = 1000;
    vehicle->vehicle.location[0] = (sint16)x;
    vehicle->vehicle.location[1] = (sint16)z;
    state->layer = world_navigation_layer(0);
    vehicle->vehicle.next_point = 0;
    vehicle->vehicle.nearest_point = -1;
    vehicle->vehicle.previous_point = -1;
    state->action_timer = 0;
    state->remote_timer = -1;
    state->turbo_delay = -1;
    vehicle->vehicle.jump_triggered = 0;
    vehicle->vehicle.turbo_triggered = 0;
    state->turbo_time = -1;
    state->region = state->layer->regions;
    for (uint32 index = 0; index < count; ++index)
    {
        state->damage[index] = 0;
    }
    sint32 total_weight = 0;
    state->target = NULL;
    state->selected = NULL;
    state->nearest = NULL;
    state->attackers = 0;
    for (uint32 group = 0; group < 12; ++group)
    {
        const AI_ACTION_GROUP *tuning = &terrain.environment.groups[group];
        AI_ACTION_GROUP *choices = &state->action_groups[group];
        const AI_ACTION_GROUP *base = &vehicle->vehicle.profile->groups[group];
        sint32 weight = (sint32)(base->weight * tuning->weight) / 100;
        total_weight = (uint32)total_weight + weight;
        choices->weight = weight;
        uint32 byte_total = 0;
        for (uint32 i = 0; i < 16; ++i)
        {
            uint32 scaled = base->actions[i] * tuning->actions[i] / 100;
            choices->actions[i] = (uint8)scaled;
            byte_total += scaled & 255;
        }
        for (uint32 i = 0; i < 16; ++i)
        {
            uint32 normalized = byte_total ? (uint32)choices->actions[i] * 100 / byte_total : 0xFFFFFFFF;
            choices->actions[i] = (uint8)normalized;
        }
    }
    for (uint32 i = 0; i < 12; ++i)
    {
        sint32 numerator = state->action_groups[i].weight * 100;
        uint32 normalized;
        if (!total_weight)
            normalized = numerator < 0 ? 1 : 0xFFFFFFFF;
        else if (numerator == -2147483647 - 1 && total_weight == -1)
            normalized = 0x80000000;
        else
            normalized = numerator / total_weight;
        state->action_groups[i].weight = normalized;
    }
    sint32 health_numerator = ((uint32)vehicle->vehicle.health) << 12;
    uint32 health_ratio;
    if (!vehicle->vehicle.max_health)
        health_ratio = health_numerator < 0 ? 1 : 0xFFFFFFFF;
    else if (health_numerator == -2147483647 - 1 && vehicle->vehicle.max_health == -1)
        health_ratio = 0x80000000;
    else
        health_ratio = health_numerator / vehicle->vehicle.max_health;
    vehicle->vehicle.objective = 1;
    state->saved_state = AI_STAY;
    state->ai_state = AI_PURSUE;
    state->health_ratio = (sint16)health_ratio;
    uint32 difficulty_case = match_settings.difficulty == 0 ? 0 : match_settings.difficulty == 1 ? 1 : 2;
    if (!match_settings.game_type)
    {
        state->health_threshold = terrain.environment.health_threshold[difficulty_case];
        state->attacker_limit = (uint8)terrain.environment.attacker_limit[difficulty_case];
    }
    else
    {
        state->health_threshold = (sint16)(difficulty_case == 0 ? 0 : difficulty_case == 1 ? 819 : 1229);
        state->attacker_limit = (uint8)(difficulty_case == 2 ? 2 : 1);
    }
    sint32 factor = vehicle->vehicle.profile->delay_scale[difficulty_case] * terrain.environment.action_delay_scale / 4096;
    state->action_delay = (uint16)factor;
    sint32 numerator = (sint16)factor * 4096;
    sint32 scaled_factor = (sint32)terrain.environment.alternate_delay_divisor ? numerator / terrain.environment.alternate_delay_divisor : numerator < 0 ? 1 : -1;
    state->turbo_delay_range = (sint16)(difficulty_case == 0 ? 22 : difficulty_case == 1 ? 15 : 4);
    state->command_range = (sint16)(difficulty_case == 0 ? 0xFFFF : difficulty_case == 1 ? 225 : 150);
    uint32 timing;
    if (difficulty_case == 0)
    {
        state->alternate_range = -1;
        state->alternate_delay = (uint16)scaled_factor;
        timing = terrain.environment.route_delay[0];
    }
    else
    {
        state->alternate_delay = (uint16)scaled_factor;
        sint32 random = match_random();
        sint32 remainder = (sint32)state->command_range ? random % state->command_range : random;
        state->alternate_range = (sint16)(difficulty_case == 1 ? 675 : 337);
        state->command_timer = (sint16)remainder;
        random = match_random();
        state->alternate_timer = (sint16)((uint32)((sint32)state->alternate_range ? random % state->alternate_range : random) + 225);
        timing = terrain.environment.route_delay[difficulty_case];
    }
    state->route_delay = (uint16)timing;
    sint32 random = match_random();
    state->route_timer = (uint16)(state->route_delay + random % 300 / 4);
    if (cheat_enabled(11))
        state->attacker_limit = 8;
    return 8;
}

void vehicle_release_ai(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80019DC0, "SCUS_942.49");
    vehicle_set_target(vehicle, 0, 0);
    vehicle_reassign_phases(vehicle);
    GAME_OBJECT *effect = vehicle->vehicle.weapons[5].active;
    if (effect)
    {
        object_request_removal(effect);
        vehicle->vehicle.weapons[5].active = NULL;
        vehicle->vehicle.remote_timer = -1;
    }
    effect = vehicle->vehicle.weapons[8].active;
    if (effect)
    {
        object_request_removal(effect);
        vehicle->vehicle.weapons[8].active = NULL;
    }
    effect = vehicle->vehicle.weapons[15].active;
    if (effect)
    {
        object_request_removal(effect);
        vehicle->vehicle.weapons[15].active = NULL;
    }
    if (vehicle->vehicle.damage)
        heap_release(vehicle->vehicle.damage);
    if (vehicle->vehicle.records)
        heap_release(vehicle->vehicle.records);
}

uint32 vehicle_find_route_point(GAME_OBJECT *vehicle, uint32 fallback)
{
    FUNCTION_MARKER(0x80019E68, "SCUS_942.49");
    const NAV_REGION *node = vehicle->vehicle.region;
    if (node->point_region >= 0)
        node = &vehicle->vehicle.layer->regions[node->point_region];
    sint32 minimum = 9999999;
    uint32 selected = 0xFFFFFFFF;
    if (node->point_count == 1)
        selected = node->points[0];
    else
    {
        for (uint32 i = 0; i < node->point_count; ++i)
        {
            const NAV_POINT *point = &terrain.navigation.points[node->points[i]];
            sint32 distance = approximate_length_2d(point->x - vehicle->vehicle.location[0], point->z - vehicle->vehicle.location[1]);
            if (distance < minimum)
            {
                minimum = distance;
                selected = node->points[i];
            }
        }
    }
    for (uint32 attempt = 0; attempt < 2; ++attempt)
    {
        if (attempt == 0)
        {
            if ((sint16)selected < 0)
                continue;
        }
        else
        {
            if ((sint16)fallback < 0)
                break;
            selected = fallback;
        }
        const NAV_POINT *point = &terrain.navigation.points[(sint16)selected];
        sint16 dx = point->x - vehicle->vehicle.location[0];
        sint16 dy = point->z - vehicle->vehicle.location[1];
        sint16 delta[2];
        delta[0] = dx;
        delta[1] = dy;
        sint32 distance = SquareRoot0(dx * dx + (uint32)(dy * dy));
        if (distance)
        {
            vehicle->vehicle.point_direction[0] = (sint16)(dx * 4096 / distance);
            vehicle->vehicle.point_direction[1] = (sint16)(dy * 4096 / distance);
        }
        else
        {
            vehicle->vehicle.point_direction[0] = 0;
            vehicle->vehicle.point_direction[1] = 0;
        }
        vehicle->vehicle.point_distance = (sint16)distance;
        if ((sint16)distance < 8193)
        {
            const NAV_LAYER *model = vehicle->vehicle.layer;
            const NAV_REGION *current_node = vehicle->vehicle.region;
            const NAV_BARRIER *blocked = world_trace_barriers(model, current_node, vehicle->vehicle.location, delta, NULL);
            if (!blocked)
                return (sint16)selected;
        }
        selected = 0xFFFFFFFF;
    }
    return (sint16)selected;
}

uint32 vehicle_update_navigation(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001A1C8, "SCUS_942.49");
    uint32 old_z = vehicle->vehicle.location[1];
    vehicle->vehicle.predicted_location[0] = (sint16)(((uint16)vehicle->vehicle.pose.t[0]) + (vehicle->vehicle.pose.t[0] - (uint32)vehicle->vehicle.location[0]) * vehicle->vehicle.profile->prediction);
    uint32 z_motion = (vehicle->vehicle.pose.t[2] - old_z) * vehicle->vehicle.profile->prediction;
    vehicle->vehicle.location[0] = (sint16)vehicle->vehicle.pose.t[0];
    vehicle->vehicle.predicted_direction[0] = (sint16)(vehicle->vehicle.predicted_location[0] - vehicle->vehicle.location[0]);
    sint32 square_x = vehicle->vehicle.predicted_direction[0] * vehicle->vehicle.predicted_direction[0];
    uint32 position_z = (uint16)vehicle->vehicle.pose.t[2];
    vehicle->vehicle.location[1] = (sint16)position_z;
    uint32 predicted_z = position_z + z_motion;
    vehicle->vehicle.predicted_location[1] = (sint16)predicted_z;
    uint32 z_difference = predicted_z - ((uint16)vehicle->vehicle.location[1]);
    sint32 dz = (sint16)z_difference;
    vehicle->vehicle.predicted_direction[1] = (sint16)z_difference;
    sint32 distance = SquareRoot0(square_x + (uint32)(dz * dz));
    if (distance)
    {
        vehicle->vehicle.predicted_direction[0] = (sint16)(vehicle->vehicle.predicted_direction[0] * 4096 / distance);
        vehicle->vehicle.predicted_direction[1] = (sint16)(vehicle->vehicle.predicted_direction[1] * 4096 / distance);
    }
    else
    {
        vehicle->vehicle.predicted_direction[0] = (sint16)0;
        vehicle->vehicle.predicted_direction[1] = (sint16)0;
    }
    sint32 height = vehicle->vehicle.pose.t[1];
    uint32 target = (uint16)vehicle->vehicle.nearest_point;
    vehicle->vehicle.predicted_speed = (sint16)distance;
    vehicle->vehicle.route_probe[0] = (sint16)0;
    vehicle->vehicle.route_probe[1] = (sint16)0;
    vehicle->vehicle.previous_point = (sint16)target;
    VEHICLE_STATE *state = &vehicle->vehicle;
    const NAV_LAYER *layer = world_navigation_layer(height);
    uint32 same_layer = state->layer == layer;
    const NAV_REGION *start = same_layer ? state->region : layer->regions;
    state->layer = layer;
    state->region = world_find_region(layer, start, state->location, NULL, 1);
    vehicle->vehicle.nearest_point = (sint16)vehicle_find_route_point(vehicle, (same_layer ? (uint32)vehicle->vehicle.previous_point : 0xFFFFFFFF));
    sint32 numerator = ((uint32)vehicle->vehicle.health) << 12;
    uint32 result;
    if (!vehicle->vehicle.max_health)
        result = numerator < 0 ? 1 : 0xFFFFFFFF;
    else if (numerator == -2147483647 - 1 && vehicle->vehicle.max_health == -1)
        result = 0x80000000;
    else
        result = numerator / vehicle->vehicle.max_health;
    vehicle->vehicle.health_ratio = (sint16)result;
    return result;
}

uint32 vehicle_update_controller(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001A390, "SCUS_942.49");
    uint32 tick = match_get_iteration();
    uint32 enabled = terrain.ai_enabled;
    uint32 phase = tick & 3;
    vehicle->vehicle.current_phase = (sint16)phase;
    if (enabled && phase == vehicle->vehicle.assigned_phase)
        vehicle_update_navigation(vehicle);
    switch (vehicle->vehicle.controller)
    {
        case CONTROL_PLAYER:
            return vehicle_read_controls(vehicle) != NULL;
        case CONTROL_AI:
            return vehicle_drive_ai(vehicle);
        case CONTROL_COAST:
            return vehicle_drive_without_ai(vehicle);
        default:
            return 0;
    }
}

uint32 vehicle_drive_without_ai(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8001A3F8, "SCUS_942.49");
    object->vehicle.input.brake = 0;
    object->vehicle.input.throttle = 7;
    object->vehicle.input.steering = 0;
    return 7;
}

uint32 vehicle_drive_ai(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001A40C, "SCUS_942.49");
    if (!vehicle_is_registered(vehicle->vehicle.target))
        vehicle->vehicle.target = NULL;
    if (vehicle->vehicle.current_phase == vehicle->vehicle.assigned_phase)
    {
        vehicle_rank_targets(vehicle);
        vehicle_choose_attack(vehicle);
        vehicle_tick_turbo_delay(vehicle);
        vehicle_trigger_route_action(vehicle);
        uint32 turbo_bits = (uint16)vehicle->vehicle.turbo_time;
        if (vehicle->vehicle.turbo_time > 0)
        {
            vehicle->vehicle.turbo_time = (sint16)(turbo_bits - 1);
            vehicle->vehicle.input.turbo = 1;
        }
        else
            vehicle->vehicle.input.turbo = 0;
        static AI_STATE (*const handlers[])(GAME_OBJECT *) = {
            [AI_FOLLOW_ROUTE] = vehicle_follow_route,
            [AI_PURSUE] = vehicle_pursue_target,
            [AI_CLOSE_RANGE] = vehicle_drive_close_range,
            [AI_OFF_ROUTE] = vehicle_return_to_route,
            [AI_RECOVER] = vehicle_recover_motion,
        };
        for (uint32 step = 0; step < 20; ++step)
        {
            AI_STATE next = handlers[vehicle->vehicle.ai_state](vehicle);
            if (next == AI_STAY)
                break;
            vehicle->vehicle.ai_state = next;
        }
    }
    sint32 target = vehicle->vehicle.desired_steering;
    uint32 value = vehicle->vehicle.input.steering;
    if ((sint32)value < target)
        vehicle->vehicle.input.steering = value + 1;
    else if (target < (sint32)value)
        vehicle->vehicle.input.steering = value - 1;
    uint32 turn_flag = 0;
    if (vehicle->vehicle.predicted_speed >= 1001)
    {
        if (vehicle->vehicle.input.steering + 9 >= 19)
            turn_flag = 1;
    }
    vehicle->vehicle.input.handbrake = turn_flag;
    target = vehicle->vehicle.desired_acceleration;
    value = vehicle->vehicle.input.throttle;
    if ((sint32)value < target)
        vehicle->vehicle.input.throttle = value + 1;
    else if (target < (sint32)value)
        vehicle->vehicle.input.throttle = value - 1;
    target = vehicle->vehicle.desired_brake;
    value = vehicle->vehicle.input.brake;
    uint32 result = value - 1;
    if ((sint32)value < target)
    {
        result = value + 1;
        vehicle->vehicle.input.brake = result;
    }
    else if (target < (sint32)value)
        vehicle->vehicle.input.brake = result;
    return result;
}

uint32 vehicle_reassign_phases(GAME_OBJECT *excluded_vehicle)
{
    FUNCTION_MARKER(0x8001A580, "SCUS_942.49");
    uint32 count = match_settings.registry.count;
    uint32 index = count - 1;
    if ((sint32)index < 0)
        return count;
    uint32 result = index << 2;
    sint32 phase = 0;
    do
    {
        GAME_OBJECT *vehicle = match_settings.registry.vehicles[index];
        if (vehicle != excluded_vehicle)
        {
            result = phase % 4;
            vehicle->vehicle.assigned_phase = (sint16)result;
            phase = (uint32)phase + 1;
        }
        index -= 1;
    } while ((sint32)index >= 0);
    return result;
}

void vehicle_record_damage(GAME_OBJECT *vehicle, GAME_OBJECT *other, uint32 amount)
{
    FUNCTION_MARKER(0x8001A5E8, "SCUS_942.49");
    if (!vehicle_is_registered(other))
        return;
    if (vehicle->vehicle.role != 2)
        return;
    if (other->vehicle.role != 1)
        return;
    if (vehicle->vehicle.objective != 4 && vehicle->vehicle.objective != 1 && vehicle->vehicle.objective != 5)
        return;
    uint32 actor_id = other->vehicle.actor;
    VEHICLE_STATE *state_data = &vehicle->vehicle;
    if (actor_id >= state_data->capacity)
        game_fail("Invalid damage source");
    state_data->damage[actor_id] += amount;
    if ((uint32)other->vehicle.attackers >= (uint32)other->vehicle.attacker_limit)
        return;
    if (vehicle->vehicle.profile->damage_threshold >= ((sint32)state_data->damage[actor_id]))
        return;
    if (match_settings.participant_count > state_data->capacity)
        game_fail("Invalid damage table size");
    for (uint32 index = match_settings.participant_count; index > 0; --index)
    {
        state_data->damage[index - 1] = 0;
    }
    if (!vehicle_route_to_point(vehicle, other->vehicle.nearest_point))
        return;
    vehicle_set_target(vehicle, other, 0);
    vehicle->vehicle.objective = 3;
}

void vehicle_refresh_portal_route(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001A728, "SCUS_942.49");
    if (vehicle->vehicle.ai_state != AI_FOLLOW_ROUTE)
        return;
    uint32 z = (uint16)vehicle->vehicle.pose.t[2];
    vehicle->vehicle.location[0] = (sint16)vehicle->vehicle.pose.t[0];
    vehicle->vehicle.location[1] = (sint16)z;
    vehicle_update_navigation(vehicle);
    uint32 count = vehicle->vehicle.route_count;
    if ((uint32)vehicle->vehicle.route_index + 1 < count)
    {
        vehicle_route_to_point(vehicle, vehicle->vehicle.route[count - 1]);
        return;
    }
    vehicle_choose_route(vehicle);
}

uint32 vehicle_schedule_turbo(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001A7AC, "SCUS_942.49");
    sint32 random = match_random();
    vehicle->vehicle.turbo_delay = (sint16)(((sint32)vehicle->vehicle.turbo_delay_range ? random % vehicle->vehicle.turbo_delay_range : random) + 4);
    return random;
}

GAME_OBJECT *vehicle_choose_opponent(void)
{
    FUNCTION_MARKER(0x8001A7EC, "SCUS_942.49");
    GAME_OBJECT *candidates[8];
    uint32 count = 0;
    uint32 last = match_settings.registry.count - 1;
    for (sint32 index = last; index >= 0; --index)
    {
        GAME_OBJECT *vehicle = match_settings.registry.vehicles[index];
        uint32 eligible = 0;
        if (vehicle->vehicle.role == 1)
        {
            eligible = (uint32)vehicle->vehicle.attackers < (uint32)vehicle->vehicle.attacker_limit;
        }
        else if (vehicle->vehicle.role == 0)
            eligible = vehicle->vehicle.attackers == 0;
        if (eligible)
        {
            /* the eight-slot wave sentinel also bounds delayed roster additions */
            candidates[count++] = vehicle;
        }
    }
    if (!count)
        return NULL;
    sint32 random = match_random();
    return candidates[random % (sint32)count];
}

uint32 vehicle_set_target(GAME_OBJECT *vehicle, GAME_OBJECT *target, TARGET_RECORD *metadata)
{
    FUNCTION_MARKER(0x8001A8C4, "SCUS_942.49");
    if (match_settings.participant_count > vehicle->vehicle.capacity)
        game_fail("Invalid damage table size");
    for (uint32 index = match_settings.participant_count; index > 0; --index)
    {
        vehicle->vehicle.damage[index - 1] = 0;
    }
    GAME_OBJECT *old_target = vehicle->vehicle.target;
    if (old_target)
    {
        old_target->vehicle.attackers = (uint8)(old_target->vehicle.attackers - 1);
    }
    vehicle->vehicle.target = target;
    vehicle->vehicle.selected = metadata;
    uint32 result;
    if (target)
    {
        target->vehicle.attackers = (uint8)(target->vehicle.attackers + 1);
        result = (uint16)(vehicle->vehicle.target)->vehicle.nearest_point;
    }
    else
        result = 0xFFFFFFFF;
    vehicle->vehicle.target_point = (sint16)result;
    return result;
}

void vehicle_rank_targets(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001A954, "SCUS_942.49");
    sint32 forward_x = vehicle->vehicle.pose.m[0][2];
    VEHICLE_STATE *state = &vehicle->vehicle;
    state->nearest = NULL;
    state->selected = NULL;
    uint32 result = match_settings.registry.count;
    sint32 forward_z = vehicle->vehicle.pose.m[2][2];
    for (uint32 index = result - 1; (sint32)index >= 0; --index)
    {
        GAME_OBJECT *other = match_settings.registry.vehicles[index];
        if (other == vehicle)
            continue;
        const NAV_LAYER *model = vehicle->vehicle.layer;
        const NAV_LAYER *other_model = other->vehicle.layer;
        if (model != other_model)
            continue;
        sint32 mode = vehicle->vehicle.role;
        if (mode == 2)
        {
            if (other->vehicle.role == mode)
            {
                if (other->vehicle.health_ratio < 1229)
                    continue;
            }
        }
        if (other->vehicle.invisibility)
            continue;
        mode = vehicle->vehicle.role;
        if (mode == 0)
        {
            if ((uint8)other->vehicle.role < 2)
                continue;
        }
        sint32 dx = other->vehicle.location[0] - vehicle->vehicle.location[0];
        sint32 dz = other->vehicle.location[1] - vehicle->vehicle.location[1];
        sint32 metric = approximate_length_2d(dx, dz);
        if (!(metric < vehicle->vehicle.profile->sight_range))
            continue;
        sint16 direction[2];
        direction[0] = dx;
        direction[1] = dz;
        model = vehicle->vehicle.layer;
        const NAV_REGION *node = vehicle->vehicle.region;
        result = world_trace_barriers(model, node, vehicle->vehicle.location, direction, NULL) != NULL;
        if (result)
            continue;
        sint32 distance = SquareRoot0(direction[0] * direction[0] + (uint32)(direction[1] * direction[1]));
        if (distance)
        {
            direction[0] = direction[0] * 4096 / distance;
            direction[1] = direction[1] * 4096 / distance;
        }
        else
        {
            direction[0] = 0;
            direction[1] = 0;
        }
        uint32 dot_word = forward_x * direction[0];
        dot_word += forward_z * direction[1];
        sint32 dot = (sint32)dot_word / 4096;
        dot = dot < -4096 ? -4096 : dot > 4096 ? 4096 : dot;
        uint32 cross_word = forward_x * direction[1];
        cross_word -= forward_z * direction[0];
        if ((sint32)cross_word < 0)
            cross_word += 4095;
        sint32 table_angle = navigation_angles[(dot < 0 ? -dot : dot)];
        sint32 angle;
        if ((sint32)cross_word < 0)
            angle = dot < 0 ? table_angle + 2048 : 2048 - table_angle;
        else
            angle = dot < 0 ? -table_angle - 2048 : table_angle - 2048;
        if (index >= state->capacity)
            game_fail("Vehicle target index outside allocated table");
        TARGET_RECORD *record = &state->records[index];
        GAME_OBJECT *current_other = match_settings.registry.vehicles[index];
        sint32 target_angle = 0;
        if (vehicle->vehicle.target == current_other)
        {
            state->selected = record;
            sint32 target_x = (sint16) - ((uint16)other->vehicle.pose.m[0][2]);
            sint32 target_z = (sint16) - ((uint16)other->vehicle.pose.m[2][2]);
            dot_word = direction[0] * target_x;
            dot_word += direction[1] * target_z;
            dot = (sint32)dot_word / 4096;
            dot = dot < -4096 ? -4096 : dot > 4096 ? 4096 : dot;
            cross_word = direction[0] * target_z;
            cross_word -= direction[1] * target_x;
            if ((sint32)cross_word < 0)
                cross_word += 4095;
            table_angle = navigation_angles[(dot < 0 ? -dot : dot)];
            if ((sint32)cross_word < 0)
                target_angle = dot < 0 ? table_angle + 2048 : 2048 - table_angle;
            else
                target_angle = dot < 0 ? -table_angle - 2048 : table_angle - 2048;
        }
        record->vehicle = match_settings.registry.vehicles[index];
        record->distance = (sint16)distance;
        record->angle = (sint16)angle;
        record->target_angle = (sint16)target_angle;
        TARGET_RECORD **link = &state->nearest;
        while (*link && (*link)->distance < record->distance)
        {
            link = &(*link)->next;
        }
        record->next = *link;
        *link = record;
    }
}

AI_STATE vehicle_check_route_loss(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001AE3C, "SCUS_942.49");
    if (vehicle->vehicle.nearest_point >= 0)
        return AI_STAY;
    if (!vehicle->vehicle.saved_state)
        vehicle->vehicle.saved_state = vehicle->vehicle.ai_state;
    return AI_OFF_ROUTE;
}

AI_STATE vehicle_check_stalled(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001AE7C, "SCUS_942.49");
    if (vehicle->vehicle.freeze_timer)
        return AI_STAY;
    if (vehicle->vehicle.predicted_speed < 200)
    {
        uint32 timer = (uint16)vehicle->vehicle.recovery_timer - 1;
        vehicle->vehicle.recovery_timer = (sint16)timer;
        if ((sint16)timer > 0)
            return AI_STAY;
        vehicle->vehicle.recovery_timer = 0;
        if (!vehicle->vehicle.saved_state)
            vehicle->vehicle.saved_state = vehicle->vehicle.ai_state;
        return AI_RECOVER;
    }
    uint32 next_timer = (uint16)vehicle->vehicle.recovery_timer + 1;
    if (vehicle->vehicle.recovery_timer < 40)
    {
        vehicle->vehicle.recovery_timer = (sint16)next_timer;
        if ((sint16)next_timer == 40)
            vehicle->vehicle.recovery_phase = 0;
    }
    return AI_STAY;
}

AI_STATE vehicle_check_health_route(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001AF24, "SCUS_942.49");
    if (vehicle->vehicle.objective == 1 || vehicle->vehicle.objective == 3 || vehicle->vehicle.objective == 4 || vehicle->vehicle.objective == 5)
    {
        if (vehicle->vehicle.health_threshold < vehicle->vehicle.health_ratio)
            return AI_STAY;
        if (vehicle->vehicle.target && (vehicle->vehicle.target)->vehicle.health_ratio < vehicle->vehicle.health_ratio)
            return AI_STAY;
        if (!vehicle_route_to_health(vehicle))
            return AI_STAY;
        vehicle_set_target(vehicle, 0, 0);
        vehicle->vehicle.objective = 2;
        return AI_FOLLOW_ROUTE;
    }
    if (vehicle->vehicle.objective == 2)
    {
        sint32 health = vehicle->vehicle.health_ratio;
        sint32 threshold = vehicle->vehicle.health_threshold;
        if (threshold < health && vehicle_choose_route(vehicle))
            return AI_FOLLOW_ROUTE;
    }
    return AI_STAY;
}

AI_STATE vehicle_try_random_route(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001B010, "SCUS_942.49");
    uint32 remaining = vehicle->vehicle.route_timer - 1;
    vehicle->vehicle.route_timer = (uint16)remaining;
    if ((sint16)remaining >= 0)
        return AI_STAY;
    uint32 random = match_random();
    vehicle->vehicle.route_timer = (uint16)(vehicle->vehicle.route_delay + random % 300 / 4);
    random = match_random();
    if (!vehicle_route_randomly(vehicle, random % 4 + 2))
        return AI_STAY;
    vehicle_set_target(vehicle, 0, 0);
    vehicle->vehicle.objective = 5;
    return AI_FOLLOW_ROUTE;
}

void vehicle_choose_attack(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001B100, "SCUS_942.49");
    uint8 hit_flags[12] = {0};
    uint32 total_weight = 0;
    TARGET_RECORD *record = vehicle->vehicle.nearest;
    while (record)
    {
        sint32 limit = vehicle->vehicle.profile->attack_angle[0];
        sint32 angle = record->angle;
        uint32 group;
        if (-limit < angle && angle < limit)
            group = 0;
        else
        {
            limit = vehicle->vehicle.profile->attack_angle[1];
            angle = record->angle;
            if (-limit < angle && angle < limit)
                group = 3;
            else
            {
                angle = record->angle;
                limit = vehicle->vehicle.profile->attack_angle[2];
                if (angle > limit || angle < -limit)
                    group = 6;
                else
                {
                    limit = vehicle->vehicle.profile->attack_angle[3];
                    if (angle <= limit && angle >= -limit)
                        goto next_record;
                    group = 9;
                }
            }
        }
        uint32 band;
        if (record->distance < vehicle->vehicle.profile->attack_range[0])
            band = 0;
        else
        {
            if (record->distance < vehicle->vehicle.profile->attack_range[1])
                band = 1;
            else
            {
                if (record->distance >= vehicle->vehicle.profile->attack_range[2])
                    goto next_record;
                band = 2;
            }
        }
        hit_flags[group + band] = 1;
        total_weight += vehicle->vehicle.action_groups[group + band].weight;
    next_record:
        record = record->next;
    }
    vehicle->vehicle.input.fire_guns = hit_flags[0] || hit_flags[1];
    if (hit_flags[0] || hit_flags[1] || hit_flags[2] || hit_flags[6] || hit_flags[7] || hit_flags[8])
    {
        if (vehicle->vehicle.command_range >= 0)
        {
            uint32 remaining = (uint16)vehicle->vehicle.command_timer - 1;
            vehicle->vehicle.command_timer = (sint16)remaining;
            if ((sint16)remaining < 0)
            {
                vehicle->vehicle.input.command = COMMAND_JUMP;
                sint32 random = match_random();
                vehicle->vehicle.command_timer = (sint16)((sint32)vehicle->vehicle.command_range ? random % vehicle->vehicle.command_range : random);
                return;
            }
        }
        if (vehicle->vehicle.alternate_range >= 0)
        {
            uint32 remaining = (uint16)vehicle->vehicle.alternate_timer - 1;
            vehicle->vehicle.alternate_timer = (sint16)remaining;
            if ((sint16)remaining < 0)
            {
                vehicle->vehicle.input.command = COMMAND_INVISIBILITY;
                sint32 random = match_random();
                vehicle->vehicle.alternate_timer = (sint16)(((sint32)vehicle->vehicle.alternate_range ? random % vehicle->vehicle.alternate_range : random) + 225);
                return;
            }
        }
    }
    if (vehicle->vehicle.weapons[5].active)
    {
        sint32 timer = vehicle->vehicle.remote_timer;
        uint32 timer_bits = (uint16)vehicle->vehicle.remote_timer;
        if (timer >= 0)
        {
            sint32 target_x = vehicle->vehicle.remote_location[0];
            sint32 own_x = vehicle->vehicle.location[0];
            sint32 target_z = vehicle->vehicle.remote_location[1];
            sint32 own_z = vehicle->vehicle.location[1];
            if (timer)
                vehicle->vehicle.remote_timer = (sint16)(timer_bits - 1);
            sint32 distance = approximate_length_2d(target_x - own_x, target_z - own_z);
            if (vehicle->vehicle.profile->attack_zone[0] < distance)
            {
                uint32 blocked = 1;
                if (timer)
                {
                    const NAV_LAYER *model = vehicle->vehicle.remote_layer;
                    blocked = vehicle_near_opponent(vehicle, model, vehicle->vehicle.remote_location, vehicle->vehicle.profile->attack_zone[1]);
                }
                if (blocked)
                {
                    vehicle->vehicle.input.weapon = 5;
                    vehicle->vehicle.input.fire_weapon = 1;
                    vehicle->vehicle.remote_timer = -1;
                    return;
                }
            }
        }
    }
    else
        vehicle->vehicle.remote_timer = -1;
    sint16 point[2];
    GAME_OBJECT *target = vehicle->vehicle.weapons[8].active;
    if (target)
    {
        point[0] = target->projectile.current.vx;
        point[1] = (vehicle->vehicle.weapons[8].active)->projectile.current.vz;
        sint32 distance = approximate_length_2d(point[0] - vehicle->vehicle.location[0], point[1] - vehicle->vehicle.location[1]);
        if (vehicle->vehicle.profile->attack_zone[2] < distance)
        {
            const NAV_LAYER *model = vehicle->vehicle.layer;
            if (vehicle_near_opponent(vehicle, model, point, vehicle->vehicle.profile->attack_zone[3]))
            {
                vehicle->vehicle.input.weapon = 8;
                vehicle->vehicle.input.fire_weapon = 1;
                return;
            }
        }
    }
    target = vehicle->vehicle.weapons[15].active;
    if (target && vehicle->vehicle.type == 11)
    {
        point[0] = target->projectile.current.vx;
        point[1] = (vehicle->vehicle.weapons[15].active)->projectile.current.vz;
        sint32 distance = approximate_length_2d(point[0] - vehicle->vehicle.location[0], point[1] - vehicle->vehicle.location[1]);
        if (vehicle->vehicle.profile->attack_zone[4] < distance)
        {
            const NAV_LAYER *model = vehicle->vehicle.layer;
            if (vehicle_near_opponent(vehicle, model, point, vehicle->vehicle.profile->attack_zone[5]))
            {
                vehicle->vehicle.input.weapon = 15;
                vehicle->vehicle.input.fire_weapon = 1;
                return;
            }
        }
    }
    uint32 remaining = vehicle->vehicle.action_timer - 1;
    vehicle->vehicle.action_timer = (uint16)remaining;
    uint32 result;
    if ((sint32)(remaining << 16) >= 0)
        return;
    if (vehicle->vehicle.target && (uint8)(vehicle->vehicle.target)->vehicle.role < 2)
        result = vehicle->vehicle.action_delay;
    else
        result = vehicle->vehicle.alternate_delay;
    vehicle->vehicle.action_timer = (uint16)result;
    if ((sint32)total_weight <= 0)
        return;
    sint32 random = match_random();
    sint32 selection = random % (sint32)total_weight;
    uint32 cumulative = 0;
    uint32 group = 0;
    for (sint32 index = 11; index >= 0; --index)
    {
        if (hit_flags[index])
        {
            cumulative += vehicle->vehicle.action_groups[index].weight;
            if ((sint32)cumulative >= selection)
            {
                group = index;
                break;
            }
        }
    }
    random = match_random();
    uint32 action_selection = random % 100;
    cumulative = 0;
    uint32 action = 0;
    for (sint32 index = 15; index >= 0; --index)
    {
        cumulative += vehicle->vehicle.action_groups[group].actions[index];
        if (cumulative >= action_selection)
        {
            action = index;
            break;
        }
    }

    switch (action)
    {
        case 0:
            vehicle->vehicle.input.weapon = 0;
            break;
        case 1:
            vehicle->vehicle.input.weapon = 1;
            break;
        case 2:
            vehicle->vehicle.input.weapon = 2;
            if (group >= 6)
            {
                vehicle->vehicle.input.command = COMMAND_REAR_ATTACK;
                return;
            }
            break;
        case 3:
            vehicle->vehicle.input.weapon = 3;
            break;
        case 4:
        case 6:
            vehicle->vehicle.input.weapon = 4;
            break;
        case 5:
            if (vehicle->vehicle.weapons[5].active)
                return;
            vehicle->vehicle.input.weapon = 5;
            vehicle->vehicle.input.fire_weapon = 1;
            vehicle->vehicle.remote_timer = 75;
            vehicle->vehicle.remote_location[0] = vehicle->vehicle.location[0];
            vehicle->vehicle.remote_location[1] = vehicle->vehicle.location[1];
            vehicle->vehicle.remote_layer = vehicle->vehicle.layer;
            return;
        case 7:
            vehicle->vehicle.input.weapon = 7;
            break;
        case 8:
            if (vehicle->vehicle.weapons[8].active)
                return;
            vehicle->vehicle.input.weapon = 8;
            break;
        case 9:
            vehicle->vehicle.input.weapon = 9;
            break;
        case 15:
            if (vehicle->vehicle.type == 11 && vehicle->vehicle.weapons[15].active)
                return;
            vehicle->vehicle.input.weapon = 15;
            break;
        default:
            return;
    }
    if (group < 6)
    {
        vehicle->vehicle.input.fire_weapon = 1;
        return;
    }
    vehicle->vehicle.input.command = COMMAND_REAR_ATTACK;
}

uint32 vehicle_tick_turbo_delay(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001B970, "SCUS_942.49");
    sint32 timer = vehicle->vehicle.turbo_delay;
    if (timer < 0)
        return timer;
    if (!timer)
        vehicle->vehicle.turbo_time = 4;
    uint32 remaining = (uint16)vehicle->vehicle.turbo_delay - 1;
    vehicle->vehicle.turbo_delay = (sint16)remaining;
    return remaining;
}

void vehicle_trigger_route_action(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001B9A4, "SCUS_942.49");
    VEHICLE_STATE *state = &vehicle->vehicle;
    if (state->nearest_point != state->previous_point)
    {
        state->jump_triggered = 0;
        state->turbo_triggered = 0;
    }
    if (state->nearest_point < 0)
        return;
    const NAV_POINT *node = &terrain.navigation.points[state->nearest_point];
    if (node->kind != 3 || state->turbo_triggered)
    {
        if (node->kind != 5)
            return;
        if (state->jump_triggered)
            return;
        if (node->threshold >= state->point_distance)
        {
            state->input.command = COMMAND_JUMP;
            state->jump_triggered = 1;
        }
        return;
    }
    if (node->threshold < state->point_distance)
        return;
    if (!node->link_count)
        return;
    for (sint32 edge = node->link_count - 1; edge >= 0; --edge)
    {
        const NAV_POINT *neighbor = &terrain.navigation.points[node->links[edge].target];
        if (neighbor->kind != 4)
            continue;
        sint32 dx = (sint16)(neighbor->x - node->x);
        sint32 dz = (sint16)(neighbor->z - node->z);
        sint32 length = SquareRoot0(dx * dx + (uint32)(dz * dz));
        sint16 direction_x;
        sint16 direction_z;
        if (length)
        {
            direction_x = dx * 4096 / length;
            direction_z = dz * 4096 / length;
        }
        else
        {
            direction_x = 0;
            direction_z = 0;
        }
        sint32 dot = (sint32)(vehicle->vehicle.pose.m[0][2] * direction_x + (uint32)(vehicle->vehicle.pose.m[2][2] * direction_z)) / 4096;
        if (dot < -4096)
            dot = -4096;
        else if (dot > 4096)
            dot = 4096;
        sint32 angle;
        if (dot < 0)
            angle = navigation_angles[-dot] + 2048;
        else
            angle = 2048 - navigation_angles[dot];
        if (angle >= 684)
            return;
        vehicle->vehicle.turbo_time = 30;
        vehicle->vehicle.turbo_triggered = 1;
        return;
    }
}

uint32 vehicle_near_opponent(GAME_OBJECT *vehicle, const NAV_LAYER *model, const sint16 *point, sint32 radius)
{
    FUNCTION_MARKER(0x8001BC78, "SCUS_942.49");
    uint32 index = match_settings.registry.count - 1;
    if ((sint32)index < 0)
        return 0;
    do
    {
        GAME_OBJECT *other = match_settings.registry.vehicles[index];
        if (other != vehicle && other->vehicle.layer == model)
        {
            if (vehicle->vehicle.role || (uint8)other->vehicle.role >= 2)
            {
                if (radius >= (sint32)approximate_length_2d(other->vehicle.location[0] - point[0], other->vehicle.location[1] - point[1]))
                    return 1;
            }
        }
        --index;
    } while ((sint32)index >= 0);
    return 0;
}

uint32 vehicle_route_to_point(GAME_OBJECT *vehicle, uint32 target)
{
    FUNCTION_MARKER(0x8001BD70, "SCUS_942.49");
    sint32 start = vehicle->vehicle.nearest_point;
    if (start < 0)
        return 0;
    sint32 target_id = (sint16)target;
    if (target_id < 0)
        return 0;
    uint32 count = world_find_target_path(vehicle->vehicle.route, (sint16)start, (sint16)target_id);
    vehicle->vehicle.route_count = (uint8)count;
    count &= 255;
    if (!count)
        return 0;
    if (count >= 2)
    {
        const NAV_POINT *nodes = terrain.navigation.points;
        sint32 dx = (sint16)(((uint16)nodes[(uint32)vehicle->vehicle.route[1]].x) - (uint32)((uint16)vehicle->vehicle.location[0]));
        sint32 dz = (sint16)(((uint16)nodes[(uint32)vehicle->vehicle.route[1]].z) - (uint32)((uint16)vehicle->vehicle.location[1]));
        sint32 distance = SquareRoot0(dx * dx + (uint32)(dz * dz));
        sint16 direction_x;
        sint16 direction_z;
        if (distance)
        {
            direction_x = dx * 4096 / distance;
            direction_z = dz * 4096 / distance;
        }
        else
        {
            direction_x = 0;
            direction_z = 0;
        }
        sint16 delta[2];
        delta[0] = dx;
        delta[1] = dz;
        if (distance >= 8193)
        {
            delta[0] = direction_x * 2;
            delta[1] = direction_z * 2;
        }
        const NAV_LAYER *model = vehicle->vehicle.layer;
        const NAV_REGION *node = vehicle->vehicle.region;
        const NAV_BARRIER *blocked = world_trace_barriers(model, node, vehicle->vehicle.location, delta, NULL);
        vehicle->vehicle.route_index = (uint8)(blocked ? 0 : 1);
    }
    else
        vehicle->vehicle.route_index = 0;
    vehicle->vehicle.next_point = vehicle->vehicle.route[vehicle->vehicle.route_index];
    vehicle_plan_route_speed(vehicle);
    return 1;
}

uint32 vehicle_route_randomly(GAME_OBJECT *object, uint32 max_length)
{
    FUNCTION_MARKER(0x8001BF10, "SCUS_942.49");
    sint32 start = object->vehicle.nearest_point;
    if (start < 0)
        return 0;
    uint32 count = world_find_random_path(object->vehicle.route, (sint16)start, (sint16)max_length);
    object->vehicle.route_count = (uint8)count;
    count &= 0xFF;
    if (!count)
        return 0;
    uint32 blocked = 1;
    if (count >= 2)
    {
        const NAV_POINT *points = terrain.navigation.points;
        sint32 delta_x = (sint16)(((uint16)points[(uint32)object->vehicle.route[1]].x) - (uint32)((uint16)object->vehicle.location[0]));
        sint32 delta_y = (sint16)(((uint16)points[(uint32)object->vehicle.route[1]].z) - (uint32)((uint16)object->vehicle.location[1]));
        sint32 distance = SquareRoot0(delta_x * delta_x + (uint32)(delta_y * delta_y));
        sint16 normalized_x;
        sint16 normalized_y;
        if (distance)
        {
            normalized_x = delta_x * 4096 / distance;
            normalized_y = delta_y * 4096 / distance;
        }
        else
        {
            normalized_x = 0;
            normalized_y = 0;
        }
        sint16 direction[2];
        direction[0] = delta_x;
        direction[1] = delta_y;
        if (distance >= 8193)
        {
            direction[0] = normalized_x * 2;
            direction[1] = normalized_y * 2;
        }
        const NAV_LAYER *model = object->vehicle.layer;
        const NAV_REGION *node = object->vehicle.region;
        blocked = world_trace_barriers(model, node, object->vehicle.location, direction, NULL) != NULL;
    }
    object->vehicle.route_index = (uint8)(blocked ? 0 : 1);
    object->vehicle.next_point = object->vehicle.route[object->vehicle.route_index];
    vehicle_plan_route_speed(object);
    return 1;
}

uint32 vehicle_route_to_health(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001C0AC, "SCUS_942.49");
    sint32 start = vehicle->vehicle.nearest_point;
    if (start < 0)
        return 0;
    uint32 count = world_find_health_path(vehicle->vehicle.route, &vehicle->vehicle.health_index, (sint16)start);
    vehicle->vehicle.route_count = (uint8)count;
    count &= 255;
    if (!count)
        return 0;
    if (count >= 2)
    {
        const NAV_POINT *nodes = terrain.navigation.points;
        sint32 dx = (sint16)(((uint16)nodes[(uint32)vehicle->vehicle.route[1]].x) - (uint32)((uint16)vehicle->vehicle.location[0]));
        sint32 dz = (sint16)(((uint16)nodes[(uint32)vehicle->vehicle.route[1]].z) - (uint32)((uint16)vehicle->vehicle.location[1]));
        sint32 distance = SquareRoot0(dx * dx + (uint32)(dz * dz));
        sint16 direction_x;
        sint16 direction_z;
        if (distance)
        {
            direction_x = dx * 4096 / distance;
            direction_z = dz * 4096 / distance;
        }
        else
        {
            direction_x = 0;
            direction_z = 0;
        }
        sint16 delta[2];
        delta[0] = dx;
        delta[1] = dz;
        if (distance >= 8193)
        {
            delta[0] = direction_x * 2;
            delta[1] = direction_z * 2;
        }
        const NAV_LAYER *model = vehicle->vehicle.layer;
        const NAV_REGION *node = vehicle->vehicle.region;
        const NAV_BARRIER *blocked = world_trace_barriers(model, node, vehicle->vehicle.location, delta, NULL);
        vehicle->vehicle.route_index = (uint8)(blocked ? 0 : 1);
    }
    else
        vehicle->vehicle.route_index = 0;
    vehicle->vehicle.next_point = vehicle->vehicle.route[vehicle->vehicle.route_index];
    vehicle_plan_route_speed(vehicle);
    return 1;
}

uint32 vehicle_choose_route(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001C23C, "SCUS_942.49");
    if (vehicle->vehicle.role == 2)
    {
        GAME_OBJECT *target = vehicle_choose_opponent();
        if (target)
        {
            if (!vehicle_route_to_point(vehicle, target->vehicle.nearest_point))
                return 0;
            vehicle_set_target(vehicle, target, 0);
            vehicle->vehicle.objective = 3;
            return 1;
        }
    }
    if (!vehicle_route_randomly(vehicle, 15))
        return 0;
    vehicle_set_target(vehicle, 0, 0);
    vehicle->vehicle.objective = 4;
    return 1;
}

void vehicle_refresh_target_route(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001C2E0, "SCUS_942.49");
    if (vehicle->vehicle.target_point < 0)
        return;
    sint32 target_node = (vehicle->vehicle.target)->vehicle.nearest_point;
    if (target_node < 0 || target_node == vehicle->vehicle.target_point)
        return;
    if (vehicle_route_to_point(vehicle, target_node))
    {
        vehicle->vehicle.target_point = (vehicle->vehicle.target)->vehicle.nearest_point;
    }
}

uint32 vehicle_plan_route_speed(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001C354, "SCUS_942.49");
    VEHICLE_STATE *state = &vehicle->vehicle;
    uint32 selected = state->route_index;
    uint32 count = state->route_count;
    state->braking_started = 0;
    state->turn_score = 4096;
    const NAV_POINT *nodes = terrain.navigation.points;
    const NAV_POINT *point = &nodes[state->route[selected]];
    if (selected + 1 >= count)
    {
        uint32 speed = 1000;
        if (point->kind)
        {
            speed = (uint16)vehicle->vehicle.profile->route_speed;
        }
        state->route_speed = (sint16)speed;
        return speed;
    }
    state->route_speed = vehicle->vehicle.profile->route_speed;
    sint32 dx = (sint16)(point->x - state->location[0]);
    sint32 dz = (sint16)(point->z - state->location[1]);

    sint32 length = SquareRoot0((uint32)(dx * dx) + (uint32)(dz * dz));
    sint16 previous_x;
    sint16 previous_z;
    if (length)
    {
        previous_x = dx * 4096 / length;
        previous_z = dz * 4096 / length;
    }
    else
    {
        previous_x = 0;
        previous_z = 0;
    }
    uint32 index = selected + 1;
    sint32 total_distance = 0;
    for (;;)
    {
        const NAV_POINT *previous = &nodes[state->route[index - 1]];
        const NAV_POINT *current = &nodes[state->route[index]];
        if (previous->kind == 1 && current->kind == 1 || state->lookahead_distance < total_distance)
            return 1;
        dx = (sint16)(current->x - previous->x);
        dz = (sint16)(current->z - previous->z);
        length = SquareRoot0((uint32)(dx * dx) + (uint32)(dz * dz));
        sint16 direction_x;
        sint16 direction_z;
        if (length)
        {
            direction_x = dx * 4096 / length;
            direction_z = dz * 4096 / length;
        }
        else
        {
            direction_x = 0;
            direction_z = 0;
        }
        total_distance = (uint32)total_distance + length;
        sint32 dot = (sint32)(previous_x * direction_x + (uint32)(previous_z * direction_z)) / 4096;
        if (dot < -4096)
            dot = -4096;
        else if (dot > 4096)
            dot = 4096;
        sint32 angle;
        if (dot < 0)
            angle = -navigation_angles[-dot];
        else
            angle = navigation_angles[dot];
        angle += 2048;
        sint32 score = angle * angle / 4096;
        if (score < vehicle->vehicle.turn_score)
        {
            vehicle->vehicle.turn_score = (sint16)score;
            sint32 scaled_speed = vehicle->vehicle.profile->route_speed * score / 4096;
            vehicle->vehicle.route_speed = (sint16)scaled_speed;
            if ((sint16)scaled_speed < 1000)
                vehicle->vehicle.route_speed = 1000;
        }
        previous_x = direction_x;
        previous_z = direction_z;
        count = vehicle->vehicle.route_count;
        ++index;
        if (index >= count)
            return 0;
    }
}

uint32 vehicle_adjust_route_speed(GAME_OBJECT *vehicle, uint32 distance)
{
    FUNCTION_MARKER(0x8001C79C, "SCUS_942.49");
    sint32 target_distance = (sint16)distance;
    if (!vehicle->vehicle.braking_started)
    {
        if (target_distance >= vehicle->vehicle.predicted_speed)
        {
            vehicle->vehicle.desired_brake = 0;
            uint32 acceleration = vehicle->vehicle.profile->acceleration;
            vehicle->vehicle.desired_acceleration = (sint8)acceleration;
            return acceleration;
        }
        uint32 saved_distance = (uint16)vehicle->vehicle.predicted_speed;
        vehicle->vehicle.braking_started = 1;
        vehicle->vehicle.braking_speed = (sint16)saved_distance;
    }
    if (vehicle->vehicle.braking_speed == target_distance || !target_distance)
        return distance << 16;
    sint32 current_squared = vehicle->vehicle.predicted_speed * vehicle->vehicle.predicted_speed;
    sint32 desired_rate = (vehicle->vehicle.route_speed * vehicle->vehicle.route_speed - current_squared) / (2 * target_distance);
    sint32 current_rate = (current_squared - vehicle->vehicle.braking_speed * vehicle->vehicle.braking_speed) / (2 * (vehicle->vehicle.braking_speed - target_distance));
    if (desired_rate + 100 < current_rate)
    {
        if (((sint32)vehicle->vehicle.input.throttle) > 0)
        {
            uint32 next = (uint8)vehicle->vehicle.input.throttle - 1;
            vehicle->vehicle.desired_acceleration = (sint8)next;
            return next;
        }
        if (((sint32)vehicle->vehicle.input.brake) >= 15)
            return 0;
        uint32 next = (uint8)vehicle->vehicle.input.brake + 1;
        vehicle->vehicle.desired_brake = (sint8)next;
        return next;
    }
    if (current_rate >= desired_rate - 100)
        return 0;
    if (((sint32)vehicle->vehicle.input.brake) > 0)
    {
        uint32 next = (uint8)vehicle->vehicle.input.brake - 1;
        vehicle->vehicle.desired_brake = (sint8)next;
        return next;
    }
    if (((sint32)vehicle->vehicle.input.throttle) >= vehicle->vehicle.profile->acceleration)
        return 0;
    uint32 next = (uint8)vehicle->vehicle.input.throttle + 1;
    vehicle->vehicle.desired_acceleration = (sint8)next;
    return next;
}

uint32 vehicle_limit_acceleration_at_barrier(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001C91C, "SCUS_942.49");
    sint32 dx = (sint16)(((uint16)vehicle->vehicle.barrier_hit[0]) - (uint32)((uint16)vehicle->vehicle.location[0]));
    sint32 dz = (sint16)(((uint16)vehicle->vehicle.barrier_hit[1]) - (uint32)((uint16)vehicle->vehicle.location[1]));
    uint32 root = SquareRoot0(dx * dx + (uint32)(dz * dz));
    sint32 numerator = root << 12;
    sint32 ratio;
    if (!vehicle->vehicle.predicted_speed)
        ratio = numerator < 0 ? 1 : -1;
    else if (numerator == -2147483647 - 1 && vehicle->vehicle.predicted_speed == -1)
        ratio = numerator;
    else
        ratio = numerator / vehicle->vehicle.predicted_speed;
    if (ratio < 0)
        ratio = 0;
    else if (ratio > 4096)
        ratio = 4096;
    sint32 acceleration = vehicle->vehicle.profile->acceleration * ratio / 4096;
    vehicle->vehicle.desired_acceleration = (sint8)acceleration;
    vehicle->vehicle.desired_brake = 0;
    return acceleration;
}

void vehicle_select_reverse(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001C9EC, "SCUS_942.49");
    vehicle->vehicle.input.gear = 0;
    vehicle->vehicle.reverse_timer = (sint16)0;
}

uint32 vehicle_select_forward(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001C9F8, "SCUS_942.49");
    vehicle->vehicle.input.gear = 2;
    return 2;
}

AI_STATE vehicle_follow_route(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001CA04, "SCUS_942.49");
    AI_STATE transition = vehicle_check_stalled(vehicle);
    if (transition)
        return transition;
    transition = vehicle_check_route_loss(vehicle);
    if (transition)
        return transition;
    transition = vehicle_check_health_route(vehicle);
    if (transition)
        return transition;
    if (vehicle->vehicle.objective == 1 || vehicle->vehicle.objective == 3)
    {
        if (!vehicle->vehicle.target)
            return vehicle_choose_route(vehicle) ? AI_FOLLOW_ROUTE : AI_STAY;
        if (vehicle->vehicle.selected)
            return AI_PURSUE;
        if (vehicle->vehicle.objective == 3)
            vehicle_refresh_target_route(vehicle);
    }
    else if (vehicle->vehicle.objective == 4)
    {
        TARGET_RECORD *record = vehicle->vehicle.nearest;
        while (record)
        {
            if (vehicle->vehicle.profile->pursuit_range < record->distance)
            {
                GAME_OBJECT *target = record->vehicle;
                if (target->vehicle.role == 0 || target->vehicle.role == 1)
                {
                    if (vehicle->vehicle.role == 2)
                    {
                        uint32 available;
                        if (target->vehicle.role == 1)
                            available = (uint32)target->vehicle.attackers < target->vehicle.attacker_limit;
                        else
                            available = !target->vehicle.attackers;
                        if (available)
                        {
                            vehicle_set_target(vehicle, target, record);
                            vehicle->vehicle.objective = 3;
                            return AI_PURSUE;
                        }
                    }
                }
                else if (target->vehicle.role == 2)
                {
                    if (!target->vehicle.attackers)
                    {
                        if (vehicle->vehicle.role != 2)
                        {
                            TARGET_RECORD *head = vehicle->vehicle.nearest;
                            vehicle_set_target(vehicle, head->vehicle, head);
                            target = record->vehicle;
                        }
                        vehicle_set_target(vehicle, target, record);
                        vehicle->vehicle.objective = 1;
                        return AI_PURSUE;
                    }
                }
            }
            record = record->next;
        }
    }
    const NAV_POINT *nodes = terrain.navigation.points;
    const NAV_POINT *target_node = &nodes[vehicle->vehicle.next_point];
    vehicle->vehicle.route_probe[0] = (sint16)(target_node->x - vehicle->vehicle.location[0]);
    uint32 delta_z = ((uint16)target_node->z) - ((uint16)vehicle->vehicle.location[1]);
    sint32 dz = (sint16)delta_z;
    vehicle->vehicle.route_probe[1] = (sint16)delta_z;
    sint32 length = SquareRoot0(vehicle->vehicle.route_probe[0] * vehicle->vehicle.route_probe[0] + (uint32)(dz * dz));
    sint16 direction_x;
    sint16 direction_z;
    if (length)
    {
        direction_x = vehicle->vehicle.route_probe[0] * 4096 / length;
        direction_z = vehicle->vehicle.route_probe[1] * 4096 / length;
    }
    else
    {
        direction_x = 0;
        direction_z = 0;
    }
    sint32 capped_distance = length;
    if (length >= 8193)
    {
        vehicle->vehicle.route_probe[0] = (sint16)(direction_x * 2);
        vehicle->vehicle.route_probe[1] = (sint16)(direction_z * 2);
        capped_distance = 8192;
    }
    const NAV_LAYER *model = vehicle->vehicle.layer;
    const NAV_REGION *node = vehicle->vehicle.region;
    if (world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.route_probe, NULL))
    {
        /* empty routes read the preceding braking flag at 0x8001cd68 */
        return vehicle_route_to_point(vehicle, ((uint32)vehicle->vehicle.route_count ? vehicle->vehicle.route[(uint32)vehicle->vehicle.route_count - 1] : vehicle->vehicle.braking_started)) ? AI_FOLLOW_ROUTE : AI_STAY;
    }
    if (target_node->threshold >= capped_distance)
    {
        uint32 next = vehicle->vehicle.route_index + 1;
        if (next >= (uint32)vehicle->vehicle.route_count)
        {
            vehicle_choose_route(vehicle);
            return AI_STAY;
        }
        uint32 advance = 1;
        if ((uint32)target_node->kind == 1)
        {
            advance = nodes[(uint32)vehicle->vehicle.route[next]].kind != 1;
        }
        if (advance)
        {
            vehicle->vehicle.route_index = (uint8)next;
            vehicle->vehicle.next_point = vehicle->vehicle.route[next];
            vehicle_plan_route_speed(vehicle);
            return AI_STAY;
        }
    }
    sint32 forward_x = vehicle->vehicle.pose.m[0][2];
    sint32 forward_z = vehicle->vehicle.pose.m[2][2];
    sint32 cross = (sint32)(direction_x * forward_z - (uint32)(direction_z * forward_x)) / 4096;
    if (cross < -4096)
        cross = -4096;
    else if (cross > 4096)
        cross = 4096;
    sint32 steering;
    if (cross < 0)
        steering = -navigation_angles[-cross];
    else
        steering = navigation_angles[cross];
    if (vehicle->vehicle.input.gear)
    {
        sint32 velocity_z = vehicle->vehicle.predicted_speed * vehicle->vehicle.pose.m[2][2] / 4096;
        vehicle->vehicle.forward_probe[0] = (sint16)(vehicle->vehicle.predicted_speed * vehicle->vehicle.pose.m[0][2] / 4096);
        vehicle->vehicle.forward_probe[1] = (sint16)velocity_z;
        vehicle->vehicle.left_probe[0] = (sint16)((sint32)((uint32)vehicle->vehicle.profile->avoidance_radius * (vehicle->vehicle.pose.m[0][2] - vehicle->vehicle.pose.m[2][2])) / 4096);
        vehicle->vehicle.left_probe[1] = (sint16)((sint32)((uint32)vehicle->vehicle.profile->avoidance_radius * (vehicle->vehicle.pose.m[2][2] + vehicle->vehicle.pose.m[0][2])) / 4096);
        vehicle->vehicle.right_probe[0] = (sint16)((sint32)((uint32)vehicle->vehicle.profile->avoidance_radius * (vehicle->vehicle.pose.m[0][2] + vehicle->vehicle.pose.m[2][2])) / 4096);
        vehicle->vehicle.right_probe[1] = (sint16)((sint32)((uint32)vehicle->vehicle.profile->avoidance_radius * (vehicle->vehicle.pose.m[2][2] - vehicle->vehicle.pose.m[0][2])) / 4096);
        model = vehicle->vehicle.layer;
        node = vehicle->vehicle.region;
        const NAV_BARRIER *main_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.forward_probe, vehicle->vehicle.barrier_hit);
        model = vehicle->vehicle.layer;
        node = vehicle->vehicle.region;
        const NAV_BARRIER *left_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.left_probe, NULL);
        model = vehicle->vehicle.layer;
        node = vehicle->vehicle.region;
        const NAV_BARRIER *right_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.right_probe, NULL);
        uint32 obstructed = left_blocked && right_blocked;
        if (!obstructed && main_blocked)
        {
            obstructed = vehicle->vehicle.predicted_speed < vehicle->vehicle.profile->avoidance_radius;
        }
        if (obstructed)
        {
            if (vehicle->vehicle.predicted_speed < 201)
            {
                uint32 acceleration = vehicle->vehicle.profile->braking;
                vehicle->vehicle.desired_brake = 0;
                vehicle->vehicle.desired_acceleration = (sint8)acceleration;
                vehicle->vehicle.desired_steering = (sint8)(steering < 0 ? 16 : -16);
                vehicle_select_reverse(vehicle);
                return AI_STAY;
            }
        }
        else
        {
            sint32 dot = (sint32)(direction_x * forward_x + (uint32)(direction_z * forward_z)) / 4096;
            if (dot < -4096)
                dot = -4096;
            else if (dot > 4096)
                dot = 4096;
            if (dot > 0)
            {
                vehicle->vehicle.desired_steering = (sint8)(steering / 128);
                vehicle_adjust_route_speed(vehicle, (sint16)(capped_distance - (uint32)target_node->threshold));
                return AI_STAY;
            }
            if ((uint32)(steering + 682) >= 1365)
            {
                vehicle->vehicle.desired_steering = (sint8)(steering < 0 ? -16 : 16);
                uint32 acceleration = vehicle->vehicle.profile->acceleration;
                vehicle->vehicle.desired_brake = 0;
                vehicle->vehicle.desired_acceleration = (sint8)acceleration;
                return AI_STAY;
            }
            if (vehicle->vehicle.predicted_speed < 201)
            {
                uint32 acceleration = vehicle->vehicle.profile->braking;
                vehicle->vehicle.desired_brake = 0;
                vehicle->vehicle.desired_acceleration = (sint8)acceleration;
                vehicle->vehicle.desired_steering = (sint8)(steering < 0 ? -16 : 16);
                vehicle_select_reverse(vehicle);
                return AI_STAY;
            }
        }
        vehicle->vehicle.desired_acceleration = 0;
        vehicle->vehicle.desired_brake = 15;
        vehicle->vehicle.desired_steering = 0;
        return AI_STAY;
    }
    sint32 velocity_x = vehicle->vehicle.predicted_speed * vehicle->vehicle.pose.m[0][2];
    vehicle->vehicle.reverse_timer = (sint16)(vehicle->vehicle.reverse_timer + 1);
    sint32 velocity_z = vehicle->vehicle.predicted_speed * vehicle->vehicle.pose.m[2][2];
    vehicle->vehicle.forward_probe[0] = (sint16)(velocity_x / 4096 * -2048 / 4096);
    vehicle->vehicle.forward_probe[1] = (sint16)(velocity_z / 4096 * -2048 / 4096);
    vehicle->vehicle.left_probe[0] = (sint16)0;
    vehicle->vehicle.left_probe[1] = (sint16)0;
    vehicle->vehicle.right_probe[0] = (sint16)0;
    vehicle->vehicle.right_probe[1] = (sint16)0;
    model = vehicle->vehicle.layer;
    node = vehicle->vehicle.region;
    const NAV_BARRIER *blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.forward_probe, vehicle->vehicle.barrier_hit);
    sint32 dot = (sint32)(direction_x * forward_x + (uint32)(direction_z * forward_z)) / 4096;
    if (dot < -4096)
        dot = -4096;
    else if (dot > 4096)
        dot = 4096;
    if (vehicle->vehicle.reverse_timer >= 41 || blocked || dot > 0 && steering >= -682 && steering < 683)
        vehicle_select_forward(vehicle);
    return AI_STAY;
}

AI_STATE vehicle_pursue_target(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001D888, "SCUS_942.49");
    AI_STATE transition = vehicle_check_stalled(vehicle);
    if (transition)
        return transition;
    transition = vehicle_check_route_loss(vehicle);
    if (transition)
        return transition;
    transition = vehicle_check_health_route(vehicle);
    if (transition)
        return transition;
    transition = vehicle_try_random_route(vehicle);
    if (transition)
        return transition;
    GAME_OBJECT *target = vehicle->vehicle.target;
    if (!target)
        return vehicle_choose_route(vehicle) ? AI_FOLLOW_ROUTE : AI_STAY;
    TARGET_RECORD *record = vehicle->vehicle.selected;
    if (!record)
    {
        sint32 target_node = target->vehicle.nearest_point;
        if (vehicle_route_to_point(vehicle, target_node) || vehicle_choose_route(vehicle))
            return AI_FOLLOW_ROUTE;
        return AI_STAY;
    }
    if (record->distance < vehicle->vehicle.profile->pursuit_range && !target->vehicle.freeze_timer)
    {
        uint32 target_angle = (uint16)record->target_angle;
        if ((uint16)(target_angle + 3414) >= 6829)
            return AI_CLOSE_RANGE;
        if ((uint16)(target_angle + 682) < 1365)
            return AI_CLOSE_RANGE;
        if (record->angle < -vehicle->vehicle.profile->attack_angle[1] || vehicle->vehicle.profile->attack_angle[1] < record->angle)
            return AI_CLOSE_RANGE;
    }
    if ((vehicle->vehicle.target)->vehicle.input.turbo)
    {
        if ((uint16)(((uint16)vehicle->vehicle.selected->angle) + 113) < 227)
            vehicle->vehicle.input.turbo = 1;
    }
    if (vehicle->vehicle.input.gear)
    {
        sint32 velocity_z = vehicle->vehicle.predicted_speed * vehicle->vehicle.pose.m[2][2] / 4096;
        vehicle->vehicle.forward_probe[0] = (sint16)(vehicle->vehicle.predicted_speed * vehicle->vehicle.pose.m[0][2] / 4096);
        vehicle->vehicle.forward_probe[1] = (sint16)velocity_z;
        vehicle->vehicle.left_probe[0] = (sint16)((sint32)((uint32)vehicle->vehicle.profile->avoidance_radius * (vehicle->vehicle.pose.m[0][2] - vehicle->vehicle.pose.m[2][2])) / 4096);
        vehicle->vehicle.left_probe[1] = (sint16)((sint32)((uint32)vehicle->vehicle.profile->avoidance_radius * (vehicle->vehicle.pose.m[2][2] + vehicle->vehicle.pose.m[0][2])) / 4096);
        vehicle->vehicle.right_probe[0] = (sint16)((sint32)((uint32)vehicle->vehicle.profile->avoidance_radius * (vehicle->vehicle.pose.m[0][2] + vehicle->vehicle.pose.m[2][2])) / 4096);
        vehicle->vehicle.right_probe[1] = (sint16)((sint32)((uint32)vehicle->vehicle.profile->avoidance_radius * (vehicle->vehicle.pose.m[2][2] - vehicle->vehicle.pose.m[0][2])) / 4096);
        const NAV_LAYER *model = vehicle->vehicle.layer;
        const NAV_REGION *node = vehicle->vehicle.region;
        const NAV_BARRIER *main_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.forward_probe, vehicle->vehicle.barrier_hit);
        model = vehicle->vehicle.layer;
        node = vehicle->vehicle.region;
        const NAV_BARRIER *left_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.left_probe, NULL);
        model = vehicle->vehicle.layer;
        node = vehicle->vehicle.region;
        const NAV_BARRIER *right_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.right_probe, NULL);
        uint32 obstructed = left_blocked && right_blocked;
        if (!obstructed && main_blocked)
        {
            obstructed = vehicle->vehicle.predicted_speed < vehicle->vehicle.profile->avoidance_radius;
        }
        if (obstructed)
        {
            if (vehicle->vehicle.predicted_speed >= 201)
            {
                vehicle->vehicle.desired_acceleration = 0;
                vehicle->vehicle.desired_brake = 15;
                vehicle->vehicle.desired_steering = 0;
                return AI_STAY;
            }
            record = vehicle->vehicle.selected;
            uint32 acceleration = vehicle->vehicle.profile->braking;
            vehicle->vehicle.desired_brake = 0;
            vehicle->vehicle.desired_acceleration = (sint8)acceleration;
            vehicle->vehicle.desired_steering = (sint8)(record->angle < 0 ? 16 : -16);
            vehicle_select_reverse(vehicle);
            return AI_STAY;
        }
        uint32 angle_bits = (uint16)vehicle->vehicle.selected->angle;
        uint32 within_range = (uint16)(angle_bits + 2047) < 4095;
        sint32 angle = (sint16)angle_bits;
        if (within_range)
            vehicle->vehicle.desired_steering = (sint8)(angle / 128);
        else
            vehicle->vehicle.desired_steering = (sint8)(angle < 0 ? -16 : 16);
        if (main_blocked)
        {
            vehicle_limit_acceleration_at_barrier(vehicle);
            return AI_STAY;
        }
        if (within_range)
        {
            if (vehicle->vehicle.selected->distance < vehicle->vehicle.profile->pursuit_range)
            {
                vehicle->vehicle.desired_acceleration = 0;
                vehicle->vehicle.desired_brake = 15;
                return AI_STAY;
            }
        }
        uint32 acceleration = vehicle->vehicle.profile->acceleration;
        vehicle->vehicle.desired_brake = 0;
        vehicle->vehicle.desired_acceleration = (sint8)acceleration;
        return AI_STAY;
    }
    sint32 velocity_x = vehicle->vehicle.predicted_speed * vehicle->vehicle.pose.m[0][2];
    vehicle->vehicle.reverse_timer = (sint16)(vehicle->vehicle.reverse_timer + 1);
    sint32 velocity_z = vehicle->vehicle.predicted_speed * vehicle->vehicle.pose.m[2][2];
    vehicle->vehicle.forward_probe[0] = (sint16)(velocity_x / 4096 * -2048 / 4096);
    vehicle->vehicle.forward_probe[1] = (sint16)(velocity_z / 4096 * -2048 / 4096);
    vehicle->vehicle.left_probe[0] = (sint16)0;
    vehicle->vehicle.left_probe[1] = (sint16)0;
    vehicle->vehicle.right_probe[0] = (sint16)0;
    vehicle->vehicle.right_probe[1] = (sint16)0;
    const NAV_LAYER *model = vehicle->vehicle.layer;
    const NAV_REGION *node = vehicle->vehicle.region;
    const NAV_BARRIER *blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.forward_probe, vehicle->vehicle.barrier_hit);
    uint32 recover = vehicle->vehicle.reverse_timer >= 41 || blocked;
    if (!recover)
    {
        recover = (uint16)(((uint16)vehicle->vehicle.selected->angle) + 682) < 1365;
    }
    if (recover)
        vehicle_select_forward(vehicle);
    return AI_STAY;
}

AI_STATE vehicle_drive_close_range(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001DDD8, "SCUS_942.49");
    AI_STATE transition = vehicle_check_stalled(vehicle);
    if (transition)
        return transition;
    transition = vehicle_check_route_loss(vehicle);
    if (transition)
        return transition;
    transition = vehicle_check_health_route(vehicle);
    if (transition)
        return transition;
    transition = vehicle_try_random_route(vehicle);
    if (transition)
        return transition;
    GAME_OBJECT *target = vehicle->vehicle.target;
    if (!target)
        return vehicle_choose_route(vehicle) ? AI_FOLLOW_ROUTE : AI_STAY;
    TARGET_RECORD *record = vehicle->vehicle.selected;
    if (!record)
    {
        sint32 target_node = target->vehicle.nearest_point;
        if (vehicle_route_to_point(vehicle, target_node) || vehicle_choose_route(vehicle))
            return AI_FOLLOW_ROUTE;
        return AI_STAY;
    }
    if (vehicle->vehicle.profile->close_range < record->distance)
        return AI_PURSUE;
    if (vehicle->vehicle.input.gear)
    {
        sint32 velocity_z = vehicle->vehicle.predicted_speed * vehicle->vehicle.pose.m[2][2] / 4096;
        vehicle->vehicle.forward_probe[0] = (sint16)(vehicle->vehicle.predicted_speed * vehicle->vehicle.pose.m[0][2] / 4096);
        vehicle->vehicle.forward_probe[1] = (sint16)velocity_z;
        vehicle->vehicle.left_probe[0] = (sint16)((sint32)((uint32)vehicle->vehicle.profile->avoidance_radius * (vehicle->vehicle.pose.m[0][2] - vehicle->vehicle.pose.m[2][2])) / 4096);
        vehicle->vehicle.left_probe[1] = (sint16)((sint32)((uint32)vehicle->vehicle.profile->avoidance_radius * (vehicle->vehicle.pose.m[2][2] + vehicle->vehicle.pose.m[0][2])) / 4096);
        vehicle->vehicle.right_probe[0] = (sint16)((sint32)((uint32)vehicle->vehicle.profile->avoidance_radius * (vehicle->vehicle.pose.m[0][2] + vehicle->vehicle.pose.m[2][2])) / 4096);
        vehicle->vehicle.right_probe[1] = (sint16)((sint32)((uint32)vehicle->vehicle.profile->avoidance_radius * (vehicle->vehicle.pose.m[2][2] - vehicle->vehicle.pose.m[0][2])) / 4096);
        const NAV_LAYER *model = vehicle->vehicle.layer;
        const NAV_REGION *node = vehicle->vehicle.region;
        const NAV_BARRIER *main_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.forward_probe, vehicle->vehicle.barrier_hit);
        model = vehicle->vehicle.layer;
        node = vehicle->vehicle.region;
        const NAV_BARRIER *left_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.left_probe, NULL);
        model = vehicle->vehicle.layer;
        node = vehicle->vehicle.region;
        const NAV_BARRIER *right_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.right_probe, NULL);
        uint32 obstructed = left_blocked && right_blocked;
        if (!obstructed && main_blocked)
        {
            obstructed = vehicle->vehicle.predicted_speed < vehicle->vehicle.profile->avoidance_radius;
        }
        if (obstructed)
        {
            if (vehicle->vehicle.predicted_speed >= 201)
            {
                vehicle->vehicle.desired_acceleration = 0;
                vehicle->vehicle.desired_brake = 15;
                vehicle->vehicle.desired_steering = 0;
                return AI_STAY;
            }
            record = vehicle->vehicle.selected;
            uint32 acceleration = vehicle->vehicle.profile->braking;
            vehicle->vehicle.desired_brake = 0;
            vehicle->vehicle.desired_acceleration = (sint8)acceleration;
            vehicle->vehicle.desired_steering = (sint8)(record->angle < 0 ? -16 : 16);
            vehicle_select_reverse(vehicle);
            return AI_STAY;
        }
        uint32 angle_bits = (uint16)vehicle->vehicle.selected->angle;
        sint32 angle = (sint16)angle_bits;
        sint32 turn = 0;
        if ((uint16)(angle_bits + 2048) < 4097)
        {
            if (angle < 0)
            {
                if (!right_blocked)
                    turn = 16;
            }
            else if (!left_blocked)
                turn = -16;
        }
        else if (angle < 0)
        {
            if (!right_blocked)
                turn = (angle + 4096) / 128;
        }
        else if (!left_blocked)
            turn = (angle - 4096) / 128;
        vehicle->vehicle.desired_steering = (sint8)turn;
        if (main_blocked)
        {
            if (vehicle->vehicle.profile->pursuit_range < vehicle->vehicle.selected->distance)
                return AI_PURSUE;
            vehicle_limit_acceleration_at_barrier(vehicle);
            return AI_STAY;
        }
        uint32 acceleration = vehicle->vehicle.profile->acceleration;
        vehicle->vehicle.desired_brake = 0;
        vehicle->vehicle.desired_acceleration = (sint8)acceleration;
        return AI_STAY;
    }
    sint32 velocity_x = vehicle->vehicle.predicted_speed * vehicle->vehicle.pose.m[0][2];
    vehicle->vehicle.reverse_timer = (sint16)(vehicle->vehicle.reverse_timer + 1);
    sint32 velocity_z = vehicle->vehicle.predicted_speed * vehicle->vehicle.pose.m[2][2];
    vehicle->vehicle.forward_probe[0] = (sint16)(velocity_x / 4096 * -2048 / 4096);
    vehicle->vehicle.forward_probe[1] = (sint16)(velocity_z / 4096 * -2048 / 4096);
    vehicle->vehicle.left_probe[0] = (sint16)0;
    vehicle->vehicle.left_probe[1] = (sint16)0;
    vehicle->vehicle.right_probe[0] = (sint16)0;
    vehicle->vehicle.right_probe[1] = (sint16)0;
    const NAV_LAYER *model = vehicle->vehicle.layer;
    const NAV_REGION *node = vehicle->vehicle.region;
    const NAV_BARRIER *blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.forward_probe, vehicle->vehicle.barrier_hit);
    uint32 recover = vehicle->vehicle.reverse_timer >= 41 || blocked;
    if (!recover)
    {
        recover = (uint16)(((uint16)vehicle->vehicle.selected->angle) + 682) < 1365;
    }
    if (recover)
    {
        vehicle_select_forward(vehicle);
        return AI_PURSUE;
    }
    return AI_STAY;
}
