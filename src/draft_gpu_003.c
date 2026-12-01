#include "game_draft_signatures.h"
#include "psx_spu.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_80089DD0 DRAFT_U32(0x80089DD0u)
#define dword_80089CA0 DRAFT_U32(0x80089CA0u)
#define dword_80089F00 DRAFT_U32(0x80089F00u)
#define dword_8007BCF4 DRAFT_U32(0x8007BCF4u)
#define dword_80089CFC DRAFT_U32(0x80089CFCu)
#define dword_80089760 DRAFT_U32(0x80089760u)
#define dword_80089764 DRAFT_U32(0x80089764u)
#define dword_80089C94 DRAFT_U32(0x80089C94u)
#define dword_80089BE8 DRAFT_U32(0x80089BE8u)
#define off_800804BC DRAFT_U32(0x800804BCu)
#define byte_800804E0 DRAFT_U8(0x800804E0u)
#define byte_800800F0 DRAFT_U8(0x800800F0u)
#define off_800800DC DRAFT_U32(0x800800DCu)
#define off_8008012C DRAFT_U32(0x8008012Cu)
#define byte_80080140 DRAFT_U8(0x80080140u)
#define dword_80081E38 DRAFT_U32(0x80081E38u)
#define word_80089D1C DRAFT_U16(0x80089D1Cu)
#define dword_80080E38 DRAFT_U32(0x80080E38u)
#define dword_8008263C DRAFT_U32(0x8008263Cu)
#define dword_80089D24 DRAFT_U32(0x80089D24u)
#define dword_80089CB8 DRAFT_U32(0x80089CB8u)
#define dword_80089E04 DRAFT_U32(0x80089E04u)
#define dword_80089D14 DRAFT_U32(0x80089D14u)
#define off_800883B0 DRAFT_U32(0x800883B0u)
#define off_800883B4 DRAFT_U32(0x800883B4u)
#define off_800883B8 DRAFT_U32(0x800883B8u)
#define off_800883CC DRAFT_U32(0x800883CCu)
#define off_800883D0 DRAFT_U32(0x800883D0u)
#define off_800883D4 DRAFT_U32(0x800883D4u)
#define byte_8007F11C DRAFT_U8(0x8007F11Cu)

/* Unverified decompiler-derived draft */
uint32 sub_8002A190(uint32 position, uint32 width, uint32 height, uint32 color, uint32 texture, uint32 ordering_table, uint32 *cursor, uint32 blend, uint32 end)
{
    FUNCTION_MARKER(0x8002A190u, "SCUS_942.49");
    if (*cursor + 48u >= end)
        return 0u;
    sub_8005B8D4();
    MATRIX matrix = {0};
    SVECTOR vertices[4] = {{0}};
    uint32 projection_flags;
    uint32 projection_parameter;
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
    uint32 vertices_address = DRAFT_LOCAL_ADDRESS(vertices, sizeof(vertices));
    uint32 flags_address = DRAFT_LOCAL_ADDRESS(&projection_flags, sizeof(projection_flags));
    uint32 parameter_address = DRAFT_LOCAL_ADDRESS(&projection_parameter, sizeof(projection_parameter));
    sub_8005C3C4(position, matrix_address + 20u, flags_address);
    uint32 negative_width = 0u - width;
    uint32 negative_height = 0u - height;
    sint16 left = (sint16)((sint32)(negative_width + (negative_width >> 31)) >> 1);
    sint16 right = (sint16)((sint32)(width + (width >> 31)) >> 1);
    sint16 top = (sint16)((sint32)(negative_height + (negative_height >> 31)) >> 1);
    sint16 bottom = (sint16)((sint32)(height + (height >> 31)) >> 1);
    vertices[0].vx = left;
    vertices[0].vy = top;
    vertices[1].vx = right;
    vertices[1].vy = top;
    vertices[2].vx = left;
    vertices[2].vy = bottom;
    vertices[3].vx = right;
    vertices[3].vy = bottom;
    matrix.m[0][0] = 4096;
    matrix.m[1][1] = 4096;
    matrix.m[2][2] = 4096;
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 xy0 = *cursor + 8u;
    uint32 xy1 = *cursor + 16u;
    uint32 xy2 = *cursor + 24u;
    uint32 xy3 = *cursor + 32u;
    sint32 depth = (sint32)sub_8005C3F4(vertices_address, vertices_address + 8u, vertices_address + 16u, vertices_address + 24u, xy0, xy1, xy2, xy3, parameter_address, flags_address);
    uint32 result = 96u;
    if (depth >= 9)
    {
        sint32 bucket_index = depth > 96 ? depth - 96 : 0;
        sint32 limit = r_s32(0x80089DD0u);
        if (bucket_index >= limit)
            bucket_index = limit - 1;
        uint32 packet;
        packet = *cursor;
        w_u32(packet + 4u, color);
        packet = *cursor;
        uint32 value = r_u32(texture);
        w_u32(packet + 12u, value);
        packet = *cursor;
        value = r_u32(texture + 4u);
        w_u32(packet + 20u, value);
        packet = *cursor;
        value = r_u16(texture + 8u);
        w_u16(packet + 28u, value);
        packet = *cursor;
        value = r_u16(texture + 10u);
        w_u16(packet + 36u, value);
        w_u8(*cursor + 3u, 9u);
        w_u8(*cursor + 7u, 44u);
        if (blend != 0u)
        {
            packet = *cursor;
            w_u16(packet + 22u, r_u16(packet + 22u) & 0xFF9Fu);
            if (blend != 4u)
            {
                packet = *cursor;
                w_u16(packet + 22u, r_u16(packet + 22u) | (blend << 5));
            }
            packet = *cursor;
            w_u8(packet + 7u, r_u8(packet + 7u) | 2u);
        }
        uint32 bucket = ordering_table + 4u * (uint32)bucket_index;
        packet = *cursor;
        uint32 old_link = r_u32(bucket);
        uint32 packet_tag = r_u32(packet);
        w_u32(packet, (packet_tag & 0xFF000000u) | (old_link & 0xFFFFFFu));
        old_link = r_u32(bucket);
        packet = *cursor;
        w_u32(bucket, (old_link & 0xFF000000u) | (packet & 0xFFFFFFu));
        result = *cursor + 40u;
        *cursor = result;
    }
    sub_8005B978();
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_8003AFA8(uint32 renderer)
{
    FUNCTION_MARKER(0x8003AFA8, "SCUS_942.49");
    for (uint32 offset = 0; offset < 64; offset += 16)
    {
        uint32 first = r_u32(renderer + 24 + offset);
        uint32 second = r_u32(renderer + 28 + offset);
        uint32 third = r_u32(renderer + 32 + offset);
        uint32 fourth = r_u32(renderer + 36 + offset);
        w_u32(renderer + 133800 + offset, first);
        w_u32(renderer + 133804 + offset, second);
        w_u32(renderer + 133808 + offset, third);
        w_u32(renderer + 133812 + offset, fourth);
    }
    SPRT *sprite = (SPRT *)psx_addr(renderer + 133864, sizeof(SPRT));
    setSprt(sprite);
    setShadeTex(sprite, 1);
    setSemiTrans(sprite, 0);
    uint32 texture = r_u32(0x80089CA0);
    sint32 right = r_u8(texture + 4);
    sint32 left = r_u8(texture);
    w_u16(renderer + 133880, right - left + 1);
    sint32 bottom = r_u8(texture + 5);
    sint32 top = r_u8(texture + 1);
    w_u16(renderer + 133882, bottom - top + 1);
    w_u16(renderer + 133878, r_u16(texture + 2));
    w_u8(renderer + 133876, r_u8(texture));
    texture = r_u32(0x80089CA0);
    w_u8(renderer + 133877, r_u8(texture + 1));
    texture = r_u32(0x80089CA0);
    uint32 dither = r_u32(0x800D2EF0);
    uint32 page = r_u16(texture + 6);
    DR_TPAGE *draw_mode = (DR_TPAGE *)psx_addr(renderer + 133884, sizeof(DR_TPAGE));
    SetDrawMode1(draw_mode, 0, dither, page);
    POLY_G4 *quad = (POLY_G4 *)psx_addr(renderer + 133892, sizeof(POLY_G4));
    setPolyG4(quad);
    setSemiTrans(quad, 0);
    w_u8(renderer + 133896, 8);
    w_u8(renderer + 133897, 8);
    w_u8(renderer + 133898, 8);
    w_u8(renderer + 133904, 8);
    w_u8(renderer + 133905, 8);
    w_u8(renderer + 133906, 8);
    w_u8(renderer + 133912, 8);
    w_u8(renderer + 133913, 8);
    w_u8(renderer + 133914, 255);
    w_u8(renderer + 133920, 8);
    w_u8(renderer + 133921, 8);
    w_u8(renderer + 133922, 255);
    quad = (POLY_G4 *)psx_addr(renderer + 133928, sizeof(POLY_G4));
    setPolyG4(quad);
    setSemiTrans(quad, 0);
    w_u8(renderer + 133932, 8);
    w_u8(renderer + 133933, 8);
    w_u8(renderer + 133934, 255);
    w_u8(renderer + 133940, 8);
    w_u8(renderer + 133941, 8);
    w_u8(renderer + 133942, 255);
    w_u8(renderer + 133948, 8);
    w_u8(renderer + 133949, 8);
    w_u8(renderer + 133950, 8);
    w_u8(renderer + 133956, 8);
    w_u8(renderer + 133957, 8);
    w_u8(renderer + 133958, 8);
    for (uint32 index = 0; index < 3; ++index)
    {
        uint32 packet = renderer + 133964 + index * 16;
        TILE *tile = (TILE *)psx_addr(packet, sizeof(TILE));
        setTile(tile);
        setSemiTrans(tile, 0);
        w_u8(packet + 4, 128);
        w_u8(packet + 5, 128);
        w_u8(packet + 6, 128);
    }
    uint32 width = r_u16(renderer + 133880);
    w_u16(renderer + 133976, 1);
    w_u16(renderer + 133992, 1);
    w_u16(renderer + 134010, 1);
    w_u16(renderer + 134008, width - 2);
    for (uint32 index = 0; index < 2; ++index)
    {
        uint32 packet = renderer + 134012 + index * 36;
        quad = (POLY_G4 *)psx_addr(packet, sizeof(POLY_G4));
        setPolyG4(quad);
        setSemiTrans(quad, 0);
        w_u8(packet + 5, 128);
        w_u8(packet + 21, 64);
        w_u8(packet + 4, 0);
        w_u8(packet + 6, 255);
        w_u8(packet + 12, 0);
        w_u8(packet + 13, 255);
        w_u8(packet + 14, 0);
        w_u8(packet + 20, 0);
        w_u8(packet + 22, 127);
        w_u8(packet + 28, 0);
        w_u8(packet + 29, 127);
        w_u8(packet + 30, 0);
    }
    return 0;
}

/* Original SCUS_942.49 0x8001B9A4, complete MIPS and pseudocode reviewed */
uint32 sub_8001B9A4(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001B9A4, "SCUS_942.49");
    sint32 node_index = r_s16(vehicle + 3386);
    sint32 previous_index = r_s16(vehicle + 3388);
    if (node_index != previous_index)
    {
        w_u8(vehicle + 3404, 0);
        w_u8(vehicle + 3405, 0);
        node_index = r_s16(vehicle + 3386);
    }
    if (node_index < 0)
        return 0x80090000;
    uint32 base = r_u32(0x80089F00);
    uint32 node = base + 28 * node_index;
    uint32 kind = r_u8(node + 9);
    if (kind != 3 || r_u8(vehicle + 3405))
    {
        node_index = r_s16(vehicle + 3386);
        base = r_u32(0x80089F00);
        node = base + 28 * node_index;
        if (r_u8(node + 9) != 5)
            return 5;
        uint32 triggered = r_u8(vehicle + 3404);
        if (triggered)
            return triggered;
        sint32 height = r_s16(vehicle + 3384);
        sint32 threshold = r_u16(node + 12);
        if (threshold >= height)
        {
            w_u32(vehicle + 3996, 0);
            w_u8(vehicle + 3404, 1);
        }
        return 1;
    }
    sint32 height = r_s16(vehicle + 3384);
    sint32 threshold = r_u16(node + 12);
    if (threshold < height)
        return 1;
    uint32 count = r_u8(node + 8);
    if (!count)
        return count;
    for (sint32 edge = count - 1; edge >= 0; --edge)
    {
        node_index = r_s16(vehicle + 3386);
        base = r_u32(0x80089F00);
        node = base + 28 * node_index;
        uint32 links = r_u32(node + 4);
        uint32 neighbor_index = r_u16(links + 4 * edge + 2);
        uint32 neighbor = base + 28 * neighbor_index;
        if (r_u8(neighbor + 9) != 4)
            continue;
        uint32 neighbor_x = r_u16(neighbor);
        uint32 node_x = r_u16(node);
        sint32 dx = (sint16)(neighbor_x - node_x);
        uint32 squared_x = dx * dx;
        node_index = r_s16(vehicle + 3386);
        uint32 neighbor_z = r_u16(neighbor + 2);
        uint32 node_z = r_u16(base + 28 * node_index + 2);
        sint32 dz = (sint16)(neighbor_z - node_z);
        uint32 squared_z = dz * dz;
        sint32 length = sub_8005B124(squared_x + squared_z);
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
        sint32 forward_x = (sint16)r_u16(vehicle + 1540);
        uint32 dot_x = forward_x * direction_x;
        sint32 forward_z = (sint16)r_u16(vehicle + 1552);
        uint32 dot_z = forward_z * direction_z;
        sint32 dot = (sint32)(dot_x + dot_z) / 4096;
        if (dot < -4096)
            dot = -4096;
        else if (dot > 4096)
            dot = 4096;
        sint32 angle;
        if (dot < 0)
            angle = r_s16(0x8007BCF4 - 2 * dot) + 2048;
        else
            angle = 2048 - r_s16(0x8007BCF4 + 2 * dot);
        if (angle >= 684)
            return 30;
        w_u16(vehicle + 3406, 30);
        w_u8(vehicle + 3405, 1);
        return 1;
    }
    return 4;
}

/* Original SCUS_942.49 0x8003138C, complete MIPS and pseudocode reviewed */
uint32 sub_8003138C(uint32 object)
{
    FUNCTION_MARKER(0x8003138C, "SCUS_942.49");
    uint32 previous = object + 32;
    uint32 current = object + 40;
    sint32 x = r_s16(current);
    sint32 y = r_s16(current + 2);
    sint32 z = r_s16(current + 4);
    w_u16(previous, x);
    w_u16(previous + 2, y);
    w_u16(previous + 4, z);
    sub_800140C8((sint16 *)psx_addr(current, 6), 136, (const sint16 *)psx_addr(object + 48, 6), (const sint16 *)psx_addr(current, 6));
    sint32 old_x = r_s16(previous);
    x = r_s16(current);
    sint32 midpoint_x = (old_x + x) / 2;
    sint32 old_y = r_s16(previous + 2);
    y = r_s16(current + 2);
    sint32 midpoint_y = (old_y + y) / 2;
    sint32 old_z = r_s16(previous + 4);
    z = r_s16(current + 4);
    sint32 midpoint_z = (old_z + z) / 2;
    w_u16(object - 20, midpoint_x);
    w_u16(object - 18, midpoint_y);
    w_u16(object - 16, midpoint_z);
    x = r_s16(current);
    y = r_s16(current + 2);
    old_x = r_s16(previous);
    z = r_s16(current + 4);
    old_z = r_s16(previous + 4);
    old_y = r_s16(previous + 2);
    uint32 delta[3];
    delta[0] = x - old_x;
    delta[2] = z - old_z;
    delta[1] = y - old_y;
    sint32 distance = sub_80013D64(delta);
    uint32 velocity_y = r_u16(object + 50);
    uint32 gravity = r_u16(0x80089D08);
    w_u32(object - 24, distance / 2);
    w_u16(object + 50, velocity_y + gravity);
    uint32 collision[8];
    uint32 hit = sub_80013484((const sint16 *)psx_addr(previous, 6), (const sint16 *)psx_addr(current, 6), 0, collision);
    if (hit == 1)
    {
        /* Retain both reads in each aligned LWL/LWR pair */
        r_u32(0x80089760);
        uint32 xy = r_u32(0x80089760);
        r_u32(0x80089764);
        uint32 zp = r_u32(0x80089764);
        SVECTOR axis;
        axis.vx = xy;
        axis.vy = xy >> 16;
        axis.vz = zp;
        axis.pad = zp >> 16;
        uint32 axis_address = draft_local_address(&axis, sizeof(axis));
        if (collision[6] != 0xFFFFFFFF)
        {
            uint32 material = r_u16(object + 46);
            sub_80012C20(material, collision[6], current);
        }
        uint32 materials = r_u32(0x80089C94);
        sint32 kind = r_s8(materials + (collision[5] << 5));
        sub_800274E0(current, 0, 128, 8, 1, 800, kind, axis_address, 0xFFFFFFFF);
        return sub_8004A570(object);
    }
    SVECTOR direction = {0};
    VectorNormalSS((SVECTOR *)psx_addr(object + 48, sizeof(SVECTOR)), &direction);
    x = r_s16(current);
    y = r_s16(current + 2);
    z = r_s16(current + 4);
    w_u32(object + 20, x);
    w_u32(object + 24, y);
    w_u32(object + 28, z);
    w_u16(object + 4, direction.vx);
    w_u16(object + 10, direction.vy);
    w_u16(object + 16, direction.vz);
    w_u16(object + 6, 0);
    w_u16(object, direction.vz);
    w_u16(object + 12, -direction.vx);
    sub_800150FC((MATRIX *)psx_addr(object, 18), 2, 0);
    if (r_u16(object + 62) >= 2)
    {
        uint32 frame = r_u16(object + 60);
        uint32 animation = r_u32(object + 64);
        uint16 next_frame = frame + 1;
        w_u16(object + 60, next_frame);
        sint32 frame_count = r_s16(animation);
        if (next_frame >= frame_count)
            w_u16(object + 60, 0);
        w_u16(object + 62, 0);
    }
    uint32 age = r_u16(object + 62) + 1;
    w_u16(object + 62, age);
    return age;
}

/* Original SCUS_942.49 0x80029ED8, complete MIPS and pseudocode reviewed */
uint32 sub_80029ED8(uint32 descriptor, uint32 primitives, uint32 vertices, uint32 ordering, uint32 *cursor, uint32 limit)
{
    FUNCTION_MARKER(0x80029ED8, "SCUS_942.49");
    uint32 face_count = r_u8(descriptor + 1);
    uint32 packet = *cursor;
    if (packet + face_count * 52 >= limit)
        return 0;
    sint32 remaining = r_u8(descriptor);
    uint32 primitive_offset = r_u32(descriptor + 4);
    uint32 first_vertex = r_u16(descriptor + 2);
    uint32 primitive = primitives + primitive_offset;
    uint32 vertex = vertices + (first_vertex << 3);
    uint32 projected = 0x1F800000;
    while (remaining > 0)
    {
        for (uint32 reg = 0; reg < 6; ++reg)
            xport_gte_write_data(reg, r_u32(vertex + (reg << 2)));
        xport_gte_execute(0x4A280030);
        for (uint32 index = 0; index < 3; ++index)
            w_u32(projected + (index << 2), xport_gte_read_data(12 + index));
        remaining -= 3;
        vertex += 24;
        projected += 12;
    }
    if (!r_u8(descriptor + 1))
        return 1;
    uint32 face = 0;
    do
    {
        uint32 index0 = r_u8(primitive + 4);
        uint32 index1 = r_u8(primitive + 5);
        uint32 index2 = r_u8(primitive + 6);
        uint32 opcode = r_u8(primitive + 3);
        uint32 two_sided = r_u8(primitive + 15);
        uint32 first = 0x1F800000 + (index0 << 2);
        uint32 second = 0x1F800000 + (index1 << 2);
        uint32 third = 0x1F800000 + (index2 << 2);
        xport_gte_write_data(12, r_u32(first));
        xport_gte_write_data(13, r_u32(second));
        xport_gte_write_data(14, r_u32(third));
        uint32 words;
        uint32 bytes;
        if (opcode == 0x38)
        {
            packet = *cursor;
            uint32 screen = r_u32(first);
            w_u32(packet + 8, screen);
            xport_gte_execute(0x4B400006);
            sint32 area = xport_gte_read_data(24);
            uint32 fourth_index = r_u8(primitive + 7);
            if (!two_sided && area <= 0)
            {
                primitive += 20;
                ++face;
                continue;
            }
            uint32 fourth = 0x1F800000 + (fourth_index << 2);
            xport_gte_write_data(12, r_u32(fourth));
            packet = *cursor;
            screen = r_u32(second);
            w_u32(packet + 16, screen);
            packet = *cursor;
            screen = r_u32(third);
            w_u32(packet + 24, screen);
            packet = *cursor;
            screen = r_u32(fourth);
            w_u32(packet + 32, screen);
            words = 8;
            bytes = 36;
        }
        else
        {
            if (opcode != 0x30)
                return 0;
            xport_gte_execute(0x4B400006);
            sint32 area = xport_gte_read_data(24);
            packet = *cursor;
            uint32 screen = r_u32(first);
            w_u32(packet + 8, screen);
            if (!two_sided && area <= 0)
            {
                primitive += 20;
                ++face;
                continue;
            }
            packet = *cursor;
            screen = r_u32(second);
            w_u32(packet + 16, screen);
            packet = *cursor;
            screen = r_u32(third);
            w_u32(packet + 24, screen);
            words = 6;
            bytes = 28;
        }
        for (uint32 index = 0; index < words / 2; ++index)
        {
            packet = *cursor;
            uint32 source = index ? primitive + ((index + 1) << 2) : primitive;
            uint32 color = r_u32(source);
            w_u32(packet + 4 + (index << 3), color);
        }
        uint32 old_link = r_u32(ordering);
        packet = *cursor;
        w_u32(packet, (old_link & 0xFFFFFF) | (words << 24));
        packet = *cursor;
        w_u32(ordering, packet & 0xFFFFFF);
        packet = *cursor;
        primitive += 20;
        *cursor = packet + bytes;
        ++face;
    } while (face < r_u8(descriptor + 1));
    return 1;
}

/* Unverified decompiler-derived draft */
uint32 sub_800525E4(void)
{
    FUNCTION_MARKER(0x800525E4, "SCUS_942.49");
    uint32 selected = 0;
    sint32 index = 0;
    uint32 offset = 0;
    uint32 page;
    uint32 row;
    uint32 count;

    w_u32(0x80089BEC, 0);
    if (!sub_80052874())
        w_u32(0x800D2968, 0);
    if (!sub_80052978())
        w_u32(0x800D2964, 0);
    page = r_u32(0x800804BC);
    count = r_u8(page + 20);
    if (count)
    {
        do
        {
            page = r_u32(0x800804BC);
            if (sub_8004C6C0(r_u32(page + offset + 28)))
            {
                selected = index;
                break;
            }
            page = r_u32(0x800804BC);
            if (r_u32(page + offset + 28) == 0x800D36E0)
            {
                selected = index;
                break;
            }
            count = r_u8(page + 20);
            ++index;
            offset += 28;
        } while (index < count);
    }

    count = r_u8(0x800800F0);
    index = 0;
    row = 0x800800DC;
    if (count)
    {
        do
        {
            if (sub_8004C6C0(r_u32(row + 28)) || r_u32(row + 28) == 0x800D36E0)
            {
                if (r_s32(0x800D2968) > 0)
                    w_u32(row + 28, 0x8008012C);
                else
                {
                    if (r_u32(0x800D296C))
                    {
                        page = r_u32(0x800804BC);
                        w_u32(row + 28, r_u32(page + 28 * selected + 28));
                    }
                    else
                        w_u32(row + 28, r_u32(0x800804BC));
                    page = r_u32(row + 28);
                    w_u32(page + 12, 0x800800DC);
                }
            }
            count = r_u8(0x800800F0);
            ++index;
            row += 28;
        } while (index < count);
    }

    count = r_u8(0x80080140);
    index = 0;
    row = 0x8008012C;
    if (count)
    {
        do
        {
            if ((sub_8004C6C0(r_u32(row + 28)) || r_u32(row + 28) == 0x800D36E0) && r_s32(0x800D2968) > 0)
            {
                if (r_u32(0x800D296C))
                {
                    page = r_u32(0x800804BC);
                    w_u32(row + 28, r_u32(page + 28 * selected + 28));
                }
                else
                    w_u32(row + 28, r_u32(0x800804BC));
                page = r_u32(row + 28);
                w_u32(page + 12, 0x8008012C);
            }
            count = r_u8(0x80080140);
            ++index;
            row += 28;
        } while (index < count);
    }
    return 0;
}

/* Unverified decompiler-derived draft */
/* Original SCUS_942.49 0x8002D3B4, complete MIPS and pseudocode reviewed */
uint32 sub_8002D3B4(uint32 object, const MATRIX *matrix)
{
    FUNCTION_MARKER(0x8002D3B4, "SCUS_942.49");
    sint16 origin[3];
    origin[0] = r_s16(object - 20);
    origin[1] = r_s16(object - 18);
    origin[2] = r_s16(object - 16);
    uint32 selected = 0;
    uint32 best = 0x80000000;
    for (sint32 index = 0; index < r_s32(0x800D340C); ++index)
    {
        uint32 candidate = r_u32(0x800D3418 + (uint32)index * 4);
        if (candidate == object)
            continue;
        if (r_s8(object + 3328) == 1)
        {
            sint32 status = r_s8(candidate + 3328);
            if (status == 0)
                continue;
            if (status == 1 && !r_u32(0x800D2F2C))
                continue;
        }
        sint16 point[3];
        point[0] = r_s16(candidate - 20);
        point[1] = r_s16(candidate - 18);
        point[2] = r_s16(candidate - 16);
        uint32 distance = sub_80015764(point[0] - origin[0], point[1] - origin[1], point[2] - origin[2]);
        sint32 direction[3];
        direction[0] = matrix->m[0][2];
        direction[1] = matrix->m[1][2];
        direction[2] = matrix->m[2][2];
        sint32 displacement[3];
        displacement[0] = point[0] - (uint32)matrix->t[0];
        displacement[1] = point[1] - (uint32)matrix->t[1];
        displacement[2] = point[2] - (uint32)matrix->t[2];
        uint32 difference = 1 - distance;
        uint32 mask = (sint32)difference >> 31;
        uint32 magnitude = 1 - (difference & mask);
        sint16 normalized[4];
        VectorNormalS((VECTOR *)displacement, (SVECTOR *)normalized);
        uint32 product_x = direction[0] * normalized[0];
        uint32 product_z = direction[2] * normalized[2];
        uint32 dot = product_x + product_z;
        uint32 scaled = (sint32)((dot << 4) + 2048) >> 12;
        uint32 score;
        if ((sint32)dot < 0)
        {
            uint32 sum = scaled + magnitude;
            uint32 sign = (sint32)sum >> 31;
            score = ((sum ^ sign) - sign) + 0x80000000;
        }
        else
            score = scaled - magnitude;
        if ((sint32)score >= (sint32)best)
        {
            best = score;
            selected = candidate;
        }
    }
    return selected;
}

/* Original SCUS_942.49 0x8002ADAC, complete MIPS and pseudocode reviewed */
uint32 sub_8002ADAC(uint32 vertices, uint32 color, uint32 ordering_table, uint32 *cursor, uint32 blend, uint32 packet_end, uint32 depth_bias)
{
    FUNCTION_MARKER(0x8002ADAC, "SCUS_942.49");
    uint32 initial_packet = *cursor;
    if (initial_packet + 32 >= packet_end)
        return 0;
    uint32 xy0 = initial_packet + 8;
    uint32 xy1 = *cursor + 12;
    uint32 xy2 = *cursor + 16;
    uint32 xy3 = *cursor + 20;
    uint32 projection;
    uint32 flags;
    uint32 projection_address = draft_local_address(&projection, sizeof(projection));
    uint32 flags_address = draft_local_address(&flags, sizeof(flags));
    sint32 depth = sub_8005C3F4(vertices, vertices + 8, vertices + 16, vertices + 24, xy0, xy1, xy2, xy3, projection_address, flags_address);
    if (depth < 9)
        return 1;
    uint32 delta = depth_bias - depth;
    uint32 negative_mask = (sint32)delta >> 31;
    uint32 bucket_word = 0 - (delta & negative_mask);
    sint32 bucket_limit = r_s32(0x80089DD0);
    if ((sint32)bucket_word >= bucket_limit)
        bucket_word = (uint32)bucket_limit - 1;
    w_u32(*cursor + 4, color);
    w_u8(*cursor + 3, 5);
    w_u8(*cursor + 7, 0x28);
    uint32 bucket = ordering_table + (bucket_word << 2);
    if (blend)
    {
        uint32 packet = *cursor;
        uint32 code = r_u8(packet + 7);
        w_u8(packet + 7, code | 2);
    }
    uint32 packet = *cursor;
    uint32 old_link = r_u32(bucket);
    uint32 tag = r_u32(packet);
    w_u32(packet, (tag & 0xFF000000) | (old_link & 0xFFFFFF));
    old_link = r_u32(bucket);
    packet = *cursor;
    w_u32(bucket, (old_link & 0xFF000000) | (packet & 0xFFFFFF));
    uint32 result;
    if (blend)
    {
        uint32 draw_mode_packet = *cursor + 24;
        *cursor = draw_mode_packet;
        uint32 dither = r_u32(0x800D2EF0);
        uint32 draw_mode = blend == 4 ? 0 : (blend & 3) << 5;
        sub_8005AEF4(draw_mode_packet, 0, dither, draw_mode);
        packet = *cursor;
        old_link = r_u32(bucket);
        tag = r_u32(packet);
        w_u32(packet, (tag & 0xFF000000) | (old_link & 0xFFFFFF));
        old_link = r_u32(bucket);
        packet = *cursor;
        w_u32(bucket, (old_link & 0xFF000000) | (packet & 0xFFFFFF));
        result = *cursor + 8;
    }
    else
        result = *cursor + 24;
    *cursor = result;
    return result;
}

/* Original SCUS_942.49 0x80029088, complete MIPS and pseudocode reviewed */
uint32 sub_80029088(uint32 object)
{
    FUNCTION_MARKER(0x80029088, "SCUS_942.49");
    uint32 collision_words[8];
    sint32 displacement[3];
    sint32 x = r_s16(object + 12);
    sint32 y = r_s16(object + 14);
    sint32 z = r_s16(object + 16);
    w_u16(object + 4, x);
    w_u16(object + 6, y);
    w_u16(object + 8, z);
    sub_800140C8((sint16 *)psx_addr(object + 12, 6), 136, (const sint16 *)psx_addr(object + 20, 6), (const sint16 *)psx_addr(object + 12, 6));
    sint32 old_x = r_s16(object + 4);
    x = r_s16(object + 12);
    sint32 midpoint_x = (old_x + x) / 2;
    sint32 old_y = r_s16(object + 6);
    y = r_s16(object + 14);
    sint32 midpoint_y = (old_y + y) / 2;
    sint32 old_z = r_s16(object + 8);
    z = r_s16(object + 16);
    sint32 midpoint_z = (old_z + z) / 2;
    w_u16(object - 20, midpoint_x);
    w_u16(object - 18, midpoint_y);
    w_u16(object - 16, midpoint_z);
    x = r_s16(object + 12);
    y = r_s16(object + 14);
    old_x = r_s16(object + 4);
    z = r_s16(object + 16);
    old_z = r_s16(object + 8);
    old_y = r_s16(object + 6);
    displacement[0] = x - old_x;
    displacement[2] = z - old_z;
    displacement[1] = y - old_y;
    sint32 length = sub_80013D64((const uint32 *)displacement);
    sint32 radius = r_u16(object + 46);
    sint32 half_length = length / 2;
    w_u32(object - 24, half_length > radius ? half_length : radius);
    if (sub_80013484((const sint16 *)psx_addr(object + 4, 6), (const sint16 *)psx_addr(object + 12, 6), 0, collision_words) == 1)
    {
        uint32 sector = collision_words[6];
        if (sector != 0xFFFFFFFF)
        {
            uint32 damage = r_u16(object + 18);
            sub_80012C20(damage, sector, object + 12);
        }
        return sub_8004A570(object);
    }
    uint32 lifetime = r_u16(object + 10);
    uint32 age = r_u32(object + 28);
    if ((lifetime >> 1) < age && (sub_80039FD4() & 63) == 1)
    {
        sint16 smoke[4];
        uint32 smoke_address = DRAFT_LOCAL_ADDRESS(smoke, sizeof(smoke));
        x = r_s16(object + 12);
        y = r_s16(object + 14);
        z = r_s16(object + 16);
        smoke[0] = (sint16)x;
        smoke[1] = (sint16)(y - 80);
        smoke[2] = (sint16)z;
        sub_800276AC(smoke_address, 2, 128, 0, 0, 0xFFFFFFFE);
    }
    uint32 phase_time = r_u16(object + 34);
    uint32 phase_duration = r_u16(object + 36);
    if (phase_time >= phase_duration)
    {
        uint32 phase = r_u16(object + 32);
        if (phase != 2)
            w_u16(object + 32, phase - 1);
        w_u16(object + 34, 0);
    }
    age = r_u32(object + 28);
    phase_time = r_u16(object + 34);
    uint32 angle = r_u16(object + 40);
    w_u16(object + 34, phase_time + 1);
    uint32 second_angle = r_u16(object + 42);
    w_u16(object + 40, angle + 8);
    lifetime = r_u16(object + 10);
    w_u32(object + 28, age + 1);
    uint32 result = second_angle + 8;
    w_u16(object + 42, result);
    if (lifetime < age)
        return sub_8004A570(object);
    return result;
}

/* Original SCUS_942.49 0x800317D0, complete MIPS and pseudocode reviewed */
uint32 sub_800317D0(uint32 object)
{
    FUNCTION_MARKER(0x800317D0, "SCUS_942.49");
    if (r_u16(object + 110))
    {
        if (r_u8(object + 321) == 1)
            sub_8002DF70(object);
        uint32 age = r_u32(object + 148) + 1;
        uint16 remaining = r_u16(object + 110) - 1;
        w_u16(object + 110, remaining);
        w_u32(object + 148, age);
        return remaining ? age : sub_8004A570(object);
    }
    uint32 radius = r_u16(object + 104);
    uint32 moved = sub_80026F98(object, object, radius, radius);
    sint32 x = r_s16(object + 8);
    sint32 y = r_s16(object + 10);
    sint32 z = r_s16(object + 12);
    w_u32(object + 136, x);
    w_u32(object + 140, y);
    w_u32(object + 144, z);
    if (!moved)
        return sub_8002DEA4(object);
    uint32 forward[3];
    forward[0] = r_s16(object + 120);
    forward[2] = r_s16(object + 132);
    forward[1] = 0;
    SVECTOR steering = {0};
    SVECTOR horizontal = {0};

    VectorNormalSS((SVECTOR *)psx_addr(object + 16, sizeof(SVECTOR)), &steering);
    VectorNormalS((VECTOR *)forward, &horizontal);
    uint32 adjustment[3];

    sub_80013FB4(adjustment, 768, &horizontal.vx);
    steering.vx += adjustment[0];
    steering.vz += adjustment[2];
    steering.vy += adjustment[1];
    VectorNormalSS(&steering, &steering);
    uint32 velocity[3];

    uint32 speed = r_u16(object + 112);
    sub_80013FB4(velocity, speed, &steering.vx);
    w_u16(object + 16, velocity[0]);
    w_u16(object + 18, velocity[1]);
    w_u16(object + 20, velocity[2]);
    uint32 normalized[3];
    VectorNormal((VECTOR *)velocity, (VECTOR *)normalized);
    w_u16(object + 120, normalized[0]);
    w_u16(object + 126, normalized[1]);
    w_u16(object + 132, normalized[2]);
    if (normalized[0] && normalized[2])
    {
        w_u16(object + 122, 0);
        w_u16(object + 116, normalized[2]);
        w_u16(object + 128, 0 - normalized[0]);
    }
    sub_800150FC((MATRIX *)psx_addr(object + 116, 18), 2, 0);
    if (r_u8(object + 321))
        sub_8002DF70(object);
    uint32 age = r_u32(object + 148) + 1;
    uint32 lifetime = r_u32(object + 152);
    w_u32(object + 148, age);
    if (lifetime < age)
    {
        w_u32(object + 68, 0);
        return sub_8002DEA4(object);
    }
    return age;
}

/* Unverified decompiler-derived draft */
uint32 sub_80038F24(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    FUNCTION_MARKER(0x80038F24u, "SCUS_942.49");
    if (*cursor + 40u >= end)
        return 0u;
    SVECTOR direction = {0};
    SVECTOR vertices[4] = {{0}};
    direction.vx = r_s16(view);
    direction.vz = r_s16(view + 4u);
    VectorNormalSS(&direction, &direction);
    sint32 width = r_s16(object + 8u) / 32;
    sint32 offset_x = (direction.vx * width) >> 12;
    sint32 offset_z = (direction.vz * width) >> 12;
    vertices[0].vx = vertices[2].vx = (sint16)(r_u16(object) - offset_x);
    vertices[1].vx = vertices[3].vx = (sint16)(r_u16(object) + offset_x);
    sint32 height = r_s16(object + 10u) / 16;
    vertices[0].vy = vertices[1].vy = (sint16)(r_u16(object + 2u) - height);
    vertices[2].vy = vertices[3].vy = (sint16)r_u16(object + 2u);
    vertices[0].vz = vertices[2].vz = (sint16)(r_u16(object + 4u) - offset_z);
    vertices[1].vz = vertices[3].vz = (sint16)(r_u16(object + 4u) + offset_z);
    uint32 packet = *cursor;
    for (uint32 index = 0; index < 3u; ++index)
    {
        draft_gte_write_data(2u * index, (uint16)vertices[index].vx | ((uint32)(uint16)vertices[index].vy << 16));
        draft_gte_write_data(2u * index + 1u, (uint16)vertices[index].vz);
    }
    draft_gte_command(0x280030u);
    w_u32(packet + 12u, r_u32(object + 20u));
    w_u32(packet + 20u, r_u32(object + 24u));
    w_u32(packet + 8u, draft_gte_read_data(12u));
    w_u32(packet + 16u, draft_gte_read_data(13u));
    w_u32(packet + 24u, draft_gte_read_data(14u));
    sint32 depth = (sint32)draft_gte_read_data(19u);
    draft_gte_write_data(0u, (uint16)vertices[3].vx | ((uint32)(uint16)vertices[3].vy << 16));
    draft_gte_write_data(1u, (uint16)vertices[3].vz);
    draft_gte_command(0x180001u);
    w_u16(packet + 28u, r_u16(object + 28u));
    uint32 result = r_u16(object + 30u);
    w_u16(packet + 36u, result);
    if (depth > 0)
    {
        w_u32(packet + 32u, draft_gte_read_data(14u));
        sint32 bucket_index = (depth >> 2) - 24;
        if (bucket_index < 0)
            bucket_index = 0;
        result = bucket_index < r_s32(0x80089DD0u);
        if (result != 0u)
        {
            uint32 color = r_u32(object + 16u);
            w_u8(packet + 3u, 9u);
            uint32 bucket = ordering_table + 4u * (uint32)bucket_index;
            w_u32(packet + 4u, color);
            w_u8(packet + 7u, 44u);
            result = (r_u32(bucket) & 0xFFFFFFu) | 0x09000000u;
            w_u32(packet, result);
            uint32 link = packet & 0xFFFFFFu;
            packet += 40u;
            w_u32(bucket, link);
        }
    }
    *cursor = packet;
    return result;
}

/* Original SCUS_942.49 0x8002F36C, complete MIPS and pseudocode reviewed */
uint32 sub_8002F36C(uint32 object)
{
    FUNCTION_MARKER(0x8002F36C, "SCUS_942.49");
    uint32 radius = r_u16(0x80089D1C);
    SVECTOR origin = {0};
    origin.vx = r_s16(object - 20);
    origin.vy = r_s16(object - 18);
    origin.vz = r_s16(object - 16);
    for (uint32 ring = 0; ring < 8; ++ring)
    {
        uint32 table = 0x80081E38 + ring * 2048;
        sint32 horizontal_sine = -r_s16(table);
        sint32 horizontal_cosine = r_s32(table) >> 16;
        sint32 angle = 1024;
        for (uint32 sample = 0; sample < 5; ++sample)
        {
            angle -= 409;
            uint32 absolute_angle = angle < 0 ? -angle : angle;
            sint32 cosine = r_s16(0x80081E3A + absolute_angle * 4);
            uint32 product = radius * cosine;
            sint32 scale = (sint32)(product + 2048) >> 12;
            uint32 point = 0x8008A550 + ring * 40 + sample * 8;
            product = (uint32)scale * horizontal_cosine;
            sint32 offset = (sint32)(product + 2048) >> 12;
            w_u16(point, (uint16)origin.vx + offset);
            sint32 vertical_sine = r_s16(0x80081E38 + absolute_angle * 4);
            if (angle >= 0)
                vertical_sine = -vertical_sine;
            product = (uint32)scale * vertical_sine;
            offset = (sint32)(product + 2048) >> 12;
            w_u16(point + 2, origin.vy - offset);
            product = (uint32)scale * horizontal_sine;
            offset = (sint32)(product + 2048) >> 12;
            w_u16(point + 4, (uint16)origin.vz + offset);
        }
    }
    uint32 collision[8];
    for (uint32 ring = 0; ring < 8; ++ring)
    {
        for (uint32 sample = 0; sample < 5; ++sample)
        {
            uint32 point = 0x8008A550 + ring * 40 + sample * 8;
            if (sub_80013484((const sint16 *)&origin.vx, (const sint16 *)psx_addr(point, 6), 0, collision) == 1 && collision[6] != 0xFFFFFFFF)
            {
                uint32 material = r_u16(0x80089D74);
                sub_80012C20(material, collision[6], 0x8008A550 + sample * 40);
            }
        }
    }
    return 0;
}

/* Unverified decompiler-derived draft */
void sub_8003858C(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end)
{
    FUNCTION_MARKER(0x8003858Cu, "SCUS_942.49");
    uint32 packet = *cursor;
    uint32 next = packet + 52u;
    if (next >= end)
        return;
    for (uint32 index = 0; index < 6u; ++index)
        draft_gte_write_data(index, r_u32(object + 4u + 4u * index));
    w_u8(packet + 3u, 12u);
    w_u8(packet + 7u, 60u);
    draft_gte_command(0x280030u);
    uint32 resource_index = r_u8(object + 38u);
    uint32 resource_base = r_u32(0x80089C94u);
    sint32 texture_index = r_s8(resource_base + 32u * resource_index + 6u);
    uint32 texture_base = r_u32(0x80089CB8u);
    uint32 texture = texture_base + 8u * (uint32)texture_index;
    w_u16(packet + 26u, r_u16(texture + 6u));
    w_u16(packet + 14u, r_u16(texture + 2u));
    w_u8(packet + 12u, r_u8(texture));
    w_u8(packet + 13u, r_u8(texture + 1u));
    w_u8(packet + 24u, r_u8(texture + 4u));
    w_u8(packet + 25u, r_u8(texture + 1u));
    w_u8(packet + 36u, r_u8(texture));
    w_u8(packet + 37u, r_u8(texture + 5u));
    w_u8(packet + 48u, r_u8(texture + 4u));
    w_u8(packet + 49u, r_u8(texture + 5u));
    for (uint32 vertex = 0; vertex < 4u; ++vertex)
        for (uint32 component = 0; component < 3u; ++component)
            w_u8(packet + 4u + 12u * vertex + component, r_u8(object + (vertex < 2u ? 36u : 37u)));
    w_u32(packet + 8u, draft_gte_read_data(12u));
    w_u32(packet + 20u, draft_gte_read_data(13u));
    w_u32(packet + 32u, draft_gte_read_data(14u));
    uint32 near_depth = draft_gte_read_data(17u);
    uint32 far_depth = draft_gte_read_data(19u);
    draft_gte_write_data(0u, r_u32(object + 28u));
    draft_gte_write_data(1u, r_u32(object + 32u));
    draft_gte_command(0x180001u);
    sint32 nearest = near_depth < far_depth ? near_depth : far_depth;
    sint32 depth = (nearest - 64) >> 2;
    if (depth <= 0)
        return;
    sint32 limit = r_s32(0x80089DD0u);
    if (depth >= limit)
        depth = limit - 1;
    w_u32(packet + 44u, draft_gte_read_data(14u));
    uint32 slot = ordering_table + 4u * (uint32)depth;
    w_u32(packet, (r_u32(slot) & 0xFFFFFFu) | 0x0C000000u);
    w_u32(slot, packet & 0xFFFFFFu);
    *cursor = next;
}

/* Unverified decompiler-derived draft */
uint32 sub_80044B5C(void)
{
    FUNCTION_MARKER(0x80044B5C, "SCUS_942.49");
    sint32 count = r_s32(0x800D2E90);
    w_u32(0x800D2F3C, 0);
    w_u32(0x800D296C, 0);
    uint32 index = 0;
    uint32 player = 0x800D2E88;
    if (count > 0)
    {
        do
        {
            w_u32(player + 388, 0);
            count = r_s32(0x800D2E90);
            ++index;
            player += 144;
        } while ((sint32)index < count);
    }
    if (r_u32(0x800D2F84))
    {
        count = r_s32(0x800D2E90);
        w_u32(0x800D2F88, 1);
        index = 0;
        player = 0x800D2E88;
        if (count > 0)
        {
            do
            {
                w_u32(player + 392, 0);
                w_u32(player + 396, 0);
                count = r_s32(0x800D2E90);
                ++index;
                player += 144;
            } while ((sint32)index < count);
        }
        w_u32(0x800D2F80, 0);
    }
    else
    {
        uint32 reset = r_u32(0x800D2F60);
        uint32 enabled = 1;
        if (!reset)
        {
            uint32 mode = r_u32(0x800D2F6C);
            enabled = mode && mode != 2;
        }
        w_u32(0x800D2F88, enabled);
        if (r_u32(0x800D2F60) == 1)
        {
            uint32 stage = r_u32(0x800D2E9C) + 1;
            w_u32(0x800D2E9C, stage);
            if (stage >= 8)
                w_u32(0x800D2E9C, 0);
        }
    }
    uint32 mode = r_u32(0x800D2F6C);
    if (mode == 1 || (!mode && r_u32(0x800D2F84)))
    {
        uint32 selected = 0;
        count = r_s32(0x800D2E94);
        if (count > 0)
        {
            for (;;)
            {
                uint32 candidate = sub_80044AE0();
                uint32 total = r_u32(0x800D2E90) + selected;
                uint32 duplicate = 0;
                for (index = 0; (sint32)index < (sint32)total; ++index)
                    if (candidate == r_u32(0x800D2EA0 + index * 4))
                        duplicate = 1;
                if (duplicate)
                    continue;
                total = r_u32(0x800D2E90) + selected;
                w_u32(0x800D2EA0 + total * 4, candidate);
                count = r_s32(0x800D2E94);
                ++selected;
                if ((sint32)selected >= count)
                    break;
            }
        }
    }
    w_u32(0x800D2F84, 0);
    w_u32(0x800D2F70, 0xFFFFFFFF);
    w_u32(0x800D2F74, 0);
    w_u32(0x800D2F78, 0);
    w_u32(0x800D2F7C, 0);
    return 0x800D2E88;
}

/* Unverified decompiler-derived draft */
uint32 sub_80043974(uint32 event, uint32 report)
{
    FUNCTION_MARKER(0x80043974, "SCUS_942.49");
    uint8 code = event;
    uint32 callback;
    uint32 index;
    uint32 track;
    /* events 1 and 4 require a readable report through byte 4 */
    if (code != 1 && code != 4)
    {
        callback = r_u32(0x80089E14);
        if (callback)
            draft_indirect(callback, 1, r_u32(0x800D2724));
        uint32 result;
        do
            result = sub_800438F4(r_u32(0x80089E08));
        while (result);
        return result;
    }
    /* native WAV completion has no position report */
    if (code == CdlDataEnd && !report)
        goto track_finished;
    if (r_u32(0x80089E18))
    {
        CdControl(CdlDemute, NULL, NULL);
        w_u32(0x80089E18, 0);
    }
    if (r_u8(report + 4) & 128)
    {
        index = r_u32(0x800D2724);
        track = r_u32(0x800D2708 + index * 12);
    }
    else
    {
        CdlLOC position;
        uint32 packed_track = r_u8(report + 1);
        position.minute = r_u8(report + 3);
        position.second = r_u8(report + 4);
        position.sector = 0;
        track = 10 * (packed_track >> 4) + (packed_track & 15);
        w_u32(0x80089E10, CdPosToInt(&position));
    }
    index = r_u32(0x800D2724);
    uint32 expected = r_u32(0x800D2708 + index * 12);
    if (track == expected || track == expected - 1)
    {
        sint32 current = r_s32(0x80089E10);
        sint32 end = r_s32(0x80089E0C);
        if (end >= current)
        {
            sint32 start = r_s32(0x80089E08);
            if (current >= start)
                return 0x800D0000;
        }
    }
track_finished:
    index = r_u32(0x800D2724);
    uint32 count = r_u32(0x800D2720);
    ++index;
    w_u32(0x800D2724, index);
    if ((sint32)index >= (sint32)count)
        w_u32(0x800D2724, count - 1);
    index = r_u32(0x800D2724);
    sint32 start = CdPosToInt((CdlLOC *)psx_addr(0x800D270C + index * 12, sizeof(CdlLOC)));
    index = r_u32(0x800D2724);
    w_u32(0x80089E08, start);
    sint32 end = CdPosToInt((CdlLOC *)psx_addr(0x800D2710 + index * 12, sizeof(CdlLOC)));
    start = r_s32(0x80089E08);
    callback = r_u32(0x80089E14);
    w_u32(0x80089E0C, end);
    w_u32(0x80089E10, start);
    if (callback)
        draft_indirect(callback, 1, r_u32(0x800D2724));
    return sub_800438F4(r_u32(0x80089E08));
}

/* Unverified decompiler-derived draft */
uint32 sub_80030AFC(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    uint32 matrix_words[8];
    SVECTOR vertices[4] = {{-70, 0, -400, 0}, {70, 0, -400, 0}, {-70, 0, 0, 0}, {70, 0, 0, 0}};
    uint32 geometry, texture, texture_table, billboard_texture, result, matrix;
    sint16 width, height;
    uint8 frame;
    FUNCTION_MARKER(0x80030AFC, "SCUS_942.49");
    if (r_u8(object + 321) == 1)
        sub_8002E2D4(object, ordering_table, cursor, end);
    result = r_u16(object + 110);
    if (result != 0)
        return result;
    geometry = r_u32(0x80089D14);
    width = r_s16(geometry + 74);
    height = r_s16(geometry + 76);
    billboard_texture = r_u32(geometry + 80);
    sub_8002A190(object + 8, width, height, 0x80808080, billboard_texture, ordering_table, cursor, 1, end);
    sub_8005B8D4();
    matrix = DRAFT_LOCAL_ADDRESS(matrix_words, sizeof(matrix_words));
    sub_8005B614(view, object + 116, matrix);
    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    frame = r_u8(object + 329);
    texture_table = r_u32(object + 340);
    texture = r_u32(texture_table + 4 * frame + 8);
    sub_8002A72C(vertices, 0x808080, texture, ordering_table, cursor, 1, end, 64);
    vertices[3].vx = 0;
    vertices[2].vx = 0;
    vertices[1].vx = 0;
    vertices[0].vx = 0;
    vertices[2].vy = 70;
    vertices[0].vy = 70;
    vertices[3].vy = -70;
    vertices[1].vy = -70;
    sub_8002A72C(vertices, 0x808080, texture, ordering_table, cursor, 1, end, 0);
    sub_8005B978();
    result = r_u8(object + 335);
    if (result != 0)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

/* Unverified decompiler-derived draft */
/* Original SCUS_942.49 0x8002E6CC, complete MIPS and pseudocode reviewed */
uint32 sub_8002E6CC(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end)
{
    FUNCTION_MARKER(0x8002E6CC, "SCUS_942.49");
    uint32 kind = r_u8(object + 326);
    SVECTOR corners[4] = {0};
    corners[0].vx = -r_u8(0x8008A9E0 + kind) / 2;
    corners[2].vx = -r_u8(0x8008A808 + kind) / 2;
    corners[1].vx = r_u8(0x8008A9E0 + kind) / 2;
    corners[3].vx = r_u8(0x8008A808 + kind) / 2;
    sint32 back = -r_u16(0x8008A9F8 + kind * 2) / 2;
    corners[1].vz = back;
    corners[0].vz = back;
    uint32 front = r_u16(0x8008A9F8 + kind * 2) / 2;
    corners[3].vz = front;
    corners[2].vz = front;
    SVECTOR transformed[4] = {0};
    uint32 corners_address = draft_local_address(corners, sizeof(corners));
    uint32 transformed_address = draft_local_address(transformed, sizeof(transformed));
    sub_8005B8D4();
    for (uint32 vertex = 0; vertex < 4; ++vertex)
    {
        sub_8005BB84(object + 116, corners_address + vertex * 8, transformed_address + vertex * 8);
        sint32 rotated_y = transformed[vertex].vy;
        sint32 rotated_x = transformed[vertex].vx;
        sint32 rotated_z = transformed[vertex].vz;
        sint32 position_x = r_s16(object + 8);
        sint32 position_z = r_s16(object + 12);
        sint16 z = rotated_z + position_z;
        sint32 position_y = r_s16(object + 10);
        sint16 x = rotated_x + position_x;
        sint16 y = rotated_y + position_y;
        transformed[vertex].vx = x;
        transformed[vertex].vz = z;
        transformed[vertex].vy = y;
        transformed[vertex].vy = sub_80013420(x, y, z);
    }
    sub_8005B978();
    return sub_8002ADAC(transformed_address, 0x101010, ordering_table, cursor, 4, end, 96);
}

/* Unverified decompiler-derived draft */
uint32 sub_8004B1AC(uint32 vehicle, uint32 source)
{
    FUNCTION_MARKER(0x8004B1AC, "SCUS_942.49");
    uint32 owner = r_u32(source + 48);
    if (owner == vehicle || !sub_80028A88(source + 52, vehicle))
        return 0;

    sint32 vehicle_y = r_s16(vehicle - 18);
    sint32 vehicle_z = r_s16(vehicle - 16);
    sint32 vehicle_x = r_s16(vehicle - 20);
    sint32 source_x = r_s16(source - 20);
    sint32 source_y = r_s16(source - 18);
    sint32 source_z = r_s16(source - 16);
    VECTOR difference = {0};
    difference.vx = source_x - vehicle_x;
    difference.vy = source_y - vehicle_y;
    difference.vz = source_z - vehicle_z;
    uint32 distance = sub_80013D64((const uint32 *)&difference.vx);
    uint32 delta = 1 - distance;
    uint32 negative = (sint32)delta >> 31;
    uint32 denominator = 1 - (delta & negative);
    uint32 magnitude;
    if (sub_80048078(12))
        magnitude = (7936 / (sint32)denominator + 256) << 2;
    else
        magnitude = 7936 / (sint32)denominator + 256;
    if (r_s8(vehicle + 0xD00) != 1 && r_s8(owner + 0xD00) == 2)
        magnitude -= magnitude / 4;

    SVECTOR normal;
    sint16 perpendicular[3];
    uint32 forward_force[3];
    uint32 side_force[3];

    VectorNormalS(&difference, &normal);
    sub_80013F78(forward_force, magnitude, &normal.vx);
    perpendicular[0] = -normal.vz;
    perpendicular[2] = normal.vx;
    perpendicular[1] = normal.vy;
    sub_80013F78(side_force, magnitude / 4, perpendicular);
    forward_force[0] += side_force[0];
    forward_force[2] += side_force[2];
    forward_force[1] += side_force[1];
    sub_80033D4C(vehicle, forward_force);
    return 1;
}

/* Original SCUS_942.49 0x800274E0, complete MIPS and pseudocode reviewed */
uint32 sub_800274E0(uint32 position, uint32 kind, uint32 scale, uint32 color, uint32 count, uint32 size, uint32 material, uint32 axis, uint32 sound)
{
    FUNCTION_MARKER(0x800274E0, "SCUS_942.49");
    const uint16 *point = (const uint16 *)psx_addr(position, 6);
    EFFECT_DESCRIPTOR descriptor = {0};
    uint32 descriptor_address = draft_local_address(&descriptor, sizeof(descriptor));
    descriptor.kind = 6;
    descriptor.flags = 0;
    descriptor.scale = scale;
    descriptor.x = point[0];
    descriptor.y = point[1];
    uint32 initial_z = point[2];
    descriptor.lifetime = 20;
    descriptor.material = 3;
    uint32 triple = (scale << 1) + scale;
    sint32 height = (sint32)(triple + (triple >> 31)) >> 1;
    descriptor.height = height;
    descriptor.sound = color;
    descriptor.radius = scale;
    descriptor.appearance = 1;
    descriptor.z = initial_z;
    uint32 angle = 0;
    uint32 radius = 0;
    uint32 negative_table = 0x80081E38;
    uint32 positive_table = negative_table;
    for (sint32 index = 0; index < (sint32)count; ++index)
    {
        sub_8004A294(6, descriptor_address);
        uint32 sign = (sint32)angle >> 31;
        uint32 magnitude = (angle ^ sign) - sign;
        sint32 x_basis = r_s16(0x80081E3A + (magnitude << 2));
        uint32 x_product = x_basis * radius;
        uint32 base_x = point[0];
        sint32 offset_x = (sint32)(x_product + 2048) >> 12;
        descriptor.x = base_x + offset_x;
        sint32 base_z = (sint16)point[2];
        sint32 z_basis;
        if ((sint32)angle < 0)
            z_basis = r_s16(negative_table);
        else
            z_basis = -r_s16(positive_table);
        uint32 z_product = z_basis * radius;
        sint32 offset_z = (sint32)(z_product + 2048) >> 12;
        uint32 relocated_z = base_z;
        relocated_z += offset_z;
        descriptor.z = relocated_z;
        negative_table -= 4096;
        positive_table += 4096;
        angle += 1024;
        radius += 200;
    }
    sint16 final_position[3];
    sint32 x = (sint16)point[0];
    sint32 y = (sint16)point[1];
    sint32 z = (sint16)point[2];
    final_position[0] = x;
    final_position[1] = y;
    final_position[2] = z;
    uint32 final_address = draft_local_address(final_position, sizeof(final_position));
    return sub_8004A294(4, kind, final_address, axis, size, material, sound, 12);
}

/* Apply static or sliding friction along the contact plane */
uint32 sub_800203D8(uint32 particle, uint32 normal, uint32 impulse, uint32 static_friction, uint32 sliding_friction)
{
    FUNCTION_MARKER(0x800203D8, "SCUS_942.49");
    VECTOR velocity = {0};
    VECTOR force = {0};
    SVECTOR tangent = {0};
    sub_800155A4((const uint32 *)psx_addr(particle + 32, 12), (const uint16 *)psx_addr(normal, 6), (uint32 *)&velocity.vx);
    sub_800155A4((const uint32 *)psx_addr(particle + 44, 12), (const uint16 *)psx_addr(normal, 6), (uint32 *)&force.vx);
    uint32 speed = sub_80013D08((const uint32 *)&velocity.vx);
    w_u32(particle + 96, speed);
    if (velocity.vx || velocity.vy || velocity.vz)
    {
        sint32 inverse_mass = r_s32(particle + 104);
        sub_8001498C((uint32 *)&velocity.vx, (const uint32 *)&force.vx, inverse_mass, 18);
        sint32 next_speed = sub_80013D08((const uint32 *)&velocity.vx);
        uint32 friction_impulse = sliding_friction * impulse;
        sint32 mass_scale = r_s32(particle + 104);
        sint32 signed_impulse = friction_impulse;
        sint32 threshold = sub_80015684(signed_impulse, mass_scale, 18);
        if (threshold >= next_speed)
        {
            uint32 mass = r_u32(particle + 108);
            sint32 scale = 0 - mass;
            return sub_8001498C((uint32 *)psx_addr(particle + 44, 12), (const uint32 *)&velocity.vx, scale, 12);
        }
        sub_800146A4((const uint32 *)&velocity.vx, (uint16 *)&tangent.vx);
        sint32 scale = 0 - friction_impulse;
        return sub_800148DC((uint32 *)psx_addr(particle + 44, 12), (const uint16 *)&tangent.vx, scale, 12);
    }
    sint32 force_length = sub_80013D08((const uint32 *)&force.vx);
    sint32 static_limit = static_friction * impulse;
    if (static_limit >= force_length)
    {
        uint32 x = r_u32(particle + 44);
        uint32 y = r_u32(particle + 48);
        uint32 z = r_u32(particle + 52);
        uint32 result = force.vz;
        w_u32(particle + 44, x - force.vx);
        w_u32(particle + 48, y - force.vy);
        w_u32(particle + 52, z - result);
        return result;
    }
    uint32 friction_impulse = (0 - sliding_friction) * impulse;
    sub_800146A4((const uint32 *)&force.vx, (uint16 *)&tangent.vx);
    sint32 scale = friction_impulse;
    return sub_800148DC((uint32 *)psx_addr(particle + 44, 12), (const uint16 *)&tangent.vx, scale, 12);
}

/* Original SCUS_942.49 0x80015FB8, complete MIPS and pseudocode reviewed */
uint32 sub_80015FB8(uint32 edge, const uint32 *query)
{
    FUNCTION_MARKER(0x80015FB8, "SCUS_942.49");
    uint32 first_index = r_u16(edge + 4);
    uint32 model = query[0];
    sint32 origin_x = (sint16)query[1];
    sint32 end_x = (sint16)query[2];
    sint32 delta_x = end_x - origin_x;
    uint32 vertices = r_u32(model + 28);
    uint32 second_index = r_u16(edge + 6);
    sint32 first_x = r_s16(vertices + first_index * 4);
    sint32 second_x = r_s16(vertices + second_index * 4);
    sint32 minimum = delta_x > 0 ? origin_x : end_x;
    sint32 maximum = delta_x > 0 ? end_x : origin_x;
    sint32 edge_delta_x = second_x - first_x;
    if (edge_delta_x > 0)
    {
        if (maximum < first_x || second_x < minimum)
            return 0;
    }
    else if (maximum < second_x || first_x < minimum)
        return 0;

    first_index = r_u16(edge + 4);
    model = query[0];
    sint32 origin_y = (sint16)(query[1] >> 16);
    sint32 end_y = (sint16)(query[2] >> 16);
    sint32 delta_y = end_y - origin_y;
    vertices = r_u32(model + 28);
    second_index = r_u16(edge + 6);
    sint32 first_y = r_s16(vertices + first_index * 4 + 2);
    sint32 second_y = r_s16(vertices + second_index * 4 + 2);
    minimum = delta_y > 0 ? origin_y : end_y;
    maximum = delta_y > 0 ? end_y : origin_y;
    sint32 edge_delta_y = second_y - first_y;
    if (edge_delta_y > 0)
    {
        if (maximum < first_y || second_y < minimum)
            return 0;
    }
    else if (maximum < second_y || first_y < minimum)
        return 0;

    xport_gte_write_control(0, delta_x);
    xport_gte_write_control(2, edge_delta_x);
    xport_gte_write_control(4, origin_x - first_x);
    xport_gte_write_data(9, delta_y);
    xport_gte_write_data(10, edge_delta_y);
    xport_gte_write_data(11, origin_y - first_y);
    xport_gte_execute(0x170000C);
    uint32 second_parameter = 0 - xport_gte_read_data(26);
    sint32 denominator = xport_gte_read_data(27);
    sint32 numerator = xport_gte_read_data(25);
    if (denominator < 0 || (sint32)second_parameter < 0 || denominator < (sint32)second_parameter)
        return 0;
    if (numerator < 0 || denominator < numerator || denominator == 0)
        return 0;
    uint32 output = query[5];
    if (output)
    {
        sint32 scale_x = (sint32)query[3];
        uint32 product = (sint64)numerator * scale_x;
        sint32 quotient = (sint32)product / denominator;
        w_u16(output, (uint32)origin_x + quotient);
        sint32 scale_y = (sint32)query[4];
        product = (sint64)numerator * scale_y;
        quotient = (sint32)product / denominator;
        output = query[5];
        w_u16(output + 2, (uint32)origin_y + quotient);
    }
    return 1;
}

/* Unverified decompiler-derived draft */
uint32 sub_80046694(uint32 frame)
{
    FUNCTION_MARKER(0x80046694, "SCUS_942.49");
    if (sub_800474AC() && r_u32(0x800D2E8C) && r_u32(0x800D2F28))
    {
        uint32 first[3];
        uint32 second[3];
        first[0] = r_u32(0x800883B0);
        first[1] = r_u32(0x800883B4);
        first[2] = r_u32(0x800883B8);
        second[0] = r_u32(0x800883CC);
        second[1] = r_u32(0x800883D0);
        second[2] = r_u32(0x800883D4);
        uint32 *lines = r_u32(0x800D2F28) == 1 ? first : second;
        sub_80045CD0(frame, 0x8007F11C, draft_local_address(lines, 3 * sizeof(*lines)), 3);
        uint32 packet = frame + 0x20BD0;
        uint32 tag = r_u32(packet);
        uint32 head = r_u32(frame + 88);
        w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(frame + 88);
        uint32 linked = (head & 0xFF000000) | (packet & 0xFFFFFF);
        w_u32(frame + 88, linked);
        packet = frame + 0x20BE0;
        tag = r_u32(packet);
        w_u32(packet, (tag & 0xFF000000) | (linked & 0xFFFFFF));
        head = r_u32(frame + 88);
        linked = (head & 0xFF000000) | (packet & 0xFFFFFF);
        w_u32(frame + 88, linked);
        packet = frame + 0x20BF0;
        tag = r_u32(packet);
        w_u32(packet, (tag & 0xFF000000) | (linked & 0xFFFFFF));
        head = r_u32(frame + 88);
        linked = (head & 0xFF000000) | (packet & 0xFFFFFF);
        w_u32(frame + 88, linked);
        return linked;
    }
    uint32 selection = r_u32(0x800D2F2C);
    if (!selection)
        return sub_80045CF4(frame);
    if (selection == 1)
        return sub_800460C8(frame);
    return 1;
}
