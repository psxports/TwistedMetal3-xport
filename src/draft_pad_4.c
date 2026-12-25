#include "game_draft_support.h"
#include "game_draft_signatures.h"

/* Original SCUS_942.49 0x8001DDD8, complete MIPS and pseudocode reviewed */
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
    sint32 distance = record->distance;
    sint32 threshold = vehicle->vehicle.profile->close_range;
    if (threshold < distance)
        return AI_PURSUE;
    if (vehicle->vehicle.input.gear)
    {
        sint32 speed = vehicle->vehicle.predicted_speed;
        sint32 axis_x = r_s16(vehicle + 1540);
        sint32 velocity_x = speed * axis_x / 4096;
        sint32 axis_z = r_s16(vehicle + 1552);
        sint32 velocity_z = speed * axis_z / 4096;
        vehicle->vehicle.forward_probe[0] = (sint16)(velocity_x);
        vehicle->vehicle.forward_probe[1] = (sint16)(velocity_z);
        axis_x = r_s16(vehicle + 1540);
        axis_z = r_s16(vehicle + 1552);
        sint32 radius = vehicle->vehicle.profile->avoidance_radius;
        uint32 probe = (uint32)radius * (axis_x - axis_z);
        vehicle->vehicle.left_probe[0] = (sint16)((sint32)probe / 4096);
        axis_z = r_s16(vehicle + 1552);
        axis_x = r_s16(vehicle + 1540);
        radius = vehicle->vehicle.profile->avoidance_radius;
        probe = (uint32)radius * (axis_z + axis_x);
        vehicle->vehicle.left_probe[1] = (sint16)((sint32)probe / 4096);
        axis_x = r_s16(vehicle + 1540);
        axis_z = r_s16(vehicle + 1552);
        radius = vehicle->vehicle.profile->avoidance_radius;
        probe = (uint32)radius * (axis_x + axis_z);
        vehicle->vehicle.right_probe[0] = (sint16)((sint32)probe / 4096);
        axis_z = r_s16(vehicle + 1552);
        axis_x = r_s16(vehicle + 1540);
        radius = vehicle->vehicle.profile->avoidance_radius;
        probe = (uint32)radius * (axis_z - axis_x);
        vehicle->vehicle.right_probe[1] = (sint16)((sint32)probe / 4096);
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
            speed = vehicle->vehicle.predicted_speed;
            radius = vehicle->vehicle.profile->avoidance_radius;
            obstructed = speed < radius;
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
            vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
            sint32 angle = record->angle;
            vehicle->vehicle.desired_steering = (sint8)(angle < 0 ? -16 : 16);
            vehicle_select_reverse(vehicle);
            return AI_STAY;
        }
        record = vehicle->vehicle.selected;
        uint32 angle_bits = (uint16)record->angle;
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
        vehicle->vehicle.desired_steering = (sint8)(turn);
        if (main_blocked)
        {
            record = vehicle->vehicle.selected;
            distance = record->distance;
            threshold = vehicle->vehicle.profile->pursuit_range;
            if (threshold < distance)
                return AI_PURSUE;
            sub_8001C91C(vehicle);
            return AI_STAY;
        }
        uint32 acceleration = vehicle->vehicle.profile->acceleration;
        vehicle->vehicle.desired_brake = 0;
        vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
        return AI_STAY;
    }
    sint32 speed = vehicle->vehicle.predicted_speed;
    sint32 axis_x = r_s16(vehicle + 1540);
    sint32 velocity_x = speed * axis_x;
    uint32 timer = (uint16)vehicle->vehicle.reverse_timer + 1;
    vehicle->vehicle.reverse_timer = (sint16)(timer);
    sint32 reverse_x = (velocity_x / 4096) * -2048 / 4096;
    speed = vehicle->vehicle.predicted_speed;
    sint32 axis_z = r_s16(vehicle + 1552);
    sint32 velocity_z = speed * axis_z;
    vehicle->vehicle.forward_probe[0] = (sint16)(reverse_x);
    sint32 reverse_z = (velocity_z / 4096) * -2048 / 4096;
    vehicle->vehicle.forward_probe[1] = (sint16)(reverse_z);
    vehicle->vehicle.left_probe[0] = (sint16)(0);
    vehicle->vehicle.left_probe[1] = (sint16)(0);
    vehicle->vehicle.right_probe[0] = (sint16)(0);
    vehicle->vehicle.right_probe[1] = (sint16)(0);
    const NAV_LAYER *model = vehicle->vehicle.layer;
    const NAV_REGION *node = vehicle->vehicle.region;
    const NAV_BARRIER *blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.forward_probe, vehicle->vehicle.barrier_hit);
    uint32 recover = vehicle->vehicle.reverse_timer >= 41 || blocked;
    if (!recover)
    {
        record = vehicle->vehicle.selected;
        uint32 angle = (uint16)record->angle;
        recover = (uint16)(angle + 682) < 1365;
    }
    if (recover)
    {
        vehicle_select_forward(vehicle);
        return AI_PURSUE;
    }
    return AI_STAY;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80025AC0(uint32 object, uint32 *ordering, uint32 **cursor, uint32 *end, MATRIX *view)
{
    SVECTOR vertices[4] = {0};
    uint32 matrix_words[8];
    sint32 projection, flags;
    uint32 primary = 0, secondary = 0;
    sint32 largest = 0, second_largest = 0;
    uint32 *packet, selector;
    const uint32 *matrix;
    FUNCTION_MARKER(0x80025AC0, "SCUS_942.49");
    packet = *cursor;
    if (end - packet <= 8)
        return 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint32 component = r_s16(object + 1542 + 2 * axis);
        sint32 magnitude = component < 0 ? -component : component;
        if (magnitude > largest)
        {
            second_largest = largest;
            largest = magnitude;
            secondary = primary;
            primary = axis;
            if (component < 0)
                primary += 3;
        }
        else if (magnitude > second_largest)
        {
            second_largest = magnitude;
            secondary = axis;
            if (component < 0)
                secondary += 3;
        }
    }
    /* a zero row leaves the original secondary selector undefined */
    if (largest == 0)
        return 0;
    if (primary >= 3)
    {
        primary -= 3;
        secondary = secondary < 3 ? secondary + 3 : secondary - 3;
    }
    if (primary < secondary)
    {
        if (secondary >= 3 && primary < secondary - 3)
            --secondary;
        --secondary;
    }
    selector = 0x8007DF88 + (primary << 4) + (secondary << 2);
    matrix = (const uint32 *)psx_addr(object + 1536, 32);
    if (r_u32(object + 4072))
    {
        for (uint32 index = 0; index < 8; ++index)
        {
            matrix_words[index] = r_u32(object + 1536 + index * 4);
        }
        uint32 phase = r_u32(object + 4072) - 6;
        uint32 magnitude = (sint32)phase < 0 ? 0 - phase : phase;
        sint32 shifted = magnitude << 12;
        sint64 product = (sint64)shifted * 0x2AAAAAAB;
        sint32 scale = (product >> 32) - (shifted >> 31);
        VECTOR scale_vector = {scale, scale, scale, 0};
        ScaleMatrixL((MATRIX *)matrix_words, &scale_vector);
        matrix = matrix_words;
    }
    for (uint32 block = 0; block < 2; ++block)
    {
        uint32 words[4];
        for (uint32 index = 0; index < 4; ++index)
        {
            words[index] = matrix[block * 4 + index];
        }
        for (uint32 index = 0; index < 4; ++index)
        {
            xport_gte_write_control(block * 4 + index, words[index]);
        }
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 corner = r_u8(selector + index);
        uint32 position = object + 952 + 8 * corner;
        xport_gte_write_data(0, r_u32(position));
        xport_gte_write_data(1, r_u32(position + 4));
        xport_gte_execute(0x480012);
        uint32 x = xport_gte_read_data(25);
        uint32 z = xport_gte_read_data(27);
        vertices[index].vx = x;
        vertices[index].vz = z;
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 corner = r_u8(selector + index);
        uint32 particle = object + 112 * corner;
        sint32 x = r_s16(particle + 1604);
        sint32 y = r_s16(particle + 1606);
        sint32 z = r_s16(particle + 1608);
        vertices[index].vy = sub_80013420(x, y, z);
    }
    uint32 shade = r_u32(object + 56) >> 3;
    uint32 color = shade | (shade << 8) | (shade << 16) | 0x2A000000;
    for (uint32 block = 0; block < 2; ++block)
    {
        uint32 words[4];
        memcpy(words, (const uint8 *)view + block * sizeof(words), sizeof(words));
        for (uint32 index = 0; index < 4; ++index)
        {
            xport_gte_write_control(block * 4 + index, words[index]);
        }
    }
    sint32 xy[4];
    RotTransPers4(&vertices[0], &vertices[1], &vertices[2], &vertices[3], &xy[0], &xy[1], &xy[2], &xy[3], &projection, &flags);
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[2 + i] = (uint32)xy[i];
    }
    packet[1] = color;
    setlen(packet, 5);
    AddPrim(ordering, packet);
    uint32 *draw_mode = packet + 6;
    setlen(draw_mode, 1);
    draw_mode[1] = match_settings.options.dither ? 0xE1000200 : 0xE1000000;
    AddPrim(ordering, draw_mode);
    *cursor = draw_mode + 2;
    return *ordering;
}

/* Original SCUS_942.49 0x8001C354, complete MIPS and pseudocode reviewed */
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
    uint32 squared_x = dx * dx, squared_z = dz * dz;
    sint32 length = sub_8005B124(squared_x + squared_z);
    sint16 previous_x;
    sint16 previous_z;
    if (length)
    {
        sint32 normalized_x = dx * 4096 / length;
        sint32 normalized_z = dz * 4096 / length;
        previous_x = normalized_x;
        previous_z = normalized_z;
    }
    else
    {
        previous_x = 0;
        previous_z = 0;
    }
    uint32 index = selected + 1;
    uint32 total_distance = 0;
    for (;;)
    {
        const NAV_POINT *previous = &nodes[state->route[index - 1]];
        const NAV_POINT *current = &nodes[state->route[index]];
        if (previous->kind == 1 && current->kind == 1)
            return 1;
        if (state->lookahead_distance < (sint32)total_distance)
            return 1;
        dx = (sint16)(current->x - previous->x);
        dz = (sint16)(current->z - previous->z);
        squared_x = dx * dx;
        squared_z = dz * dz;
        length = sub_8005B124(squared_x + squared_z);
        sint16 direction_x;
        sint16 direction_z;
        if (length)
        {
            sint32 normalized_x = dx * 4096 / length;
            sint32 normalized_z = dz * 4096 / length;
            direction_x = normalized_x;
            direction_z = normalized_z;
        }
        else
        {
            direction_x = 0;
            direction_z = 0;
        }
        uint32 dot_x = previous_x * direction_x;
        uint32 dot_z = previous_z * direction_z;
        total_distance += length;
        sint32 dot = (sint32)(dot_x + dot_z) / 4096;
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
        sint32 minimum_score = vehicle->vehicle.turn_score;
        if (score < minimum_score)
        {
            vehicle->vehicle.turn_score = (sint16)(score);
            sint32 resource_speed = vehicle->vehicle.profile->route_speed;
            sint32 scaled_speed = resource_speed * score / 4096;
            vehicle->vehicle.route_speed = (sint16)(scaled_speed);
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

/* Original SCUS_942.49 0x80017C30, complete MIPS and pseudocode reviewed */
uint32 vehicle_initialize(GAME_OBJECT *object, const VEHICLE_SPAWN *spawn)
{
    FUNCTION_MARKER(0x80017C30, "SCUS_942.49");
    uint32 resource_id = spawn->type;
    uint32 parameter_1 = spawn->actor;
    uint32 variant = spawn->player;
    uint32 mode = spawn->role;
    object->vehicle = (VEHICLE_STATE){0};
    object->vehicle.actor = parameter_1;
    object->vehicle.player = variant;
    object->vehicle.type = resource_id;
    static const VEHICLE_PROFILE default_profile = {
        .radar = {255, 255, 255},
        .drive_mode = 0,
        .particle_size = 128,
        .wheel_size = 256,
        .extent = {15027, 0, -19024, -10793, -7945, -5866},
        .base_force = 0,
        .drive_force = 6553600,
        .mass = 18570,
        .brake_base = 524288,
        .brake_gain = 20971520,
        .scale_y = 3072,
        .scale_x = 4096,
        .scale_z = 4096,
        .pitch_base = 1700,
        .pitch_gain = 8192,
        .engine_sample = 1,
        .special_sample = 0,
        .volume_base = 0,
        .volume_gain = 0,
        .attack = 2048,
        .defense = 2048,
        .material = 0,
        .health = {4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096},
        .acceleration = 15,
        .braking = 11,
        .route_speed = 6000,
        .prediction = 20,
        .avoidance_radius = 300,
        .sight_range = 8192,
        .pursuit_range = 1000,
        .close_range = 3000,
        .delay_scale = {10, 5, 1},
        .attack_angle = {228, 456, 3868, 3640},
        .attack_range = {500, 4000, 6000},
        .damage_threshold = 1000,
        .groups = {
            {9, {30, 10, 25, 5, 0, 0, 5, 10, 0, 0, 0, 0, 0, 0, 0, 15}},
            {9, {30, 10, 25, 5, 0, 0, 5, 10, 0, 0, 0, 0, 0, 0, 0, 15}},
            {9, {10, 10, 10, 5, 10, 0, 10, 10, 10, 10, 0, 0, 0, 0, 0, 15}},
            {9, {40, 10, 30, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15}},
            {8, {10, 40, 20, 5, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 15}},
            {8, {10, 15, 10, 5, 15, 0, 10, 0, 10, 10, 0, 0, 0, 0, 0, 15}},
            {8, {30, 10, 30, 5, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 15}},
            {8, {10, 20, 20, 5, 0, 20, 0, 10, 0, 0, 0, 0, 0, 0, 0, 15}},
            {8, {10, 10, 10, 5, 15, 15, 0, 10, 0, 10, 0, 0, 0, 0, 0, 15}},
            {8, {40, 10, 30, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15}},
            {8, {20, 20, 10, 5, 0, 30, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15}},
            {8, {10, 10, 10, 5, 20, 20, 0, 0, 0, 10, 0, 0, 0, 0, 0, 15}},
        },
        .attack_zone = {1500, 500, 1500, 500, 1500, 500},
        .turbo_gain = 5735,
    };
    const VEHICLE_PROFILE *profile = assets_vehicle_profile(resource_id);
    object->vehicle.profile = profile ? profile : &default_profile;
    object->vehicle.input.gear = 2;
    object->vehicle.input.command = 0xFFFFFFFF;
    object->vehicle.input.pad_type = 65;
    object->vehicle.input.brake = 15;
    object->vehicle.input.weapon = 15;
    object->vehicle.input.axis_flags = 192;
    object->vehicle.input.steering = 0;
    object->vehicle.input.throttle = 0;
    object->vehicle.input.fire_guns = 0;
    object->vehicle.input.fire_weapon = 0;
    object->vehicle.input.turbo = 0;
    object->vehicle.input.handbrake = 0;
    w_u16(object + 4108, 0);
    w_u16(object + 4110, 0);
    uint32 difficulty = match_settings.difficulty;
    object->vehicle.turbo_capacity = 4096;
    object->vehicle.turbo_energy = object->vehicle.turbo_capacity;
    object->vehicle.command_capacity = 4096;
    object->vehicle.command_energy = object->vehicle.command_capacity;
    sint32 initial_value = object->vehicle.profile->health[mode * 3 + difficulty];
    w_u32(object + 4096, initial_value);
    w_u32(object + 4092, initial_value);
    if (mode == 1)
    {
        variant = object->vehicle.player;
        XASSERT(variant < 8);
        const PLAYER_CONTROLS *controls = &match_settings.players[variant].controls;
        const CONTROL_PROFILE *twist = &controls->profiles[1];
        const CONTROL_PROFILE *analog = &controls->profiles[2];
        sint32 high = twist->axes[0].limit;
        sint32 low = twist->axes[0].deadzone;
        sint32 denominator = high - low;
        object->vehicle.input.twist_steering = (sint16)(denominator ? 65536 / denominator : -1);
        high = analog->axes[2].limit;
        low = analog->axes[2].deadzone;
        denominator = high - low;
        object->vehicle.input.stick_steering = (sint16)(denominator ? 65536 / denominator : -1);
        uint32 pedal = twist->swap_pedals == 1 ? 2 : 1;
        high = twist->axes[pedal].limit;
        low = twist->axes[pedal].deadzone;
        denominator = high - low;
        object->vehicle.input.twist_throttle = (sint16)(denominator ? 61440 / denominator : -1);
        high = analog->axes[0].limit;
        low = analog->axes[0].deadzone;
        denominator = high - low;
        object->vehicle.input.stick_throttle_x = (sint16)(denominator ? 61440 / denominator : -1);
        high = analog->axes[1].limit;
        low = analog->axes[1].deadzone;
        denominator = high - low;
        object->vehicle.input.stick_throttle_y = (sint16)(denominator ? 61440 / denominator : -1);
        pedal = twist->swap_pedals == 1 ? 1 : 2;
        high = twist->axes[pedal].limit;
        low = twist->axes[pedal].deadzone;
        denominator = high - low;
        object->vehicle.input.twist_brake = (sint16)(denominator ? 61440 / denominator : -1);
        high = analog->axes[0].limit;
        low = analog->axes[0].deadzone;
        denominator = high - low;
        object->vehicle.input.stick_brake_x = (sint16)(denominator ? 61440 / denominator : -1);
        high = analog->axes[1].limit;
        low = analog->axes[1].deadzone;
        denominator = high - low;
        object->vehicle.input.stick_brake_y = (sint16)(denominator ? 61440 / denominator : -1);
    }
    sub_8001E430(object, spawn->position, spawn->heading);
    vehicle_initialize_ai(object, mode);
    vehicle_bind_models(object);
    vehicle_init_chassis(object, 0);
    vehicle_initialize_weapons(object);
    uint32 x = r_u32(object + 1580);
    uint32 y = r_u32(object + 1584);
    uint32 z = r_u32(object + 1588);
    object->position[0] = (sint16)x;
    object->position[1] = (sint16)y;
    object->position[2] = (sint16)z;
    uint32 sound_id = object->vehicle.profile->engine_sample;
    uint32 sound_mode = 1;
    object->vehicle.engine_sound = object_create(22, &(const SOUND_SPAWN){.sample = sound_id, .flags = sound_mode, .owner = object});
    vehicle_register(object);
    return 1;
}

/* Original SCUS_942.49 0x80029AB0, complete MIPS and pseudocode reviewed */
uint32 effect_draw_tinted_mesh(const EFFECT_MESH *mesh, uint32 color, uint32 *ordering_table, uint32 **packet_pointer, uint32 *packet_end)
{
    FUNCTION_MARKER(0x80029AB0, "SCUS_942.49");
    uint32 face_count = mesh->face_count;
    uint32 *packet = *packet_pointer;
    if ((uint32)(packet_end - packet) <= face_count * 13)
        return 0;
    uint32 projected[45], depths[45];
    for (uint32 i = 0; i < mesh->vertex_count; i += 3)
    {
        uint32 words[6];
        memcpy(words, mesh->vertices + i, sizeof(words));
        for (uint32 word = 0; word < 6; ++word)
        {
            xport_gte_write_data(word, words[word]);
        }
        xport_gte_execute(0x4A280030);
        for (uint32 index = 0; index < 3; ++index)
        {
            projected[i + index] = xport_gte_read_data(12 + index);
        }
        for (uint32 index = 0; index < 3; ++index)
        {
            depths[i + index] = xport_gte_read_data(17 + index);
        }
    }
    for (uint32 face = 0; face < face_count; ++face)
    {
        const EFFECT_FACE *primitive = &mesh->faces[face];
        const WORLD_UV *texture = primitive->uv;
        uint32 opcode = primitive->opcode;
        uint32 quad = opcode == 0x2C || opcode == 0x2E;
        if (!quad && opcode != 0x24 && opcode != 0x26)
            return 0;
        uint32 double_sided = primitive->double_sided;
        uint32 index0 = primitive->indices[0];
        uint32 index1 = primitive->indices[1];
        uint32 index2 = primitive->indices[2];
        uint32 screen0 = projected[index0];
        uint32 screen1 = projected[index1];
        uint32 screen2 = projected[index2];
        xport_gte_write_data(12, screen0);
        xport_gte_write_data(13, screen1);
        xport_gte_write_data(14, screen2);
        packet[3] = texture->first | ((uint32)texture->clut << 16);
        packet[5] = texture->second | ((uint32)texture->page << 16);
        xport_gte_execute(0x4B400006);
        sint32 depth;
        uint32 size;
        if (quad)
        {
            packet[2] = screen0;
            packet[4] = screen1;
            packet[6] = screen2;
            sint32 first_area = xport_gte_read_data(24);
            uint32 index3 = primitive->indices[3];
            uint32 screen3 = projected[index3];
            xport_gte_write_data(12, screen3);
            packet[7] = (packet[7] & 0xFFFF0000u) | texture->third;
            packet[9] = (packet[9] & 0xFFFF0000u) | texture->fourth;
            xport_gte_execute(0x4B400006);
            uint32 depth0 = depths[index0];
            uint32 depth1 = depths[index1];
            uint32 sum = depth0 + depth1;
            uint32 depth2 = depths[index2];
            uint32 depth3 = depths[index3];
            sum += depth2;
            sum += depth3;
            depth = (sint32)sum >> 4;
            sint32 second_area = xport_gte_read_data(24);
            if ((!double_sided && second_area > 0 && first_area <= 0) || depth < 41)
            {
                continue;
            }
            packet[1] = color;
            uint32 last_screen = screen3;
            setcode(packet, opcode);
            packet[8] = last_screen;
            size = 40;
        }
        else
        {
            uint32 depth0 = depths[index0];
            uint32 depth1 = depths[index1];
            uint32 depth2 = depths[index2];
            uint32 sum = depth0 + depth1 + depth2 + depth0;
            depth = (sint32)sum >> 4;
            sint32 area = xport_gte_read_data(24);
            packet[7] = (packet[7] & 0xFFFF0000u) | texture->third;
            if ((!double_sided && area <= 0) || depth < 41)
            {
                continue;
            }
            packet[2] = screen0;
            packet[4] = screen1;
            uint32 last_screen = screen2;
            packet[1] = color;
            setcode(packet, opcode);
            packet[6] = last_screen;
            size = 32;
        }
        uint32 limit = frame_render.ordering_count;
        if (depth >= (sint32)limit)
            depth = limit - 1;
        uint32 *bucket = ordering_table + depth;
        setlen(packet, size == 40 ? 9 : 7);
        AddPrim(bucket, packet);
        packet += size / 4;
        *packet_pointer = packet;
    }
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 hud_draw_messages(sint32 player, uint32 *head)
{
    FUNCTION_MARKER(0x800417CC, "SCUS_942.49");
    uint32 index;
    uint32 visible = 0;
    sint32 maximum_width = 0;
    sint32 count;
    uint32 text_y;
    if ((uint32)player >= 4)
        return 0;
    const HUD_MESSAGES *messages = &frame_render.messages[player];
    count = (sint32)messages->count;
    if (count <= 0)
        return count;
    index = 0;
    do
    {
        sint32 text_width = hud_text_width(&compact_font, messages->lines[index]);
        sint32 screen_limit = frame_render.view_width - 16;
        if ((sint32)((uint32)text_width + 108) < screen_limit)
        {
            ++visible;
            if (maximum_width < text_width)
                maximum_width = text_width;
        }
        ++index;
    } while ((sint32)index < (sint32)messages->count);
    if (!visible)
        return 0;
    PLAYER_HUD *hud = &frame_render.draw->players[player];
    uint16 width = (uint16)(maximum_width + 4);
    uint16 height = (uint16)(visible * (compact_font.line_height + 2) + 2);
    setWH(&hud->message, width, height);
    TILE *border = hud->borders;
    border[0].w = border[2].w = (sint16)(width + 2);
    border[1].p[0].x = (sint16)(width + 102);
    border[1].h = border[3].h = (sint16)(height + 2);
    border[2].p[0].y = (sint16)(height + 14);
    text_y = 16;
    if ((sint32)messages->count > 0)
    {
        index = 0;
        do
        {
            const char *text = messages->lines[index];
            uint32 text_width = hud_text_width(&compact_font, text);
            sint32 screen_limit = frame_render.view_width - 16;
            if ((sint32)(text_width + 108) < screen_limit)
            {
                hud_draw_text(text, &compact_font, 104, text_y, head, 18, 128, 128, 128, 1, 1);
                text_y += 2 + compact_font.line_height;
            }
            ++index;
        } while ((sint32)index < (sint32)messages->count);
    }
    for (index = 0; index < 4; ++index)
    {
        AddPrim(head, &border[index]);
    }
    AddPrim(head, &hud->message);
    return *head & 0xFFFFFF;
}

/* Original SCUS_942.49 0x80027FE0, complete MIPS and pseudocode reviewed */
uint32 sub_80027FE0(GAME_OBJECT *effect, const uint32 *parameters)
{
    FUNCTION_MARKER(0x80027FE0, "SCUS_942.49");
    const sint16 *position = (const sint16 *)psx_addr(parameters[0], 6);
    const uint32 *color_source = (const uint32 *)psx_addr(parameters[1], 4);
    sint32 count = (sint16)parameters[2];
    if (count < 8)
        count = 8;
    w_u16(effect + 140, count);
    sint32 delay = (sint16)parameters[3];
    if (delay < 0)
        delay = 0;
    w_u16(effect + 142, delay);
    sint32 segments = (sint16)parameters[4];
    if (segments < 32)
        segments = 32;
    w_u16(effect + 144, segments);
    uint32 divisor = parameters[5];
    uint32 delta = 1 - divisor;
    uint32 mask = (sint32)delta >> 31;
    divisor = 1 - (delta & mask);
    w_u32(effect + 136, divisor);
    w_u32(effect + 224, parameters[6]);
    uint32 axis = parameters[7];
    if (axis)
    {
        const sint16 *direction = (const sint16 *)psx_addr(axis, 6);
        uint32 packed;
        memcpy(&packed, direction, sizeof(packed));
        sint32 z = direction[2];
        /* Preserve both aligned SWL/SWR writes */
        w_u32(effect + 252, packed);
        w_u32(effect + 252, packed);
        w_u16(effect + 256, z);
        w_u16(effect + 258, 1);
    }
    else
    {
        w_u16(effect + 256, 0);
        w_u16(effect + 254, 0);
        w_u16(effect + 252, 0);
        w_u16(effect + 258, 0);
    }
    uint32 source_matrix = parameters[8];
    uint32 sprite = parameters[9];
    if (sprite != RING_UNTEXTURED && sprite >= 8)
        draft_unimplemented("Invalid ring sprite");
    effect->contacts.ring_texture = sprite == RING_UNTEXTURED ? NULL : terrain.effect_sprites[sprite].frames[0];
    w_u32(effect + 248, parameters[10]);
    w_u32(effect + 148, parameters[11]);
    uint32 finish = parameters[12];
    uint32 start = r_u32(effect + 148);
    w_u32(effect + 152, finish);
    uint32 parameter = (uint16)parameters[13];
    uint32 sum = start + finish;
    w_u16(effect + 264, parameter);
    w_u32(effect + 156, (sint32)sum / 4);
    if (source_matrix)
    {
        for (uint32 group = 0; group < 2; ++group)
        {
            const uint32 *source = (const uint32 *)psx_addr(source_matrix + group * 16, 16);
            uint32 a = source[0];
            uint32 b = source[1];
            uint32 c = source[2];
            uint32 d = source[3];
            uint32 destination = effect + 276 + group * 16;
            w_u32(destination, a);
            w_u32(destination + 4, b);
            w_u32(destination + 8, c);
            w_u32(destination + 12, d);
        }
    }
    else
    {
        w_u32(effect + 280, 0);
        w_u32(effect + 288, 0);
        w_u32(effect + 276, 4096);
        w_u32(effect + 284, 4096);
        w_u16(effect + 292, 4096);
    }
    w_u32(effect + 296, position[0]);
    w_u32(effect + 300, position[1]);
    w_u32(effect + 304, position[2]);
    sint32 x = position[0];
    sint32 y = position[1];
    sint32 z = position[2];
    effect->position[0] = (sint16)x;
    effect->position[1] = (sint16)y;
    effect->position[2] = (sint16)z;
    sint32 segment_count = r_s16(effect + 144);
    effect->radius = 1;
    w_u16(effect + 128, 0);
    w_u16(effect + 130, 0);
    sint32 spacing = segment_count / 4;
    if (spacing < 16)
        spacing = 16;
    w_u16(effect + 146, spacing);
    uint32 color = *color_source;
    sint32 color_divisor = r_s32(effect + 136);
    sint32 green_channel = (color >> 8) & 255;
    sint32 green = green_channel / color_divisor;
    sint32 blue_channel = (color >> 16) & 255;
    sint32 blue = blue_channel / color_divisor;
    sint32 red_channel = color & 255;
    sint32 red = red_channel / color_divisor;
    uint32 green_byte = green & 255;
    uint32 blue_byte = blue & 255;
    uint32 red_byte = red & 255;
    w_u32(effect + 132, (blue_byte << 16) | (green_byte << 8) | red_byte);
    uint32 positive_table = 0x80081E38;
    for (uint32 index = 0; index < 32; ++index)
    {
        sint32 cosine = r_s16(0x80081E3A + (index << 9));
        w_u16(effect + (index << 2), cosine);
        sint32 sine = -r_s16(positive_table);
        w_u16(effect + (index << 2) + 2, sine);
        positive_table += 512;
    }
    for (uint32 index = 0; index < 16; ++index)
    {
        w_u32(effect + 220 - (index << 2), 0);
    }
    w_u16(effect + 260, 26);
    w_u16(effect + 262, 1200);
    uint32 point_y = position[1];
    uint32 sound = r_s16(effect + 260);
    uint32 point_x = position[0];
    uint32 point_z = position[2];
    uint32 volume = r_s16(effect + 262);
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 22, .position = {point_x, point_y, point_z}, .pitch = volume});
    w_u32(effect + 268, *color_source);
    return effect_create_proxies(effect, position);
}
