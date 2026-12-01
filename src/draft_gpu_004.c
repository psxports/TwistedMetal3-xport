#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_80089DD0 DRAFT_U32(0x80089DD0u)
#define dword_8007EA14 DRAFT_U32(0x8007EA14u)
#define dword_8007EA10 DRAFT_U32(0x8007EA10u)
#define dword_80089DAC DRAFT_U32(0x80089DACu)
#define dword_80089D14 DRAFT_U32(0x80089D14u)
#define dword_80089CE0 DRAFT_U32(0x80089CE0u)
#define dword_80089E04 DRAFT_U32(0x80089E04u)
#define dword_800896A0 DRAFT_U32(0x800896A0u)
#define dword_80089EFC DRAFT_U32(0x80089EFCu)
#define dword_80089F08 DRAFT_U32(0x80089F08u)
#define dword_80089CA4 DRAFT_U32(0x80089CA4u)
#define dword_800896A4 DRAFT_U32(0x800896A4u)
#define dword_80089D24 DRAFT_U32(0x80089D24u)
#define off_80087E30 DRAFT_U32(0x80087E30u)
#define dword_80087DF0 DRAFT_U32(0x80087DF0u)
#define dword_80087DAC DRAFT_U32(0x80087DACu)
#define dword_8007E8A4 DRAFT_U32(0x8007E8A4u)
#define dword_80087B78 DRAFT_U32(0x80087B78u)
#define dword_80089890 DRAFT_U32(0x80089890u)
#define off_8007E130 DRAFT_U32(0x8007E130u)

/* Unverified decompiler-derived draft */
uint32 sub_8003F098(uint32 camera, uint32 vehicle, uint32 reversed)
{
    FUNCTION_MARKER(0x8003F098, "SCUS_942.49");
    static const uint32 vehicle_offsets[6] = {1536, 1542, 1548, 1540, 1546, 1552};
    static const uint32 camera_offsets[6] = {0, 2, 4, 16, 18, 20};
    uint32 i;
    uint32 x;
    uint32 y;
    uint32 z;
    sint32 near_distance;
    sint32 far_distance;
    uint32 ground;
    sint32 pitch;
    sint32 tilt;
    sint32 current_y;
    sint32 distance;
    sint32 limit;
    w_u16(camera + 8, r_u16(vehicle + 1538));
    w_u16(camera + 10, r_u16(vehicle + 1544));
    w_u16(camera + 12, r_u16(vehicle + 1550));
    for (i = 0; i < 6; ++i)
    {
        uint32 coefficient = r_u16(vehicle + vehicle_offsets[i]);
        if (reversed)
            coefficient = 0 - coefficient;
        w_u16(camera + camera_offsets[i], coefficient);
    }
    x = r_u32(vehicle + 1580);
    y = r_u32(vehicle + 1584);
    z = r_u32(vehicle + 1588);
    w_u32(camera + 48, x);
    w_u32(camera + 52, y);
    w_u32(camera + 56, z);
    sub_800148DC((uint32 *)psx_addr(camera + 48, 12), (const uint16 *)psx_addr(camera + 16, 6), -96, 12);
    if (r_u32(0x800D2E88) == 2)
    {
        near_distance = 40;
        far_distance = 64;
    }
    else
    {
        near_distance = 64;
        far_distance = 96;
    }
    x = r_u32(camera + 48);
    y = r_u32(camera + 52);
    z = r_u32(camera + 56);
    ground = sub_80013420(x, y, z);
    pitch = r_s16(vehicle + 1544);
    tilt = (4096 - pitch) / 2;
    current_y = r_s32(camera + 52);
    distance = near_distance + (((far_distance - near_distance) * tilt + 2048) >> 12);
    limit = ground - distance;
    if (limit < current_y)
        w_u32(camera + 52, limit);
    return limit;
}

/* Resolve coincident vehicle particles and settle the body */
uint32 sub_80023CB8(uint32 vehicle)
{
    FUNCTION_MARKER(0x80023CB8, "SCUS_942.49");
    uint32 coincident = 0;
    uint32 first;
    uint32 index;
    sub_80023B38(vehicle);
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
uint32 sub_80033534(uint32 vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80033534, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 target = sub_8002E964(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    w_u8(0x8008AB76, 180);
    w_u8(0x8008A7CE, 180);
    w_u8(0x8008ACBE, 180);
    sub_8004A294(8, 15, 14, vehicle, target, position_address, matrix_address, mode);
    w_u8(0x8008AB76, 255);
    w_u8(0x8008A7CE, 0);
    w_u8(0x8008ACBE, 0);
    sub_80026B88(vehicle, 0, &position);
    sub_8004A294(8, 15, 14, vehicle, target, position_address, matrix_address, mode);
    w_u8(0x8008AB76, 0);
    w_u8(0x8008A7CE, 0);
    w_u8(0x8008ACBE, 255);
    sub_80026B88(vehicle, 1, &position);
    sub_8004A294(8, 15, 14, vehicle, target, position_address, matrix_address, mode);
    uint32 resource = r_u32(vehicle + 4040);
    uint32 sound = r_u8(resource + 55);
    return sub_8004A294(22, sound, 5, vehicle, 1200);
}

/* Original SCUS_942.49 0x80027358, complete MIPS and pseudocode reviewed */
uint32 sub_80027358(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end)
{
    FUNCTION_MARKER(0x80027358, "SCUS_942.49");
    uint32 packet = *cursor;
    if (packet + 20 >= end)
        return 0;
    sint32 projection_parameter;
    sint32 projection_flags;
    uint32 parameter_address = draft_local_address(&projection_parameter, sizeof(projection_parameter));
    uint32 flags_address = draft_local_address(&projection_flags, sizeof(projection_flags));
    sint32 first_depth = sub_8005C334(object + 8, packet + 8, parameter_address, flags_address);
    if (first_depth <= 0)
        return first_depth;
    packet = *cursor;
    uint32 second_depth = sub_8005C334(object, packet + 16, parameter_address, flags_address);
    uint32 result = first_depth + second_depth;
    if ((sint32)second_depth <= 0)
        return result;
    sint32 depth = (sint32)(result + (result >> 31)) >> 1;
    uint32 limit = r_u32(0x80089DD0);
    if (depth >= (sint32)limit)
        depth = limit - 1;
    w_u8(*cursor + 3, 4);
    w_u8(*cursor + 7, 0x50);
    packet = *cursor;
    w_u8(packet + 7, r_u8(packet + 7) & 0xFD);
    w_u8(*cursor + 4, 255);
    w_u8(*cursor + 5, 255);
    w_u8(*cursor + 6, 0);
    w_u8(*cursor + 12, 255);
    w_u8(*cursor + 13, 0);
    w_u8(*cursor + 14, 0);
    packet = *cursor;
    uint32 bucket = ordering_table + ((uint32)depth << 2);
    uint32 old_link = r_u32(bucket);
    uint32 packet_tag = r_u32(packet);
    w_u32(packet, (packet_tag & 0xFF000000) | (old_link & 0xFFFFFF));
    old_link = r_u32(bucket);
    packet = *cursor;
    w_u32(bucket, (old_link & 0xFF000000) | (packet & 0xFFFFFF));
    result = *cursor + 20;
    *cursor = result;
    return result;
}

/* Original SCUS_942.49 0x8001A40C, complete MIPS and pseudocode reviewed */
uint32 sub_8001A40C(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001A40C, "SCUS_942.49");
    if (!sub_800470DC(r_u32(vehicle + 3684)))
        w_u32(vehicle + 3684, 0);
    sint32 phase = r_s16(vehicle + 3336);
    sint32 assigned_phase = r_s16(vehicle + 3334);
    if (phase == assigned_phase)
    {
        sub_8001A954(vehicle);
        sub_8001B100(vehicle);
        sub_8001B970(vehicle);
        sub_8001B9A4(vehicle);
        sint32 turbo_time = r_s16(vehicle + 3406);
        uint32 turbo_bits = r_u16(vehicle + 3406);
        if (turbo_time > 0)
        {
            w_u16(vehicle + 3406, turbo_bits - 1);
            w_u32(vehicle + 3960, 1);
        }
        else
            w_u32(vehicle + 3960, 0);
        for (uint32 step = 0; step < 20; ++step)
        {
            uint32 callback = r_u32(vehicle + 3320);
            uint32 next = draft_indirect(callback, 1, vehicle);
            if (!next)
                break;
            w_u32(vehicle + 3320, next);
        }
    }
    sint32 target = r_s8(vehicle + 3330);
    uint32 value = r_u32(vehicle + 3932);
    if ((sint32)value < target)
        w_u32(vehicle + 3932, value + 1);
    else if (target < (sint32)value)
        w_u32(vehicle + 3932, value - 1);
    uint32 turn_flag = 0;
    if (r_s16(vehicle + 3392) >= 1001)
    {
        uint32 turning = r_u32(vehicle + 3932) + 9;
        if (turning >= 19)
            turn_flag = 1;
    }
    w_u32(vehicle + 3964, turn_flag);
    target = r_s8(vehicle + 3331);
    value = r_u32(vehicle + 3936);
    if ((sint32)value < target)
        w_u32(vehicle + 3936, value + 1);
    else if (target < (sint32)value)
        w_u32(vehicle + 3936, value - 1);
    target = r_s8(vehicle + 3332);
    value = r_u32(vehicle + 3940);
    uint32 result = value - 1;
    if ((sint32)value < target)
    {
        result = value + 1;
        w_u32(vehicle + 3940, result);
    }
    else if (target < (sint32)value)
        w_u32(vehicle + 3940, result);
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
        uint32 random = sub_80039FD4();
        sint16 folded = (random << 15) | random;
        w_u32(particle + 36, 2 * folded);
        random = sub_80039FD4();
        sint16 downward = random;
        w_u32(particle + 40, -downward);
        random = sub_80039FD4();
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
uint32 sub_8001C79C(uint32 vehicle, uint32 distance)
{
    FUNCTION_MARKER(0x8001C79C, "SCUS_942.49");
    sint32 target_distance = (sint16)distance;
    if (!r_u8(vehicle + 3714))
    {
        sint32 current_distance = r_s16(vehicle + 3392);
        if (target_distance >= current_distance)
        {
            uint32 resource = r_u32(vehicle + 4040);
            w_u8(vehicle + 3332, 0);
            uint32 acceleration = r_u8(resource + 84);
            w_u8(vehicle + 3331, acceleration);
            return acceleration;
        }
        uint32 saved_distance = r_u16(vehicle + 3392);
        w_u8(vehicle + 3714, 1);
        w_u16(vehicle + 3708, saved_distance);
    }
    sint32 saved_distance = r_s16(vehicle + 3708);
    if (saved_distance == target_distance || !target_distance)
        return distance << 16;
    sint32 speed = r_s16(vehicle + 3706);
    sint32 speed_squared = speed * speed;
    sint32 current_distance = r_s16(vehicle + 3392);
    sint32 current_squared = current_distance * current_distance;
    sint32 desired_rate = (speed_squared - current_squared) / (2 * target_distance);
    sint32 saved_squared = saved_distance * saved_distance;
    sint32 current_rate = (current_squared - saved_squared) / (2 * (saved_distance - target_distance));
    if (desired_rate + 100 < current_rate)
    {
        sint32 acceleration = r_s32(vehicle + 3936);
        if (acceleration > 0)
        {
            uint32 next = r_u8(vehicle + 3936) - 1;
            w_u8(vehicle + 3331, next);
            return next;
        }
        sint32 brake = r_s32(vehicle + 3940);
        if (brake >= 15)
            return 0;
        uint32 next = r_u8(vehicle + 3940) + 1;
        w_u8(vehicle + 3332, next);
        return next;
    }
    if (current_rate >= desired_rate - 100)
        return 0;
    sint32 brake = r_s32(vehicle + 3940);
    if (brake > 0)
    {
        uint32 next = r_u8(vehicle + 3940) - 1;
        w_u8(vehicle + 3332, next);
        return next;
    }
    uint32 resource = r_u32(vehicle + 4040);
    sint32 maximum = r_u8(resource + 84);
    sint32 acceleration = r_s32(vehicle + 3936);
    if (acceleration >= maximum)
        return 0;
    uint32 next = r_u8(vehicle + 3936) + 1;
    w_u8(vehicle + 3331, next);
    return next;
}

void sub_8003DF8C(void)
{
    FUNCTION_MARKER(0x8003DF8C, "SCUS_942.49");
    uint32 threshold = r_u32(0x800D2F20) == 2 ? 3 : 2;
    /* Keep the existing native clock poll while waiting for interrupt-owned state */
    while (!r_u32(0x8007EA14) || r_u32(0x8007EA10) < threshold)
        VSync(-1);
    if (!r_u32(0x80089DB8))
        sub_80057F80(r_u32(0x80089DB4) + 4);
    sub_80056424();
    if (!r_u32(0x80089DCC))
        w_u32(0x8007EA14, 0);
    uint32 elapsed = r_u32(0x8007EA10);
    uint32 overshoot = elapsed > threshold;
    w_u32(0x8007EA10, overshoot);
    sub_80056444();
    uint32 budget;
    uint32 bound;
    uint32 retain;
    if (overshoot)
    {
        if (r_u32(0x800D2EF8) && r_u32(0x800D2F18) == 3 && !r_u32(0x80089DCC))
            w_u32(0x80089DCC, 1);
        budget = r_u32(0x80089DC0);
        bound = r_u32(0x80089DC4);
        budget -= 20;
        w_u32(0x80089DC0, budget);
        retain = (sint32)bound < (sint32)budget;
    }
    else
    {
        budget = r_u32(0x80089DC0);
        bound = r_u32(0x80089DC8);
        budget += 20;
        w_u32(0x80089DC0, budget);
        retain = (sint32)budget < (sint32)bound;
    }
    if (!retain)
        w_u32(0x80089DC0, bound);
    if (r_u32(0x80089DCC) != 2)
        sub_80057D44(r_u32(0x80089DB0) + 8276);
}

/* Unverified decompiler-derived draft */
uint32 sub_80031EA8(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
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
    uint32 geometry = r_u32(0x80089D14);
    uint32 primitives = r_u32(geometry + 912);
    uint32 vertices = r_u32(geometry + 916);
    sub_80029660(geometry + 24, primitives, vertices, 0, ordering_table, cursor, end);
    sub_8005B978();
    result = r_u8(object + 335);
    if (result)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

void sub_80030184(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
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
    uint32 texture = r_u32(object + 84);
    sub_8002A72C(corners, color, texture, ordering_table, cursor, 1, end, 64);
    sub_8005B978();
}

/* Unverified decompiler-derived draft */
uint32 sub_8003EDC0(uint32 output, sint32 capacity)
{
    FUNCTION_MARKER(0x8003EDC0, "SCUS_942.49");
    uint32 filled = 0;
    uint32 port;
    uint32 second;
    uint32 first;
    for (port = 0; port < 2; ++port)
    {
        if ((sint32)filled >= capacity)
            break;
        filled = sub_8003EA38(port * 16, 0x800D1BD8 + port * 34, filled, capacity);
    }
    while ((sint32)filled < capacity)
    {
        uint32 packet = output + filled * 24;
        uint32 disconnected = r_u32(packet + 20);
        ++filled;
        w_u8(packet + 12, 0);
        w_u8(packet + 13, 0);
        w_u16(packet, 0);
        w_u16(packet + 6, 0);
        w_u16(packet + 8, 0);
        w_u16(packet + 10, 0);
        w_u8(packet + 14, 255);
        w_u8(packet + 2, 0);
        w_u8(packet + 4, 0);
        w_u32(packet + 20, disconnected + 1);
    }
    if (capacity > 0)
    {
        uint32 total = capacity;
        uint32 index;
        for (index = 0; index < total; ++index)
        {
            uint32 packet = output + index * 24;
            uint32 previous = r_u16(packet + 6);
            uint32 buttons = r_u16(packet);
            uint32 current;
            w_u16(packet + 8, buttons & ~previous);
            previous = r_u16(packet + 6);
            current = r_u16(packet);
            w_u16(packet + 10, previous & ~buttons);
            if (current)
                w_u32(packet + 16, 0);
            else
            {
                uint32 idle = r_u32(packet + 16);
                w_u32(packet + 16, idle + 1);
            }
        }
    }
    second = r_u16(output + 24);
    first = r_u16(output);
    return (second << 16) | first;
}

/* Original SCUS_942.49 0x8001A5E8, complete MIPS and pseudocode reviewed */
uint32 sub_8001A5E8(uint32 vehicle, uint32 other, uint32 amount)
{
    FUNCTION_MARKER(0x8001A5E8, "SCUS_942.49");
    if (!sub_800470DC(other))
        return 2;
    if (r_s8(vehicle + 3328) != 2)
        return 1;
    if (r_s8(other + 3328) != 1)
        return 4;
    sint32 state = r_s8(vehicle + 3329);
    if (state != 4 && state != 1 && state != 5)
        return 5;
    uint32 actor_id = r_u32(other + 3920);
    uint32 table = r_u32(vehicle + 3440);
    uint32 entry = table + (actor_id << 2);
    uint32 value = r_u32(entry);
    w_u32(entry, value + amount);
    uint32 current = r_u8(other + 3700);
    uint32 limit = r_u8(other + 3701);
    if (current >= limit)
        return 0;
    actor_id = r_u32(other + 3920);
    table = r_u32(vehicle + 3440);
    uint32 resource = r_u32(vehicle + 4040);
    entry = table + (actor_id << 2);
    sint32 threshold = r_s16(resource + 134);
    sint32 accumulated = r_s32(entry);
    if (threshold >= accumulated)
        return 0x800D0000;
    uint32 index = r_u32(0x800D2E98) - 1;
    if ((sint32)index >= 0)
    {
        do
        {
            uint32 offset = index << 2;
            table = r_u32(vehicle + 3440);
            index -= 1;
            w_u32(table + offset, 0);
        } while ((sint32)index >= 0);
    }
    uint32 previous_target = r_s16(other + 3386);
    if (!sub_8001BD70(vehicle, previous_target))
        return 0;
    sub_8001A8C4(vehicle, other, 0);
    w_u8(vehicle + 3329, 3);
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
        uint32 result = sub_800470DC(owner);
        if (result)
        {
            w_u32(owner + 4304, 0);
            return sub_80033E94(owner, 11);
        }
        return result;
    }
    if (sub_800470DC(owner))
    {
        w_u32(owner + 4208, 0);
        sub_80033E94(owner, 5);
    }
    SVECTOR position = {0};
    position.vx = r_s16(object - 20);
    position.vy = r_s16(object - 18);
    position.vz = r_s16(object - 16);
    uint32 position_address = draft_local_address(&position, sizeof(position));
    sub_8002F2A8(position_address);
    uint32 geometry = r_u32(0x80089D14);
    uint32 finish = r_u32(0x80089D54);
    position.vy -= 32;
    owner = r_u32(object + 36);
    uint32 texture = r_u32(geometry + 600);
    uint32 start = r_u32(0x80089D50);
    uint32 color_address = draft_local_address(&color, sizeof(color));
    sub_8004A294(9, position_address, color_address, 80, 1365, 384, 20, owner, 0, 0, texture, 1, start, finish, 1);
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
        return sub_8004A570(effect);
    return 0;
}

/* Unverified decompiler-derived draft */
uint32 sub_800481E8(uint32 input)
{
    FUNCTION_MARKER(0x800481E8, "SCUS_942.49");
    uint32 fraction = sub_80015684(r_s32(0x80089E28), (sint32)input, 12);
    uint32 total = r_u32(0x80089E2C) + fraction;
    sint32 denominator = r_s32(0x80089E30);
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
    sub_8005AEF4(mode_address, 0, r_u32(0x800D2EF0), page);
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

/* Original SCUS_942.49 0x800157E8, complete MIPS and pseudocode reviewed */
uint32 sub_800157E8(void)
{
    FUNCTION_MARKER(0x800157E8, "SCUS_942.49");
    if (!r_u32(0x800896A0))
        return 0;
    uint32 index = 0;
    uint32 resource_offset = 0;
    uint32 model_offset = 0;
    if (r_u16(0x80089EFE))
    {
        do
        {
            uint32 resource = r_u32(0x80089F08) + resource_offset;
            uint32 model = r_u32(0x80089CA4) + model_offset;
            uint32 mismatch = sub_80056784(resource, model + 300);
            uint32 invalidate = mismatch != 0;
            if (!invalidate)
            {
                resource = r_u32(0x80089F08) + resource_offset;
                model = r_u32(0x80089CA4) + model_offset;
                sint32 resource_id = r_s16(resource + 18);
                uint32 model_id = r_u8(model);
                if (resource_id != model_id)
                    invalidate = 1;
                else if (r_s16(resource + 20) <= 0 && r_s16(resource + 22) <= 0)
                    invalidate = 1;
                else if (r_s16(resource + 16) >= 0)
                    sub_80016D28((sint16)index, 0);
            }
            if (invalidate)
            {
                resource = r_u32(0x80089F08) + resource_offset;
                w_u16(resource + 16, 0xFFFF);
            }
            resource_offset += 36;
            uint32 count = r_u16(0x80089EFE);
            ++index;
            model_offset += 316;
            if (index >= count)
                break;
        } while (1);
    }
    w_u32(0x800896A8, 0);
    return 0;
}

/* Unverified decompiler-derived draft */
void sub_80034BEC(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end)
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
    uint32 frames = r_u32(object + 164u);
    uint32 texture = r_u32(frames + 4u * frame + 8u);
    matrix_value.m[0][0] = 4096;
    matrix_value.m[1][1] = 4096;
    matrix_value.m[2][2] = 4096;
    sub_8005CBC4(r_u16(object + 158u), matrix);
    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    sub_8002A72C((const SVECTOR *)psx_addr(object + 124u, 4 * sizeof(SVECTOR)), 0x808080u, texture, ordering_table, cursor, 1u, end, 200u);
    sub_8005B978();
}

/* Original SCUS_942.49 0x80028D80, complete MIPS and pseudocode reviewed */
uint32 sub_80028D80(uint32 effect)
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
        uint32 animation = r_u32(effect + 24);
        w_u8(effect + 21, frame);
        sint32 frame_count = r_s16(animation);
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
                sub_8004A570(effect);
        }
    }
    uint32 result = r_u8(effect + 8) + 1;
    w_u8(effect + 8, result);
    return result;
}

/* Original SCUS_942.49 0x8001BC78, complete MIPS and pseudocode reviewed */
uint32 sub_8001BC78(uint32 vehicle, uint32 model, uint32 point, sint32 radius)
{
    FUNCTION_MARKER(0x8001BC78, "SCUS_942.49");
    uint32 index = r_u32(0x800D340C) - 1;
    if ((sint32)index < 0)
        return 0;
    uint32 entry = 0x800D3418 + index * 4;
    do
    {
        uint32 other = r_u32(entry);
        if (other != vehicle && r_u32(other + 3396) == model)
        {
            sint32 mode = r_s8(vehicle + 3328);
            if (mode || r_u8(other + 3328) >= 2)
            {
                sint32 other_x = r_s16(other + 3348);
                sint32 point_x = r_s16(point);
                sint32 other_z = r_s16(other + 3350);
                sint32 point_z = r_s16(point + 2);
                sint32 distance = sub_80015724(other_x - point_x, other_z - point_z);
                if (radius >= distance)
                    return 1;
            }
        }
        --index;
        entry -= 4;
    } while ((sint32)index >= 0);
    return 0;
}

uint32 sub_800292D4(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end)
{
    FUNCTION_MARKER(0x800292D4, "SCUS_942.49");
    uint32 frame = r_u16(object + 32);
    uint32 frames = r_u32(object + 48);
    uint32 texture = r_u32(frames + 4 * frame + 8);
    sint16 x = r_s16(object - 20);
    sint16 y = r_s16(object - 18);
    sint16 z = r_s16(object - 16);
    SVECTOR position = {x, y, z, 0};
    uint32 position_address = DRAFT_LOCAL_ADDRESS(&position, sizeof(position));
    uint32 width = r_u16(object + 40);
    uint32 height = r_u16(object + 42);
    sub_8002A190(position_address, width, height, 0x404040, texture, ordering_table, cursor, 1, end);
    width = r_u16(object + 40);
    height = r_u16(object + 42);
    return sub_8002A190(object + 12, width, height, 0x404040, texture, ordering_table, cursor, 1, end);
}

/* Unverified decompiler-derived draft */
uint32 sub_8004B384(uint32 object, uint32 proxy)
{
    FUNCTION_MARKER(0x8004B384, "SCUS_942.49");
    uint32 radius_owner = r_u32(proxy + 4);
    sint32 x = r_s16(object - 20);
    uint32 radius = r_u32(object - 24);
    sint32 y = r_s16(object - 18);
    sint32 z = r_s16(object - 16);
    uint32 other_radius = r_u32(radius_owner - 24);
    uint32 position_owner = r_u32(proxy + 4);
    sint32 other_x = r_s16(position_owner - 20);
    uint32 radius_sum = radius + other_radius;
    uint32 radius_squared = radius_sum * radius_sum;
    sint32 other_y = r_s16(position_owner - 18);
    sint32 other_z = r_s16(position_owner - 16);
    VECTOR delta;
    VECTOR squared;
    uint32 delta_address;
    uint32 squared_address;
    uint32 distance_squared;

    delta.vx = x - other_x;
    delta.vy = y - other_y;
    delta.vz = z - other_z;
    delta_address = draft_local_address(&delta, sizeof(delta));
    squared_address = draft_local_address(&squared, sizeof(squared));
    sub_8005C0FC(delta_address, squared_address);
    distance_squared = (uint32)squared.vx + (uint32)squared.vy + (uint32)squared.vz;
    if ((sint32)distance_squared < (sint32)radius_squared)
        sub_8004A6AC(object - 48, r_u32(proxy + 4) - 48);
    return 1;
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
    sub_8004A294(9, position_address, color_address, 32, 1024, 128, 30, owner, 0, 0, 0, 1, start, finish, 1);
    position.vy -= 200;
    return sub_800276AC(position_address, 0, 800, mode, 0, 0xFFFFFFFF);
}

/* Unverified decompiler-derived draft */
uint32 sub_80033BCC(uint32 vehicle, uint32 firing_mode)
{
    FUNCTION_MARKER(0x80033BCC, "SCUS_942.49");
    uint32 weapon = r_u32(vehicle + 3968);
    uint32 entry;
    if ((sint32)weapon < 15)
        entry = 0x8008ABB0 + (weapon << 2);
    else
        entry = 0x8008A708 + (r_u32(vehicle + 3928) << 2);
    uint32 interval = r_u32(entry);
    uint32 cooldown = (interval * 30 + 2048) >> 12;
    w_u16(vehicle + (weapon << 4) + 4126, cooldown);
    weapon = r_u32(vehicle + 3968);
    uint32 callback = r_u32(vehicle + (weapon << 4) + 4132);
    draft_indirect(callback, 2, vehicle, firing_mode);
    if (r_u32(vehicle + 3968) == 15 && r_s8(vehicle + 3328) == 1)
    {
        uint32 type = r_u32(vehicle + 3928);
        uint32 player = r_u32(vehicle + 3924);
        sub_80047364(player, type + 22);
    }
    uint32 persistent = sub_80033CB4(vehicle);
    if (!persistent)
        return sub_80033E94(vehicle, r_u32(vehicle + 3968));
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
uint32 sub_8002F7B0(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    FUNCTION_MARKER(0x8002F7B0, "SCUS_942.49");
    sub_8005B8D4();
    uint32 composed_matrix[8];
    uint32 matrix = DRAFT_LOCAL_ADDRESS(composed_matrix, sizeof(composed_matrix));
    sub_8005B614(view, object, matrix);
    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    uint32 variant = r_u16(object + 32);
    uint32 geometry = r_u32(0x80089D14);
    uint32 primitives = r_u32(geometry + 912);
    uint32 vertices = r_u32(geometry + 916);
    uint32 group = geometry + (variant == 1 ? 56 : 40);
    uint32 result = sub_80029660(group, primitives, vertices, 0, ordering_table, cursor, end);
    sub_8005B978();
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_80053A3C(uint32 controller, uint32 player)
{
    FUNCTION_MARKER(0x80053A3C, "SCUS_942.49");
    uint32 step = (r_u16(0x800D1D08 + 24 * controller) & 0x8000) ? 0xFFFFFFFF : 1;
    uint32 selection = 0x800D28D0 + 4 * player;
    uint32 vehicle;

    for (;;)
    {
        vehicle = r_u32(selection);
        if (vehicle == 11)
        {
            if (!sub_80048078(3))
                goto advance;
            vehicle = r_u32(selection);
        }
        if (vehicle == 7)
        {
            if (!sub_80048078(4))
                goto advance;
        }
        vehicle = r_u32(selection);
        if (vehicle - 14 >= 2)
            return 0;
    advance:
        vehicle = r_u32(selection) + step;
        w_u32(selection, vehicle);
        if (vehicle >= 16)
            w_u32(selection, 0);
    }
}

/* original 0x8001A7EC, complete MIPS and roster lifetime reviewed */
uint32 sub_8001A7EC(void)
{
    FUNCTION_MARKER(0x8001A7EC, "SCUS_942.49");
    uint32 candidates[8];
    uint32 count = 0;
    uint32 last = r_u32(0x800D340C) - 1;
    for (sint32 index = last; index >= 0; --index)
    {
        uint32 vehicle = r_u32(0x800D3418 + ((uint32)index << 2));
        sint32 kind = r_s8(vehicle + 3328);
        uint32 eligible = 0;
        if (kind == 1)
        {
            uint32 users = r_u8(vehicle + 3700);
            uint32 limit = r_u8(vehicle + 3701);
            eligible = users < limit;
        }
        else if (kind == 0)
            eligible = r_u8(vehicle + 3700) == 0;
        if (eligible)
        {
            /* the eight-slot wave sentinel also bounds delayed roster additions */
            candidates[count++] = vehicle;
        }
    }
    if ((sint32)count <= 0)
        return 0;
    sint32 random = sub_80039FD4();
    return candidates[random % (sint32)count];
}

/* Transform the eight vehicle particles to fixed-point world positions */
uint32 sub_80023B38(uint32 vehicle)
{
    FUNCTION_MARKER(0x80023B38, "SCUS_942.49");
    uint32 index;
    sub_8005BD24(vehicle + 1536);
    sub_8005BDB4(vehicle + 1536);
    for (index = 0; index < 8; ++index)
    {
        uint32 source = vehicle + 408 + index * 8;
        uint32 particle = vehicle + 1592 + index * 112;
        SVECTOR transformed;
        sint32 flags;
        sint16 x;
        sint16 y;
        sint16 z;
        RotTransSV((SVECTOR *)psx_addr(source, sizeof(SVECTOR)), &transformed, &flags);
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

/* Unverified decompiler-derived draft */
uint32 sub_80048448(uint32 image)
{
    FUNCTION_MARKER(0x80048448, "SCUS_942.49");
    PSX_RECT rectangle;
    uint32 rectangle_address = draft_local_address(&rectangle, sizeof(rectangle));
    uint32 block = image + 8;
    if ((r_u8(image + 4) & 8) != 0)
    {
        rectangle.x = r_u16(block + 4);
        rectangle.y = r_u16(block + 6);
        rectangle.w = r_u16(block + 8);
        rectangle.h = r_u16(block + 10);
        sub_800579FC(rectangle_address, image + 20);
        sub_80057750(0);
        block += r_u32(image + 8);
    }
    rectangle.x = r_u16(block + 4);
    rectangle.y = r_u16(block + 6);
    rectangle.w = r_u16(block + 8);
    rectangle.h = r_u16(block + 10);
    sub_800579FC(rectangle_address, block + 12);
    return sub_80057750(0);
}

/* Unverified decompiler-derived draft */
uint32 sub_8003E964(uint32 player, uint32 effect)
{
    FUNCTION_MARKER(0x8003E964, "SCUS_942.49");
    uint32 id = r_u8(0x800D1D00 + player * 24 + 14);
    uint32 preset = 0x8007E8A4 + effect * 8;
    uint32 pulse_duration = r_u8(preset);
    sint32 port = (sint32)(id << 24) >> 28;
    uint32 slot = port * 4 + (id & 15);
    uint32 ramp_duration;
    uint32 record;
    sint32 current_priority;
    sint32 priority;
    uint32 start;
    uint32 target;
    if (pulse_duration)
        sub_8003E828(slot, pulse_duration);
    ramp_duration = r_u8(preset + 1);
    if (!ramp_duration)
        return 0;
    record = 0x800D1C20 + slot * 28;
    current_priority = r_s16(record + 26);
    priority = r_s32(preset + 4);
    if (current_priority < priority)
        return 1;
    w_u16(record + 26, r_u16(preset + 4));
    start = r_u8(preset + 2);
    target = r_u8(preset + 3);
    ramp_duration = r_u8(preset + 1);
    return sub_8003E888(slot, start, target, ramp_duration);
}

/* original 0x8002DEA4, complete MIPS and hit callback ABI reviewed */
uint32 sub_8002DEA4(uint32 object)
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
            if (r_u32(object + 68) >= 10)
                w_u32(object + 68, 0);
            uint32 surface_index = r_u32(object + 68);
            uint32 surface_base = r_u32(0x80089C94);
            uint32 surface = surface_base + (surface_index << 5);
            descriptor = r_u32(object + 156);
            sint32 surface_kind = r_s8(surface);
            callback = r_u32(descriptor + 24);
            draft_indirect(callback, 2, object, (uint32)surface_kind);
        }
    }
    if (r_u8(object + 321) != 1)
        return sub_8004A570(object);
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
uint32 sub_80033A80(uint32 vehicle, uint32 step)
{
    FUNCTION_MARKER(0x80033A80, "SCUS_942.49");
    uint32 selected = r_u32(vehicle + 3968);
    sint32 cooldown = r_s16(vehicle + (selected << 4) + 4126);
    sub_80033A4C(vehicle, step);
    selected = r_u32(vehicle + 3968);
    sint32 ammo = r_s16(vehicle + (selected << 4) + 4120);
    for (uint32 remaining = 15; !ammo && remaining; --remaining)
    {
        sub_80033A4C(vehicle, step);
        selected = r_u32(vehicle + 3968);
        ammo = r_s16(vehicle + (selected << 4) + 4120);
    }
    selected = r_u32(vehicle + 3968);
    uint32 slot = vehicle + (selected << 4);
    w_u16(slot + 4126, cooldown);
    return slot;
}

/* Unverified decompiler-derived draft */
uint32 sub_800473BC(uint32 mode, uint32 parameter, ...)
{
    FUNCTION_MARKER(0x800473BC, "SCUS_942.49");
    if (mode == 1)
    {
        va_list arguments;
        uint32 limit;
        w_u32(0x800D3460, 0x80047394);
        w_u32(0x800D3464, parameter);
        va_start(arguments, parameter);
        limit = va_arg(arguments, uint32);
        va_end(arguments);
        w_u32(0x800D346C, limit);
    }
    else if (mode == 0)
    {
        w_u32(0x800D3460, 0x80047394);
        w_u32(0x800D3464, 0x80087B78);
        w_u32(0x800D346C, parameter);
    }
    else if (mode == 2)
        w_u32(0x800D3460, parameter);
    return sub_80063304(4, 0, r_u32(0x800D3460));
}

/* Original SCUS_942.49 0x80031C30, complete MIPS and pseudocode reviewed */
uint32 sub_80031C30(uint32 vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80031C30, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 target = sub_8002E964(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    sub_8004A294(8, 15, 21, vehicle, target, position_address, matrix_address, mode);
    uint32 resource = r_u32(vehicle + 4040);
    uint32 sound = r_u8(resource + 55);
    return sub_8004A294(22, sound, 5, vehicle, 1200);
}

void sub_8002FD9C(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    FUNCTION_MARKER(0x8002FD9C, "SCUS_942.49");
    uint32 matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B8D4();
    sub_8005B614(view, object, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 resource = r_u32(0x80089D14);
    uint32 color = r_u32(object + 80);
    uint32 first = r_u32(resource + 912);
    uint32 second = r_u32(resource + 916);
    sub_80029AB0(resource + 16, first, second, 0, color, ordering_table, cursor, end);
    sub_8005B978();
}

/* Unverified decompiler-derived draft */
uint32 sub_8004A000(uint32 size)
{
    FUNCTION_MARKER(0x8004A000, "SCUS_942.49");
    uint32 link = 0x80089890;
    uint32 required, block, units, remaining, tail, next;
    if (size == 0)
        return 0;
    required = (size + 15) >> 3;
    if (r_u32(0x80089890) != 0)
    {
        for (;;)
        {
            block = r_u32(link);
            if (r_s32(block + 4) >= (sint32)required)
                break;
            next = r_u32(block);
            link = block;
            if (next == 0)
                break;
        }
    }
    block = r_u32(link);
    if (block == 0)
        return 0;
    units = r_u32(block + 4);
    remaining = units - required;
    if (units == required)
    {
        next = r_u32(block);
        w_u32(link, next);
    }
    else
    {
        w_u32(block + 4, required);
        tail = r_u32(link) + (required << 3);
        w_u32(tail + 4, remaining);
        next = r_u32(link);
        next = r_u32(next);
        w_u32(tail, next);
        w_u32(link, tail);
    }
    return block + 8;
}

/* Original SCUS_942.49 0x80018CAC, complete MIPS and pseudocode reviewed */
uint32 sub_80018CAC(uint32 vehicle)
{
    FUNCTION_MARKER(0x80018CAC, "SCUS_942.49");
    sub_80019DC0(vehicle);
    sub_800267E8();
    if (r_u32(vehicle + 3928) == 6)
    {
        uint32 item = r_u32(vehicle + 4392);
        while (item)
        {
            uint32 next = r_u32(item + 4);
            sub_8004A0F8(item);
            item = next;
        }
    }
    uint32 item = r_u32(vehicle + 4380);
    while (item)
    {
        uint32 next = r_u32(item + 8);
        sub_8004A0F8(item);
        item = next;
    }
    uint32 sound = r_u32(vehicle + 4052);
    if (sound)
        sub_8004A570(sound);
    return sub_80046F1C(vehicle);
}

/* Original SCUS_942.49 0x8002C050, complete MIPS and pseudocode reviewed */
uint32 sub_8002C050(uint32 vehicle, uint32 pickup, uint32 kind)
{
    FUNCTION_MARKER(0x8002C050, "SCUS_942.49");
    if (r_s8(vehicle + 3328) != 1)
        return 1;
    uint32 slot = vehicle + (kind << 4);
    sint32 maximum = r_u8(0x8007E130 + kind * 20 + 9);
    sint32 current = r_s16(slot + 4120);
    sint32 missing = maximum - current;
    if (missing <= 0)
        return 0;
    sub_80033A10(vehicle, kind);
    sint32 amount = r_u16(pickup + 2);
    if (amount > missing)
        amount = missing;
    uint32 value = r_u16(slot + 4120);
    w_u16(slot + 4120, value + amount);
    return 1;
}

/* Original SCUS_942.49 0x8001477C, complete MIPS and pseudocode reviewed */
uint32 sub_8001477C(uint32 output, uint32 input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x8001477C, "SCUS_942.49");
    sint32 components[3];
    sint32 previous[3];
    components[0] = r_s16(input);
    components[1] = r_s16(input + 2);
    components[2] = r_s16(input + 4);
    previous[0] = r_s16(output);
    previous[1] = r_s16(output + 2);
    previous[2] = r_s16(output + 4);
    uint32 high_shift = 32 - shift;
    uint32 low_shift = (shift - 1) & 31;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> low_shift;
        uint32 high = (uint32)(product >> 32) << (high_shift & 31);
        uint32 rounded = ((low >> 1) | high) + (low & 1);
        w_u16(output + index * 2, previous[index] + rounded);
    }
    return high_shift;
}

/* Original SCUS_942.49 0x8001AE7C, complete MIPS and pseudocode reviewed */
uint32 sub_8001AE7C(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001AE7C, "SCUS_942.49");
    if (r_u32(vehicle + 4100))
        return 0;
    if (r_s16(vehicle + 3392) < 200)
    {
        uint32 timer = r_u16(vehicle + 3340) - 1;
        w_u16(vehicle + 3340, timer);
        if ((sint16)timer > 0)
            return 0;
        uint32 saved_callback = r_u32(vehicle + 3324);
        w_u16(vehicle + 3340, 0);
        if (!saved_callback)
        {
            uint32 callback = r_u32(vehicle + 3320);
            w_u32(vehicle + 3324, callback);
        }
        return 0x8001E2BC;
    }
    sint32 timer = r_s16(vehicle + 3340);
    uint32 next_timer = r_u16(vehicle + 3340) + 1;
    if (timer < 40)
    {
        w_u16(vehicle + 3340, next_timer);
        if ((sint16)next_timer == 40)
            w_u16(vehicle + 3342, 0);
    }
    return 0;
}

/* Original SCUS_942.49 0x80019DC0, complete MIPS and pseudocode reviewed */
void sub_80019DC0(uint32 vehicle)
{
    FUNCTION_MARKER(0x80019DC0, "SCUS_942.49");
    sub_8001A8C4(vehicle, 0, 0);
    sub_8001A580(vehicle);
    uint32 effect = r_u32(vehicle + 4208);
    if (effect)
    {
        sub_8004A570(effect);
        w_u32(vehicle + 4208, 0);
        w_u16(vehicle + 3414, 0xFFFF);
    }
    effect = r_u32(vehicle + 4256);
    if (effect)
    {
        sub_8004A570(effect);
        w_u32(vehicle + 4256, 0);
    }
    effect = r_u32(vehicle + 4368);
    if (effect)
    {
        sub_8004A570(effect);
        w_u32(vehicle + 4368, 0);
    }
    sub_8004A0F8(r_u32(vehicle + 3440));
    sub_8004A0F8(r_u32(vehicle + 3696));
}
