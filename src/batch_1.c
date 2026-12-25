#include "batch.h"

void sub_80010000(uint32 list, uint32 *ordering_entry, uint32 **packet_cursor, uint32 *packet_end, uint32 model, uint32 part)
{
    FUNCTION_MARKER(0x80010000, "SCUS_942.49");
    uint32 *packet = *packet_cursor;
    uint32 part_table = model + part * 4;
    uint32 geometry = r_u32(part_table);
    uint32 required = r_u32(geometry + 4) * 40;
    if (required < (uint32)(packet_end - packet) * 4)
    {
        uint32 faces = r_u32(part_table + 12);
        uint32 vertices = r_u32(part_table + 24);
        uint32 node_base = geometry + 36;
        uint32 tint = r_u32(model + 56);
        uint32 stride = r_u32(model + 52) << 3;
        uint32 loaded_matrix = 0;
        sint32 nodes = r_s8(list);
        while (nodes-- > 0)
        {
            uint32 node = node_base + (uint32)r_s8(++list) * 24;
            /* The consecutive branch delay slots leave 0x96 for every nonnegative selector */
            uint32 matrix = r_s8(node + 23) < 0 ? 0x1F800078 : 0x1F800096;
            if (matrix != loaded_matrix)
            {
                loaded_matrix = matrix;
                for (uint32 index = 0; index < 5; ++index)
                {
                    xport_gte_write_control(index, r_u32(matrix + index * 4));
                }
                for (uint32 index = 0; index < 3; ++index)
                {
                    xport_gte_write_control(index + 5, r_u32(matrix + 18 + index * 4));
                }
            }
            uint32 entry = node + stride;
            uint32 vertex_info = r_u32(entry + 4);
            uint32 vertex = vertices + (vertex_info & 0xFFFF) * 8;
            sint32 remaining = vertex_info >> 16;
            if (!remaining)
                continue;
            uint32 screen = 0x1F8000D2;
            do
            {
                for (uint32 index = 0; index < 6; ++index)
                {
                    xport_gte_write_data(index, r_u32(vertex + index * 4));
                }
                remaining -= 3;
                xport_gte_execute(0x4A280030);
                vertex += 24;
                for (uint32 index = 0; index < 3; ++index)
                {
                    w_u32(screen + index * 4, xport_gte_read_data(12 + index));
                }
                screen += 12;
            } while (remaining > 0);
            uint32 face_info = r_u32(entry);
            uint32 face = faces + (face_info & 0xFFFF) * 20;
            sint32 face_count = face_info >> 16;
            while (face_count-- > 0)
            {
                uint32 color_code = r_u32(face);
                uint32 indices = r_u32(face + 16);
                uint32 flags = color_code >> 24;
                uint32 point_address[3], points[3];
                for (uint32 index = 0; index < 3; ++index)
                {
                    point_address[index] = 0x1F8000D2 + ((indices >> (index * 8)) & 255) * 4;
                }
                if (!(flags & 128))
                {
                    for (uint32 index = 0; index < 3; ++index)
                    {
                        xport_gte_write_data(12 + index, r_u32(point_address[index]));
                    }
                    points[0] = r_u32(point_address[0]);
                    points[1] = r_u32(point_address[1]);
                    xport_gte_execute(0x4B400006);
                    sint32 area = (sint32)xport_gte_read_data(24);
                    points[2] = r_u32(point_address[2]);
                    if (area <= 0)
                    {
                        face += 20;
                        continue;
                    }
                }
                else
                    for (uint32 index = 0; index < 3; ++index)
                    {
                        points[index] = r_u32(point_address[index]);
                    }
                uint32 bytes, fourth = 0;
                if ((flags & 127) != 36)
                    fourth = r_u32(0x1F8000D2 + (indices >> 24) * 4);
                packet[2] = points[0];
                packet[4] = points[1];
                packet[6] = points[2];
                if ((flags & 127) == 36)
                {
                    uint32 uv0 = r_u32(face + 4), uv1 = r_u32(face + 8);
                    uint16 uv2 = r_u16(face + 12);
                    packet[3] = uv0;
                    packet[5] = uv1;
                    packet[7] = (packet[7] & 0xFFFF0000u) | (uint16)uv2;
                    packet[1] = (color_code & 0x7FFFFFFF) | tint;
                    setlen(packet, 7);
                    bytes = 32;
                }
                else
                {
                    packet[8] = fourth;
                    uint32 uv0 = r_u32(face + 4), uv1 = r_u32(face + 8);
                    uint16 uv2 = r_u16(face + 12), uv3 = r_u16(face + 14);
                    packet[3] = uv0;
                    packet[5] = uv1;
                    packet[7] = (packet[7] & 0xFFFF0000u) | (uint16)uv2;
                    packet[9] = (packet[9] & 0xFFFF0000u) | (uint16)uv3;
                    packet[1] = (color_code & 0x7FFFFFFF) | tint;
                    setlen(packet, 9);
                    bytes = 40;
                }
                AddPrim(ordering_entry, packet);
                packet += bytes / 4;
                face += 20;
            }
        }
    }
    *packet_cursor = packet;
}

void sub_800103A4(uint32 list, uint32 *ordering_entry, uint32 **packet_cursor, uint32 *packet_end, uint32 model, uint32 part)
{
    FUNCTION_MARKER(0x800103A4, "SCUS_942.49");
    uint32 *packet = *packet_cursor;
    uint32 part_table = model + part * 4;
    uint32 geometry = r_u32(part_table);
    uint32 required = r_u32(geometry + 4) * 76 + 12;
    if (required < (uint32)(packet_end - packet) * 4)
    {
        uint32 faces = r_u32(part_table + 12);
        uint32 vertices = r_u32(part_table + 24);
        uint32 node_base = geometry + 36;
        uint32 tint = r_u32(model + 56);
        uint32 difference = tint - 127;
        tint = (difference & (uint32)((sint32)difference >> 31)) + 127;
        uint32 stride = r_u32(model + 52) << 3;
        uint32 loaded_matrix = 0;
        sint32 nodes = r_s8(list);
        while (nodes-- > 0)
        {
            uint32 node = node_base + (uint32)r_s8(++list) * 24;
            /* The consecutive branch delay slots leave 0x96 for every nonnegative selector */
            uint32 matrix = r_s8(node + 23) < 0 ? 0x1F800078 : 0x1F800096;
            if (matrix != loaded_matrix)
            {
                loaded_matrix = matrix;
                for (uint32 index = 0; index < 5; ++index)
                {
                    xport_gte_write_control(index, r_u32(matrix + index * 4));
                }
                for (uint32 index = 0; index < 3; ++index)
                {
                    xport_gte_write_control(index + 5, r_u32(matrix + 18 + index * 4));
                }
            }
            uint32 entry = node + stride;
            uint32 vertex_info = r_u32(entry + 4);
            uint32 vertex = vertices + (vertex_info & 0xFFFF) * 8;
            sint32 remaining = vertex_info >> 16;
            if (!remaining)
                continue;
            uint32 screen = 0x1F8000D2;
            do
            {
                for (uint32 index = 0; index < 6; ++index)
                {
                    xport_gte_write_data(index, r_u32(vertex + index * 4));
                }
                remaining -= 3;
                xport_gte_execute(0x4A280030);
                vertex += 24;
                for (uint32 index = 0; index < 3; ++index)
                {
                    w_u32(screen + index * 4, xport_gte_read_data(12 + index));
                }
                screen += 12;
            } while (remaining > 0);
            uint32 face_info = r_u32(entry);
            uint32 face = faces + (face_info & 0xFFFF) * 20;
            sint32 face_count = face_info >> 16;
            while (face_count-- > 0)
            {
                uint32 color_code = r_u32(face);
                uint32 indices = r_u32(face + 16);
                uint32 flags = color_code >> 24;
                uint32 point_address[3], points[3];
                for (uint32 index = 0; index < 3; ++index)
                {
                    point_address[index] = 0x1F8000D2 + ((indices >> (index * 8)) & 255) * 4;
                }
                if (!(flags & 128))
                {
                    for (uint32 index = 0; index < 3; ++index)
                    {
                        xport_gte_write_data(12 + index, r_u32(point_address[index]));
                    }
                    points[0] = r_u32(point_address[0]);
                    points[1] = r_u32(point_address[1]);
                    xport_gte_execute(0x4B400006);
                    sint32 area = (sint32)xport_gte_read_data(24);
                    points[2] = r_u32(point_address[2]);
                    if (area <= 0)
                    {
                        face += 20;
                        continue;
                    }
                }
                else
                    for (uint32 index = 0; index < 3; ++index)
                    {
                        points[index] = r_u32(point_address[index]);
                    }
                uint32 bytes, fourth = 0;
                if ((flags & 127) != 36)
                    fourth = r_u32(0x1F8000D2 + (indices >> 24) * 4);
                packet[2] = points[0];
                packet[4] = points[1];
                packet[6] = points[2];
                if ((flags & 127) == 36)
                {
                    uint32 uv0 = r_u32(face + 4), uv1 = r_u32(face + 8);
                    uint16 uv2 = r_u16(face + 12);
                    packet[3] = uv0;
                    packet[5] = uv1;
                    packet[7] = (packet[7] & 0xFFFF0000u) | (uint16)uv2;
                    packet[1] = (color_code & 0x7FFFFFFF) | tint;
                    setlen(packet, 7);
                    bytes = 32;
                }
                else
                {
                    packet[8] = fourth;
                    uint32 uv0 = r_u32(face + 4), uv1 = r_u32(face + 8);
                    uint16 uv2 = r_u16(face + 12), uv3 = r_u16(face + 14);
                    packet[3] = uv0;
                    packet[5] = uv1;
                    packet[7] = (packet[7] & 0xFFFF0000u) | (uint16)uv2;
                    packet[9] = (packet[9] & 0xFFFF0000u) | (uint16)uv3;
                    packet[1] = (color_code & 0x7FFFFFFF) | tint;
                    setlen(packet, 9);
                    bytes = 40;
                }
                AddPrim(ordering_entry, packet);
                packet += bytes / 4;
                face += 20;
            }
        }
    }
    *packet_cursor = packet;
}

void sub_80010764(uint32 list, uint32 *ordering_entry, uint32 **packet_cursor, uint32 *packet_end, uint32 model, uint32 part)
{
    FUNCTION_MARKER(0x80010764, "SCUS_942.49");
    uint32 *packet = *packet_cursor;
    uint32 part_table = model + part * 4;
    uint32 geometry = r_u32(part_table);
    uint32 required = r_u32(geometry + 4) * 36 + 12;
    if (required < (uint32)(packet_end - packet) * 4)
    {
        uint32 faces = r_u32(part_table + 12);
        uint32 vertices = r_u32(part_table + 24);
        uint32 node_base = geometry + 36;
        uint32 tint = r_u32(model + 56);
        uint32 difference = tint - 127;
        tint = (difference & (uint32)((sint32)difference >> 31)) + 127;
        uint32 stride = r_u32(model + 52) << 3;
        uint32 loaded_matrix = 0;
        sint32 nodes = r_s8(list);
        while (nodes-- > 0)
        {
            uint32 node = node_base + (uint32)r_s8(++list) * 24;
            /* The consecutive branch delay slots leave 0x96 for every nonnegative selector */
            uint32 matrix = r_s8(node + 23) < 0 ? 0x1F800078 : 0x1F800096;
            if (matrix != loaded_matrix)
            {
                loaded_matrix = matrix;
                for (uint32 index = 0; index < 5; ++index)
                {
                    xport_gte_write_control(index, r_u32(matrix + index * 4));
                }
                for (uint32 index = 0; index < 3; ++index)
                {
                    xport_gte_write_control(index + 5, r_u32(matrix + 18 + index * 4));
                }
            }
            uint32 entry = node + stride;
            uint32 vertex_info = r_u32(entry + 4);
            uint32 vertex = vertices + (vertex_info & 0xFFFF) * 8;
            sint32 remaining = vertex_info >> 16;
            if (!remaining)
                continue;
            uint32 screen = 0x1F8000D2;
            do
            {
                for (uint32 index = 0; index < 6; ++index)
                {
                    xport_gte_write_data(index, r_u32(vertex + index * 4));
                }
                remaining -= 3;
                xport_gte_execute(0x4A280030);
                vertex += 24;
                for (uint32 index = 0; index < 3; ++index)
                {
                    w_u32(screen + index * 4, xport_gte_read_data(12 + index));
                }
                screen += 12;
            } while (remaining > 0);
            uint32 face_info = r_u32(entry);
            uint32 face = faces + (face_info & 0xFFFF) * 20;
            sint32 face_count = face_info >> 16;
            while (face_count-- > 0)
            {
                uint32 color_code = r_u32(face);
                uint32 indices = r_u32(face + 16);
                uint32 flags = color_code >> 24;
                uint32 point_address[3], points[3];
                for (uint32 index = 0; index < 3; ++index)
                {
                    point_address[index] = 0x1F8000D2 + ((indices >> (index * 8)) & 255) * 4;
                }
                if (!(flags & 128))
                {
                    for (uint32 index = 0; index < 3; ++index)
                    {
                        xport_gte_write_data(12 + index, r_u32(point_address[index]));
                    }
                    points[0] = r_u32(point_address[0]);
                    points[1] = r_u32(point_address[1]);
                    xport_gte_execute(0x4B400006);
                    sint32 area = (sint32)xport_gte_read_data(24);
                    points[2] = r_u32(point_address[2]);
                    if (area <= 0)
                    {
                        face += 20;
                        continue;
                    }
                }
                else
                    for (uint32 index = 0; index < 3; ++index)
                    {
                        points[index] = r_u32(point_address[index]);
                    }
                uint32 bytes, fourth = 0;
                if ((flags & 127) != 36)
                    fourth = r_u32(0x1F8000D2 + (indices >> 24) * 4);
                packet[2] = points[0];
                packet[4] = points[1];
                packet[6] = points[2];
                if ((flags & 127) == 36)
                {
                    uint32 uv0 = r_u32(face + 4), uv1 = r_u32(face + 8);
                    uint16 uv2 = r_u16(face + 12);
                    packet[3] = uv0;
                    packet[5] = uv1;
                    packet[7] = (packet[7] & 0xFFFF0000u) | (uint16)uv2;
                    packet[1] = (color_code & 0x7FFFFFFF) | tint;
                    setlen(packet, 7);
                    bytes = 32;
                }
                else
                {
                    packet[8] = fourth;
                    uint32 uv0 = r_u32(face + 4), uv1 = r_u32(face + 8);
                    uint16 uv2 = r_u16(face + 12), uv3 = r_u16(face + 14);
                    packet[3] = uv0;
                    packet[5] = uv1;
                    packet[7] = (packet[7] & 0xFFFF0000u) | (uint16)uv2;
                    packet[9] = (packet[9] & 0xFFFF0000u) | (uint16)uv3;
                    packet[1] = (color_code & 0x7FFFFFFF) | tint;
                    setlen(packet, 9);
                    bytes = 40;
                }
                AddPrim(ordering_entry, packet);
                packet += bytes / 4;
                face += 20;
            }
        }
    }
    *packet_cursor = packet;
}

uint32 world_set_stage_visibility(const WORLD_SECTOR *sector, uint32 group, uint8 visible)
{
    FUNCTION_MARKER(0x80012A20, "SCUS_942.49");
    if (group >= sector->stage_count)
        draft_unimplemented("Invalid sector visibility stage");
    const SECTOR_STAGE *stage = &sector->stages[group];
    if (!stage->face_count)
        return 0;
    for (uint32 i = 0; i < stage->face_count; ++i)
    {
        WORLD_FACE *face = terrain.sector_faces[stage->first_face + i];
        face->visible = visible;
    }
    return group * 9;
}

uint32 world_set_sector_collision(const WORLD_SECTOR *sector, uint16 value)
{
    FUNCTION_MARKER(0x80012AC8, "SCUS_942.49");
    const SECTOR_STAGE *stage = &sector->stages[sector->current];
    if (!stage->collision_count)
        return 0;
    for (uint32 i = 0; i < stage->collision_count; ++i)
    {
        terrain.polygons[stage->first_collision + i].edges[0].pad = (sint16)value;
    }
    return sector->current * 8;
}

uint32 sub_80013C84(const uint32 *vector)
{
    FUNCTION_MARKER(0x80013C84, "SCUS_942.49");
    sint32 x = (sint32)vector[0];
    sint32 y = (sint32)vector[1];
    sint32 z = (sint32)vector[2];
    uint64 sum = (uint64)((sint64)x * x) + (uint64)((sint64)y * y) + (uint64)((sint64)z * z);
    uint32 rounded = (uint32)(sum >> 12) + ((uint32)(sum >> 11) & 1);
    return sub_80013BA0(rounded);
}

sint16 *sub_80013FF0(sint16 *output, uint32 scale, const sint16 *input)
{
    FUNCTION_MARKER(0x80013FF0, "SCUS_942.49");
    sint16 x = input[0], y = input[1], z = input[2];
    xport_gte_write_data(8, scale);
    xport_gte_write_data(9, x);
    xport_gte_write_data(10, y);
    xport_gte_write_data(11, z);
    xport_gte_execute(0x4B98003D);
    uint32 mx = xport_gte_read_data(25), my = xport_gte_read_data(26), mz = xport_gte_read_data(27);
    output[0] = mx;
    output[1] = my;
    output[2] = mz;
    return output;
}

uint32 sub_80014710(const uint32 *input, uint16 *output)
{
    FUNCTION_MARKER(0x80014710, "SCUS_942.49");
    sint32 length = sub_80013C84(input);
    sint32 scale = length ? 0x40000000 / length : 0;
    sub_80014AD4(output, input, scale, 18);
    return length;
}

uint32 sub_80014C9C(const uint32 *input, uint16 *output, uint32 *length_output)
{
    FUNCTION_MARKER(0x80014C9C, "SCUS_942.49");
    uint32 length = sub_800146A4(input, output);
    length_output[0] = length;
    return length;
}

uint32 sub_80015014(uint32 origin, uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x80015014, "SCUS_942.49");
    sint16 direction[4];
    uint32 length;
    sub_80014C9C((const uint32 *)psx_addr(vector, 12), (uint16 *)direction, &length);
    return sub_80014EDC((const uint32 *)psx_addr(origin, 12), direction, length, (MATRIX *)psx_addr(output, 32));
}

uint32 sub_80015064(uint32 origin, uint32 target, uint32 angle, uint32 output)
{
    FUNCTION_MARKER(0x80015064, "SCUS_942.49");
    sint16 direction[4];
    uint32 tx = r_u32(target), ty = r_u32(target + 4);
    uint32 ox = r_u32(origin), tz = r_u32(target + 8), oz = r_u32(origin + 8);
    uint32 oy = r_u32(origin + 4);
    direction[0] = (sint16)(uint16)(tx - ox);
    direction[2] = (sint16)(uint16)(tz - oz);
    direction[1] = (sint16)(uint16)(ty - oy);
    VectorNormalSS((SVECTOR *)direction, (SVECTOR *)direction);
    return sub_80014EDC((const uint32 *)psx_addr(origin, 12), direction, angle, (MATRIX *)psx_addr(output, 32));
}

uint32 sub_800152BC(uint32 a, uint32 b, uint32 c, uint32 d, uint32 *first_output, uint32 *second_output, uint32 *denominator_output)
{
    FUNCTION_MARKER(0x800152BC, "SCUS_942.49");
    uint32 ax = r_u32(a), bx = r_u32(b), cx = r_u32(c), dx = r_u32(d);
    uint32 abx = bx - ax, cdx = dx - cx;
    uint32 low = ax, high = bx;
    if ((sint32)abx <= 0)
    {
        low = bx;
        high = ax;
    }
    if ((sint32)cdx > 0)
    {
        if ((sint32)high < (sint32)cx || (sint32)dx < (sint32)low)
            return 0;
    }
    else if ((sint32)high < (sint32)dx || (sint32)cx < (sint32)low)
        return 0;
    uint32 az = r_u32(a + 8), bz = r_u32(b + 8), cz = r_u32(c + 8), dz = r_u32(d + 8);
    uint32 abz = bz - az, cdz = dz - cz;
    low = az;
    high = bz;
    if ((sint32)abz <= 0)
    {
        low = bz;
        high = az;
    }
    if ((sint32)cdz > 0)
    {
        if ((sint32)high < (sint32)cz || (sint32)dz < (sint32)low)
            return 0;
    }
    else if ((sint32)high < (sint32)dz || (sint32)cz < (sint32)low)
        return 0;
    uint32 horizontal[4], vertical[4], product[4];
    horizontal[0] = abx;
    horizontal[1] = cdx;
    horizontal[2] = ax - cx;
    vertical[0] = abz;
    vertical[1] = cdz;
    vertical[2] = az - cz;
    OuterProduct0((VECTOR *)horizontal, (VECTOR *)vertical, (VECTOR *)product);
    uint32 first = product[0], second = 0 - product[1], denominator = product[2];
    if ((sint32)denominator < 0)
    {
        if ((sint32)second > 0 || (sint32)second < (sint32)denominator || (sint32)first > 0 || (sint32)first < (sint32)denominator)
            return 0;
    }
    else if ((sint32)second < 0 || (sint32)denominator < (sint32)second || (sint32)first < 0 || (sint32)denominator < (sint32)first)
        return 0;
    if (!denominator)
        return 2;
    *first_output = first;
    *second_output = second;
    *denominator_output = denominator;
    return 1;
}

uint32 sub_80015468(uint32 a, uint32 b, uint32 c, uint32 d)
{
    FUNCTION_MARKER(0x80015468, "SCUS_942.49");
    uint32 result[3];
    if (sub_800152BC(a, b, c, d, result, result + 1, result + 2) != 1)
        return 0;
    sint32 denominator = result[2], second = result[1];
    if (denominator > 0 && second >= denominator)
        return 0;
    if (denominator < 0 && denominator >= second)
        return 0;
    return result[2];
}

uint32 world_health_available(void)
{
    FUNCTION_MARKER(0x8001746C, "SCUS_942.49");
    for (uint32 index = terrain.health_count; index > 0; --index)
    {
        if (terrain.health[index - 1].object->pickup.state == PICKUP_ACTIVE)
            return 1;
    }
    return 0;
}

uint32 vehicle_drive_without_ai(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8001A3F8, "SCUS_942.49");
    object->vehicle.input.brake = 0;
    object->vehicle.input.throttle = 7;
    object->vehicle.input.steering = 0;
    return 7;
}

uint32 sub_80026760(uint32 object, uint32 kind, uint32 position)
{
    FUNCTION_MARKER(0x80026760, "SCUS_942.49");
    uint32 source = object + (kind == 4 ? 308 : 228);
    uint32 destination = kind == 4 ? 0x1F8000A0 : 0x1F8000C0;
    sint32 x = r_s16(position + 16), y = r_s16(position + 18);
    sint32 offset = r_s8(source + 19), z = r_s16(position + 20);
    w_u32(destination + 20, x);
    w_u32(destination + 24, y + offset);
    w_u32(destination + 28, z);
    sub_800142E4(r_s16(source + 44), destination);
    sub_8005B614(0x1F800080, destination, destination);
    return destination;
}

uint32 sub_8002E8B8(uint32 matrix, uint32 point)
{
    FUNCTION_MARKER(0x8002E8B8, "SCUS_942.49");
    sint32 normal_x = r_s16(matrix + 4);
    r_s16(matrix + 10);
    sint32 normal_z = r_s16(matrix + 16);
    sint32 x = r_s16(point - 20);
    r_s16(point - 18);
    sint32 z = r_s16(point - 16);
    sint16 dx = (sint16)(uint16)(x - r_u16(matrix + 20));
    r_u16(matrix + 24);
    sint16 dz = (sint16)(uint16)(z - r_u16(matrix + 28));
    uint32 dot = (uint32)(dx * normal_x) + (uint32)(dz * normal_z);
    return (sint32)dot > 0 ? point : 0;
}

uint32 sub_80030E34(uint32 object, uint32 handle)
{
    FUNCTION_MARKER(0x80030E34, "SCUS_942.49");
    sub_800276AC(object + 8, 0, 256, 0, 0, 0xFFFFFFFF);
    return sub_8004B500(handle, 0);
}

/* Original SCUS_942.49 0x8001C0AC, complete MIPS and pseudocode reviewed */
uint32 vehicle_route_to_health(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001C0AC, "SCUS_942.49");
    sint32 start = vehicle->vehicle.nearest_point;
    if (start < 0)
        return 0;
    uint32 count = world_find_health_path(vehicle->vehicle.route, &vehicle->vehicle.health_index, (sint16)start);
    vehicle->vehicle.route_count = (uint8)(count);
    count &= 255;
    if (!count)
        return 0;
    if (count >= 2)
    {
        uint32 index = vehicle->vehicle.route[1];
        const NAV_POINT *nodes = terrain.navigation.points;
        uint32 node_x = (uint16)nodes[index].x;
        uint32 own_x = (uint16)vehicle->vehicle.location[0];
        sint32 dx = (sint16)(node_x - own_x);
        uint32 squared_x = dx * dx;
        index = vehicle->vehicle.route[1];
        uint32 node_z = (uint16)nodes[index].z;
        uint32 own_z = (uint16)vehicle->vehicle.location[1];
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
        const NAV_LAYER *model = vehicle->vehicle.layer;
        const NAV_REGION *node = vehicle->vehicle.region;
        const NAV_BARRIER *blocked = world_trace_barriers(model, node, vehicle->vehicle.location, delta, NULL);
        vehicle->vehicle.route_index = (uint8)(blocked ? 0 : 1);
    }
    else
        vehicle->vehicle.route_index = 0;
    uint32 selected = vehicle->vehicle.route_index;
    uint32 next_node = vehicle->vehicle.route[selected];
    vehicle->vehicle.next_point = (sint16)(next_node);
    vehicle_plan_route_speed(vehicle);
    return 1;
}

uint32 sub_800276F0(sint16 x, sint16 y, sint16 z, uint32 mode, uint32 amount)
{
    FUNCTION_MARKER(0x800276F0, "SCUS_942.49");
    sint16 position[4];
    position[0] = x;
    position[1] = y;
    position[2] = z;
    uint32 size = 64, duration = 36, color = 0x202020;
    uint32 address = DRAFT_LOCAL_ADDRESS(position, sizeof(position));
    uint32 size_address = DRAFT_LOCAL_ADDRESS(&size, sizeof(size));
    uint32 duration_address = DRAFT_LOCAL_ADDRESS(&duration, sizeof(duration));
    uint32 color_address = DRAFT_LOCAL_ADDRESS(&color, sizeof(color));
    sub_800276AC(address, mode, amount, 0, 0, 0xFFFFFFFF);
    object_create(5, (const uint32[]){address, size_address, duration_address});
    return object_create(9, (const uint32[]){address, color_address, 80, 1365, 384, 20, 0, 0, 0, 5, 1, 2048, 2048, 1});
}

uint32 world_face_indices(const WORLD_FACE *face, uint32 indices[4])
{
    FUNCTION_MARKER(0x80012418, "SCUS_942.49");
    uint32 count = (face->colors[0] & 0x08000000) ? 4 : 3;
    for (uint32 i = 0; i < count; ++i)
    {
        indices[i] = face->vertex[i];
    }
    return count;
}

uint32 world_face_center(const WORLD_FACE *face, const SVECTOR *vertices, uint32 output[3])
{
    FUNCTION_MARKER(0x800124BC, "SCUS_942.49");
    uint32 indices[4];
    uint32 count = world_face_indices(face, indices);
    sint32 x = 0, y = 0, z = 0;
    for (uint32 i = 0; i < count; ++i)
    {
        const SVECTOR *vertex = &vertices[indices[i]];
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
    }
    output[0] = x / (sint32)count;
    output[1] = y / (sint32)count;
    output[2] = z / (sint32)count;
    return output[2];
}

const SVECTOR *world_cell_face_vertices(const WORLD_FACE *face, const WORLD_CELL *cell, uint32 side)
{
    FUNCTION_MARKER(0x800125A4, "SCUS_942.49");
    const CELL_MESH *mesh = &cell->meshes[side];
    if (!mesh->face_count || face < mesh->faces || face >= mesh->faces + mesh->face_count)
        return NULL;
    return mesh->vertices;
}

const SVECTOR *world_find_face_vertices(const WORLD_FACE *face, sint32 x, sint32 z)
{
    FUNCTION_MARKER(0x80012674, "SCUS_942.49");
    uint32 px = x, pz = z;
    sint32 x_span = 1, z_span = 0, x_step = 0, z_step = 0;
    sint32 x_direction = 1, z_direction = -1;
    uint32 moving_x = 1;
    for (;;)
    {
        const WORLD_CELL *cell = world_find_cell((sint32)px, (sint32)pz);
        if (cell)
        {
            const SVECTOR *vertices = world_cell_face_vertices(face, cell, 0);
            if (vertices)
                return vertices;
            /* The original second-match branch clears its return in the delay slot */
            if (world_cell_face_vertices(face, cell, 1))
                return 0;
        }
        if (moving_x)
        {
            if (x_step == x_span)
            {
                moving_x = 0;
                z_direction = -z_direction;
                z_step = 1;
                ++z_span;
            }
            else
                ++x_step;
        }
        else if (z_step == z_span)
        {
            moving_x = 1;
            x_step = 1;
            ++x_span;
            x_direction = -x_direction;
        }
        else
            ++z_step;
        if (moving_x)
            px += (uint32)x_direction * 1024;
        else
            pz += (uint32)z_direction * 1024;
        if (x_span >= 129 || z_span >= 129)
            return 0;
    }
}

uint32 world_scatter_sector(const WORLD_SECTOR *sector, uint32 position)
{
    FUNCTION_MARKER(0x800127C4, "SCUS_942.49");
    const SECTOR_STAGE *stage = &sector->stages[sector->current];
    if (!stage->face_count)
        return 0;
    for (uint32 index = 0; index < stage->face_count; ++index)
    {
        const WORLD_FACE *face = terrain.sector_faces[stage->first_face + index];
        sint32 x = r_s16(position);
        sint32 z = r_s16(position + 4);
        const SVECTOR *vertices = world_find_face_vertices(face, x, z);
        if (!vertices)
            continue;
        DEBRIS_SPAWN spawn = {.face = face, .vertices = vertices};
        world_face_center(face, vertices, spawn.center);
        uint32 y = spawn.center[1] - r_s16(position + 2);
        if ((sint32)y > 0)
            y = 0 - y;
        VECTOR velocity = {(sint32)(spawn.center[0] - x), (sint32)(y << 3), (sint32)(spawn.center[2] - z), 0};
        VectorNormal(&velocity, &velocity);
        spawn.velocity[0] = (uint32)velocity.vx * (uint32)((sint32)match_random() % 1536 + 768);
        spawn.velocity[1] = (uint32)velocity.vy * (uint32)((sint32)match_random() % 1536 + 768);
        spawn.velocity[2] = (uint32)velocity.vz * (uint32)((sint32)match_random() % 1536 + 768);
        object_create(14, &spawn);
    }
    return sector->current * 8;
}

uint32 world_damage_sector(sint16 ticks, uint32 group, uint32 position)
{
    FUNCTION_MARKER(0x80012C20, "SCUS_942.49");
    if (group >= terrain.sector_count)
        draft_unimplemented("Invalid world sector");
    WORLD_SECTOR *sector = &terrain.sectors[group];
    uint32 selected = sector->current;
    uint32 last = sector->stage_count - 1;
    if (selected == last)
        return last;
    if (sector->moving)
        return sector->moving;
    const SECTOR_STAGE *stage = &sector->stages[selected];
    sector->damage = (uint16)(sector->damage + ticks);
    if ((sint16)sector->damage < stage->threshold)
        return (uint32)stage->threshold;
    sector->damage = 0;
    if (stage->scatter)
    {
        world_scatter_sector(sector, position);
        object_create(12, (const uint32[]){1, TIMER_GROUP_VISIBILITY, 3, group, selected, 0});
    }
    else
        world_set_stage_visibility(sector, selected, 0);
    world_set_sector_collision(sector, 0);
    if (stage->motion)
    {
        object_create(3, (const uint32[]){group});
        sector->moving = 1;
    }
    ++sector->current;
    if (!stage->motion)
        world_set_stage_visibility(sector, sector->current, 1);
    world_set_sector_collision(sector, 1);
    world_set_navigation_frame(sector->resource, sector->current);
    GAME_OBJECT **items = sector->pickups;
    if (items && sector->current >= last)
    {
        for (uint32 i = 0; items[i]; ++i)
        {
            items[i]->pickup.state = PICKUP_ACTIVE;
        }
        heap_release(items);
        sector->pickups = NULL;
    }
    return sub_800276AC(position, 0, 500, 0, 0, 0xFFFFFFFF);
}

uint32 sub_8002AB90(uint32 position, sint32 width, sint32 height, uint32 color, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x8002AB90, "SCUS_942.49");
    if (end - *cursor <= 8)
        return 0;
    MATRIX matrix = {0};
    SVECTOR corners[4] = {0};
    uint32 flags;
    sint32 projection, status;
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
    uint32 flags_address = DRAFT_LOCAL_ADDRESS(&flags, sizeof(flags));
    sub_8005B8D4();
    sub_8005C3C4(position, matrix_address + 20, flags_address);
    sint32 left = (sint32)(0 - (uint32)width) / 2;
    sint32 right = width / 2;
    sint32 top = (sint32)(0 - (uint32)height) / 2;
    sint32 bottom = height / 2;
    corners[2].vx = left;
    corners[0].vx = left;
    corners[3].vx = right;
    corners[1].vx = right;
    corners[1].vy = top;
    corners[0].vy = top;
    corners[3].vy = bottom;
    corners[2].vy = bottom;
    matrix.m[0][0] = 4096;
    matrix.m[1][1] = 4096;
    matrix.m[2][2] = 4096;
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 *packet = *cursor;
    sint32 xy[4];
    sint32 depth = RotTransPers4(corners, corners + 1, corners + 2, corners + 3, &xy[0], &xy[1], &xy[2], &xy[3], &projection, &status);
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[2 + i] = (uint32)xy[i];
    }
    uint32 result = 1;
    if (depth >= 9)
    {
        uint32 difference = 96 - (uint32)depth;
        uint32 bucket = 0 - (difference & (uint32)((sint32)difference >> 31));
        sint32 limit = (sint32)frame_render.ordering_count;
        if ((sint32)bucket >= limit)
            bucket = (uint32)limit - 1;
        packet[1] = color;
        setlen(packet, 5);
        setcode(packet, 40);
        AddPrim(ordering_table + bucket, packet);
        *cursor = packet + 6;
        result = gpu_packet_link((uintptr)*cursor);
    }
    sub_8005B978();
    return result;
}

uint32 sub_800309D4(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x800309D4, "SCUS_942.49");
    uint32 matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B8D4();
    sub_8005B614(view, object + 116, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 result = effect_draw_mesh(&terrain.effect_meshes[8], ordering_table, cursor, end);
    sub_8005B978();
    return result;
}

uint32 sub_80032EA0(GAME_OBJECT *object, uint32 mode)
{
    FUNCTION_MARKER(0x80032EA0, "SCUS_942.49");
    MATRIX matrix;
    SVECTOR position;
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
    uint32 position_address = DRAFT_LOCAL_ADDRESS(&position, sizeof(position));
    GAME_OBJECT *target = vehicle_aim_weapon(mode, object, &matrix);
    sub_80026B88(object, 2, &position);
    object_create(8, (const uint32[]){3, 3, object, target, position_address, matrix_address, mode});
    object_create(19, (const uint32[]){object, 30, 15});
    return object_create(22, &(const SOUND_SPAWN){.sample = (uint32)object->vehicle.profile->special_sample, .flags = 5, .owner = object, .pitch = 1300});
}

uint32 sub_80032F60(void)
{
    FUNCTION_MARKER(0x80032F60, "SCUS_942.49");
    uint32 result = 0;
    sint16 position[4];
    uint32 position_address = DRAFT_LOCAL_ADDRESS(position, sizeof(position));
    for (uint32 index = 0; index < 128; ++index)
    {
        const WORLD_MARKER *point = &terrain.markers[index];
        uint32 kind = point->kind;
        if (kind == 3)
        {
            sint16 x = point->x;
            uint32 duration = r_u32(0x80089D7C);
            sint16 y = point->y;
            sint16 z = point->z;
            uint32 first = r_u32(0x80089D10);
            uint32 second = r_u32(0x80089D78);
            uint32 third = r_u32(0x80089D88);
            position[0] = x;
            position[1] = y;
            position[2] = z;
            result = object_create(25, (const uint32[]){0, (duration * 30 + 2048) >> 12, position_address, first, second, third});
        }
        else if (!kind)
            break;
    }
    return result;
}

uint32 sub_8003302C(void)
{
    FUNCTION_MARKER(0x8003302C, "SCUS_942.49");
    uint32 result = 0;
    sint16 position[4];
    uint32 position_address = DRAFT_LOCAL_ADDRESS(position, sizeof(position));
    for (uint32 index = 0; index < 128; ++index)
    {
        const WORLD_MARKER *point = &terrain.markers[index];
        uint32 kind = point->kind;
        if (kind == 5)
        {
            sint16 x = point->x;
            uint32 duration = r_u32(0x80089D84);
            sint16 y = point->y;
            sint16 z = point->z;
            uint32 first = r_u32(0x80089D24);
            uint32 second = r_u32(0x80089D80);
            uint32 third = r_u32(0x80089D00);
            position[0] = x;
            position[1] = y;
            position[2] = z;
            result = object_create(25, (const uint32[]){0, (duration * 30 + 2048) >> 12, position_address, first, second, third});
        }
        else if (!kind)
            break;
    }
    return result;
}

uint32 sub_800328F4(GAME_OBJECT *object, uint32 mode)
{
    FUNCTION_MARKER(0x800328F4, "SCUS_942.49");
    uint32 offset[2];
    MATRIX matrix;
    SVECTOR position;
    sint16 transformed[4];
    uint32 offset_address = DRAFT_LOCAL_ADDRESS(offset, sizeof(offset));
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
    uint32 position_address = DRAFT_LOCAL_ADDRESS(&position, sizeof(position));
    uint32 transformed_address = DRAFT_LOCAL_ADDRESS(transformed, sizeof(transformed));
    offset[0] = r_u32(0x80089768);
    offset[1] = r_u32(0x8008976C);
    GAME_OBJECT *target = vehicle_aim_weapon(mode, object, &matrix);
    sub_80026B88(object, 2, &position);
    sub_8005BB84(object + 1536, offset_address, transformed_address);
    transformed[0] = (sint16)(uint16)(transformed[0] + position.vx);
    transformed[1] = (sint16)(uint16)(transformed[1] + position.vy);
    transformed[2] = (sint16)(uint16)(transformed[2] + position.vz);
    object_create(8, (const uint32[]){15, 22, object, target, position_address, matrix_address, mode});
    sub_80026B88(object, 0, &position);
    object_create(8, (const uint32[]){15, 22, object, target, position_address, matrix_address, mode});
    sub_80026B88(object, 1, &position);
    object_create(8, (const uint32[]){15, 23, object, target, position_address, matrix_address, mode});
    return object_create(22, &(const SOUND_SPAWN){.sample = (uint32)object->vehicle.profile->special_sample, .flags = 5, .owner = object, .pitch = 1200});
}

uint32 sub_80024DF0(uint32 list, uint32 *ordering_entry, uint32 **cursor, uint32 *end, uint32 model, uint32 part)
{
    FUNCTION_MARKER(0x80024DF0, "SCUS_942.49");
    uint32 table = model + part * 4;
    uint32 geometry = r_u32(table);
    uint32 face_capacity = r_u32(geometry + 4);
    uint32 *packet = *cursor;
    if ((uint32)(end - packet) <= face_capacity * 9 + 2)
        return 0;
    uint32 loaded_matrix = 0;
    uint32 tint_difference = r_u32(model + 56) - 127;
    uint32 nodes = r_u8(list);
    uint32 node_base = geometry + 36;
    uint32 faces = r_u32(table + 12);
    uint32 vertices = r_u32(table + 24);
    uint32 node_stride = r_u32(model + 52) << 3;
    uint32 tint = ((tint_difference & (uint32)((sint32)tint_difference >> 31)) + 127) << 1;
    while (nodes)
    {
        uint32 node = node_base + (uint32)r_u8(++list) * 24;
        sint32 selector = r_s8(node + 23);
        uint32 entry = node + node_stride;
        uint32 matrix = 0x1F800080;
        if (selector >= 0 && selector <= 3)
        {
            uint32 parameters;
            if (selector == 0)
            {
                parameters = model + 68;
                matrix = 0x1F800040;
            }
            else if (selector == 1)
            {
                parameters = model + 148;
                matrix = 0x1F800000;
            }
            else if (selector == 2)
            {
                parameters = model + 308;
                matrix = 0x1F800060;
            }
            else
            {
                parameters = model + 228;
                matrix = 0x1F800020;
            }
            sint32 x = r_s16(node + 16);
            sint32 y = r_s16(node + 18);
            sint32 adjustment = r_s8(parameters + 19);
            sint32 z = r_s16(node + 20);
            w_u32(matrix + 20, x);
            w_u32(matrix + 24, y + adjustment);
            w_u32(matrix + 28, z);
            sint32 angle = r_s16(parameters + 44);
            if (selector == 2)
                sub_800142E4(angle, matrix);
            else
            {
                sint32 yaw = selector == 3 ? 2048 : r_s16(parameters + 46);
                if (selector == 1 || selector == 3)
                    angle = -angle;
                if (selector == 1)
                    yaw += 2048;
                sub_8001441C(angle, yaw, matrix);
            }
            sub_8005B614(0x1F800080, matrix, matrix);
        }
        else if (selector >= 0)
        {
            uint32 callback = r_u32(model + 48);
            if (callback)
            {
                matrix = draft_indirect(callback, 3, model, (uint32)selector, node);
                if (!matrix)
                {
                    --nodes;
                    continue;
                }
            }
        }
        if (matrix != loaded_matrix)
        {
            for (uint32 index = 0; index < 8; ++index)
            {
                xport_gte_write_control(index, r_u32(matrix + index * 4));
            }
            loaded_matrix = matrix;
        }
        uint32 vertex = vertices + ((uint32)r_s16(entry + 4) << 3);
        sint32 vertex_count = r_s16(entry + 6);
        uint32 screen = 0x1F8000E0;
        while (vertex_count > 0)
        {
            for (uint32 index = 0; index < 6; ++index)
            {
                xport_gte_write_data(index, r_u32(vertex + index * 4));
            }
            xport_gte_execute(0x4A280030);
            vertex_count -= 3;
            vertex += 24;
            for (uint32 index = 0; index < 3; ++index)
            {
                w_u32(screen + index * 4, xport_gte_read_data(12 + index));
            }
            screen += 12;
        }
        uint32 face = faces + (uint32)r_s16(entry) * 20;
        sint32 face_count = r_s16(entry + 2);
        while (face_count-- > 0)
        {
            uint32 flags = r_u8(face + 3);
            uint32 kind = flags & 127;
            if (kind == 36 || kind == 44)
            {
                if (!(flags & 128))
                {
                    uint32 first = r_u8(face + 16);
                    uint32 second = r_u8(face + 17);
                    uint32 third = r_u8(face + 18);
                    xport_gte_write_data(12, r_u32(0x1F8000E0 + first * 4));
                    xport_gte_write_data(13, r_u32(0x1F8000E0 + second * 4));
                    xport_gte_write_data(14, r_u32(0x1F8000E0 + third * 4));
                    xport_gte_execute(0x4B400006);
                    sint32 area = (sint32)xport_gte_read_data(24);
                    if (kind == 36 && area <= 0)
                    {
                        face += 20;
                        continue;
                    }
                    if (kind == 44 && area <= 0)
                    {
                        xport_gte_write_data(12, r_u32(0x1F8000E0 + (uint32)r_u8(face + 19) * 4));
                        xport_gte_execute(0x4B400006);
                        if ((sint32)xport_gte_read_data(24) > 0)
                        {
                            face += 20;
                            continue;
                        }
                    }
                }
                uint32 first = r_u8(face + 16);
                uint32 second = r_u8(face + 17);
                uint32 third = r_u8(face + 18);
                uint32 fourth = kind == 44 ? r_u8(face + 19) : 0;
                uint32 xy0 = r_u32(0x1F8000E0 + first * 4);
                uint32 xy1 = r_u32(0x1F8000E0 + second * 4);
                uint32 xy2 = r_u32(0x1F8000E0 + third * 4);
                uint32 xy3 = kind == 44 ? r_u32(0x1F8000E0 + fourth * 4) : 0;
                if (kind == 36)
                {
                    setlen(packet, 6);
                    setcode(packet, 0x32);
                    setRGB0(packet, tint, tint, tint);
                    setRGB1((POLY_G3 *)packet, 0, tint, tint);
                    setRGB2((POLY_G3 *)packet, 0, 0, tint);
                }
                else
                {
                    setlen(packet, 8);
                    setcode(packet, 0x3A);
                    setRGB0(packet, 0, tint, tint);
                    setRGB1((POLY_G4 *)packet, 0, 0, tint);
                    setRGB2((POLY_G4 *)packet, 0, tint, tint);
                    setRGB3((POLY_G4 *)packet, tint, tint, tint);
                }
                packet[2] = xy0;
                packet[4] = xy1;
                packet[6] = xy2;
                if (kind == 44)
                    packet[8] = xy3;
                AddPrim(ordering_entry, packet);
                packet += kind == 36 ? 7 : 9;
            }
            face += 20;
        }
        --nodes;
    }
    setlen(packet, 1);
    uint32 mode = match_settings.options.dither;
    packet[1] = mode ? 0xE1000220 : 0xE1000020;
    *cursor = packet + 2;
    return mode;
}

void world_draw_primitives(const WORLD_PRIMITIVE *records, sint32 count, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x8002B374, "SCUS_942.49");
    for (sint32 index = 0; index < count; ++index, ++records)
    {
        uint32 *packet = *cursor;
        if (end - packet <= 13)
            return;
        uint32 kind = records->colors[0] >> 24;
        const WORLD_UV *texture = records->uv;
        if (kind != 52 && kind != 60)
            continue;
        uint32 words[8];
        memcpy(words, records->vertices, sizeof(words));
        for (uint32 word = 0; word < 6; ++word)
        {
            xport_gte_write_data(word, words[word]);
        }
        packet[3] = texture->first | ((uint32)texture->clut << 16);
        xport_gte_execute(0x4A280030);
        packet[6] = texture->second | ((uint32)texture->page << 16);
        sint32 depth = (sint32)xport_gte_read_data(17);
        if (kind == 60)
        {
            packet[2] = xport_gte_read_data(12);
            packet[5] = xport_gte_read_data(13);
            packet[8] = xport_gte_read_data(14);
        }
        xport_gte_execute(0x4B400006);
        packet[9] = (packet[9] & 0xFFFF0000u) | texture->third;
        if (kind == 60)
            packet[12] = (packet[12] & 0xFFFF0000u) | texture->fourth;
        sint32 area = (sint32)xport_gte_read_data(24);
        if ((!(uint8)records->vertices[0].pad && area <= 0) || depth <= 0)
            continue;
        uint32 packet_words;
        if (kind == 52)
        {
            packet[1] = records->colors[0];
            packet[4] = records->colors[1];
            packet[7] = records->colors[2];
            packet[2] = xport_gte_read_data(12);
            packet[5] = xport_gte_read_data(13);
            packet[8] = xport_gte_read_data(14);
            depth >>= 2;
            sint32 limit = (sint32)frame_render.ordering_count;
            if (depth >= limit)
                depth = (sint32)((uint32)limit - 1);
            packet_words = 10;
        }
        else
        {
            xport_gte_write_data(0, words[6]);
            xport_gte_write_data(1, words[7]);
            packet[1] = records->colors[0];
            packet[4] = records->colors[1];
            xport_gte_execute(0x4A280030);
            sint32 limit = (sint32)frame_render.ordering_count;
            depth >>= 2;
            if (depth >= limit)
                depth = (sint32)((uint32)limit - 1);
            packet[11] = xport_gte_read_data(12);
            packet[7] = records->colors[2];
            packet[10] = records->colors[3];
            packet_words = 13;
        }
        setlen(packet, packet_words - 1);
        AddPrim(ordering_table + depth, packet);
        *cursor = packet + packet_words;
    }
}

void sub_8002B66C(uint32 records, sint32 count, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x8002B66C, "SCUS_942.49");
    for (sint32 index = 0; index < count; ++index, records += 40)
    {
        uint32 *packet = *cursor;
        if (end - packet <= 10)
            return;
        uint32 kind = r_u8(records + 35);
        uint32 texture = r_u32(records + 36);
        if (kind != 36 && kind != 44)
            continue;
        for (uint32 word = 0; word < 6; ++word)
        {
            xport_gte_write_data(word, r_u32(records + word * 4));
        }
        packet[3] = r_u32(texture);
        xport_gte_execute(0x4A280030);
        packet[5] = r_u32(texture + 4);
        sint32 depth = (sint32)xport_gte_read_data(17);
        if (kind == 44)
        {
            packet[2] = xport_gte_read_data(12);
            packet[4] = xport_gte_read_data(13);
            packet[6] = xport_gte_read_data(14);
        }
        xport_gte_execute(0x4B400006);
        packet[7] = (packet[7] & 0xFFFF0000u) | r_u16(texture + 8);
        if (kind == 44)
            packet[9] = (packet[9] & 0xFFFF0000u) | r_u16(texture + 10);
        sint32 area = (sint32)xport_gte_read_data(24);
        if ((!r_u16(records + 6) && area <= 0) || depth <= 0)
            continue;
        uint32 packet_words;
        if (kind == 36)
        {
            packet[1] = r_u32(records + 32);
            packet[2] = xport_gte_read_data(12);
            packet[4] = xport_gte_read_data(13);
            packet[6] = xport_gte_read_data(14);
            depth >>= 2;
            sint32 limit = (sint32)frame_render.ordering_count;
            if (depth >= limit)
                depth = (sint32)((uint32)limit - 1);
            packet_words = 8;
        }
        else
        {
            xport_gte_write_data(0, r_u32(records + 24));
            xport_gte_write_data(1, r_u32(records + 28));
            packet[1] = r_u32(records + 32);
            xport_gte_execute(0x4A280030);
            sint32 limit = (sint32)frame_render.ordering_count;
            depth >>= 2;
            if (depth >= limit)
                depth = (sint32)((uint32)limit - 1);
            packet[8] = xport_gte_read_data(12);
            packet_words = 10;
        }
        setlen(packet, packet_words - 1);
        AddPrim(ordering_table + depth, packet);
        *cursor = packet + packet_words;
    }
}

void sub_80030560(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80030560, "SCUS_942.49");
    if (r_u32(object + 88))
    {
        uint32 x = r_u32(object + 92);
        uint32 y = r_u32(object + 96);
        uint32 z = r_u32(object + 100);
        w_u16(object + 8, x);
        w_u16(object + 10, y);
        w_u16(object + 12, z);
        uint32 victim = r_u32(object + 88);
        object->projectile_hit.material = 0;
        if (!r_u32(victim - 48))
            vehicle_apply_damage(r_u32(object + 88), r_u32(object + 24), (uint32)r_u16(object + 104), object + 92, "KILLED BY %s'S %s", object->shooter_name, object->weapon_name);
        sub_8002DEA4(object);
        return;
    }
    WORLD_HIT collision;
    uint32 vector[4], scale[4];
    sint16 direction[4];

    uint32 scale_address = DRAFT_LOCAL_ADDRESS(scale, sizeof(scale));
    sint32 x = r_s16(object + 8);
    sint32 y = r_s16(object + 10);
    sint32 z = r_s16(object + 12);
    w_u16(object, x);
    w_u16(object + 2, y);
    w_u16(object + 4, z);
    sub_800140C8((sint16 *)psx_addr(object + 8, 6), 136, (const sint16 *)psx_addr(object + 16, 6), (const sint16 *)psx_addr(object + 8, 6));
    vector[0] = r_s16(object + 8) - r_s16(object);
    vector[2] = r_s16(object + 12) - r_s16(object + 4);
    vector[1] = r_s16(object + 10) - r_s16(object + 2);
    sub_80013D64(vector);
    vector[0] = r_s16(object + 16);
    vector[1] = r_s16(object + 18);
    vector[2] = r_s16(object + 20);
    uint32 maximum_speed = r_u16(object + 112);
    uint32 length = sub_80013D64(vector);
    uint32 difference = 1024 - length;
    uint32 speed = 1024 - (difference & (uint32)((sint32)difference >> 31));
    difference = maximum_speed - speed;
    speed += difference & (uint32)((sint32)difference >> 31);
    uint32 collisions = 0;
    for (;;)
    {
        uint32 result = world_trace_segment((const sint16 *)psx_addr(object, 6), (const sint16 *)psx_addr(object + 8, 6), 2, &collision);
        if (result != 1)
            break;
        ++collisions;
        w_u16(object + 8, (sint32)(collision.position[0] + 2048) >> 12);
        w_u16(object + 10, (sint32)(collision.position[1] + 2048) >> 12);
        w_u16(object + 12, (sint32)(collision.position[2] + 2048) >> 12);
        if (collisions >= 4 || collision.material == 7)
        {
            object->projectile_hit.material = 0;
            sub_8002DEA4(object);
            return;
        }
    }
    if (collisions)
    {
        direction[0] = (sint16)(uint16)(r_u16(object) - ((sint32)(collision.position[0] + 2048) >> 12));
        direction[1] = (sint16)(uint16)(r_u16(object + 2) - ((sint32)(collision.position[1] + 2048) >> 12));
        direction[2] = (sint16)(uint16)(r_u16(object + 4) - ((sint32)(collision.position[2] + 2048) >> 12));
        VectorNormalSS((SVECTOR *)direction, (SVECTOR *)direction);
        sint32 nx = (sint16)collision.normal[0];
        sint32 ny = (sint16)collision.normal[1];
        sint32 nz = (sint16)collision.normal[2];
        uint32 dot = (uint32)(nx * direction[0]) + (uint32)(ny * direction[1]) + (uint32)(nz * direction[2]) + 2048;
        uint32 doubled = (uint32)((sint32)dot >> 12) << 1;
        vector[0] = (uint32)((sint32)((uint32)nx * doubled + 2048) >> 12) - direction[0];
        vector[1] = (uint32)((sint32)((uint32)ny * doubled + 2048) >> 12) - direction[1];
        vector[2] = (uint32)((sint32)((uint32)nz * doubled + 2048) >> 12) - direction[2];
        VectorNormalS((VECTOR *)vector, (SVECTOR *)direction);
        sub_80013FB4(vector, speed, direction);
        w_u16(object + 16, vector[0]);
        w_u16(object + 18, vector[1]);
        w_u16(object + 20, vector[2]);
    }
    w_u16(object + 18, r_u16(object + 18) + 512);
    sint32 midpoint_x = (r_s16(object) + r_s16(object + 8)) / 2;
    w_u32(object + 136, midpoint_x);
    sint32 midpoint_y = (r_s16(object + 2) + r_s16(object + 10)) / 2 - 64;
    w_u32(object + 140, midpoint_y);
    sint32 midpoint_z = (r_s16(object + 4) + r_s16(object + 12)) / 2;
    uint32 stored_x = r_u32(object + 136);
    uint32 stored_y = r_u32(object + 140);
    w_u32(object + 144, midpoint_z);
    w_u16(object - 20, stored_x);
    w_u16(object - 18, stored_y);
    w_u16(object - 16, midpoint_z);
    uint32 biased_speed = speed - 1024;
    if ((sint32)biased_speed < 0)
        biased_speed = speed - 1;
    uint32 angle = ((uint32)((sint32)biased_speed >> 10) << 6) | 32;
    sub_8005C884(angle, object + 116);
    sub_80015298((MATRIX *)psx_addr(object + 116, 18));
    if (cheat_enabled(14))
    {
        scale[0] = r_u32(0x80088190);
        scale[1] = r_u32(0x80088194);
        scale[2] = r_u32(0x80088198);
        sub_8005BBE4(object + 116, scale_address);
    }
    w_u32(object + 148, r_u32(object + 148) + 1);
    if (object_outside_world(object))
    {
        object->projectile_hit.material = 0;
        sub_8002DEA4(object);
    }
}

uint32 sub_80033150(uint32 object)
{
    FUNCTION_MARKER(0x80033150, "SCUS_942.49");
    sint16 position[4], direction[4];
    uint32 vector[4];
    MATRIX matrix = {0};
    uint32 position_address = DRAFT_LOCAL_ADDRESS(position, sizeof(position));
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
    if (!r_u32(object + 4304))
    {
        position[0] = (sint16)((r_s16(object + 2164) + r_s16(object + 2052)) / 2);
        position[1] = (sint16)((r_s16(object + 2166) + r_s16(object + 2054)) / 2);
        position[2] = (sint16)((r_s16(object + 2168) + r_s16(object + 2056)) / 2);
        /* weapon slot 11 retains constructor 10 and its three payload words */
        uint32 result = object_create((uint32)r_s16(object + 4298), (const uint32[]){(uint32)r_s16(object + 4300), object, position_address});
        w_u32(object + 4304, result);
        return r_u32(object + 4304);
    }
    const WORLD_MARKER *markers = terrain.markers;
    uint32 kind = markers[0].kind;
    uint32 index = 0;
    if (kind != 2)
    {
        if (kind)
        {
            while (index + 1 < 128)
            {
                ++index;
                kind = markers[index].kind;
                if (!kind || kind == 2)
                    break;
            }
        }
        kind = terrain.markers[index].kind;
    }
    if (kind == 2 && index < 128)
    {
        uint32 effect = r_u32(object + 4304);
        sint32 x = r_s16(effect - 20);
        sint32 y = r_s16(effect - 18);
        sint32 z = r_s16(effect - 16);
        const WORLD_MARKER *point = &terrain.markers[index];
        position[0] = point->x;
        position[1] = point->y;
        position[2] = point->z;
        vector[0] = x - position[0];
        vector[1] = y - position[1];
        vector[2] = z - position[2];
        VectorNormalS((VECTOR *)vector, (SVECTOR *)direction);
        matrix.m[1][0] = 0;
        matrix.m[0][2] = direction[0];
        matrix.m[1][2] = direction[1];
        matrix.m[2][2] = direction[2];
        matrix.m[0][0] = direction[2];
        matrix.m[2][0] = -direction[0];
        sub_800150FC(&matrix, 2, 0);
        uint32 duration = r_u32(0x80089D64);
        uint32 speed = r_u32(0x80089D70);
        uint32 last = r_u32(0x80089D04);
        uint32 sound = r_u32(0x80089D0C);
        object_create(20, (const uint32[]){object, matrix_address, position_address, speed, (duration * 30 + 2048) >> 12, sound, last});
    }
    object_request_removal(r_u32(object + 4304));
    w_u32(object + 4304, 0);
    return r_u32(object + 4304);
}

uint32 sub_800333A4(uint32 object, const WORLD_MARKER *markers)
{
    FUNCTION_MARKER(0x800333A4, "SCUS_942.49");
    uint32 index = 0;
    uint32 kind = markers[0].kind;
    if (kind != 2)
    {
        if (kind)
        {
            while (index + 1 < 128)
            {
                ++index;
                kind = markers[index].kind;
                if (!kind || kind == 2)
                    break;
            }
        }
        kind = terrain.markers[index].kind;
    }
    if (kind != 2 || index >= 128)
        return 0;
    GAME_OBJECT *source = prop_get_aiming();
    if (!source)
        return 0;
    sint16 position[4], direction[4];
    uint32 vector[4];
    MATRIX matrix = {0};
    uint32 position_address = DRAFT_LOCAL_ADDRESS(position, sizeof(position));
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
    const WORLD_MARKER *point = &terrain.markers[index];
    position[0] = point->x;
    position[1] = point->y;
    position[2] = point->z;
    vector[0] = source->prop.transform.m[0][2];
    vector[1] = source->prop.transform.m[1][2];
    vector[2] = source->prop.transform.m[2][2];
    VectorNormalS((VECTOR *)vector, (SVECTOR *)direction);
    matrix.m[1][0] = 0;
    matrix.m[0][2] = direction[0];
    matrix.m[1][2] = direction[1];
    matrix.m[2][2] = direction[2];
    matrix.m[0][0] = direction[2];
    matrix.m[2][0] = -direction[0];
    sub_800150FC(&matrix, 2, 0);
    uint32 duration = r_u32(0x80089D64);
    uint32 speed = r_u32(0x80089D70);
    uint32 last = r_u32(0x80089D04);
    uint32 sound = r_u32(0x80089D0C);
    return object_create(20, (const uint32[]){object, matrix_address, position_address, speed, (duration * 30 + 2048) >> 12, sound, last});
}

GAME_OBJECT *prop_get_aiming(void)
{
    FUNCTION_MARKER(0x800354B0, "SCUS_942.49");
    return terrain.aiming_prop;
}

uint32 sector_motion_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80034EC0, "SCUS_942.49");
    SECTOR_MOTION *motion = &object->motion;
    const SECTOR_STAGE *stage = motion->stage;
    MATRIX *transform = &motion->transform;
    sint16 position[3];
    memcpy(position, object->position, sizeof(position));
    ++motion->age;
    if (motion->age > stage->delay)
    {
        if (motion->rotating)
        {
            VECTOR first = {transform->m[0][2], transform->m[1][2], transform->m[2][2], 0};
            VECTOR second = {stage->target.m[0][2], stage->target.m[1][2], stage->target.m[2][2], 0};
            VECTOR cross;
            OuterProduct0(&first, &second, &cross);
            cross.vx = (sint32)((uint32)cross.vx + 2048) >> 12;
            cross.vy = (sint32)((uint32)cross.vy + 2048) >> 12;
            cross.vz = (sint32)((uint32)cross.vz + 2048) >> 12;
            Square0(&cross, &first);
            if ((sint32)SquareRoot0((sint32)((uint32)first.vx + first.vy + first.vz)) < 513)
                motion->rotating = 0;
            else
            {
                SVECTOR normal;
                VectorNormalS(&cross, &normal);
                sint16 direction[3] = {normal.vx, normal.vy, normal.vz};
                for (uint32 axis = 0; axis < 3; ++axis)
                {
                    position[axis] = (sint16)transform->t[axis];
                }
                sub_80014EA8(direction, motion->angle, transform);
                for (uint32 axis = 0; axis < 3; ++axis)
                {
                    transform->t[axis] = position[axis];
                }
                motion->angle += (motion->angular_speed + 2048) >> 12;
                motion->angular_speed += 1024;
                if (motion->angular_speed > 0x80000)
                    motion->angular_speed = 0x80000;
            }
        }
        if (motion->translating)
        {
            sint16 delta[3];
            uint32 step = (motion->speed + 2048) >> 12;
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                delta[axis] = (sint16)((uint32)stage->target.t[axis] - position[axis]);
                sint32 distance = delta[axis];
                sint32 sign = (distance > 0) - (distance < 0);
                uint32 magnitude = distance < 0 ? -distance : distance;
                if (magnitude > step)
                    magnitude = step;
                position[axis] = (sint16)(position[axis] + sign * (sint32)magnitude);
                transform->t[axis] = position[axis];
                object->position[axis] = position[axis];
            }
            motion->speed += 2048;
            if (motion->speed > 0x44444)
                motion->speed = 0x44444;
            VECTOR difference = {delta[0], delta[1], delta[2], 0}, squared;
            Square0(&difference, &squared);
            uint32 sum = xport_gte_read_data(9);
            sum += xport_gte_read_data(10);
            sum += xport_gte_read_data(11);
            if ((sint32)SquareRoot0((sint32)sum) < 32)
                motion->translating = 0;
        }
        if (!motion->rotating && !motion->translating)
        {
            motion->sector->moving = 0;
            world_set_stage_visibility(motion->sector, motion->sector->current, 1);
            object_request_removal(object);
        }
    }
    if (motion->age % motion->period)
        return motion->age;
    uint32 index = motion->particle_index;
    motion->particle_index = index < stage->primitive_count ? index + 1 : 0;
    /* the particle cycle samples the position just beyond the final primitive */
    SVECTOR pivot, delta;
    uint32 sample = stage->first_primitive + index;
    pivot = sample == terrain.motion_count ? terrain.motion_tail : terrain.motion_records[sample].vertices[0];
    ApplyMatrixSV(transform, &pivot, &delta);
    delta.vx = (sint16)(delta.vx + position[0]);
    delta.vy = (sint16)(delta.vy + position[1]);
    delta.vz = (sint16)(delta.vz + position[2]);
    return sub_800276AC(DRAFT_LOCAL_ADDRESS(&delta, sizeof(delta)), 0, 800, 0, 0, 0xFFFFFFFF);
}
