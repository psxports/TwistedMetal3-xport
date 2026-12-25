#include "game_draft_signatures.h"

extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Original SCUS_942.49 0x8003231C, complete MIPS and pseudocode reviewed */
uint32 sub_8003231C(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8003231C, "SCUS_942.49");
    if (r_u16(object + 110))
    {
        if (r_u8(object + 321) == 1)
            sub_8002DF70(object);
        uint32 age = r_u32(object + 148) + 1;
        uint16 remaining = r_u16(object + 110) - 1;
        w_u16(object + 110, remaining);
        w_u32(object + 148, age);
        return remaining ? age : object_request_removal(object);
    }
    uint32 target = r_u32(object + 88);
    if (target && !r_u32(target - 48))
        sub_8002DEA4(object);
    sint32 x = r_s16(object + 8);
    sint32 y = r_s16(object + 10);
    sint32 z = r_s16(object + 12);
    w_u16(object + 4, z);
    w_u16(object, x);
    w_u16(object + 2, y);
    sub_800140C8((sint16 *)psx_addr(object + 8, 6), 136, (const sint16 *)psx_addr(object + 16, 6), (const sint16 *)psx_addr(object + 8, 6));
    x = r_s16(object + 8);
    y = r_s16(object + 10);
    sint32 old_x = r_s16(object);
    z = r_s16(object + 12);
    sint32 old_z = r_s16(object + 4);
    sint32 old_y = r_s16(object + 2);
    sint32 delta[3];
    delta[0] = x - old_x;
    delta[2] = z - old_z;
    delta[1] = y - old_y;
    sub_80013D64((const uint32 *)delta);
    old_x = r_s16(object);
    x = r_s16(object + 8);
    old_y = r_s16(object + 2);
    w_u16(object - 20, (old_x + x) / 2);
    y = r_s16(object + 10);
    z = r_s16(object + 12);
    old_z = r_s16(object + 4);
    w_u16(object - 18, (old_y + y) / 2);
    w_u16(object - 16, (old_z + z) / 2);
    x = r_s16(object + 8);
    y = r_s16(object + 10);
    z = r_s16(object + 12);
    uint32 trail = r_u8(object + 321);
    w_u32(object + 136, x);
    w_u32(object + 140, y);
    w_u32(object + 144, z);
    if (trail)
        sub_8002DF70(object);
    uint32 age = r_u32(object + 148) + 1;
    uint32 lifetime = r_u32(object + 152);
    w_u32(object + 148, age);
    if (lifetime < age)
    {
        object->projectile_hit.material = 0;
        return sub_8002DEA4(object);
    }
    return age;
}

uint32 sub_800324D0(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x800324D0, "SCUS_942.49");
    uint32 result = r_u16(object + 110);
    if (result)
        return result;
    xport_gte_write_data(0, r_u32(object + 8));
    xport_gte_write_data(1, r_u32(object + 12));
    xport_gte_execute(0x480012);
    sint32 depth = xport_gte_read_data(27);
    sub_8005B8D4();
    uint32 matrix[8];
    uint32 address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B614(view, object + 116, address);
    sub_8005BD24(address);
    sub_8005BDB4(address);
    uint32 geometry = r_u32(object + 160);
    if (depth > 0)
    {
        sint32 bucket = depth >> 2;
        sint32 limit = (sint32)frame_render.ordering_count;
        uint32 index = bucket < limit ? bucket : (uint32)limit - 1;
        uint32 *entry = ordering_table + index;
        sint32 group = r_s16(object + 324);
        sub_8002B00C(geometry, group, entry, cursor, end);
    }
    sub_8005B978();
    result = r_u8(object + 335);
    if (result)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

/* Original SCUS_942.49 0x800325E0, complete MIPS and pseudocode reviewed */
uint32 sub_800325E0(uint32 object)
{
    FUNCTION_MARKER(0x800325E0, "SCUS_942.49");
    SVECTOR position = {0};
    position.vx = r_s16(object - 20);
    position.vy = r_s16(object - 18);
    position.vz = r_s16(object - 16);
    uint32 color = 0x104060;
    uint32 owner = r_u32(object + 160);
    uint32 finish = r_u32(0x80089D34);
    uint32 texture = 0;
    uint32 start = r_u32(0x80089D30);
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 color_address = draft_local_address(&color, sizeof(color));
    object_create(9, (const uint32[]){position_address, color_address, 80, 1024, 384, 20, owner, 0, 0, texture, 1, start, finish, 1});
    position.vy -= 200;
    sub_8002F2A8(position_address);
    owner = r_u32(object + 160);
    uint32 result = vehicle_is_registered(owner);
    if (result)
        return vehicle_consume_ammo(owner, r_u8(object + 327));
    return result;
}

/* Original SCUS_942.49 0x8002B00C, complete MIPS and pseudocode reviewed */
uint32 sub_8002B00C(uint32 model, uint32 group_index, uint32 *bucket, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x8002B00C, "SCUS_942.49");
    sint32 group = (sint16)group_index;
    uint32 header = r_u32(model);
    uint32 primitive_base = r_u32(model + 12);
    uint32 vertex_base = r_u32(model + 24);
    uint32 descriptor = header + 36 + group * 24;
    sint32 capacity_count = r_s16(descriptor + 2);
    uint32 first_primitive = r_u16(descriptor);
    uint32 required = (uint32)(capacity_count * 40);
    uint32 vertex_count_word = r_u16(descriptor + 6);
    uint32 first_vertex = r_u16(descriptor + 4);
    uint32 primitive_count_word = r_u16(descriptor + 2);
    if (required >= (uint32)(end - *cursor) * 4)
        return 0;
    uint32 vertex = vertex_base + (sint16)first_vertex * 8;
    uint32 scratch = 0x1F800000;
    sint32 remaining_vertices = (sint16)vertex_count_word;
    while (remaining_vertices > 0)
    {
        for (uint32 reg = 0; reg < 6; ++reg)
        {
            xport_gte_write_data(reg, r_u32(vertex + reg * 4));
        }
        xport_gte_execute(0x4A280030);
        for (uint32 reg = 0; reg < 3; ++reg)
        {
            w_u32(scratch + reg * 4, xport_gte_read_data(12 + reg));
        }
        remaining_vertices -= 3;
        vertex += 24;
        scratch += 12;
    }
    sint32 count = (sint16)primitive_count_word;
    uint32 primitive = primitive_base + (sint16)first_primitive * 20;
    while (count > 0)
    {
        uint32 opcode = r_u8(primitive + 3);
        uint32 kind = opcode & 0x7F;
        if (kind == 0x24 || kind == 0x2C)
        {
            uint32 emit = 1;
            if (!(opcode & 0x80))
            {
                uint32 index0 = r_u8(primitive + 16);
                uint32 index1 = r_u8(primitive + 17);
                uint32 index2 = r_u8(primitive + 18);
                xport_gte_write_data(12, r_u32(0x1F800000 + index0 * 4));
                xport_gte_write_data(13, r_u32(0x1F800000 + index1 * 4));
                xport_gte_write_data(14, r_u32(0x1F800000 + index2 * 4));
                xport_gte_execute(0x4B400006);
                sint32 area = xport_gte_read_data(24);
                if (kind == 0x24)
                    emit = area > 0;
                else if (area <= 0)
                {
                    uint32 index3 = r_u8(primitive + 19);
                    xport_gte_write_data(12, r_u32(0x1F800000 + index3 * 4));
                    xport_gte_execute(0x4B400006);
                    emit = (sint32)xport_gte_read_data(24) <= 0;
                }
            }
            if (emit)
            {
                uint32 corners = kind == 0x24 ? 3 : 4;
                uint32 indices[4];
                uint32 screen[4];
                for (uint32 i = 0; i < corners; ++i)
                {
                    indices[i] = r_u8(primitive + 16 + i);
                }
                uint32 *packet = *cursor;
                for (uint32 i = 0; i < corners; ++i)
                {
                    screen[i] = r_u32(0x1F800000 + indices[i] * 4);
                }
                for (uint32 i = 0; i < corners; ++i)
                {
                    packet[2 + 2 * i] = screen[i];
                }
                uint32 uv0 = r_u32(primitive + 4);
                uint32 uv1 = r_u32(primitive + 8);
                sint32 uv2 = r_s16(primitive + 12);
                sint32 uv3;
                if (corners == 4)
                    uv3 = r_s16(primitive + 14);
                packet[3] = uv0;
                packet[5] = uv1;
                packet[7] = (packet[7] & 0xFFFF0000u) | (uint16)uv2;
                if (corners == 4)
                    packet[9] = (packet[9] & 0xFFFF0000u) | (uint16)uv3;
                setlen(packet, corners == 4 ? 9 : 7);
                AddPrim(bucket, packet);
                uint32 command = r_u8(primitive + 3) & 0x7F;
                packet[1] = (command << 24) | 0x00808080;
                *cursor = packet + (corners == 4 ? 10 : 8);
            }
        }
        --count;
        primitive += 20;
    }
    return 1;
}
