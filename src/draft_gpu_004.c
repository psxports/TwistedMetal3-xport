#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_80089DAC DRAFT_U32(0x80089DACu)
#define dword_80089CE0 DRAFT_U32(0x80089CE0u)
#define dword_80089E04 DRAFT_U32(0x80089E04u)
#define dword_80089EFC DRAFT_U32(0x80089EFCu)
#define dword_80089F08 DRAFT_U32(0x80089F08u)
#define dword_800896A4 DRAFT_U32(0x800896A4u)
#define dword_80089D24 DRAFT_U32(0x80089D24u)
#define off_80087E30 DRAFT_U32(0x80087E30u)
#define dword_80087DF0 DRAFT_U32(0x80087DF0u)
#define dword_80087DAC DRAFT_U32(0x80087DACu)
#define off_8007E130 DRAFT_U32(0x8007E130u)

/* Resolve coincident vehicle particles and settle the body */
uint32 sub_80023CB8(uint32 vehicle)
{
    FUNCTION_MARKER(0x80023CB8, "SCUS_942.49");
    uint32 coincident = 0;
    uint32 first;
    uint32 index;
    vehicle_transform_particles(vehicle);
    sub_80023BFC(vehicle);
    for (first = 0; first < 7; ++first)
    {
        uint32 first_position = vehicle + 1604 + first * 112;
        sint16 first_x = r_s16(first_position);
        uint32 second;
        for (second = first + 1; second < 8; ++second)
        {
            uint32 second_position = vehicle + 1604 + second * 112;
            sint16 second_x = r_s16(second_position);
            if (first_x == second_x)
            {
                sint16 first_y = r_s16(first_position + 2);
                sint16 second_y = r_s16(second_position + 2);
                if (first_y == second_y)
                {
                    sint16 first_z = r_s16(first_position + 4);
                    sint16 second_z = r_s16(second_position + 4);
                    if (first_z == second_z)
                        coincident = 1;
                }
            }
        }
    }
    if (coincident)
    {
        for (index = 0; index < 8; ++index)
        {
            uint32 particle = vehicle + 1592 + index * 112;
            uint32 scale = index < 4 ? 0x800000 : 0x1000000;
            sub_800148DC((uint32 *)psx_addr(particle + 32, 12), (const uint16 *)psx_addr(particle + 84, 6), scale, 12);
        }
        return 0;
    }
    {
        uint16 counter = r_u16(vehicle + 3308) + 4;
        w_u16(vehicle + 3308, counter);
        if ((sint16)counter < 128)
            return 128;
    }
    w_u16(vehicle + 3308, 128);
    for (index = 0; index < 8; ++index)
    {
        uint32 particle = vehicle + 1592 + index * 112;
        w_u32(particle + 32, 0);
        w_u32(particle + 36, 0);
        w_u32(particle + 40, 0);
        w_u16(particle + 84, 0);
        w_u16(particle + 86, 0);
        w_u16(particle + 88, 0);
    }
    return 0;
}

/* Original SCUS_942.49 0x80033534, complete MIPS and pseudocode reviewed */
uint32 sub_80033534(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80033534, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    w_u8(0x8008AB76, 180);
    w_u8(0x8008A7CE, 180);
    w_u8(0x8008ACBE, 180);
    object_create(8, (const uint32[]){15, 14, vehicle, target, position_address, matrix_address, mode});
    w_u8(0x8008AB76, 255);
    w_u8(0x8008A7CE, 0);
    w_u8(0x8008ACBE, 0);
    sub_80026B88(vehicle, 0, &position);
    object_create(8, (const uint32[]){15, 14, vehicle, target, position_address, matrix_address, mode});
    w_u8(0x8008AB76, 0);
    w_u8(0x8008A7CE, 0);
    w_u8(0x8008ACBE, 255);
    sub_80026B88(vehicle, 1, &position);
    object_create(8, (const uint32[]){15, 14, vehicle, target, position_address, matrix_address, mode});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    return object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
}

/* Original SCUS_942.49 0x80027358, complete MIPS and pseudocode reviewed */
uint32 sub_80027358(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80027358, "SCUS_942.49");
    uint32 *packet = *cursor;
    if (end - packet <= 5)
        return 0;
    sint32 projection_parameter;
    sint32 projection_flags;
    sint32 xy;
    sint32 first_depth = sub_8005C334(object + 8, &xy, &projection_parameter, &projection_flags);
    packet[2] = (uint32)xy;
    if (first_depth <= 0)
        return first_depth;
    uint32 second_depth = sub_8005C334(object, &xy, &projection_parameter, &projection_flags);
    packet[4] = (uint32)xy;
    uint32 result = first_depth + second_depth;
    if ((sint32)second_depth <= 0)
        return result;
    sint32 depth = (sint32)(result + (result >> 31)) >> 1;
    uint32 limit = frame_render.ordering_count;
    if (depth >= (sint32)limit)
        depth = limit - 1;
    setlen(packet, 4);
    packet[1] = 0x5000FFFF;
    packet[3] = (packet[3] & 0xFF000000u) | 255;
    AddPrim(ordering_table + depth, packet);
    *cursor = packet + 5;
    return gpu_packet_link((uintptr)*cursor);
}

/* Original SCUS_942.49 0x8001A40C, complete MIPS and pseudocode reviewed */
uint32 vehicle_drive_ai(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001A40C, "SCUS_942.49");
    if (!vehicle_is_registered(vehicle->vehicle.target))
        vehicle->vehicle.target = NULL;
    sint32 phase = vehicle->vehicle.current_phase;
    sint32 assigned_phase = vehicle->vehicle.assigned_phase;
    if (phase == assigned_phase)
    {
        vehicle_rank_targets(vehicle);
        vehicle_choose_attack(vehicle);
        vehicle_tick_turbo_delay(vehicle);
        vehicle_trigger_route_action(vehicle);
        sint32 turbo_time = vehicle->vehicle.turbo_time;
        uint32 turbo_bits = (uint16)vehicle->vehicle.turbo_time;
        if (turbo_time > 0)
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
        uint32 turning = vehicle->vehicle.input.steering + 9;
        if (turning >= 19)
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

/* Original SCUS_942.49 0x80027B74, complete MIPS and pseudocode reviewed */
uint32 sub_80027B74(uint32 effect, const uint32 *parameters)
{
    FUNCTION_MARKER(0x80027B74, "SCUS_942.49");
    uint32 position = parameters[0];
    uint32 type = parameters[1];
    uint32 owner = parameters[2];
    sint32 x = r_s16(position);
    sint32 y = r_s16(position + 2);
    sint32 z = r_s16(position + 4);
    w_u16(effect - 20, x);
    w_u16(effect - 18, y);
    w_u16(effect - 16, z);
    w_u8(effect + 1, r_u8(type));
    uint32 particle = effect;
    for (uint32 index = 0; index < 12; ++index)
    {
        uint32 matrix = particle + 4;
        w_u32(matrix + 4, 0);
        w_u32(matrix + 12, 0);
        w_u32(matrix, 4096);
        w_u32(matrix + 8, 4096);
        w_u16(matrix + 16, 4096);
        w_u32(particle + 24, r_s16(position));
        w_u32(particle + 28, r_s16(position + 2));
        w_u32(particle + 32, r_s16(position + 4));
        uint32 random = match_random();
        sint16 folded = (random << 15) | random;
        w_u32(particle + 36, 2 * folded);
        random = match_random();
        sint16 downward = random;
        w_u32(particle + 40, -downward);
        random = match_random();
        folded = (random << 15) | random;
        w_u32(particle + 44, 2 * folded);
        w_u16(particle + 48, folded % 16);
        w_u16(particle + 50, 0);
        particle += 48;
    }
    x = r_s16(position);
    z = r_s16(position + 4);
    uint32 ground = sub_800133FC(x, z);
    w_u16(effect + 2, ground + 32);
    w_u32(effect + 580, r_u32(owner));
    return 1;
}

/* Original SCUS_942.49 0x8001C79C, complete MIPS and pseudocode reviewed */
uint32 vehicle_adjust_route_speed(GAME_OBJECT *vehicle, uint32 distance)
{
    FUNCTION_MARKER(0x8001C79C, "SCUS_942.49");
    sint32 target_distance = (sint16)distance;
    if (!vehicle->vehicle.braking_started)
    {
        sint32 current_distance = vehicle->vehicle.predicted_speed;
        if (target_distance >= current_distance)
        {
            vehicle->vehicle.desired_brake = 0;
            uint32 acceleration = vehicle->vehicle.profile->acceleration;
            vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
            return acceleration;
        }
        uint32 saved_distance = (uint16)vehicle->vehicle.predicted_speed;
        vehicle->vehicle.braking_started = 1;
        vehicle->vehicle.braking_speed = (sint16)(saved_distance);
    }
    sint32 saved_distance = vehicle->vehicle.braking_speed;
    if (saved_distance == target_distance || !target_distance)
        return distance << 16;
    sint32 speed = vehicle->vehicle.route_speed;
    sint32 speed_squared = speed * speed;
    sint32 current_distance = vehicle->vehicle.predicted_speed;
    sint32 current_squared = current_distance * current_distance;
    sint32 desired_rate = (speed_squared - current_squared) / (2 * target_distance);
    sint32 saved_squared = saved_distance * saved_distance;
    sint32 current_rate = (current_squared - saved_squared) / (2 * (saved_distance - target_distance));
    if (desired_rate + 100 < current_rate)
    {
        sint32 acceleration = (sint32)vehicle->vehicle.input.throttle;
        if (acceleration > 0)
        {
            uint32 next = (uint8)vehicle->vehicle.input.throttle - 1;
            vehicle->vehicle.desired_acceleration = (sint8)(next);
            return next;
        }
        sint32 brake = (sint32)vehicle->vehicle.input.brake;
        if (brake >= 15)
            return 0;
        uint32 next = (uint8)vehicle->vehicle.input.brake + 1;
        vehicle->vehicle.desired_brake = (sint8)(next);
        return next;
    }
    if (current_rate >= desired_rate - 100)
        return 0;
    sint32 brake = (sint32)vehicle->vehicle.input.brake;
    if (brake > 0)
    {
        uint32 next = (uint8)vehicle->vehicle.input.brake - 1;
        vehicle->vehicle.desired_brake = (sint8)(next);
        return next;
    }
    sint32 maximum = vehicle->vehicle.profile->acceleration;
    sint32 acceleration = (sint32)vehicle->vehicle.input.throttle;
    if (acceleration >= maximum)
        return 0;
    uint32 next = (uint8)vehicle->vehicle.input.throttle + 1;
    vehicle->vehicle.desired_acceleration = (sint8)(next);
    return next;
}

/* Unverified decompiler-derived draft */
uint32 sub_80031EA8(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80031EA8, "SCUS_942.49");
    uint32 result = r_u16(object + 110);
    if (result)
        return result;
    sub_8005B8D4();
    uint32 local_matrix[8], combined_matrix[8];
    for (uint32 block = 0; block < 2; ++block)
    {
        uint32 offset = block * 16;
        uint32 first = r_u32(object + 116 + offset);
        uint32 second = r_u32(object + 120 + offset);
        uint32 third = r_u32(object + 124 + offset);
        uint32 fourth = r_u32(object + 128 + offset);
        local_matrix[block * 4] = first;
        local_matrix[block * 4 + 1] = second;
        local_matrix[block * 4 + 2] = third;
        local_matrix[block * 4 + 3] = fourth;
    }
    uint32 local_address = DRAFT_LOCAL_ADDRESS(local_matrix, sizeof(local_matrix));
    uint32 combined_address = DRAFT_LOCAL_ADDRESS(combined_matrix, sizeof(combined_matrix));
    uint32 yaw = r_u32(object + 148) << 7;
    sub_8005CA24(yaw, local_address);
    uint32 pitch = 0u - (r_u32(object + 148) << 8);
    sub_8005C884(pitch, local_address);
    sub_8005B614(view, local_address, combined_address);
    sub_8005BD24(combined_address);
    sub_8005BDB4(combined_address);
    effect_draw_mesh(&terrain.effect_meshes[3], ordering_table, cursor, end);
    sub_8005B978();
    result = r_u8(object + 335);
    if (result)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

void sub_80030184(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80030184, "SCUS_942.49");
    uint32 matrix[8];
    SVECTOR corners[4] = {0};
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    /* Preserve the original discarded position reads */
    r_s16(object - 20);
    r_s16(object - 18);
    r_s16(object - 16);
    sub_8005B8D4();
    sub_8005B614(view, object + 4, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 negative_width = r_u16(object + 50);
    corners[2].vx = corners[0].vx = -(sint32)negative_width / 2;
    uint32 positive_width = r_u16(object + 50);
    corners[3].vx = corners[1].vx = positive_width >> 1;
    uint32 negative_height = r_u16(object + 58);
    corners[1].vy = corners[0].vy = -(sint32)negative_height / 2;
    uint32 positive_height = r_u16(object + 58);
    corners[3].vy = corners[2].vy = positive_height >> 1;
    uint32 color = r_u32(object + 80);
    const WORLD_UV *texture = object->trail_texture;
    billboard_draw_quad(corners, color, texture, ordering_table, cursor, 1, end, 64);
    sub_8005B978();
}

/* Original SCUS_942.49 0x8001A5E8, complete MIPS and pseudocode reviewed */
uint32 vehicle_record_damage(GAME_OBJECT *vehicle, GAME_OBJECT *other, uint32 amount)
{
    FUNCTION_MARKER(0x8001A5E8, "SCUS_942.49");
    if (!vehicle_is_registered(other))
        return 2;
    if (vehicle->vehicle.role != 2)
        return 1;
    if (other->vehicle.role != 1)
        return 4;
    sint32 state = vehicle->vehicle.objective;
    if (state != 4 && state != 1 && state != 5)
        return 5;
    uint32 actor_id = other->vehicle.actor;
    VEHICLE_STATE *state_data = &vehicle->vehicle;
    if (actor_id >= state_data->capacity)
        draft_unimplemented("Invalid damage source");
    state_data->damage[actor_id] += amount;
    uint32 current = other->vehicle.attackers;
    uint32 limit = other->vehicle.attacker_limit;
    if (current >= limit)
        return 0;
    sint32 threshold = vehicle->vehicle.profile->damage_threshold;
    sint32 accumulated = (sint32)state_data->damage[actor_id];
    if (threshold >= accumulated)
        return 0x800D0000;
    if (match_settings.participant_count > state_data->capacity)
        draft_unimplemented("Invalid damage table size");
    for (uint32 index = match_settings.participant_count; index > 0; --index)
    {
        state_data->damage[index - 1] = 0;
    }
    uint32 previous_target = other->vehicle.nearest_point;
    if (!vehicle_route_to_point(vehicle, previous_target))
        return 0;
    vehicle_set_target(vehicle, other, 0);
    vehicle->vehicle.objective = 3;
    return 3;
}

/* Original SCUS_942.49 0x8002F650, complete MIPS and pseudocode reviewed */
uint32 sub_8002F650(uint32 object)
{
    FUNCTION_MARKER(0x8002F650, "SCUS_942.49");
    uint32 color = 0x808080;
    uint32 mode = r_u16(object + 32);
    uint32 owner = r_u32(object + 36);
    if (mode)
    {
        uint32 result = vehicle_is_registered(owner);
        if (result)
        {
            w_u32(owner + 4304, 0);
            return vehicle_consume_ammo(owner, 11);
        }
        return result;
    }
    if (vehicle_is_registered(owner))
    {
        w_u32(owner + 4208, 0);
        vehicle_consume_ammo(owner, 5);
    }
    SVECTOR position = {0};
    position.vx = r_s16(object - 20);
    position.vy = r_s16(object - 18);
    position.vz = r_s16(object - 16);
    uint32 position_address = draft_local_address(&position, sizeof(position));
    sub_8002F2A8(position_address);
    uint32 finish = r_u32(0x80089D54);
    position.vy -= 32;
    owner = r_u32(object + 36);
    uint32 texture = 5;
    uint32 start = r_u32(0x80089D50);
    uint32 color_address = draft_local_address(&color, sizeof(color));
    object_create(9, (const uint32[]){position_address, color_address, 80, 1365, 384, 20, owner, 0, 0, texture, 1, start, finish, 1});
    return sub_8002F36C(object);
}

/* Original SCUS_942.49 0x80014D6C, complete MIPS and pseudocode reviewed */
uint32 sub_80014D6C(const uint32 *quaternion, MATRIX *matrix)
{
    FUNCTION_MARKER(0x80014D6C, "SCUS_942.49");
    uint32 x = quaternion[0];
    uint32 w = quaternion[3];
    uint32 y = quaternion[1];
    uint32 z = quaternion[2];
    uint32 wx = w * (x << 1);
    uint32 wy = w * (y << 1);
    uint32 wz = w * (z << 1);
    uint32 xy = x * (y << 1);
    uint32 yy = y * (y << 1);
    uint32 zz = z * (z << 1);
    uint32 xz = x * (z << 1);
    uint32 xx = x * (x << 1);
    uint32 yz = y * (z << 1);
    matrix->t[2] = 0;
    matrix->t[1] = 0;
    matrix->t[0] = 0;
    yy = (sint32)(yy + 2048) >> 12;
    zz = (sint32)(zz + 2048) >> 12;
    matrix->m[0][0] = 4096 - (yy + zz);
    wz = (sint32)(wz + 2048) >> 12;
    xy = (sint32)(xy + 2048) >> 12;
    wy = (sint32)(wy + 2048) >> 12;
    xz = (sint32)(xz + 2048) >> 12;
    matrix->m[0][1] = xy - wz;
    matrix->m[0][2] = xz + wy;
    matrix->m[1][0] = xy + wz;
    matrix->m[2][0] = xz - wy;
    xx = (sint32)(xx + 2048) >> 12;
    matrix->m[1][1] = 4096 - (xx + zz);
    wx = (sint32)(wx + 2048) >> 12;
    matrix->m[2][2] = 4096 - (xx + yy);
    yz = (sint32)(yz + 2048) >> 12;
    matrix->m[1][2] = yz - wx;
    uint32 result = yz + wx;
    matrix->m[2][1] = result;
    return result;
}

/* Original SCUS_942.49 0x80027CDC, complete MIPS and pseudocode reviewed */
uint32 sub_80027CDC(uint32 effect)
{
    FUNCTION_MARKER(0x80027CDC, "SCUS_942.49");
    uint32 active = 12;
    uint32 particle = effect;
    for (uint32 index = 0; index < 12; ++index)
    {
        sint32 ground = r_u16(effect + 2);
        sint32 y = r_s32(particle + 28);
        if (ground < y)
            --active;
        else
        {
            uint32 angle = r_u16(particle + 50);
            uint32 rotation_speed = r_u16(particle + 48);
            uint32 gravity = r_u32(0x80089CE0);
            uint32 velocity_x = r_u32(particle + 36);
            angle += rotation_speed;
            sint16 rotation = angle;
            sint32 delta_x = (sint32)(velocity_x + 512) >> 10;
            uint32 velocity_y = r_u32(particle + 40);
            w_u16(particle + 50, angle);
            w_u32(particle + 40, velocity_y + gravity);
            uint32 x = r_u32(particle + 24);
            uint32 velocity_z = r_u32(particle + 44);
            sint32 delta_z = (sint32)(velocity_z + 512) >> 10;
            w_u32(particle + 24, x + delta_x);
            uint32 z = r_u32(particle + 32);
            velocity_y = r_u32(particle + 40);
            w_u32(particle + 32, z + delta_z);
            uint32 next_y = r_u32(particle + 28);
            sint32 delta_y = (sint32)(velocity_y + 512) >> 10;
            w_u32(particle + 28, next_y + delta_y);
            sub_8005CA24(rotation, particle + 4);
            rotation = r_s16(particle + 50);
            sub_8005C884(rotation, particle + 4);
        }
        particle += 48;
    }
    if (!active)
        return object_request_removal(effect);
    return 0;
}

/* Unverified decompiler-derived draft */
uint32 assets_draw_progress(uint32 input)
{
    FUNCTION_MARKER(0x800481E8, "SCUS_942.49");
    uint32 fraction = sub_80015684((sint32)assets.current_bytes, (sint32)input, 12);
    uint32 total = assets.completed_bytes + fraction;
    sint32 denominator = (sint32)assets.total_bytes;
    sint32 numerator = (sint32)(total << 8);
    uint32 quotient;
    uint32 progress, width;
    uint16 page;
    uint32 draw_mode[2] = {0};
    TILE tile = {0};
    uint32 mode_address = draft_local_address(draw_mode, sizeof(draw_mode));
    uint32 tile_address = draft_local_address(&tile, sizeof(tile));

    if (denominator == 0)
        quotient = numerator < 0 ? 1 : 0xFFFFFFFF;
    else
        quotient = (sint64)numerator / denominator;
    progress = quotient << 4;
    sub_8005FA24(0);
    sub_800481A8();
    page = sub_8005AD34(0, 2, 0, 0);
    sub_8005AEF4(mode_address, 0, match_settings.options.dither, page);
    sub_80057CE8(mode_address);
    sub_80057750(0);
    setTile(&tile);
    tile.rgbc.r = 35;
    tile.rgbc.g = 35;
    tile.rgbc.b = 20;
    tile.p[0].x = 41;
    tile.p[0].y = 168;
    width = 242 * (4096 - progress) + 2048;
    tile.w = (sint32)width >> 12;
    tile.h = 10;
    tile.rgbc.code |= 2;
    sub_80057CE8(tile_address);
    return sub_80057750(0);
}

/* Unverified decompiler-derived draft */
void sub_80034BEC(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80034BECu, "SCUS_942.49");
    sub_8005B8D4();
    SVECTOR position = {0};
    MATRIX matrix_value = {0};
    uint32 flags;
    position.vx = r_s16(object - 20u);
    position.vy = r_s16(object - 18u);
    position.vz = r_s16(object - 16u);
    uint32 matrix = DRAFT_LOCAL_ADDRESS(&matrix_value, sizeof(matrix_value));
    uint32 position_address = DRAFT_LOCAL_ADDRESS(&position, sizeof(position));
    uint32 flags_address = DRAFT_LOCAL_ADDRESS(&flags, sizeof(flags));
    sub_8005C3C4(position_address, matrix + 20u, flags_address);
    uint32 frame = r_u16(object + 160u);
    const WORLD_UV *texture = terrain.effect_animations[4].frames[frame];
    matrix_value.m[0][0] = 4096;
    matrix_value.m[1][1] = 4096;
    matrix_value.m[2][2] = 4096;
    sub_8005CBC4(r_u16(object + 158u), matrix);
    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    billboard_draw_quad((const SVECTOR *)psx_addr(object + 124u, 4 * sizeof(SVECTOR)), 0x808080u, texture, ordering_table, cursor, 1u, end, 200u);
    sub_8005B978();
}

/* Original SCUS_942.49 0x80028D80, complete MIPS and pseudocode reviewed */
uint32 sub_80028D80(GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x80028D80, "SCUS_942.49");
    sint32 x = r_s16(effect - 20);
    sint32 y = r_s16(effect - 18);
    sint32 z = r_s16(effect - 16);
    sint16 position[3];
    position[0] = x;
    position[1] = y;
    position[2] = z;
    uint32 tick = r_u8(effect + 8);
    uint32 spawn_mask = r_u8(effect + 12);
    if (!(tick & spawn_mask))
    {
        sint32 size = r_s16(effect + 14);
        sub_80028B60(draft_local_address(position, sizeof(position)), size);
    }
    if (r_u8(effect + 6) >= 2)
    {
        uint32 frame = r_u8(effect + 21) + 1;
        const EFFECT_ANIMATION *animation = effect->animation;
        w_u8(effect + 21, frame);
        sint32 frame_count = animation->count;
        frame &= 255;
        if ((sint32)frame >= frame_count)
            w_u8(effect + 21, 0);
        w_u8(effect + 6, 0);
    }
    uint32 animation_tick = r_u8(effect + 6);
    tick = r_u8(effect + 8);
    w_u8(effect + 6, animation_tick + 1);
    if (tick >= 30)
    {
        uint32 limit = r_u8(effect + 7);
        if (limit != 255)
        {
            uint32 cycles = r_u8(effect + 9);
            w_u8(effect + 8, 0);
            ++cycles;
            w_u8(effect + 9, cycles);
            cycles &= 255;
            if (cycles >= limit)
                object_request_removal(effect);
        }
    }
    uint32 result = r_u8(effect + 8) + 1;
    w_u8(effect + 8, result);
    return result;
}

/* Original SCUS_942.49 0x8001BC78, complete MIPS and pseudocode reviewed */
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
            sint32 mode = vehicle->vehicle.role;
            if (mode || (uint8)other->vehicle.role >= 2)
            {
                sint32 other_x = other->vehicle.location[0];
                sint32 point_x = point[0];
                sint32 other_z = other->vehicle.location[1];
                sint32 point_z = point[1];
                sint32 distance = sub_80015724(other_x - point_x, other_z - point_z);
                if (radius >= distance)
                    return 1;
            }
        }
        --index;
    } while ((sint32)index >= 0);
    return 0;
}

uint32 sub_800292D4(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x800292D4, "SCUS_942.49");
    uint32 frame = r_u16(object + 32);
    const WORLD_UV *texture = terrain.effect_animations[0].frames[frame];
    sint16 x = r_s16(object - 20);
    sint16 y = r_s16(object - 18);
    sint16 z = r_s16(object - 16);
    SVECTOR position = {x, y, z, 0};
    uint32 position_address = DRAFT_LOCAL_ADDRESS(&position, sizeof(position));
    uint32 width = r_u16(object + 40);
    uint32 height = r_u16(object + 42);
    billboard_draw_sprite(position_address, width, height, 0x404040, texture, ordering_table, cursor, 1, end);
    width = r_u16(object + 40);
    height = r_u16(object + 42);
    return billboard_draw_sprite(object + 12, width, height, 0x404040, texture, ordering_table, cursor, 1, end);
}

/* Original SCUS_942.49 0x80031210, complete MIPS and pseudocode reviewed */
uint32 sub_80031210(uint32 object, uint32 mode)
{
    FUNCTION_MARKER(0x80031210, "SCUS_942.49");
    SVECTOR position = {0};
    position.vx = r_s16(object + 8);
    position.vy = r_s16(object + 10);
    position.vz = r_s16(object + 12);
    uint32 color = 0x202020;
    uint32 owner = r_u32(object + 160);
    uint32 start = r_u32(0x80089D58);
    uint32 finish = r_u32(0x80089D5C);
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 color_address = draft_local_address(&color, sizeof(color));
    object_create(9, (const uint32[]){position_address, color_address, 32, 1024, 128, 30, owner, 0, 0, RING_UNTEXTURED, 1, start, finish, 1});
    position.vy -= 200;
    return sub_800276AC(position_address, 0, 800, mode, 0, 0xFFFFFFFF);
}

/* Unverified decompiler-derived draft */
uint32 vehicle_fire_weapon(GAME_OBJECT *vehicle, uint32 firing_mode)
{
    FUNCTION_MARKER(0x80033BCC, "SCUS_942.49");
    uint32 weapon = vehicle->vehicle.input.weapon;
    uint32 entry;
    if ((sint32)weapon < 15)
        entry = 0x8008ABB0 + (weapon << 2);
    else
        entry = 0x8008A708 + (vehicle->vehicle.type << 2);
    uint32 interval = r_u32(entry);
    uint32 cooldown = (interval * 30 + 2048) >> 12;
    w_u16(vehicle + (weapon << 4) + 4126, cooldown);
    weapon = vehicle->vehicle.input.weapon;
    uint32 callback = r_u32(vehicle + (weapon << 4) + 4132);
    draft_indirect(callback, 2, vehicle, firing_mode);
    if (vehicle->vehicle.input.weapon == 15 && vehicle->vehicle.role == 1)
    {
        uint32 type = vehicle->vehicle.type;
        uint32 player = vehicle->vehicle.player;
        pad_player_feedback(player, type + 22);
    }
    uint32 persistent = sub_80033CB4(vehicle);
    if (!persistent)
        return vehicle_consume_ammo(vehicle, vehicle->vehicle.input.weapon);
    return persistent;
}

/* Integrate one particle and clear its accumulated forces */
uint32 sub_80020FDC(uint32 particle)
{
    FUNCTION_MARKER(0x80020FDC, "SCUS_942.49");
    sint32 inverse_mass = r_s32(particle + 104);
    sub_8001498C((uint32 *)psx_addr(particle + 32, 12), (const uint32 *)psx_addr(particle + 44, 12), inverse_mass, 18);
    sint32 x = r_s16(particle + 12);
    sint32 y = r_s16(particle + 14);
    sint32 z = r_s16(particle + 16);
    w_u16(particle + 4, x);
    w_u16(particle + 6, y);
    w_u16(particle + 8, z);
    sub_8001498C((uint32 *)psx_addr(particle + 20, 12), (const uint32 *)psx_addr(particle + 32, 12), 8738, 18);
    uint32 position_x = r_u32(particle + 20);
    uint32 position_y = r_u32(particle + 24);
    sint32 rounded_x = (sint32)(position_x + 2048) >> 12;
    sint32 rounded_y = (sint32)(position_y + 2048) >> 12;
    w_u16(particle + 12, rounded_x);
    uint32 position_z = r_u32(particle + 28);
    w_u16(particle + 14, rounded_y);
    sint32 rounded_z = (sint32)(position_z + 2048) >> 12;
    w_u16(particle + 16, rounded_z);
    w_u32(particle + 44, 0);
    w_u32(particle + 48, 0);
    w_u32(particle + 52, 0);
    w_u32(particle + 68, 0);
    w_u32(particle + 72, 0);
    w_u32(particle + 76, 0);
    w_u32(particle + 56, 0);
    w_u32(particle + 60, 0);
    w_u32(particle + 64, 0);
    return particle + 68;
}

/* Unverified decompiler-derived draft */
uint32 sub_8002F7B0(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x8002F7B0, "SCUS_942.49");
    sub_8005B8D4();
    uint32 composed_matrix[8];
    uint32 matrix = DRAFT_LOCAL_ADDRESS(composed_matrix, sizeof(composed_matrix));
    sub_8005B614(view, object, matrix);
    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    uint32 variant = r_u16(object + 32);
    uint32 result = effect_draw_mesh(&terrain.effect_meshes[variant == 1 ? 7 : 5], ordering_table, cursor, end);
    sub_8005B978();
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_80053A3C(uint32 controller, uint32 player)
{
    FUNCTION_MARKER(0x80053A3C, "SCUS_942.49");
    uint32 step = (pad_inputs[controller].pressed & 0x8000) ? 0xFFFFFFFF : 1;
    XASSERT(player < 16);
    uint32 *selection = &menu_settings.vehicle_types[player];
    uint32 vehicle;

    for (;;)
    {
        vehicle = *selection;
        if (vehicle == 11)
        {
            if (!cheat_enabled(3))
                goto advance;
            vehicle = *selection;
        }
        if (vehicle == 7)
        {
            if (!cheat_enabled(4))
                goto advance;
        }
        vehicle = *selection;
        if (vehicle - 14 >= 2)
            return 0;
    advance:
        vehicle = *selection + step;
        *selection = vehicle;
        if (vehicle >= 16)
            *selection = 0;
    }
}

/* original 0x8001A7EC, complete MIPS and roster lifetime reviewed */
GAME_OBJECT *vehicle_choose_opponent(void)
{
    FUNCTION_MARKER(0x8001A7EC, "SCUS_942.49");
    GAME_OBJECT *candidates[8];
    uint32 count = 0;
    uint32 last = match_settings.registry.count - 1;
    for (sint32 index = last; index >= 0; --index)
    {
        GAME_OBJECT *vehicle = match_settings.registry.vehicles[index];
        sint32 kind = vehicle->vehicle.role;
        uint32 eligible = 0;
        if (kind == 1)
        {
            uint32 users = vehicle->vehicle.attackers;
            uint32 limit = vehicle->vehicle.attacker_limit;
            eligible = users < limit;
        }
        else if (kind == 0)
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

/* Transform the eight vehicle particles to fixed-point world positions */
uint32 vehicle_transform_particles(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80023B38, "SCUS_942.49");
    uint32 index;
    sub_8005BD24(vehicle + 1536);
    sub_8005BDB4(vehicle + 1536);
    for (index = 0; index < 8; ++index)
    {
        SVECTOR *source = &vehicle->vehicle.suspension.corners[index];
        uint32 particle = vehicle + 1592 + index * 112;
        SVECTOR transformed;
        sint32 flags;
        sint16 x;
        sint16 y;
        sint16 z;
        RotTransSV(source, &transformed, &flags);
        /* The original stores IR3 as a complete sign-extended word */
        w_u32(particle + 16, (sint32)transformed.vz);
        w_u16(particle + 12, transformed.vx);
        w_u16(particle + 14, transformed.vy);
        x = r_s16(particle + 12);
        y = r_s16(particle + 14);
        z = r_s16(particle + 16);
        w_u32(particle + 20, (uint32)x << 12);
        w_u32(particle + 24, (uint32)y << 12);
        w_u32(particle + 28, (uint32)z << 12);
    }
    return 0;
}


/* original 0x8002DEA4, complete MIPS and hit callback ABI reviewed */
uint32 sub_8002DEA4(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002DEA4, "SCUS_942.49");
    uint32 target = r_u32(object + 88);
    uint32 callback;
    if (target)
    {
        uint32 descriptor = r_u32(object + 156);
        callback = r_u32(descriptor + 20);
        if (callback)
            draft_indirect(callback, 2, object, target);
    }
    else
    {
        uint32 descriptor = r_u32(object + 156);
        callback = r_u32(descriptor + 24);
        if (callback)
        {
            if (object->projectile_hit.material >= 10)
                object->projectile_hit.material = 0;
            uint32 surface_index = object->projectile_hit.material;
            descriptor = r_u32(object + 156);
            if ((uint32)surface_index >= terrain.material_count)
                draft_unimplemented("Invalid surface material");
            sint32 surface_kind = terrain.materials[surface_index].kind;
            callback = r_u32(descriptor + 24);
            draft_indirect(callback, 2, object, (uint32)surface_kind);
        }
    }
    if (r_u8(object + 321) != 1)
        return object_request_removal(object);
    w_u16(object + 110, 30);
    return 30;
}

/* Unverified decompiler-derived draft */
uint32 sub_80056350(uint32 base, uint32 relocations)
{
    FUNCTION_MARKER(0x80056350, "SCUS_942.49");
    uint32 entry;
    uint32 cursor;
    uint32 jump_base;

    if (r_u32(relocations) == 0xFFFFFFFF)
        return 0xFFFFFFFF;
    jump_base = (base << 4) >> 6;
    entry = r_u32(relocations);
    cursor = relocations + 4;
    for (;;)
    {
        uint32 target = base + (entry & 0xFFFFFFFC);
        switch (entry & 3)
        {
            case 0:
                w_u32(target, r_u32(target) + base);
                break;
            case 1:
            {
                uint32 addend = r_u32(cursor);
                uint32 value = base + addend + 0x8000;
                cursor += 4;
                w_u16(target, value >> 16);
                break;
            }
            case 2:
                w_u16(target, r_u16(target) + base);
                break;
            case 3:
                w_u32(target, r_u32(target) + jump_base);
                break;
        }
        entry = r_u32(cursor);
        cursor += 4;
        if (entry == 0xFFFFFFFF)
            return 0xFFFFFFFF;
    }
}

/* Original SCUS_942.49 0x80033A80, complete MIPS and pseudocode reviewed */
uint32 vehicle_cycle_weapon(GAME_OBJECT *vehicle, uint32 step)
{
    FUNCTION_MARKER(0x80033A80, "SCUS_942.49");
    uint32 selected = vehicle->vehicle.input.weapon;
    sint32 cooldown = r_s16(vehicle + (selected << 4) + 4126);
    vehicle_step_weapon(vehicle, step);
    selected = vehicle->vehicle.input.weapon;
    sint32 ammo = r_s16(vehicle + (selected << 4) + 4120);
    for (uint32 remaining = 15; !ammo && remaining; --remaining)
    {
        vehicle_step_weapon(vehicle, step);
        selected = vehicle->vehicle.input.weapon;
        ammo = r_s16(vehicle + (selected << 4) + 4120);
    }
    selected = vehicle->vehicle.input.weapon;
    uint32 slot = vehicle + (selected << 4);
    w_u16(slot + 4126, cooldown);
    return slot;
}

/* Original SCUS_942.49 0x80031C30, complete MIPS and pseudocode reviewed */
uint32 sub_80031C30(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80031C30, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    object_create(8, (const uint32[]){15, 21, vehicle, target, position_address, matrix_address, mode});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    return object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
}

void sub_8002FD9C(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x8002FD9C, "SCUS_942.49");
    uint32 matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B8D4();
    sub_8005B614(view, object, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 color = r_u32(object + 80);
    effect_draw_tinted_mesh(&terrain.effect_meshes[2], color, ordering_table, cursor, end);
    sub_8005B978();
}

/* Original SCUS_942.49 0x80018CAC, complete MIPS and pseudocode reviewed */
void vehicle_release(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80018CAC, "SCUS_942.49");
    vehicle_release_ai(vehicle);
    sub_800267E8();
    if (vehicle->vehicle.type == 6)
    {
        HIT_TARGET *item = vehicle->vehicle.hits;
        while (item)
        {
            HIT_TARGET *next = item->next;
            heap_release(item);
            item = next;
        }
    }
    VEHICLE_CONTACT *item = vehicle->vehicle.contacts;
    while (item)
    {
        VEHICLE_CONTACT *next = item->next;
        heap_release(item);
        item = next;
    }
    uint32 sound = r_u32(vehicle + 4052);
    if (sound)
        object_request_removal(sound);
    vehicle_unregister(vehicle);
}

/* Original SCUS_942.49 0x8002C050, complete MIPS and pseudocode reviewed */
uint32 sub_8002C050(GAME_OBJECT *vehicle, GAME_OBJECT *pickup, uint32 kind)
{
    FUNCTION_MARKER(0x8002C050, "SCUS_942.49");
    if (vehicle->vehicle.role != 1)
        return 1;
    uint32 slot = vehicle + (kind << 4);
    sint32 maximum = r_u8(0x8007E130 + kind * 20 + 9);
    sint32 current = r_s16(slot + 4120);
    sint32 missing = maximum - current;
    if (missing <= 0)
        return 0;
    vehicle_select_if_empty(vehicle, kind);
    sint32 amount = pickup->pickup.units;
    if (amount > missing)
        amount = missing;
    uint32 value = r_u16(slot + 4120);
    w_u16(slot + 4120, value + amount);
    return 1;
}

/* Original SCUS_942.49 0x8001477C, complete MIPS and pseudocode reviewed */
uint32 skid_offset_vertex(SVECTOR *output, const SVECTOR *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x8001477C, "SCUS_942.49");
    sint32 components[3] = {input->vx, input->vy, input->vz};
    sint16 *values[3] = {&output->vx, &output->vy, &output->vz};
    uint32 high_shift = 32 - shift;
    uint32 low_shift = (shift - 1) & 31;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> low_shift;
        uint32 high = (uint32)(product >> 32) << (high_shift & 31);
        uint32 rounded = ((low >> 1) | high) + (low & 1);
        *values[index] = (sint16)(*values[index] + rounded);
    }
    return high_shift;
}

/* Original SCUS_942.49 0x8001AE7C, complete MIPS and pseudocode reviewed */
AI_STATE vehicle_check_stalled(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001AE7C, "SCUS_942.49");
    if (r_u32(vehicle + 4100))
        return AI_STAY;
    if (vehicle->vehicle.predicted_speed < 200)
    {
        uint32 timer = (uint16)vehicle->vehicle.recovery_timer - 1;
        vehicle->vehicle.recovery_timer = (sint16)(timer);
        if ((sint16)timer > 0)
            return AI_STAY;
        vehicle->vehicle.recovery_timer = 0;
        if (!vehicle->vehicle.saved_state)
            vehicle->vehicle.saved_state = vehicle->vehicle.ai_state;
        return AI_RECOVER;
    }
    sint32 timer = vehicle->vehicle.recovery_timer;
    uint32 next_timer = (uint16)vehicle->vehicle.recovery_timer + 1;
    if (timer < 40)
    {
        vehicle->vehicle.recovery_timer = (sint16)(next_timer);
        if ((sint16)next_timer == 40)
            vehicle->vehicle.recovery_phase = 0;
    }
    return AI_STAY;
}

/* Original SCUS_942.49 0x80019DC0, complete MIPS and pseudocode reviewed */
void vehicle_release_ai(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80019DC0, "SCUS_942.49");
    vehicle_set_target(vehicle, 0, 0);
    vehicle_reassign_phases(vehicle);
    uint32 effect = r_u32(vehicle + 4208);
    if (effect)
    {
        object_request_removal(effect);
        w_u32(vehicle + 4208, 0);
        vehicle->vehicle.remote_timer = -1;
    }
    effect = r_u32(vehicle + 4256);
    if (effect)
    {
        object_request_removal(effect);
        w_u32(vehicle + 4256, 0);
    }
    effect = r_u32(vehicle + 4368);
    if (effect)
    {
        object_request_removal(effect);
        w_u32(vehicle + 4368, 0);
    }
    if (vehicle->vehicle.damage)
        heap_release(vehicle->vehicle.damage);
    if (vehicle->vehicle.records)
        heap_release(vehicle->vehicle.records);
}
