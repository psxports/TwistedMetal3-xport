#include "game_draft_signatures.h"

/* Round signed fixed point products toward zero after 32 bit wrapping */
static sint32 ai_shift_zero(uint32 value, uint32 shift)
{
    if ((sint32)value < 0)
        value += (1u << shift) - 1u;
    return (sint32)value >> shift;
}

static uint32 ai_product(sint32 left, sint32 right)
{
    return (uint32)((sint64)left * right);
}

/* Preserve MIPS signed division result including its hardware corner cases */
static sint32 ai_divide(uint32 numerator, sint32 denominator)
{
    if (!denominator)
        return (sint32)numerator < 0 ? 1 : -1;
    if (numerator == 0x80000000u && denominator == -1)
        return (sint32)0x80000000u;
    return (sint32)numerator / denominator;
}

/* Original SCUS_942.49 0x8001D390, complete MIPS and pseudocode reviewed */
uint32 sub_8001D390(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001D390, "SCUS_942.49");
    uint32 transition = sub_8001AE7C(vehicle);
    if (transition)
        return transition;
    if (r_s16(vehicle + 3386) >= 0)
    {
        uint32 saved_callback = r_u32(vehicle + 3324);
        w_u32(vehicle + 3324, 0);
        return saved_callback;
    }
    if (r_u32(vehicle + 3948))
    {
        sint32 speed = r_s16(vehicle + 3392);
        sint32 axis_x = r_s16(vehicle + 1540);
        sint32 velocity_x = speed * axis_x / 4096;
        sint32 axis_z = r_s16(vehicle + 1552);
        sint32 velocity_z = speed * axis_z / 4096;
        w_u16(vehicle + 3356, velocity_x);
        uint32 resource = r_u32(vehicle + 4040);
        w_u16(vehicle + 3358, velocity_z);
        axis_x = r_s16(vehicle + 1540);
        axis_z = r_s16(vehicle + 1552);
        sint32 radius = r_s16(resource + 90);
        uint32 probe = (uint32)radius * (axis_x - axis_z);
        resource = r_u32(vehicle + 4040);
        w_u16(vehicle + 3360, (sint32)probe / 4096);
        axis_z = r_s16(vehicle + 1552);
        axis_x = r_s16(vehicle + 1540);
        radius = r_s16(resource + 90);
        probe = (uint32)radius * (axis_z + axis_x);
        resource = r_u32(vehicle + 4040);
        w_u16(vehicle + 3362, (sint32)probe / 4096);
        axis_x = r_s16(vehicle + 1540);
        axis_z = r_s16(vehicle + 1552);
        radius = r_s16(resource + 90);
        probe = (uint32)radius * (axis_x + axis_z);
        resource = r_u32(vehicle + 4040);
        w_u16(vehicle + 3364, (sint32)probe / 4096);
        axis_z = r_s16(vehicle + 1552);
        axis_x = r_s16(vehicle + 1540);
        radius = r_s16(resource + 90);
        probe = (uint32)radius * (axis_z - axis_x);
        w_u16(vehicle + 3366, (sint32)probe / 4096);
        uint32 model = r_u32(vehicle + 3396);
        uint32 node = r_u32(vehicle + 3400);
        uint32 main_blocked = sub_800163A0(model, node, vehicle + 3348, (const sint16 *)psx_addr(vehicle + 3356, 4), vehicle + 3372);
        model = r_u32(vehicle + 3396);
        node = r_u32(vehicle + 3400);
        uint32 left_blocked = sub_800163A0(model, node, vehicle + 3348, (const sint16 *)psx_addr(vehicle + 3360, 4), 0);
        model = r_u32(vehicle + 3396);
        node = r_u32(vehicle + 3400);
        uint32 right_blocked = sub_800163A0(model, node, vehicle + 3348, (const sint16 *)psx_addr(vehicle + 3364, 4), 0);
        uint32 obstructed = left_blocked && right_blocked;
        if (!obstructed)
        {
            if (!main_blocked)
            {
                resource = r_u32(vehicle + 4040);
                uint32 acceleration = r_u8(resource + 84);
                sint32 turn = left_blocked ? 1 : right_blocked ? -1 : 0;
                w_u8(vehicle + 3332, 0);
                w_u8(vehicle + 3330, turn);
                w_u8(vehicle + 3331, acceleration);
                return 0;
            }
            resource = r_u32(vehicle + 4040);
            speed = r_s16(vehicle + 3392);
            radius = r_s16(resource + 90);
            if (speed >= radius)
            {
                uint32 target_x = r_u16(vehicle + 3372);
                uint32 own_x = r_u16(vehicle + 3348);
                sint32 dx = (sint16)(target_x - own_x);
                uint32 squared_x = dx * dx;
                uint32 target_z = r_u16(vehicle + 3374);
                uint32 own_z = r_u16(vehicle + 3350);
                sint32 dz = (sint16)(target_z - own_z);
                uint32 squared_z = dz * dz;
                uint32 root = sub_8005B124(squared_x + squared_z);
                sint32 divisor = r_s16(vehicle + 3392);
                sint32 numerator = root << 12;
                sint32 ratio;
                if (!divisor)
                    ratio = numerator < 0 ? 1 : -1;
                else if (numerator == -2147483647 - 1 && divisor == -1)
                    ratio = numerator;
                else
                    ratio = numerator / divisor;
                if (ratio < 0)
                    ratio = 0;
                else if (ratio > 4096)
                    ratio = 4096;
                resource = r_u32(vehicle + 4040);
                sint32 maximum = r_u8(resource + 84);
                sint32 acceleration = maximum * ratio / 4096;
                w_u8(vehicle + 3331, acceleration);
                w_u8(vehicle + 3332, 0);
                sint32 turn = ratio / 256;
                if (!left_blocked)
                {
                    if (right_blocked)
                        turn = -turn;
                    else
                    {
                        uint32 end_index = r_u16(main_blocked + 6);
                        model = r_u32(vehicle + 3396);
                        uint32 start_index = r_u16(main_blocked + 4);
                        uint32 vertices = r_u32(model + 28);
                        uint32 end = vertices + 4 * end_index;
                        uint32 begin = vertices + 4 * start_index;
                        sint32 end_x = r_s16(end);
                        sint32 begin_x = r_s16(begin);
                        sint32 velocity_x = r_s16(vehicle + 3356);
                        uint32 dot_x = velocity_x * (end_x - begin_x);
                        sint32 begin_z = r_s16(begin + 2);
                        sint32 end_z = r_s16(end + 2);
                        sint32 velocity_z = r_s16(vehicle + 3358);
                        uint32 dot_z = velocity_z * (end_z - begin_z);
                        if ((sint32)(dot_x + dot_z) > 0)
                            turn = -turn;
                    }
                }
                w_u8(vehicle + 3330, turn);
                return 0;
            }
        }
        if (r_s16(vehicle + 3392) >= 201)
        {
            w_u8(vehicle + 3331, 0);
            w_u8(vehicle + 3332, 15);
            w_u8(vehicle + 3330, 0);
            return 0;
        }
        resource = r_u32(vehicle + 4040);
        uint32 acceleration = r_u8(resource + 85);
        w_u8(vehicle + 3332, 0);
        w_u8(vehicle + 3331, acceleration);
        uint32 random = sub_80039FD4();
        w_u8(vehicle + 3330, (random & 1) ? 16 : -16);
        sub_8001C9EC(vehicle);
        return 0;
    }
    sint32 speed = r_s16(vehicle + 3392);
    sint32 axis_x = r_s16(vehicle + 1540);
    sint32 velocity_x = speed * axis_x;
    uint32 timer = r_u16(vehicle + 3338) + 1;
    w_u16(vehicle + 3338, timer);
    sint32 reverse_x = (velocity_x / 4096) * -2048 / 4096;
    speed = r_s16(vehicle + 3392);
    sint32 axis_z = r_s16(vehicle + 1552);
    sint32 velocity_z = speed * axis_z;
    w_u16(vehicle + 3356, reverse_x);
    sint32 reverse_z = (velocity_z / 4096) * -2048 / 4096;
    w_u16(vehicle + 3358, reverse_z);
    w_u16(vehicle + 3360, 0);
    w_u16(vehicle + 3362, 0);
    w_u16(vehicle + 3364, 0);
    w_u16(vehicle + 3366, 0);
    uint32 model = r_u32(vehicle + 3396);
    uint32 node = r_u32(vehicle + 3400);
    uint32 blocked = sub_800163A0(model, node, vehicle + 3348, (const sint16 *)psx_addr(vehicle + 3356, 4), vehicle + 3372);
    if (r_s16(vehicle + 3338) >= 41 || blocked)
        sub_8001C9F8(vehicle);
    return 0;
}

/* Original SCUS_942.49 0x8001E2BC, complete MIPS and pseudocode reviewed */
uint32 sub_8001E2BC(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001E2BC, "SCUS_942.49");
    if (r_s16(vehicle + 3392) >= 200)
    {
        uint32 saved_callback = r_u32(vehicle + 3324);
        w_u16(vehicle + 3340, 10);
        w_u32(vehicle + 3324, 0);
        return saved_callback;
    }
    uint32 remaining = r_u16(vehicle + 3340) - 1;
    w_u16(vehicle + 3340, remaining);
    if ((sint16)remaining > 0)
        return 0;
    sint32 phase = r_s16(vehicle + 3342);
    if ((uint32)phase < 8)
    {
        r_u32(0x80087F94 + 4 * phase);
        switch (phase)
        {
            case 0:
            case 2:
            case 4:
            {
                w_u8(vehicle + 3330, phase == 0 ? 0 : phase == 2 ? -16 : 16);
                sub_8001C9EC(vehicle);
                uint32 resource = r_u32(vehicle + 4040);
                uint32 acceleration = r_u8(resource + 85);
                w_u8(vehicle + 3332, 0);
                w_u8(vehicle + 3331, acceleration);
                break;
            }
            case 1:
            case 3:
            case 5:
            {
                w_u8(vehicle + 3330, phase == 1 ? 0 : -16);
                sub_8001C9F8(vehicle);
                uint32 resource = r_u32(vehicle + 4040);
                uint32 acceleration = r_u8(resource + 84);
                w_u8(vehicle + 3332, 0);
                w_u8(vehicle + 3331, acceleration);
                break;
            }
            case 6:
                w_u32(vehicle + 3996, 0);
                break;
            case 7:
                w_u16(vehicle + 3406, 30);
                break;
        }
    }
    uint32 next_phase = r_u16(vehicle + 3342) + 1;
    w_u16(vehicle + 3342, next_phase);
    if ((sint16)next_phase >= 8)
        w_u16(vehicle + 3342, 0);
    w_u16(vehicle + 3340, 10);
    return 0;
}
