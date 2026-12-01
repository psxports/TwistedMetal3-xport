#include "batch.h"

void sub_80010000(uint32 list, uint32 ordering_entry, uint32 *packet_cursor, uint32 packet_end, uint32 model, uint32 part)
{
    FUNCTION_MARKER(0x80010000, "SCUS_942.49");
    uint32 packet = *packet_cursor;
    uint32 part_table = model + part * 4;
    uint32 geometry = r_u32(part_table);
    uint32 maximum_end = packet + r_u32(geometry + 4) * 40;
    if ((sint32)maximum_end < (sint32)packet_end)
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
                    xport_gte_write_control(index, r_u32(matrix + index * 4));
                for (uint32 index = 0; index < 3; ++index)
                    xport_gte_write_control(index + 5, r_u32(matrix + 18 + index * 4));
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
                    xport_gte_write_data(index, r_u32(vertex + index * 4));
                remaining -= 3;
                xport_gte_execute(0x4A280030);
                vertex += 24;
                for (uint32 index = 0; index < 3; ++index)
                    w_u32(screen + index * 4, xport_gte_read_data(12 + index));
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
                    point_address[index] = 0x1F8000D2 + ((indices >> (index * 8)) & 255) * 4;
                if (!(flags & 128))
                {
                    for (uint32 index = 0; index < 3; ++index)
                        xport_gte_write_data(12 + index, r_u32(point_address[index]));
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
                        points[index] = r_u32(point_address[index]);
                uint32 bytes, fourth = 0;
                if ((flags & 127) != 36)
                    fourth = r_u32(0x1F8000D2 + (indices >> 24) * 4);
                w_u32(packet + 8, points[0]);
                w_u32(packet + 16, points[1]);
                w_u32(packet + 24, points[2]);
                if ((flags & 127) == 36)
                {
                    uint32 uv0 = r_u32(face + 4), uv1 = r_u32(face + 8);
                    uint16 uv2 = r_u16(face + 12);
                    w_u32(packet + 12, uv0);
                    w_u32(packet + 20, uv1);
                    w_u16(packet + 28, uv2);
                    w_u32(packet + 4, (color_code & 0x7FFFFFFF) | tint);
                    w_u8(packet + 3, 7);
                    bytes = 32;
                }
                else
                {
                    w_u32(packet + 32, fourth);
                    uint32 uv0 = r_u32(face + 4), uv1 = r_u32(face + 8);
                    uint16 uv2 = r_u16(face + 12), uv3 = r_u16(face + 14);
                    w_u32(packet + 12, uv0);
                    w_u32(packet + 20, uv1);
                    w_u16(packet + 28, uv2);
                    w_u16(packet + 36, uv3);
                    w_u32(packet + 4, (color_code & 0x7FFFFFFF) | tint);
                    w_u8(packet + 3, 9);
                    bytes = 40;
                }
                uint32 previous = r_u32(ordering_entry);
                w_u32(packet, (r_u32(packet) & 0xFF000000) | (previous & 0xFFFFFF));
                w_u32(ordering_entry, packet & 0xFFFFFF);
                packet += bytes;
                face += 20;
            }
        }
    }
    *packet_cursor = packet;
}

void sub_800103A4(uint32 list, uint32 ordering_entry, uint32 *packet_cursor, uint32 packet_end, uint32 model, uint32 part)
{
    FUNCTION_MARKER(0x800103A4, "SCUS_942.49");
    uint32 packet = *packet_cursor;
    uint32 part_table = model + part * 4;
    uint32 geometry = r_u32(part_table);
    uint32 maximum_end = packet + r_u32(geometry + 4) * 76 + 12;
    if ((sint32)maximum_end < (sint32)packet_end)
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
                    xport_gte_write_control(index, r_u32(matrix + index * 4));
                for (uint32 index = 0; index < 3; ++index)
                    xport_gte_write_control(index + 5, r_u32(matrix + 18 + index * 4));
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
                    xport_gte_write_data(index, r_u32(vertex + index * 4));
                remaining -= 3;
                xport_gte_execute(0x4A280030);
                vertex += 24;
                for (uint32 index = 0; index < 3; ++index)
                    w_u32(screen + index * 4, xport_gte_read_data(12 + index));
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
                    point_address[index] = 0x1F8000D2 + ((indices >> (index * 8)) & 255) * 4;
                if (!(flags & 128))
                {
                    for (uint32 index = 0; index < 3; ++index)
                        xport_gte_write_data(12 + index, r_u32(point_address[index]));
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
                        points[index] = r_u32(point_address[index]);
                uint32 bytes, fourth = 0;
                if ((flags & 127) != 36)
                    fourth = r_u32(0x1F8000D2 + (indices >> 24) * 4);
                w_u32(packet + 8, points[0]);
                w_u32(packet + 16, points[1]);
                w_u32(packet + 24, points[2]);
                if ((flags & 127) == 36)
                {
                    uint32 uv0 = r_u32(face + 4), uv1 = r_u32(face + 8);
                    uint16 uv2 = r_u16(face + 12);
                    w_u32(packet + 12, uv0);
                    w_u32(packet + 20, uv1);
                    w_u16(packet + 28, uv2);
                    w_u32(packet + 4, (color_code & 0x7FFFFFFF) | tint);
                    w_u8(packet + 3, 7);
                    bytes = 32;
                }
                else
                {
                    w_u32(packet + 32, fourth);
                    uint32 uv0 = r_u32(face + 4), uv1 = r_u32(face + 8);
                    uint16 uv2 = r_u16(face + 12), uv3 = r_u16(face + 14);
                    w_u32(packet + 12, uv0);
                    w_u32(packet + 20, uv1);
                    w_u16(packet + 28, uv2);
                    w_u16(packet + 36, uv3);
                    w_u32(packet + 4, (color_code & 0x7FFFFFFF) | tint);
                    w_u8(packet + 3, 9);
                    bytes = 40;
                }
                uint32 previous = r_u32(ordering_entry);
                w_u32(packet, (r_u32(packet) & 0xFF000000) | (previous & 0xFFFFFF));
                w_u32(ordering_entry, packet & 0xFFFFFF);
                packet += bytes;
                face += 20;
            }
        }
    }
    *packet_cursor = packet;
}

void sub_80010764(uint32 list, uint32 ordering_entry, uint32 *packet_cursor, uint32 packet_end, uint32 model, uint32 part)
{
    FUNCTION_MARKER(0x80010764, "SCUS_942.49");
    uint32 packet = *packet_cursor;
    uint32 part_table = model + part * 4;
    uint32 geometry = r_u32(part_table);
    uint32 maximum_end = packet + r_u32(geometry + 4) * 36 + 12;
    if ((sint32)maximum_end < (sint32)packet_end)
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
                    xport_gte_write_control(index, r_u32(matrix + index * 4));
                for (uint32 index = 0; index < 3; ++index)
                    xport_gte_write_control(index + 5, r_u32(matrix + 18 + index * 4));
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
                    xport_gte_write_data(index, r_u32(vertex + index * 4));
                remaining -= 3;
                xport_gte_execute(0x4A280030);
                vertex += 24;
                for (uint32 index = 0; index < 3; ++index)
                    w_u32(screen + index * 4, xport_gte_read_data(12 + index));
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
                    point_address[index] = 0x1F8000D2 + ((indices >> (index * 8)) & 255) * 4;
                if (!(flags & 128))
                {
                    for (uint32 index = 0; index < 3; ++index)
                        xport_gte_write_data(12 + index, r_u32(point_address[index]));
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
                        points[index] = r_u32(point_address[index]);
                uint32 bytes, fourth = 0;
                if ((flags & 127) != 36)
                    fourth = r_u32(0x1F8000D2 + (indices >> 24) * 4);
                w_u32(packet + 8, points[0]);
                w_u32(packet + 16, points[1]);
                w_u32(packet + 24, points[2]);
                if ((flags & 127) == 36)
                {
                    uint32 uv0 = r_u32(face + 4), uv1 = r_u32(face + 8);
                    uint16 uv2 = r_u16(face + 12);
                    w_u32(packet + 12, uv0);
                    w_u32(packet + 20, uv1);
                    w_u16(packet + 28, uv2);
                    w_u32(packet + 4, (color_code & 0x7FFFFFFF) | tint);
                    w_u8(packet + 3, 7);
                    bytes = 32;
                }
                else
                {
                    w_u32(packet + 32, fourth);
                    uint32 uv0 = r_u32(face + 4), uv1 = r_u32(face + 8);
                    uint16 uv2 = r_u16(face + 12), uv3 = r_u16(face + 14);
                    w_u32(packet + 12, uv0);
                    w_u32(packet + 20, uv1);
                    w_u16(packet + 28, uv2);
                    w_u16(packet + 36, uv3);
                    w_u32(packet + 4, (color_code & 0x7FFFFFFF) | tint);
                    w_u8(packet + 3, 9);
                    bytes = 40;
                }
                uint32 previous = r_u32(ordering_entry);
                w_u32(packet, (r_u32(packet) & 0xFF000000) | (previous & 0xFFFFFF));
                w_u32(ordering_entry, packet & 0xFFFFFF);
                packet += bytes;
                face += 20;
            }
        }
    }
    *packet_cursor = packet;
}

uint32 sub_80012324(sint32 x, sint32 z)
{
    FUNCTION_MARKER(0x80012324, "SCUS_942.49");
    sint32 column = (x >> 10) + 32;
    sint32 row = (z >> 10) + 32;
    if ((uint32)column >= 64 || row < 0 || row >= 64)
        return 0;
    uint32 world = r_u32(0x80089C98);
    uint32 cell = r_u16(world + (uint32)column * 2 + (uint32)row * 128);
    if (cell == 0xFFFF)
        return 0;
    return world + cell * 56 + 0x283C;
}

uint32 sub_80012A20(uint32 object, uint32 group, uint8 visible)
{
    FUNCTION_MARKER(0x80012A20, "SCUS_942.49");
    uint32 record = object + group * 72;
    uint32 count = r_u32(record + 68);
    if ((sint32)count <= 0)
        return count;
    uint32 index = 0;
    do
    {
        uint32 first = r_u32(record + 64);
        uint32 offsets = r_u32(0x80089C90);
        uint32 faces = r_u32(0x80089CC0);
        uint32 face = faces + r_u32(offsets + (first + index) * 4);
        uint8 code = r_u8(face + 3);
        if (code == 60 || code == 52)
            w_u8(face + 19, visible);
        else
            w_u8(face + 10, visible);
        count = r_u32(record + 68);
        ++index;
    } while ((sint32)index < (sint32)count);
    return group * 9;
}

uint32 sub_80012AC8(uint32 object, uint16 value)
{
    FUNCTION_MARKER(0x80012AC8, "SCUS_942.49");
    uint32 selected = r_u8(object + 1);
    uint32 count = r_u32(object + selected * 72 + 76);
    if ((sint32)count <= 0)
        return count;
    uint32 index = 0;
    do
    {
        uint32 first = r_u32(object + selected * 72 + 72);
        uint32 model = r_u32(0x80089EE0) + (first + index) * 76;
        w_u16(model + 50, value);
        selected = r_u8(object + 1);
        count = r_u32(object + selected * 72 + 76);
        ++index;
    } while ((sint32)index < (sint32)count);
    return selected * 8;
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

uint32 sub_80016D28(sint16 resource, sint16 frame)
{
    FUNCTION_MARKER(0x80016D28, "SCUS_942.49");
    uint32 result = r_u32(0x800896A0);
    if (!result)
        return result;
    if (resource >= r_u16(0x80089EFE))
        return (uint32)(sint32)resource << 3;
    uint32 offset = (uint32)(sint32)resource * 36;
    uint32 record = r_u32(0x80089F08) + offset;
    if (frame >= r_s16(record + 18))
        return 0;
    result = r_s16(record + 16);
    if ((sint32)result < 0)
        return result;
    sint32 count = r_s16(record + 20) - 1;
    uint32 frame_offset = (uint32)(sint32)frame * 8;
    while (count >= 0)
    {
        record = r_u32(0x80089F08) + offset;
        uint32 sources = r_u32(record + 32), mappings = r_u32(record + 24);
        uint32 source = r_u32(sources + frame_offset) + (uint32)count;
        uint32 mapping = mappings + (uint32)count * 4;
        sint16 owner = r_s16(mapping);
        sint16 element = r_s16(mapping + 2);
        uint32 destination = r_u32(0x8008A010 + (uint32)(sint32)owner * 40 + 32);
        uint8 value = r_u8(source);
        w_u8(destination + (uint32)(sint32)element * 8, value);
        --count;
    }
    record = r_u32(0x80089F08) + offset;
    result = r_s16(record + 22);
    count = (sint32)result - 1;
    while (count >= 0)
    {
        record = r_u32(0x80089F08) + offset;
        uint32 sources = r_u32(record + 32), mappings = r_u32(record + 28);
        uint32 source = r_u32(sources + frame_offset + 4) + (uint32)count;
        uint32 element = r_u16(mappings + (uint32)count * 2);
        uint32 destination = r_u32(0x80089F00);
        uint8 value = r_u8(source);
        result = destination + element * 28;
        w_u8(result + 11, value);
        --count;
    }
    return result;
}

uint32 sub_8001746C(void)
{
    FUNCTION_MARKER(0x8001746C, "SCUS_942.49");
    sint32 last = (sint32)(r_u32(0x800896A8) - 1);
    if (last < 0)
        return 0;
    uint32 entry = 0x80089F10 + ((uint32)last << 3);
    do
    {
        uint32 object = r_u32(entry);
        uint8 type = r_u8(object + 1);
        --last;
        if (type == 2)
            return 1;
        entry -= 8;
    } while (last >= 0);
    return 0;
}

uint32 sub_800174C0(uint32 path, uint32 resource_output, sint16 start)
{
    FUNCTION_MARKER(0x800174C0, "SCUS_942.49");
    uint32 start_offset = (uint32)(sint32)start * 28;
    if (!r_u8(r_u32(0x80089F00) + start_offset + 11))
        return 0;
    if (!sub_8001746C())
        return 0;
    w_u16(r_u32(0x80089F00) + start_offset + 14, 0);
    uint32 generation = r_u16(0x800896B8);
    uint32 nodes = r_u32(0x80089F00);
    w_u16(0x800896B8, generation + 1);
    w_u8(nodes + start_offset + 20, 0);
    nodes = r_u32(0x80089F00);
    generation = r_u16(0x800896B8);
    w_u16(nodes + start_offset + 18, generation);
    w_u8(r_u32(0x80089F00) + start_offset + 21, 1);
    w_u16(r_u32(0x80089F00) + start_offset + 22, 0xFFFF);
    w_u16(r_u32(0x80089F00) + start_offset + 24, 0xFFFF);
    w_u16(r_u32(0x80089F00) + start_offset + 26, 0xFFFF);
    sint16 head = start;
    sint32 remaining = 4999;
    for (;;)
    {
        if (head < 0)
        {
            w_u16(resource_output, 0xFFFF);
            return 0;
        }
        sint16 current = head;
        uint32 current_offset = (uint32)(sint32)current * 28;
        nodes = r_u32(0x80089F00);
        head = r_s16(nodes + current_offset + 26);
        if (head >= 0)
            w_u16(nodes + (uint32)(sint32)head * 28 + 24, 0xFFFF);
        w_u8(r_u32(0x80089F00) + current_offset + 21, 2);
        sint32 resource = (sint32)(r_u32(0x800896A8) - 1);
        if (resource >= 0)
        {
            uint32 entry = 0x80089F10 + ((uint32)resource << 3);
            do
            {
                if (current == r_s16(entry + 4))
                {
                    uint32 object = r_u32(entry);
                    if (r_u8(object + 1) == 2)
                    {
                        w_u16(resource_output, resource);
                        uint32 length = (r_u8(r_u32(0x80089F00) + current_offset + 20) + 1) & 255;
                        if (length >= 101)
                            length = 100;
                        uint32 output = path + (length - 1) * 2;
                        sint16 node = current;
                        do
                        {
                            w_u16(output, node);
                            node = r_s16(r_u32(0x80089F00) + (uint32)(sint32)node * 28 + 22);
                            output -= 2;
                        } while (node >= 0);
                        return length;
                    }
                }
                --resource;
                entry -= 8;
            } while (resource >= 0);
        }
        sint32 edge = r_u8(r_u32(0x80089F00) + current_offset + 8) - 1;
        while (edge >= 0)
        {
            nodes = r_u32(0x80089F00);
            uint32 current_node = nodes + current_offset;
            uint32 link = r_u32(current_node + 4) + (uint32)edge * 4;
            sint16 signed_neighbor = r_s16(link + 2);
            uint32 neighbor_offset = (uint32)(sint32)signed_neighbor * 28;
            uint32 neighbor_node = nodes + neighbor_offset;
            uint8 enabled = r_u8(neighbor_node + 11);
            uint16 neighbor = r_u16(link + 2);
            if (!enabled)
                goto next_edge;
            uint32 cost = r_u16(current_node + 14) + r_u16(link);
            generation = r_u16(0x800896B8);
            if (r_u16(neighbor_node + 18) == generation)
            {
                uint8 state = r_u8(neighbor_node + 21);
                if (state == 2)
                    goto next_edge;
                if (state == 1)
                {
                    if ((cost & 0xFFFF) >= r_u16(neighbor_node + 14))
                        goto next_edge;
                    w_u16(neighbor_node + 22, current);
                    w_u16(r_u32(0x80089F00) + neighbor_offset + 14, cost);
                    nodes = r_u32(0x80089F00);
                    uint32 depth = r_u8(nodes + current_offset + 20) + 1;
                    w_u8(nodes + neighbor_offset + 20, depth);
                    nodes = r_u32(0x80089F00);
                    neighbor_node = nodes + neighbor_offset;
                    sint16 previous = r_s16(neighbor_node + 24);
                    if (previous >= 0)
                        w_u16(nodes + (uint32)(sint32)previous * 28 + 26, r_u16(neighbor_node + 26));
                    else
                        head = -1;
                    nodes = r_u32(0x80089F00);
                    neighbor_node = nodes + neighbor_offset;
                    sint16 next = r_s16(neighbor_node + 26);
                    if (next >= 0)
                        w_u16(nodes + (uint32)(sint32)next * 28 + 24, r_u16(neighbor_node + 24));
                }
            }
            else
            {
                w_u16(neighbor_node + 18, generation);
                w_u16(r_u32(0x80089F00) + neighbor_offset + 14, cost);
                w_u16(r_u32(0x80089F00) + neighbor_offset + 22, current);
                nodes = r_u32(0x80089F00);
                uint32 depth = r_u8(nodes + current_offset + 20) + 1;
                w_u8(nodes + neighbor_offset + 20, depth);
                w_u8(r_u32(0x80089F00) + neighbor_offset + 21, 1);
            }
            if (head < 0)
            {
                w_u16(r_u32(0x80089F00) + neighbor_offset + 26, 0xFFFF);
                head = (sint16)neighbor;
                w_u16(r_u32(0x80089F00) + neighbor_offset + 24, 0xFFFF);
            }
            else
            {
                sint16 scan = head, previous = -1;
                nodes = r_u32(0x80089F00);
                neighbor_node = nodes + neighbor_offset;
                uint16 cost_limit = r_u16(neighbor_node + 14);
                uint32 scan_node;
                for (;;)
                {
                    scan_node = nodes + (uint32)(sint32)scan * 28;
                    if (r_u16(scan_node + 14) >= cost_limit)
                        break;
                    previous = scan;
                    scan = r_s16(scan_node + 26);
                    if (scan < 0)
                        break;
                }
                if (previous >= 0)
                {
                    uint32 previous_offset = (uint32)(sint32)previous * 28;
                    w_u16(neighbor_node + 26, r_u16(nodes + previous_offset + 26));
                    nodes = r_u32(0x80089F00);
                    neighbor_node = nodes + neighbor_offset;
                    sint16 next = r_s16(neighbor_node + 26);
                    if (next >= 0)
                        w_u16(nodes + (uint32)(sint32)next * 28 + 24, neighbor);
                    w_u16(r_u32(0x80089F00) + previous_offset + 26, neighbor);
                    w_u16(r_u32(0x80089F00) + neighbor_offset + 24, previous);
                }
                else
                {
                    w_u16(neighbor_node + 26, head);
                    sint16 old_head = head;
                    head = (sint16)neighbor;
                    w_u16(r_u32(0x80089F00) + neighbor_offset + 24, 0xFFFF);
                    w_u16(r_u32(0x80089F00) + (uint32)(sint32)old_head * 28 + 24, neighbor);
                }
            }
        next_edge:
            --edge;
        }
        if (remaining-- <= 0)
            return 0;
    }
}

uint32 sub_8001A3F8(uint32 object)
{
    FUNCTION_MARKER(0x8001A3F8, "SCUS_942.49");
    w_u32(object + 3940, 0);
    w_u32(object + 3936, 7);
    w_u32(object + 3932, 0);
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
uint32 sub_8001C0AC(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001C0AC, "SCUS_942.49");
    sint32 start = r_s16(vehicle + 3386);
    if (start < 0)
        return 0;
    uint32 count = sub_800174C0(vehicle + 3716, vehicle + 3918, start);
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
    sub_8004A294(5, address, size_address, duration_address);
    return sub_8004A294(9, address, color_address, 80, 1365, 384, 20, 0, 0, 0, r_u32(r_u32(0x80089D14) + 600), 1, 2048, 2048, 1);
}

uint32 sub_80012418(uint32 face, uint32 first, uint32 second, uint32 third, uint32 fourth)
{
    FUNCTION_MARKER(0x80012418, "SCUS_942.49");
    uint8 code = r_u8(face + 3);
    if (code != 36 && code != 44 && code != 52 && code != 60)
        draft_unimplemented("Terrain face opcode outside the validated asset format");
    w_u32(first, r_u8(face + 4));
    w_u32(second, r_u8(face + 5));
    w_u32(third, r_u8(face + 6));
    if (code == 44 || code == 60)
    {
        w_u32(fourth, r_u8(face + 7));
        return 4;
    }
    return 3;
}

uint32 sub_800124BC(uint32 face, uint32 vertices, uint32 output)
{
    FUNCTION_MARKER(0x800124BC, "SCUS_942.49");
    uint32 indices[4];
    uint32 address = DRAFT_LOCAL_ADDRESS(indices, sizeof(indices));
    uint32 count = sub_80012418(face, address, address + 4, address + 8, address + 12);
    w_u32(output, 0);
    w_u32(output + 4, 0);
    w_u32(output + 8, 0);
    for (uint32 index = 0; index < count; ++index)
    {
        uint32 vertex = vertices + indices[index] * 8;
        uint32 x = r_u32(output), y = r_u32(output + 4);
        sint32 vx = r_s16(vertex);
        uint32 z = r_u32(output + 8);
        sint32 vy = r_s16(vertex + 2), vz = r_s16(vertex + 4);
        w_u32(output, x + vx);
        w_u32(output + 4, y + vy);
        w_u32(output + 8, z + vz);
    }
    sint32 x = r_s32(output) / (sint32)count;
    sint32 y = r_s32(output + 4) / (sint32)count;
    sint32 z = r_s32(output + 8) / (sint32)count;
    w_u32(output, x);
    w_u32(output + 4, y);
    w_u32(output + 8, z);
    return z;
}

uint32 sub_800125A4(uint32 face, uint32 cell, uint32 side)
{
    FUNCTION_MARKER(0x800125A4, "SCUS_942.49");
    uint32 record = cell + side * 8;
    uint32 cursor = r_u32(0x80089CC0) + r_u32(record + 44);
    if (face < cursor || !r_u8(record + 41))
        return 0;
    uint32 vertices = r_u32(0x80089CB0);
    uint32 index = 0;
    do
    {
        if (cursor == face)
            return vertices + r_u16(cell + side * 8 + 42) * 8;
        uint8 code = r_u8(cursor + 3);
        if (code == 52 || code == 60)
            cursor += 24;
        else if (code == 36 || code == 44)
            cursor += 16;
        else
            draft_unimplemented("Terrain face stride outside the validated asset format");
        ++index;
    } while ((sint32)index < r_u8(cell + side * 8 + 41));
    return 0;
}

uint32 sub_80012674(uint32 face, sint32 x, sint32 z)
{
    FUNCTION_MARKER(0x80012674, "SCUS_942.49");
    uint32 px = x, pz = z;
    sint32 x_span = 1, z_span = 0, x_step = 0, z_step = 0;
    sint32 x_direction = 1, z_direction = -1;
    uint32 moving_x = 1;
    for (;;)
    {
        uint32 cell = sub_80012324((sint32)px, (sint32)pz);
        if (cell)
        {
            uint32 vertices = sub_800125A4(face, cell, 0);
            if (vertices)
                return vertices;
            /* The original second-match branch clears its return in the delay slot */
            if (sub_800125A4(face, cell, 1))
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

uint32 sub_800127C4(uint32 object, uint32 position)
{
    FUNCTION_MARKER(0x800127C4, "SCUS_942.49");
    uint32 selected = r_u8(object + 1);
    uint32 count = r_u32(object + selected * 72 + 68);
    if ((sint32)count <= 0)
        return count;
    uint32 center[4], velocity[4];
    uint32 center_address = DRAFT_LOCAL_ADDRESS(center, sizeof(center));
    uint32 velocity_address = DRAFT_LOCAL_ADDRESS(velocity, sizeof(velocity));
    uint32 index = 0;
    do
    {
        sint32 x = r_s16(position);
        uint32 first = r_u32(object + selected * 72 + 64);
        uint32 offsets = r_u32(0x80089C90);
        uint32 faces = r_u32(0x80089CC0);
        uint32 face = faces + r_u32(offsets + (first + index) * 4);
        sint32 z = r_s16(position + 4);
        uint32 vertices = sub_80012674(face, x, z);
        if (vertices)
        {
            sub_800124BC(face, vertices, center_address);
            uint32 cx = center[0], cy = center[1];
            x = r_s16(position);
            uint32 cz = center[2];
            z = r_s16(position + 4);
            velocity[0] = cx - x;
            velocity[2] = cz - z;
            uint32 y = cy - r_s16(position + 2);
            if ((sint32)y > 0)
                y = 0 - y;
            velocity[1] = y << 3;
            VectorNormal((VECTOR *)velocity, (VECTOR *)velocity);
            sint32 random = sub_80039FD4();
            uint32 vx = velocity[0] * (uint32)(random % 1536 + 768);
            random = sub_80039FD4();
            uint32 vy = velocity[1] * (uint32)(random % 1536 + 768);
            random = sub_80039FD4();
            uint32 vz = velocity[2] * (uint32)(random % 1536 + 768);
            velocity[0] = vx;
            velocity[1] = vy;
            velocity[2] = vz;
            sub_8004A294(14, face, vertices, center_address, velocity_address);
        }
        selected = r_u8(object + 1);
        count = r_u32(object + selected * 72 + 68);
        ++index;
    } while ((sint32)index < (sint32)count);
    return selected * 8;
}

uint32 sub_80012C20(sint16 ticks, uint32 group, uint32 position)
{
    FUNCTION_MARKER(0x80012C20, "SCUS_942.49");
    uint32 object = r_u32(0x80089CA4) + group * 316;
    uint32 result = r_u8(object) - 1;
    if (r_u8(object + 1) == result)
        return result;
    result = r_u8(object + 2);
    if (result)
        return result;
    uint32 elapsed = r_u16(object + 4) + ticks;
    uint32 selected = r_u8(object + 1);
    w_u16(object + 4, elapsed);
    result = r_s16(object + selected * 72 + 8);
    if ((sint16)(uint16)elapsed < (sint32)result)
        return result;
    w_u16(object + 4, 0);
    if (r_u8(object + selected * 72 + 12))
    {
        sub_800127C4(object, position);
        sub_8004A294(12, 1, 0x80012A20, 3, object, (uint32)r_u8(object + 1), 0);
    }
    else
        sub_80012A20(object, selected, 0);
    sub_80012AC8(object, 0);
    selected = r_u8(object + 1);
    if (r_u8(object + selected * 72 + 16))
    {
        sub_8004A294(3, object);
        w_u8(object + 2, 1);
    }
    uint32 next = (r_u8(object + 1) + 1) & 255;
    w_u8(object + 1, next);
    if (!r_u8(object + (next - 1) * 72 + 16))
        sub_80012A20(object, next, 1);
    sub_80012AC8(object, 1);
    sub_80016D28(r_s16(object + 6), r_u8(object + 1));
    uint32 items = r_u32(object + 296);
    if (items && (sint32)r_u8(object + 1) >= (sint32)(r_u8(object) - 1))
    {
        if (r_u32(items))
        {
            uint32 item = r_u32(items);
            items += 4;
            do
            {
                w_u8(item + 1, 2);
                item = r_u32(items);
                items += 4;
            } while (item);
        }
        sub_8004A0F8(r_u32(object + 296));
        w_u32(object + 296, 0);
    }
    return sub_800276AC(position, 0, 500, 0, 0, 0xFFFFFFFF);
}

uint32 sub_8002AB90(uint32 position, sint32 width, sint32 height, uint32 color, uint32 ordering_table, uint32 *cursor, uint32 end)
{
    FUNCTION_MARKER(0x8002AB90, "SCUS_942.49");
    if (*cursor + 32 >= end)
        return 0;
    MATRIX matrix = {0};
    SVECTOR corners[4] = {0};
    uint32 flags, projection;
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
    uint32 corners_address = DRAFT_LOCAL_ADDRESS(corners, sizeof(corners));
    uint32 flags_address = DRAFT_LOCAL_ADDRESS(&flags, sizeof(flags));
    uint32 projection_address = DRAFT_LOCAL_ADDRESS(&projection, sizeof(projection));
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
    uint32 screen0 = *cursor + 8;
    uint32 screen1 = *cursor + 12;
    uint32 screen2 = *cursor + 16;
    uint32 screen3 = *cursor + 20;
    sint32 depth = sub_8005C3F4(corners_address, corners_address + 8, corners_address + 16, corners_address + 24, screen0, screen1, screen2, screen3, projection_address, flags_address);
    uint32 result = 1;
    if (depth >= 9)
    {
        uint32 difference = 96 - (uint32)depth;
        uint32 bucket = 0 - (difference & (uint32)((sint32)difference >> 31));
        sint32 limit = r_s32(0x80089DD0);
        if ((sint32)bucket >= limit)
            bucket = (uint32)limit - 1;
        w_u32(*cursor + 4, color);
        w_u8(*cursor + 3, 5);
        w_u8(*cursor + 7, 40);
        uint32 entry = ordering_table + (bucket << 2);
        uint32 packet = *cursor;
        uint32 packet_tag = r_u32(packet);
        uint32 entry_tag = r_u32(entry);
        w_u32(packet, (packet_tag & 0xFF000000) | (entry_tag & 0xFFFFFF));
        entry_tag = r_u32(entry);
        packet = *cursor;
        w_u32(entry, (entry_tag & 0xFF000000) | (packet & 0xFFFFFF));
        result = *cursor + 24;
        *cursor = result;
    }
    sub_8005B978();
    return result;
}

uint32 sub_800309D4(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    FUNCTION_MARKER(0x800309D4, "SCUS_942.49");
    uint32 matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B8D4();
    sub_8005B614(view, object + 116, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 resource = r_u32(0x80089D14);
    uint32 result = sub_80029660(resource + 64, r_u32(resource + 912), r_u32(resource + 916), 0, ordering_table, cursor, end);
    sub_8005B978();
    return result;
}

uint32 sub_80032EA0(uint32 object, uint32 mode)
{
    FUNCTION_MARKER(0x80032EA0, "SCUS_942.49");
    MATRIX matrix;
    SVECTOR position;
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
    uint32 position_address = DRAFT_LOCAL_ADDRESS(&position, sizeof(position));
    uint32 target = sub_8002E964(mode, object, &matrix);
    sub_80026B88(object, 2, &position);
    sub_8004A294(8, 3, 3, object, target, position_address, matrix_address, mode);
    sub_8004A294(19, object, 30, 15);
    return sub_8004A294(22, (uint32)r_u8(r_u32(object + 4040) + 55), 5, object, 1300);
}

uint32 sub_80032F60(void)
{
    FUNCTION_MARKER(0x80032F60, "SCUS_942.49");
    uint32 result = 0;
    sint16 position[4];
    uint32 position_address = DRAFT_LOCAL_ADDRESS(position, sizeof(position));
    for (uint32 index = 0; index < 128; ++index)
    {
        uint32 point = r_u32(0x80089C98) + index * 8 + 9216;
        uint32 kind = r_u8(point + 6);
        if (kind == 3)
        {
            sint16 x = r_s16(point);
            uint32 duration = r_u32(0x80089D7C);
            sint16 y = r_s16(point + 2);
            sint16 z = r_s16(point + 4);
            uint32 first = r_u32(0x80089D10);
            uint32 second = r_u32(0x80089D78);
            uint32 third = r_u32(0x80089D88);
            position[0] = x;
            position[1] = y;
            position[2] = z;
            result = sub_8004A294(25, 0, (duration * 30 + 2048) >> 12, position_address, first, second, third);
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
        uint32 point = r_u32(0x80089C98) + index * 8 + 9216;
        uint32 kind = r_u8(point + 6);
        if (kind == 5)
        {
            sint16 x = r_s16(point);
            uint32 duration = r_u32(0x80089D84);
            sint16 y = r_s16(point + 2);
            sint16 z = r_s16(point + 4);
            uint32 first = r_u32(0x80089D24);
            uint32 second = r_u32(0x80089D80);
            uint32 third = r_u32(0x80089D00);
            position[0] = x;
            position[1] = y;
            position[2] = z;
            result = sub_8004A294(25, 0, (duration * 30 + 2048) >> 12, position_address, first, second, third);
        }
        else if (!kind)
            break;
    }
    return result;
}

uint32 sub_800328F4(uint32 object, uint32 mode)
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
    uint32 target = sub_8002E964(mode, object, &matrix);
    sub_80026B88(object, 2, &position);
    sub_8005BB84(object + 1536, offset_address, transformed_address);
    transformed[0] = (sint16)(uint16)(transformed[0] + position.vx);
    transformed[1] = (sint16)(uint16)(transformed[1] + position.vy);
    transformed[2] = (sint16)(uint16)(transformed[2] + position.vz);
    sub_8004A294(8, 15, 22, object, target, position_address, matrix_address, mode);
    sub_80026B88(object, 0, &position);
    sub_8004A294(8, 15, 22, object, target, position_address, matrix_address, mode);
    sub_80026B88(object, 1, &position);
    sub_8004A294(8, 15, 23, object, target, position_address, matrix_address, mode);
    return sub_8004A294(22, (uint32)r_u8(r_u32(object + 4040) + 55), 5, object, 1200);
}

uint32 sub_80024DF0(uint32 list, uint32 ordering_entry, uint32 *cursor, uint32 end, uint32 model, uint32 part)
{
    FUNCTION_MARKER(0x80024DF0, "SCUS_942.49");
    uint32 table = model + part * 4;
    uint32 geometry = r_u32(table);
    uint32 face_capacity = r_u32(geometry + 4);
    uint32 packet = *cursor;
    if (packet + face_capacity * 36 + 8 >= end)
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
                xport_gte_write_control(index, r_u32(matrix + index * 4));
            loaded_matrix = matrix;
        }
        uint32 vertex = vertices + ((uint32)r_s16(entry + 4) << 3);
        sint32 vertex_count = r_s16(entry + 6);
        uint32 screen = 0x1F8000E0;
        while (vertex_count > 0)
        {
            for (uint32 index = 0; index < 6; ++index)
                xport_gte_write_data(index, r_u32(vertex + index * 4));
            xport_gte_execute(0x4A280030);
            vertex_count -= 3;
            vertex += 24;
            for (uint32 index = 0; index < 3; ++index)
                w_u32(screen + index * 4, xport_gte_read_data(12 + index));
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
                uint32 bytes;
                if (kind == 36)
                {
                    w_u8(packet + 3, 6);
                    w_u8(packet + 7, 50);
                    w_u8(packet + 4, tint);
                    w_u8(packet + 5, tint);
                    w_u8(packet + 6, tint);
                    w_u8(packet + 12, 0);
                    w_u8(packet + 13, tint);
                    w_u8(packet + 14, tint);
                    w_u8(packet + 20, 0);
                    w_u8(packet + 21, 0);
                    w_u8(packet + 22, tint);
                    bytes = 28;
                }
                else
                {
                    w_u8(packet + 3, 8);
                    w_u8(packet + 7, 58);
                    w_u8(packet + 4, 0);
                    w_u8(packet + 5, tint);
                    w_u8(packet + 6, tint);
                    w_u8(packet + 12, 0);
                    w_u8(packet + 13, 0);
                    w_u8(packet + 14, tint);
                    w_u8(packet + 20, 0);
                    w_u8(packet + 21, tint);
                    w_u8(packet + 22, tint);
                    w_u8(packet + 28, tint);
                    w_u8(packet + 29, tint);
                    w_u8(packet + 30, tint);
                    bytes = 36;
                }
                w_u32(packet + 8, xy0);
                w_u32(packet + 16, xy1);
                w_u32(packet + 24, xy2);
                if (kind == 44)
                    w_u32(packet + 32, xy3);
                uint32 packet_tag = r_u32(packet);
                uint32 ordering_tag = r_u32(ordering_entry);
                w_u32(packet, (packet_tag & 0xFF000000) | (ordering_tag & 0xFFFFFF));
                ordering_tag = r_u32(ordering_entry);
                uint32 packet_link = packet & 0xFFFFFF;
                packet += bytes;
                w_u32(ordering_entry, (ordering_tag & 0xFF000000) | packet_link);
            }
            face += 20;
        }
        --nodes;
    }
    w_u8(packet + 3, 1);
    uint32 mode = r_u32(0x800D2EF0);
    w_u32(packet + 4, mode ? 0xE1000220 : 0xE1000020);
    *cursor = packet + 8;
    return mode;
}

void sub_8002B374(uint32 records, sint32 count, uint32 ordering_table, uint32 *cursor, uint32 end)
{
    FUNCTION_MARKER(0x8002B374, "SCUS_942.49");
    for (sint32 index = 0; index < count; ++index, records += 52)
    {
        uint32 packet = *cursor;
        if (packet + 52 >= end)
            return;
        uint32 kind = r_u8(records + 35);
        uint32 texture = r_u32(records + 48);
        if (kind != 52 && kind != 60)
            continue;
        for (uint32 word = 0; word < 6; ++word)
            xport_gte_write_data(word, r_u32(records + word * 4));
        w_u32(packet + 12, r_u32(texture));
        xport_gte_execute(0x4A280030);
        w_u32(*cursor + 24, r_u32(texture + 4));
        sint32 depth = (sint32)xport_gte_read_data(17);
        if (kind == 60)
        {
            packet = *cursor;
            w_u32(packet + 8, xport_gte_read_data(12));
            w_u32(packet + 20, xport_gte_read_data(13));
            w_u32(packet + 32, xport_gte_read_data(14));
        }
        xport_gte_execute(0x4B400006);
        w_u16(*cursor + 36, r_u16(texture + 8));
        if (kind == 60)
            w_u16(*cursor + 48, r_u16(texture + 10));
        sint32 area = (sint32)xport_gte_read_data(24);
        if ((!r_u8(records + 6) && area <= 0) || depth <= 0)
            continue;
        uint32 bytes, tag;
        if (kind == 52)
        {
            w_u32(*cursor + 4, r_u32(records + 32));
            w_u32(*cursor + 16, r_u32(records + 36));
            w_u32(*cursor + 28, r_u32(records + 40));
            packet = *cursor;
            w_u32(packet + 8, xport_gte_read_data(12));
            w_u32(packet + 20, xport_gte_read_data(13));
            w_u32(packet + 32, xport_gte_read_data(14));
            depth >>= 2;
            sint32 limit = r_s32(0x80089DD0);
            if (depth >= limit)
                depth = (sint32)((uint32)limit - 1);
            bytes = 40;
            tag = 0x09000000;
        }
        else
        {
            xport_gte_write_data(0, r_u32(records + 24));
            xport_gte_write_data(1, r_u32(records + 28));
            w_u32(*cursor + 4, r_u32(records + 32));
            w_u32(*cursor + 16, r_u32(records + 36));
            xport_gte_execute(0x4A280030);
            sint32 limit = r_s32(0x80089DD0);
            depth >>= 2;
            if (depth >= limit)
                depth = (sint32)((uint32)limit - 1);
            w_u32(*cursor + 44, xport_gte_read_data(12));
            w_u32(*cursor + 28, r_u32(records + 40));
            w_u32(*cursor + 40, r_u32(records + 44));
            bytes = 52;
            tag = 0x0C000000;
        }
        uint32 entry = ordering_table + ((uint32)depth << 2);
        uint32 previous = r_u32(entry);
        packet = *cursor;
        w_u32(packet, (previous & 0xFFFFFF) | tag);
        w_u32(entry, *cursor & 0xFFFFFF);
        *cursor = *cursor + bytes;
    }
}

void sub_8002B66C(uint32 records, sint32 count, uint32 ordering_table, uint32 *cursor, uint32 end)
{
    FUNCTION_MARKER(0x8002B66C, "SCUS_942.49");
    for (sint32 index = 0; index < count; ++index, records += 40)
    {
        uint32 packet = *cursor;
        if (packet + 40 >= end)
            return;
        uint32 kind = r_u8(records + 35);
        uint32 texture = r_u32(records + 36);
        if (kind != 36 && kind != 44)
            continue;
        for (uint32 word = 0; word < 6; ++word)
            xport_gte_write_data(word, r_u32(records + word * 4));
        w_u32(packet + 12, r_u32(texture));
        xport_gte_execute(0x4A280030);
        w_u32(*cursor + 20, r_u32(texture + 4));
        sint32 depth = (sint32)xport_gte_read_data(17);
        if (kind == 44)
        {
            packet = *cursor;
            w_u32(packet + 8, xport_gte_read_data(12));
            w_u32(packet + 16, xport_gte_read_data(13));
            w_u32(packet + 24, xport_gte_read_data(14));
        }
        xport_gte_execute(0x4B400006);
        w_u16(*cursor + 28, r_u16(texture + 8));
        if (kind == 44)
            w_u16(*cursor + 36, r_u16(texture + 10));
        sint32 area = (sint32)xport_gte_read_data(24);
        if ((!r_u16(records + 6) && area <= 0) || depth <= 0)
            continue;
        uint32 bytes, tag;
        if (kind == 36)
        {
            w_u32(*cursor + 4, r_u32(records + 32));
            packet = *cursor;
            w_u32(packet + 8, xport_gte_read_data(12));
            w_u32(packet + 16, xport_gte_read_data(13));
            w_u32(packet + 24, xport_gte_read_data(14));
            depth >>= 2;
            sint32 limit = r_s32(0x80089DD0);
            if (depth >= limit)
                depth = (sint32)((uint32)limit - 1);
            bytes = 32;
            tag = 0x07000000;
        }
        else
        {
            xport_gte_write_data(0, r_u32(records + 24));
            xport_gte_write_data(1, r_u32(records + 28));
            w_u32(*cursor + 4, r_u32(records + 32));
            xport_gte_execute(0x4A280030);
            sint32 limit = r_s32(0x80089DD0);
            depth >>= 2;
            if (depth >= limit)
                depth = (sint32)((uint32)limit - 1);
            w_u32(*cursor + 32, xport_gte_read_data(12));
            bytes = 40;
            tag = 0x09000000;
        }
        uint32 entry = ordering_table + ((uint32)depth << 2);
        uint32 previous = r_u32(entry);
        packet = *cursor;
        w_u32(packet, (previous & 0xFFFFFF) | tag);
        w_u32(entry, *cursor & 0xFFFFFF);
        *cursor = *cursor + bytes;
    }
}

void sub_80030560(uint32 object)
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
        w_u32(object + 68, 0);
        if (!r_u32(victim - 48))
            sub_800239C0(r_u32(object + 88), r_u32(object + 24), (uint32)r_u16(object + 104), object + 92, 0x8008817C, object + 28, r_u32(object + 44));
        sub_8002DEA4(object);
        return;
    }
    uint32 collision[8], vector[4], scale[4];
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
        uint32 result = sub_80013484((const sint16 *)psx_addr(object, 6), (const sint16 *)psx_addr(object + 8, 6), 2, collision);
        if (result != 1)
            break;
        ++collisions;
        w_u16(object + 8, (sint32)(collision[0] + 2048) >> 12);
        w_u16(object + 10, (sint32)(collision[1] + 2048) >> 12);
        w_u16(object + 12, (sint32)(collision[2] + 2048) >> 12);
        if (collisions >= 4 || collision[5] == 7)
        {
            w_u32(object + 68, 0);
            sub_8002DEA4(object);
            return;
        }
    }
    if (collisions)
    {
        direction[0] = (sint16)(uint16)(r_u16(object) - ((sint32)(collision[0] + 2048) >> 12));
        direction[1] = (sint16)(uint16)(r_u16(object + 2) - ((sint32)(collision[1] + 2048) >> 12));
        direction[2] = (sint16)(uint16)(r_u16(object + 4) - ((sint32)(collision[2] + 2048) >> 12));
        VectorNormalSS((SVECTOR *)direction, (SVECTOR *)direction);
        sint32 nx = (sint16)collision[3];
        sint32 ny = (sint16)(collision[3] >> 16);
        sint32 nz = (sint16)collision[4];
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
    if (sub_80048078(14))
    {
        scale[0] = r_u32(0x80088190);
        scale[1] = r_u32(0x80088194);
        scale[2] = r_u32(0x80088198);
        sub_8005BBE4(object + 116, scale_address);
    }
    w_u32(object + 148, r_u32(object + 148) + 1);
    if (sub_8004A8F4(object))
    {
        w_u32(object + 68, 0);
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
        uint32 result = sub_8004A294((uint32)r_s16(object + 4298), (uint32)r_s16(object + 4300), object, position_address);
        w_u32(object + 4304, result);
        return r_u32(object + 4304);
    }
    uint32 world = r_u32(0x80089C98);
    uint32 kind = r_u8(world + 9222);
    uint32 index = 0;
    if (kind != 2)
    {
        if (kind)
        {
            uint32 point = world;
            while (index < 128)
            {
                point += 8;
                kind = r_u8(point + 9222);
                ++index;
                if (!kind || kind == 2)
                    break;
            }
        }
        kind = r_u8(r_u32(0x80089C98) + index * 8 + 9222);
    }
    if (kind == 2 && index < 128)
    {
        uint32 effect = r_u32(object + 4304);
        sint32 x = r_s16(effect - 20);
        sint32 y = r_s16(effect - 18);
        sint32 z = r_s16(effect - 16);
        uint32 point = r_u32(0x80089C98) + index * 8 + 9216;
        position[0] = r_s16(point);
        position[1] = r_s16(point + 2);
        position[2] = r_s16(point + 4);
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
        sub_8004A294(20, object, matrix_address, position_address, speed, (duration * 30 + 2048) >> 12, sound, last);
    }
    sub_8004A570(r_u32(object + 4304));
    w_u32(object + 4304, 0);
    return r_u32(object + 4304);
}

uint32 sub_800333A4(uint32 object, uint32 world)
{
    FUNCTION_MARKER(0x800333A4, "SCUS_942.49");
    uint32 index = 0;
    uint32 kind = r_u8(world + 9222);
    if (kind != 2)
    {
        if (kind)
        {
            uint32 point = world;
            while (index < 128)
            {
                point += 8;
                kind = r_u8(point + 9222);
                ++index;
                if (!kind || kind == 2)
                    break;
            }
        }
        kind = r_u8(r_u32(0x80089C98) + index * 8 + 9222);
    }
    if (kind != 2 || index >= 128)
        return 0;
    uint32 source = sub_800354B0();
    if (!source)
        return 0;
    sint16 position[4], direction[4];
    uint32 vector[4];
    MATRIX matrix = {0};
    uint32 position_address = DRAFT_LOCAL_ADDRESS(position, sizeof(position));
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
    uint32 point = r_u32(0x80089C98) + index * 8 + 9216;
    position[0] = r_s16(point);
    position[1] = r_s16(point + 2);
    position[2] = r_s16(point + 4);
    vector[0] = r_s16(source + 4);
    vector[1] = r_s16(source + 10);
    vector[2] = r_s16(source + 16);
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
    return sub_8004A294(20, object, matrix_address, position_address, speed, (duration * 30 + 2048) >> 12, sound, last);
}

uint32 sub_800354B0(void)
{
    FUNCTION_MARKER(0x800354B0, "SCUS_942.49");
    return r_u32(0x80089770);
}

uint32 sub_80034EC0(uint32 object)
{
    FUNCTION_MARKER(0x80034EC0, "SCUS_942.49");
    uint32 count = r_u32(object + 72) + 1;
    sint16 position[4], direction[4], delta[4];
    uint32 first[4], second[4], cross[4];
    uint32 delta_address = DRAFT_LOCAL_ADDRESS(delta, sizeof(delta));
    uint32 first_address = DRAFT_LOCAL_ADDRESS(first, sizeof(first));
    uint32 second_address = DRAFT_LOCAL_ADDRESS(second, sizeof(second));
    uint32 cross_address = DRAFT_LOCAL_ADDRESS(cross, sizeof(cross));
    position[0] = r_s16(object - 20);
    w_u32(object + 72, count);
    position[1] = r_s16(object - 18);
    position[2] = r_s16(object - 16);
    uint32 group = r_u32(object) + (uint32)r_s16(object + 4) * 72;
    if ((uint32)r_u16(group + 22) < r_u32(object + 72))
    {
        if (r_u8(object + 78))
        {
            first[0] = r_s16(object + 12);
            first[1] = r_s16(object + 18);
            first[2] = r_s16(object + 24);
            second[0] = r_s16(object + 44);
            second[1] = r_s16(object + 50);
            second[2] = r_s16(object + 56);
            sub_8005C1C0(first_address, second_address, cross_address);
            cross[0] = (sint32)(cross[0] + 2048) >> 12;
            cross[1] = (sint32)(cross[1] + 2048) >> 12;
            cross[2] = (sint32)(cross[2] + 2048) >> 12;
            sub_8005C0FC(cross_address, first_address);
            if ((sint32)sub_8005B124(first[0] + first[1] + first[2]) < 513)
                w_u8(object + 78, 0);
            else
            {
                VectorNormalS((VECTOR *)cross, (SVECTOR *)direction);
                position[0] = (sint16)(uint16)r_u32(object + 28);
                position[1] = (sint16)(uint16)r_u32(object + 32);
                position[2] = (sint16)(uint16)r_u32(object + 36);
                sub_80014EA8(direction, (uint32)r_u16(object + 76), (MATRIX *)psx_addr(object + 8, 32));
                w_u32(object + 28, position[0]);
                w_u32(object + 32, position[1]);
                w_u32(object + 36, position[2]);
                uint32 acceleration = r_u32(object + 80);
                uint32 angle = r_u16(object + 76);
                uint32 next_acceleration = r_u32(object + 80) + 1024 - 0x80000;
                angle += (acceleration + 2048) >> 12;
                w_u16(object + 76, angle);
                w_u32(object + 80, (next_acceleration & (uint32)((sint32)next_acceleration >> 31)) + 0x80000);
            }
        }
        if (r_u8(object + 79))
        {
            uint32 target_x = r_u32(object + 60);
            uint32 target_y = r_u32(object + 64);
            uint32 target_z = r_u32(object + 68);
            delta[0] = (sint16)(uint16)(target_x - position[0]);
            delta[1] = (sint16)(uint16)(target_y - position[1]);
            delta[2] = (sint16)(uint16)(target_z - position[2]);
            uint32 step = (r_u32(object + 84) + 2048) >> 12;
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                sint32 distance = delta[axis];
                sint32 sign = (distance > 0) - (distance < 0);
                uint32 magnitude = distance < 0 ? -distance : distance;
                if (magnitude > step)
                    magnitude = step;
                position[axis] = (sint16)(uint16)(position[axis] + sign * (sint32)magnitude);
            }
            w_u32(object + 28, position[0]);
            w_u32(object + 32, position[1]);
            w_u32(object + 36, position[2]);
            w_u16(object - 20, position[0]);
            w_u16(object - 18, position[1]);
            w_u16(object - 16, position[2]);
            uint32 acceleration = r_u32(object + 84) + 2048;
            w_u32(object + 84, acceleration);
            if (acceleration > 0x44444)
                w_u32(object + 84, 0x44444);
            sub_8005C304(delta_address, first_address);
            if ((sint32)sub_8005B124(first[0] + first[1] + first[2]) < 32)
                w_u8(object + 79, 0);
        }
        if (!(r_u32(object + 76) & 0xFFFF0000))
        {
            w_u8(r_u32(object) + 2, 0);
            uint32 owner = r_u32(object);
            sub_80012A20(owner, r_u8(owner + 1), 1);
            sub_8004A570(object);
        }
    }
    uint32 period = (uint32)r_s16(object + 6);
    count = r_u32(object + 72);
    uint32 remainder = period ? count % period : count;
    if (remainder)
        return count;
    group = r_u32(object) + (uint32)r_s16(object + 4) * 72;
    uint32 primitives = r_u32(0x80089CA8);
    uint32 first_index = r_u16(group + 20);
    uint32 index = r_u16(object + 88);
    uint32 primitive = primitives + first_index * 52 + index * 52;
    if (index < (uint32)r_u8(group + 18))
        w_u16(object + 88, index + 1);
    else
        w_u16(object + 88, 0);
    sub_8005BB84(object + 8, primitive, delta_address);
    delta[0] = (sint16)(uint16)(delta[0] + position[0]);
    delta[1] = (sint16)(uint16)(delta[1] + position[1]);
    delta[2] = (sint16)(uint16)(delta[2] + position[2]);
    return sub_800276AC(delta_address, 0, 800, 0, 0, 0xFFFFFFFF);
}
