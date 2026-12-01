#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Original SCUS_942.49 0x8001D888, complete MIPS and pseudocode reviewed */
uint32 sub_8001D888(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001D888, "SCUS_942.49");
    uint32 transition = sub_8001AE7C(vehicle);
    if (transition)
        return transition;
    transition = sub_8001AE3C(vehicle);
    if (transition)
        return transition;
    transition = sub_8001AF24(vehicle);
    if (transition)
        return transition;
    transition = sub_8001B010(vehicle);
    if (transition)
        return transition;
    uint32 target = r_u32(vehicle + 3684);
    if (!target)
        return sub_8001C23C(vehicle) ? 0x8001CA04 : 0;
    uint32 record = r_u32(vehicle + 3688);
    if (!record)
    {
        sint32 target_node = r_s16(target + 3386);
        if (sub_8001BD70(vehicle, target_node) || sub_8001C23C(vehicle))
            return 0x8001CA04;
        return 0;
    }
    uint32 resource = r_u32(vehicle + 4040);
    sint32 distance = r_s16(record + 4);
    sint32 threshold = r_s16(resource + 104);
    if (distance < threshold && !r_u32(target + 4100))
    {
        uint32 target_angle = r_u16(record + 8);
        if ((uint16)(target_angle + 3414) >= 6829)
            return 0x8001DDD8;
        if ((uint16)(target_angle + 682) < 1365)
            return 0x8001DDD8;
        sint32 limit = r_s16(resource + 122);
        sint32 angle = r_s16(record + 6);
        if (angle < -limit || limit < angle)
            return 0x8001DDD8;
    }
    target = r_u32(vehicle + 3684);
    if (r_u32(target + 3960))
    {
        record = r_u32(vehicle + 3688);
        uint32 angle = r_u16(record + 6);
        if ((uint16)(angle + 113) < 227)
            w_u32(vehicle + 3960, 1);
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
        if (!obstructed && main_blocked)
        {
            resource = r_u32(vehicle + 4040);
            speed = r_s16(vehicle + 3392);
            radius = r_s16(resource + 90);
            obstructed = speed < radius;
        }
        if (obstructed)
        {
            if (r_s16(vehicle + 3392) >= 201)
            {
                w_u8(vehicle + 3331, 0);
                w_u8(vehicle + 3332, 15);
                w_u8(vehicle + 3330, 0);
                return 0;
            }
            resource = r_u32(vehicle + 4040);
            record = r_u32(vehicle + 3688);
            uint32 acceleration = r_u8(resource + 85);
            w_u8(vehicle + 3332, 0);
            w_u8(vehicle + 3331, acceleration);
            sint32 angle = r_s16(record + 6);
            w_u8(vehicle + 3330, angle < 0 ? 16 : -16);
            sub_8001C9EC(vehicle);
            return 0;
        }
        record = r_u32(vehicle + 3688);
        uint32 angle_bits = r_u16(record + 6);
        uint32 within_range = (uint16)(angle_bits + 2047) < 4095;
        sint32 angle = (sint16)angle_bits;
        if (within_range)
            w_u8(vehicle + 3330, angle / 128);
        else
            w_u8(vehicle + 3330, angle < 0 ? -16 : 16);
        if (main_blocked)
        {
            sub_8001C91C(vehicle);
            return 0;
        }
        if (within_range)
        {
            record = r_u32(vehicle + 3688);
            resource = r_u32(vehicle + 4040);
            distance = r_s16(record + 4);
            threshold = r_s16(resource + 104);
            if (distance < threshold)
            {
                w_u8(vehicle + 3331, 0);
                w_u8(vehicle + 3332, 15);
                return 0;
            }
        }
        else
            resource = r_u32(vehicle + 4040);
        uint32 acceleration = r_u8(resource + 84);
        w_u8(vehicle + 3332, 0);
        w_u8(vehicle + 3331, acceleration);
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
    uint32 recover = r_s16(vehicle + 3338) >= 41 || blocked;
    if (!recover)
    {
        record = r_u32(vehicle + 3688);
        uint32 angle = r_u16(record + 6);
        recover = (uint16)(angle + 682) < 1365;
    }
    if (recover)
        sub_8001C9F8(vehicle);
    return 0;
}
