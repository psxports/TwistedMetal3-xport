#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Original SCUS_942.49 0x8001BD70, complete MIPS and pseudocode reviewed */
uint32 sub_8001BD70(uint32 vehicle, uint32 target)
{
    FUNCTION_MARKER(0x8001BD70, "SCUS_942.49");
    sint32 start = r_s16(vehicle + 3386);
    if (start < 0)
        return 0;
    sint32 target_id = (sint16)target;
    if (target_id < 0)
        return 0;
    uint32 count = sub_8001682C(vehicle + 3716, start, target_id);
    w_u8(vehicle + 3394, count);
    count &= 255;
    if (!count)
        return 0;
    if (count >= 2)
    {
        uint32 index = r_u16(vehicle + 3718);
        uint32 nodes = r_u32(0x80089F00);
        uint32 node_x = r_u16(nodes + index * 28);
        uint32 own_x = r_u16(vehicle + 3348);
        sint32 dx = (sint16)(node_x - own_x);
        uint32 squared_x = dx * dx;
        index = r_u16(vehicle + 3718);
        uint32 node_z = r_u16(nodes + index * 28 + 2);
        uint32 own_z = r_u16(vehicle + 3350);
        sint32 dz = (sint16)(node_z - own_z);
        uint32 squared_z = dz * dz;
        sint32 distance = sub_8005B124(squared_x + squared_z);
        sint16 direction_x;
        sint16 direction_z;
        if (distance)
        {
            sint32 normalized_x = dx * 4096 / distance;
            sint32 normalized_z = dz * 4096 / distance;
            direction_x = normalized_x;
            direction_z = normalized_z;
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
        uint32 model = r_u32(vehicle + 3396);
        uint32 node = r_u32(vehicle + 3400);
        uint32 blocked = sub_800163A0(model, node, vehicle + 3348, delta, 0);
        w_u8(vehicle + 3395, blocked ? 0 : 1);
    }
    else
        w_u8(vehicle + 3395, 0);
    uint32 selected = r_u8(vehicle + 3395);
    uint32 next_node = r_u16(vehicle + 3716 + 2 * selected);
    w_u16(vehicle + 3390, next_node);
    sub_8001C354(vehicle);
    return 1;
}
