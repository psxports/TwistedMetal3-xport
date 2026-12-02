#include "batch.h"
#include "game_file_catalog.h"

static sint32 asset_read_state;

void sub_800353D0(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    FUNCTION_MARKER(0x800353D0, "SCUS_942.49");
    uint32 selected = (uint32)r_s16(object + 4);
    uint32 owner = r_u32(object);
    uint32 primitives = r_u32(0x80089CA8);
    uint32 group = owner + selected * 72;
    uint32 first = r_u16(group + 20);
    sint32 count = r_u8(group + 18);
    primitives += first * 52;
    uint32 matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B8D4();
    sub_8005B614(view, object + 8, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    sub_8002B374(primitives, count, ordering_table, cursor, end);
    sub_8005B978();
}

uint32 sub_800355EC(uint32 output)
{
    FUNCTION_MARKER(0x800355EC, "SCUS_942.49");
    uint32 random = sub_80039FD4();
    w_u16(output, 1023 - (random & 2047));
    random = sub_80039FD4();
    w_u16(output + 2, 255 - (random & 511));
    random = (uint32)sub_80039FD4() & 2047;
    w_u16(output + 4, 1023 - random);
    return random;
}

uint32 sub_8003564C(uint32 object)
{
    FUNCTION_MARKER(0x8003564C, "SCUS_942.49");
    if (!r_u16(object + 46))
        return sub_8004A570(object);
    sint16 position[4], direction[4];
    uint32 vector[4];
    uint32 direction_address = DRAFT_LOCAL_ADDRESS(direction, sizeof(direction));
    uint32 descriptor = r_u32(object + 32);
    uint32 kind = r_u8(descriptor + 26);
    if (kind == 1)
    {
        uint32 owner = 0;
        sint32 total = r_s32(0x800D340C);
        for (sint32 index = 0; index < total; ++index)
        {
            uint32 candidate = r_u32(0x800D3418 + (uint32)index * 4);
            if (r_s16(candidate + 4280))
            {
                owner = candidate;
                break;
            }
        }
        if (owner)
        {
            sint32 best_distance = 0x7FFFFFFF;
            uint32 target = 0;
            sint32 index = 0;
            if (r_s32(0x800D340C) > 0)
            {
                do
                {
                    uint32 candidate = r_u32(0x800D3418 + (uint32)index * 4);
                    if (candidate != owner)
                    {
                        position[0] = r_s16(candidate - 20);
                        position[1] = r_s16(candidate - 18);
                        position[2] = r_s16(candidate - 16);
                        descriptor = r_u32(object + 32);
                        sint32 distance = (sint32)sub_80015764(position[0] - r_s16(descriptor + 4), position[1] - r_s16(descriptor + 6), position[2] - r_s16(descriptor + 8));
                        if (distance < best_distance)
                        {
                            best_distance = distance;
                            target = candidate;
                        }
                    }
                    ++index;
                } while (index < r_s32(0x800D340C));
            }
            if (target)
            {
                position[0] = r_s16(target - 20);
                position[1] = r_s16(target - 18);
                position[2] = r_s16(target - 16);
                descriptor = r_u32(object + 32);
                direction[0] = (sint16)(uint16)(position[0] - r_s16(descriptor + 4));
                direction[1] = (sint16)(uint16)(position[1] - r_s16(descriptor + 6));
                direction[2] = (sint16)(uint16)(position[2] - r_s16(descriptor + 8));
                VectorNormalSS((SVECTOR *)direction, (SVECTOR *)direction);
                w_u16(object + 4, direction[0]);
                w_u16(object + 10, direction[1]);
                w_u16(object + 16, direction[2]);
                w_u16(object + 6, 0);
                w_u16(object, direction[2]);
                w_u16(object + 12, -direction[0]);
                sub_800150FC((MATRIX *)psx_addr(object, 18), 2, 0);
            }
        }
    }
    else if (kind == 2)
    {
        position[0] = r_s16(object - 20);
        position[1] = r_s16(object - 18);
        position[2] = r_s16(object - 16);
        vector[0] = position[0] - r_s16(object + 48);
        vector[1] = position[1] - r_s16(object + 50);
        vector[2] = position[2] - r_s16(object + 52);
        sint32 distance = (sint32)sub_80013D64(vector) / 2;
        descriptor = r_u32(object + 32);
        uint32 refresh = 1;
        if (distance < (sint32)r_u16(descriptor + 12) && r_s16(object + 54) < r_s32(object + 24) && r_s16(object + 50) >= r_s32(object + 24))
        {
            refresh = r_s32(object + 36) % 120 == 0;
            if (refresh)
                sub_800355EC(direction_address);
        }
        else
        {
            direction[0] = (sint16)(uint16)(r_s16(object + 48) - position[0]);
            direction[1] = (sint16)(uint16)(r_s16(object + 50) - position[1]);
            direction[2] = (sint16)(uint16)(r_s16(object + 52) - position[2]);
        }
        if (refresh)
        {
            VectorNormalSS((SVECTOR *)direction, (SVECTOR *)direction);
            if (!direction[0] && !direction[1] && !direction[2])
            {
                sub_800355EC(direction_address);
                VectorNormalSS((SVECTOR *)direction, (SVECTOR *)direction);
            }
            sint32 random = (sint32)sub_80039FD4();
            uint32 maximum = r_u16(r_u32(object + 32) + 16);
            sint32 remainder = maximum ? random % (sint32)maximum : random;
            uint32 speed = maximum + (maximum >> 1) - (uint32)remainder;
            uint32 product = (uint32)direction[0] * speed + 2048;
            w_u16(object + 40, (sint32)product >> 12);
            product = (uint32)direction[1] * speed + 2048;
            w_u16(object + 42, (sint32)product >> 12);
            product = (uint32)direction[2] * speed + 2048;
            w_u16(object + 44, (sint32)product >> 12);
        }
        sint32 dx = r_s16(object + 40);
        uint32 x = r_u32(object + 20);
        sint32 dy = r_s16(object + 42);
        uint32 y = r_u32(object + 24);
        w_u32(object + 20, x + dx);
        sint32 dz = r_s16(object + 44);
        w_u32(object + 24, y + dy);
        uint32 z = r_u32(object + 28) + dz;
        x = r_u32(object + 20);
        w_u16(object - 20, x);
        y = r_u32(object + 24);
        w_u32(object + 28, z);
        w_u16(object - 16, z);
        w_u16(object - 18, y);
    }
    descriptor = r_u32(object + 32);
    if (r_u8(descriptor + 26) != 1)
    {
        sint32 angle = r_s16(descriptor + 20);
        if (angle)
            sub_8005C884(angle, object);
        descriptor = r_u32(object + 32);
        angle = r_s16(descriptor + 22);
        if (angle)
        {
            sub_8005CA24(angle, object);
            descriptor = r_u32(object + 32);
        }
        angle = r_s16(descriptor + 24);
        if (angle)
            sub_8005CBC4(angle, object);
    }
    w_u32(object + 36, r_u32(object + 36) + 1);
    return sub_80015298((MATRIX *)psx_addr(object, 18));
}

void sub_80035B68(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    FUNCTION_MARKER(0x80035B68, "SCUS_942.49");
    uint32 matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B8D4();
    sub_8005B614(view, object, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 descriptor = r_u32(object + 32);
    sint32 count = r_u8(descriptor + 27);
    sub_8002B374(descriptor + 28, count, ordering_table, cursor, end);
    sub_8005B978();
}

uint32 sub_80035C00(uint32 object)
{
    FUNCTION_MARKER(0x80035C00, "SCUS_942.49");
    sint32 x = r_s16(object - 20);
    sint32 y = r_s16(object - 18);
    sint32 z = r_s16(object - 16);
    uint32 radius = r_u32(object - 24);
    uint32 difference = 1 - ((uint32)1 << (radius & 31));
    uint32 range = 1 - (difference & (uint32)((sint32)difference >> 31));
    uint32 midpoint = range + (uint32)((sint32)(range + (range >> 31)) >> 1);
    uint32 delay = 0;
    for (uint32 index = 0; index < 8; ++index)
    {
        sint32 random = (sint32)sub_80039FD4();
        sint32 offset = 512 - random % 1024;
        random = (sint32)sub_80039FD4();
        sint32 remainder = random % (sint32)range;
        uint32 power = midpoint - (uint32)remainder;
        sint32 px = (sint16)(uint16)(x + offset);
        sint32 py = (sint16)(uint16)(y + offset);
        sint32 pz = (sint16)(uint16)(z + offset);
        sub_8004A294(12, delay, 0x800276F0, 5, (uint32)px, (uint32)py, (uint32)pz, 0, power);
        delay += 15;
    }
    if (r_u8(r_u32(object + 32) + 26) == 1)
        w_u32(0x80089770, 0);
    return 1;
}

uint32 sub_80036BBC(uint32 object, const uint32 *arguments)
{
    FUNCTION_MARKER(0x80036BBC, "SCUS_942.49");
    uint32 face = arguments[0];
    uint32 vertices = arguments[1];
    uint32 position = arguments[2];
    uint32 velocity = arguments[3];
    uint32 x = r_u32(position);
    uint32 y = r_u32(position + 4);
    uint32 z = r_u32(position + 8);
    w_u16(object + 2, y);
    w_u16(object + 4, z);
    w_u16(object, x);
    x = (uint32)r_s16(object);
    uint32 gravity = r_u32(0x80089CE0);
    w_u32(object + 8, x << 12);
    y = (uint32)r_s16(object + 2);
    w_u32(object + 16, (uint32)(sint32)(sint16)(uint16)z << 12);
    w_u32(object + 12, y << 12);
    x = r_u32(velocity);
    y = r_u32(velocity + 4);
    z = r_u32(velocity + 8);
    w_u32(object + 20, x);
    w_u32(object + 24, y);
    w_u32(object + 28, z);
    gravity <<= 12;
    w_u32(object + 32, gravity);
    gravity = sub_80015684(gravity, 8738, 18);
    w_u32(object + 32, gravity);
    gravity = sub_80015684(gravity, 8738, 18);
    w_u32(object + 32, gravity);
    sub_80014C04((uint32 *)psx_addr(object + 20, 12), (const uint32 *)psx_addr(object + 20, 12), 8738, 18);
    sub_80014128((MATRIX *)psx_addr(object + 68, 32));
    sint32 px = r_s16(object);
    sint32 py = r_s16(object + 2);
    sint32 pz = r_s16(object + 4);
    w_u32(object + 88, px);
    w_u32(object + 92, py);
    w_u32(object + 96, pz);
    sint16 direction[4];
    uint32 center[4], indices[4];
    uint32 center_address = DRAFT_LOCAL_ADDRESS(center, sizeof(center));
    uint32 indices_address = DRAFT_LOCAL_ADDRESS(indices, sizeof(indices));
    sint32 rx = (sint32)sub_80039FD4() % 128 - 64;
    sint32 ry = (sint32)sub_80039FD4() % 128 - 64;
    sint32 rz = (sint32)sub_80039FD4() % 128 - 64;
    direction[0] = (sint16)rx;
    direction[1] = (sint16)ry;
    direction[2] = (sint16)rz;
    VectorNormalSS((SVECTOR *)direction, (SVECTOR *)direction);
    sint32 random = (sint32)sub_80039FD4();
    sub_80014EA8(direction, random % 409, (MATRIX *)psx_addr(object + 36, 32));
    random = (sint32)sub_80039FD4();
    w_u32(object + 100, random % 4 + 1);
    sub_800124BC(face, vertices, center_address);
    sint32 count = sub_80012418(face, indices_address, indices_address + 4, indices_address + 8, indices_address + 12);
    w_u32(object + 104, 0);
    for (sint32 index = 0; index < count; ++index)
    {
        uint32 vertex = vertices + indices[index] * 8;
        sint32 vx = r_s16(vertex);
        sint32 vy = r_s16(vertex + 2);
        sint32 vz = r_s16(vertex + 4);
        uint32 relative = object + 108 + (uint32)index * 8;
        w_u16(relative, (uint32)vx - center[0]);
        w_u16(relative + 2, (uint32)vy - center[1]);
        w_u16(relative + 4, (uint32)vz - center[2]);
        vx = r_s16(relative);
        vy = r_s16(relative + 2);
        vz = r_s16(relative + 4);
        uint32 squared = (uint32)(vx * vx) + (uint32)(vy * vy) + (uint32)(vz * vz);
        sint32 radius = sub_8005B124(squared);
        if (r_s32(object + 104) < radius)
            w_u32(object + 104, radius);
    }
    uint32 kind = r_u8(face + 3);
    if (kind != 36 && kind != 44 && kind != 52 && kind != 60)
        return 1;
    uint32 stride = kind >= 52 ? 12 : 8;
    uint32 texture_offset = kind >= 52 ? 20 : 12;
    uint32 corners = kind == 44 || kind == 60 ? 4 : 3;
    uint32 packet_words = kind == 36 ? 7 : kind == 60 ? 12 : 9;
    w_u8(object + 143, packet_words);
    w_u8(object + 147, kind);
    w_u16(object + 154, r_u16(r_u32(face + texture_offset) + 2));
    w_u16(object + 154 + stride, r_u16(r_u32(face + texture_offset) + 6));
    for (uint32 corner = 0; corner < corners; ++corner)
    {
        uint32 uv_offset = corner < 3 ? corner * 4 : 10;
        w_u8(object + 152 + corner * stride, r_u8(r_u32(face + texture_offset) + uv_offset));
        w_u8(object + 153 + corner * stride, r_u8(r_u32(face + texture_offset) + uv_offset + 1));
    }
    uint32 colors = kind >= 52 ? corners : 1;
    for (uint32 corner = 0; corner < colors; ++corner)
    {
        uint32 color_offset = corner ? corner * 4 + 4 : 0;
        for (uint32 channel = 0; channel < 3; ++channel)
            w_u8(object + 144 + corner * stride + channel, r_u8(face + color_offset + channel));
    }
    return 1;
}

uint32 sub_80037344(uint32 object)
{
    FUNCTION_MARKER(0x80037344, "SCUS_942.49");
    uint32 vy = r_u32(object + 24);
    uint32 gravity = r_u32(object + 32);
    uint32 x = r_u32(object + 8);
    uint32 vx = r_u32(object + 20);
    w_u32(object + 24, vy + gravity);
    uint32 y = r_u32(object + 12);
    uint32 z = r_u32(object + 16);
    vy = r_u32(object + 24);
    uint32 vz = r_u32(object + 28);
    w_u32(object + 8, x + vx);
    w_u32(object + 12, y + vy);
    w_u32(object + 16, z + vz);
    x = r_u32(object + 8);
    z = r_u32(object + 16);
    w_u32(object + 88, (sint32)(x + 2048) >> 12);
    y = r_u32(object + 12);
    w_u32(object + 96, (sint32)(z + 2048) >> 12);
    w_u32(object + 92, (sint32)(y + 2048) >> 12);
    sub_8005BA24(object + 68, object + 36);
    uint32 timer = r_u32(object + 100) - 1;
    w_u32(object + 100, timer);
    if ((sint32)timer > 0)
        return timer;
    w_u32(object + 100, 4);
    sint16 endpoint[4], impact[4];
    uint32 collision[8];
    uint32 impact_address = DRAFT_LOCAL_ADDRESS(impact, sizeof(impact));
    x = r_u32(object + 88);
    y = r_u32(object + 92);
    z = r_u32(object + 96);
    endpoint[0] = (sint16)(uint16)x;
    endpoint[1] = (sint16)(uint16)y;
    endpoint[2] = (sint16)(uint16)z;
    if (sub_80013484((const sint16 *)psx_addr(object, 6), endpoint, 0, collision) == 1)
    {
        impact[0] = (sint16)((sint32)(collision[0] + 2048) >> 12);
        impact[2] = (sint16)((sint32)(collision[2] + 2048) >> 12);
        impact[1] = (sint16)((sint32)(collision[1] + 2048) >> 12);
        uint32 diameter = r_u32(object + 104) << 1;
        sint32 random = (sint32)sub_80039FD4();
        if (random % 3 == 0)
        {
            uint32 kind = (sub_80039FD4() & 1) ? 0xFFFFFFFE : 0xFFFFFFFF;
            sint32 material = r_s8(r_u32(0x80089C94) + (collision[5] << 5));
            sub_800276AC(impact_address, 0, diameter, material, 0, kind);
            impact[1] = (sint16)(uint16)(impact[1] - ((sint32)diameter >> 1));
        }
        if (!(sub_80039FD4() & 3))
        {
            sint32 material = r_s8(r_u32(0x80089C94) + (collision[5] << 5));
            sub_800276AC(impact_address, 2, diameter, material, 0, 0xFFFFFFFE);
        }
        return sub_8004A570(object);
    }
    w_u16(object, endpoint[0]);
    w_u16(object + 2, endpoint[1]);
    w_u16(object + 4, endpoint[2]);
    sub_80015298((MATRIX *)psx_addr(object + 68, 18));
    w_u16(object - 20, endpoint[0]);
    w_u16(object - 18, endpoint[1]);
    w_u16(object - 16, endpoint[2]);
    return object - 20;
}

void sub_800375AC(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    FUNCTION_MARKER(0x800375AC, "SCUS_942.49");
    uint32 packet = *cursor;
    if (packet + 52 >= end)
        return;
    sub_8005B8D4();
    uint32 matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B614(view, object + 68, matrix_address);
    for (uint32 index = 0; index < 8; ++index)
        xport_gte_write_control(index, matrix[index]);
    for (uint32 index = 0; index < 6; ++index)
        xport_gte_write_data(index, r_u32(object + 108 + index * 4));
    xport_gte_execute(0x4A280030);
    uint32 kind = r_u8(object + 147);
    if (kind != 36 && kind != 44 && kind != 52 && kind != 60)
    {
        *cursor = packet;
        sub_8005B978();
        return;
    }
    uint32 bytes = kind == 36 ? 32 : kind == 60 ? 52 : 40;
    uint32 full_blocks = bytes / 16;
    for (uint32 block = 0; block < full_blocks; ++block)
    {
        uint32 source = object + 140 + block * 16;
        uint32 a = r_u32(source), b = r_u32(source + 4);
        uint32 c = r_u32(source + 8), d = r_u32(source + 12);
        w_u32(packet + block * 16, a);
        w_u32(packet + block * 16 + 4, b);
        w_u32(packet + block * 16 + 8, c);
        w_u32(packet + block * 16 + 12, d);
    }
    uint32 copied = full_blocks * 16;
    if (bytes - copied == 8)
    {
        uint32 a = r_u32(object + 140 + copied);
        uint32 b = r_u32(object + 144 + copied);
        w_u32(packet + copied, a);
        w_u32(packet + copied + 4, b);
    }
    else if (bytes - copied == 4)
        w_u32(packet + copied, r_u32(object + 140 + copied));
    xport_gte_execute(0x4B58002D);
    uint32 stride = kind >= 52 ? 12 : 8;
    w_u32(packet + 8, xport_gte_read_data(12));
    w_u32(packet + 8 + stride, xport_gte_read_data(13));
    w_u32(packet + 8 + stride * 2, xport_gte_read_data(14));
    sint32 depth = xport_gte_read_data(7);
    uint32 quad = kind == 44 || kind == 60;
    if (quad)
    {
        xport_gte_write_data(0, r_u32(object + 132));
        xport_gte_write_data(1, r_u32(object + 136));
        xport_gte_execute(0x4A180001);
    }
    if (depth <= 0)
    {
        sub_8005B978();
        return;
    }
    sint32 limit = r_s32(0x80089DD0);
    if (depth >= limit)
        depth = (sint32)((uint32)limit - 1);
    if (quad)
        w_u32(packet + 8 + stride * 3, xport_gte_read_data(14));
    uint32 entry = ordering_table + ((uint32)depth << 2);
    uint32 tag = kind == 36 ? 0x07000000 : kind == 60 ? 0x0C000000 : 0x09000000;
    w_u32(packet, (r_u32(entry) & 0xFFFFFF) | tag);
    w_u32(entry, packet & 0xFFFFFF);
    *cursor = packet + bytes;
    sub_8005B978();
}

uint32 sub_800379E0(uint32 object, const uint32 *arguments)
{
    FUNCTION_MARKER(0x800379E0, "SCUS_942.49");
    w_u32(object, arguments[0]);
    const MATRIX *matrix = (const MATRIX *)psx_addr(arguments[1], sizeof(MATRIX));
    for (uint32 block = 0; block < 2; ++block)
    {
        uint32 words[4];
        memcpy(words, (const uint8 *)matrix + block * 16, sizeof(words));
        for (uint32 word = 0; word < 4; ++word)
            w_u32(object + 4 + block * 16 + word * 4, words[word]);
    }
    const SVECTOR *position = (const SVECTOR *)psx_addr(arguments[2], sizeof(SVECTOR));
    for (uint32 copy = 0; copy < 3; ++copy)
    {
        sint32 x = position->vx;
        sint32 y = position->vy;
        sint32 z = position->vz;
        w_u16(object + 36 + copy * 8, x);
        w_u16(object + 38 + copy * 8, y);
        w_u16(object + 40 + copy * 8, z);
    }
    sint16 direction[4];
    uint32 velocity[4];

    uint32 speed = arguments[3];
    direction[0] = matrix->m[0][2];
    direction[1] = matrix->m[1][2];
    direction[2] = matrix->m[2][2];
    sub_80013FB4(velocity, speed, direction);
    uint32 x = velocity[0], y = velocity[1], z = velocity[2];
    w_u16(object + 60, x);
    w_u16(object + 62, y);
    w_u16(object + 64, z);
    uint32 first = (uint16)arguments[4];
    sint32 px = r_s16(object + 44);
    w_u16(object + 42, first);
    uint32 second = (uint16)arguments[5];
    w_u16(object + 50, second);
    uint32 variant = arguments[6];
    w_u16(object - 20, px);
    sint32 py = r_s16(object + 46);
    w_u16(object + 76, 14);
    w_u32(object + 72, variant);
    sint32 pz = r_s16(object + 48);
    w_u32(object + 68, 0);
    w_u16(object + 58, 0);
    w_u16(object - 18, py);
    w_u16(object - 16, pz);
    sub_8004A294(22, (uint32)r_s16(object + 76), 13, object, 1180, 160);
    sub_8004A294(22, (uint32)r_s16(object + 76), 0);
    uint32 environment = r_u32(0x80089CBC);
    w_u8(0x80089D20, r_u8(environment + 21));
    w_u8(0x80089D21, r_u8(environment + 22));
    uint32 blue = r_u8(environment + 23);
    w_u32(0x80089838, 1);
    w_u8(0x80089D22, blue);
    return 1;
}

uint32 sub_80037F30(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end)
{
    FUNCTION_MARKER(0x80037F30, "SCUS_942.49");
    sint16 corners[16] = {0}, offset[4] = {-256, 0, 0, 0}, transformed[4];
    uint32 corners_address = DRAFT_LOCAL_ADDRESS(corners, sizeof(corners));
    uint32 offset_address = DRAFT_LOCAL_ADDRESS(offset, sizeof(offset));
    uint32 transformed_address = DRAFT_LOCAL_ADDRESS(transformed, sizeof(transformed));
    sub_8005B8D4();
    sub_8005BB84(object + 4, offset_address, transformed_address);
    for (uint32 endpoint = 0; endpoint < 2; ++endpoint)
        for (uint32 axis = 0; axis < 3; ++axis)
            corners[endpoint * 4 + axis] = (sint16)(uint16)(transformed[axis] + r_s16(object + 36 + endpoint * 8 + axis * 2));
    offset[0] = 256;
    offset[1] = 0;
    offset[2] = 0;
    sub_8005BB84(object + 4, offset_address, transformed_address);
    for (uint32 endpoint = 0; endpoint < 2; ++endpoint)
        for (uint32 axis = 0; axis < 3; ++axis)
            corners[8 + endpoint * 4 + axis] = (sint16)(uint16)(transformed[axis] + r_s16(object + 36 + endpoint * 8 + axis * 2));
    sub_8005B978();
    uint32 texture = r_u32(r_u32(0x80089D14) + 808);
    w_u32(0x80089D90, ordering_table);
    w_u32(0x80089D98, end);
    w_u32(0x80089D9C, texture);
    return sub_80038118(corners_address, cursor);
}

uint32 sub_80037BFC(uint32 object)
{
    FUNCTION_MARKER(0x80037BFC, "SCUS_942.49");
    uint32 red = r_u8(0x80089D20);
    uint32 green = r_u8(0x80089D21);
    w_u8(0x80089D20, red > 12 ? red - 12 : 0);
    uint32 blue = r_u8(0x80089D22);
    w_u8(0x80089D21, green > 12 ? green - 12 : 0);
    w_u8(0x80089D22, blue > 12 ? blue - 12 : 0);
    sint32 x = r_s16(object + 44);
    sint32 y = r_s16(object + 46);
    sint32 z = r_s16(object + 48);
    w_u16(object + 52, x);
    w_u16(object + 54, y);
    w_u16(object + 56, z);
    sub_800140C8((sint16 *)psx_addr(object + 44, 6), 136, (const sint16 *)psx_addr(object + 60, 6), (const sint16 *)psx_addr(object + 44, 6));
    x = (r_s16(object + 52) + r_s16(object + 44)) / 2;
    y = (r_s16(object + 54) + r_s16(object + 46)) / 2;
    z = (r_s16(object + 56) + r_s16(object + 48)) / 2;
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    uint32 vector[4], collision[8], tint[2], color = 0x808080;
    sint16 impact[4];
    uint32 tint_address = DRAFT_LOCAL_ADDRESS(tint, sizeof(tint));
    uint32 color_address = DRAFT_LOCAL_ADDRESS(&color, sizeof(color));
    uint32 impact_address = DRAFT_LOCAL_ADDRESS(impact, sizeof(impact));
    vector[0] = r_s16(object + 44) - r_s16(object + 52);
    vector[2] = r_s16(object + 48) - r_s16(object + 56);
    vector[1] = r_s16(object + 46) - r_s16(object + 54);
    sint32 radius = (sint32)sub_80013D64(vector) / 2;
    w_u32(object - 24, radius);
    if (sub_80013484((const sint16 *)psx_addr(object + 52, 6), (const sint16 *)psx_addr(object + 44, 6), 0, collision) == 1)
    {
        tint[0] = r_u32(0x80089774);
        tint[1] = r_u32(0x80089778);
        if (collision[6] != 0xFFFFFFFF)
            sub_80012C20((sint16)r_u16(object + 50), collision[6], object + 44);
        else if (r_s8(r_u32(0x80089C94) + (collision[5] << 5)) == 7)
        {
            uint32 result = sub_8004A570(object);
            w_u16(object + 58, 1);
            return result;
        }
        impact[0] = (sint16)((sint32)(collision[0] + 2048) >> 12);
        impact[1] = (sint16)((sint32)(collision[1] + 2048) >> 12);
        impact[2] = (sint16)((sint32)(collision[2] + 2048) >> 12);
        sint32 material = r_s8(r_u32(0x80089C94) + (collision[5] << 5));
        sub_800274E0(impact_address, 0, 128, 8, 1, 768, material, tint_address, 0xFFFFFFFF);
        uint32 texture = r_u32(r_u32(0x80089D14) + 600);
        uint32 first = r_u32(object + 72);
        uint32 second = r_u32(object + 72);
        sub_8004A294(9, impact_address, color_address, 80, 1365, 384, 20, 0, 0, 0, texture, 1, first, second, 1);
    }
    uint32 age = r_u32(object + 68);
    uint32 limit = r_u16(object + 42);
    uint32 result = age + 1;
    w_u32(object + 68, result);
    if (age > limit)
        return sub_8004A570(object);
    return result;
}

uint32 sub_80038118(uint32 corners, uint32 *cursor)
{
    FUNCTION_MARKER(0x80038118, "SCUS_942.49");
    sint16 segment[16] = {0};
    uint32 vector[4];
    uint32 segment_address = DRAFT_LOCAL_ADDRESS(segment, sizeof(segment));
    for (uint32 corner = 0; corner < 4; ++corner)
        for (uint32 axis = 0; axis < 3; ++axis)
            segment[corner * 4 + axis] = r_s16(corners + corner * 8 + axis * 2);
    vector[0] = segment[0] - segment[4];
    vector[1] = segment[1] - segment[5];
    vector[2] = segment[2] - segment[6];
    if ((sint32)sub_80013D64(vector) / 2 < 513)
    {
        uint32 color = r_u32(0x8008977C);
        uint32 end = r_u32(0x80089D98);
        uint32 ordering_table = r_u32(0x80089D90);
        uint32 texture = r_u32(0x80089D9C);
        return sub_8002A72C((const SVECTOR *)segment, color, texture, ordering_table, cursor, 1, end, 128);
    }
    for (uint32 axis = 0; axis < 3; ++axis)
        segment[axis] = (sint16)((r_s16(corners + axis * 2) + r_s16(corners + 8 + axis * 2)) / 2);
    for (uint32 axis = 0; axis < 3; ++axis)
        segment[8 + axis] = (sint16)((r_s16(corners + 16 + axis * 2) + r_s16(corners + 24 + axis * 2)) / 2);
    sub_80038118(segment_address, cursor);
    for (uint32 axis = 0; axis < 3; ++axis)
        segment[4 + axis] = segment[axis];
    for (uint32 axis = 0; axis < 3; ++axis)
        segment[12 + axis] = segment[8 + axis];
    for (uint32 axis = 0; axis < 3; ++axis)
        segment[axis] = r_s16(corners + axis * 2);
    for (uint32 axis = 0; axis < 3; ++axis)
        segment[8 + axis] = r_s16(corners + 16 + axis * 2);
    return sub_80038118(segment_address, cursor);
}

uint32 sub_80039154(uint32 object)
{
    FUNCTION_MARKER(0x80039154, "SCUS_942.49");
    uint32 material = r_u8(object + 21);
    uint32 materials = r_u32(0x80089C94);
    sint32 index = r_s8(materials + material * 32 + 13) + r_s8(object + 6);
    uint32 offset = (uint32)index << 3;
    uint32 texture = r_u32(0x80089CB8) + offset;
    material = r_u8(object + 21);
    uint32 clut = r_u16(texture + 2);
    uint32 flags = materials + material * 32;
    w_u16(object + 30, clut);
    uint32 page = r_u16(texture + 6);
    if (!r_s8(flags + 12))
        page = (page & 0x180) | (((page << 4) & 0x100) >> 4) | 0x20 | (page & 15) | (page & 0x800);
    w_u16(object + 34, page);
    uint32 u;
    if (r_u8(object + 20))
    {
        u = r_u8(r_u32(0x80089CB8) + offset + 4);
        w_u8(object + 36, u);
        w_u8(object + 28, u);
        u = r_u8(r_u32(0x80089CB8) + offset);
    }
    else
    {
        u = r_u8(r_u32(0x80089CB8) + offset);
        w_u8(object + 36, u);
        w_u8(object + 28, u);
        u = r_u8(r_u32(0x80089CB8) + offset + 4);
    }
    w_u8(object + 38, u);
    w_u8(object + 32, u);
    uint32 v = r_u8(r_u32(0x80089CB8) + offset + 1);
    w_u8(object + 33, v);
    w_u8(object + 29, v);
    v = r_u8(r_u32(0x80089CB8) + offset + 5);
    w_u8(object + 39, v);
    w_u8(object + 37, v);
    return v;
}

uint32 sub_800392C8(uint32 object, const uint32 *arguments)
{
    FUNCTION_MARKER(0x800392C8, "SCUS_942.49");
    uint32 position = arguments[0];
    uint32 velocity = arguments[1];
    uint32 material = arguments[2];
    uint32 x = r_u32(position), y = r_u32(position + 4), z = r_u32(position + 8);
    w_u16(object, x);
    w_u16(object + 2, y);
    w_u16(object + 4, z);
    sub_80014AD4((uint16 *)psx_addr(object + 8, 6), (const uint32 *)psx_addr(velocity, 12), 8738, 18);
    sub_80014A3C((uint16 *)psx_addr(object + 8, 6), (const uint16 *)psx_addr(object + 8, 6), 1365, 12);
    w_u8(object + 21, material);
    sint32 length = sub_80013D64((const uint32 *)psx_addr(velocity, 12));
    w_u16(object + 16, length / 16);
    w_u16(object + 18, length / 32);
    w_u8(object + 14, 1);
    sint32 random = (sint32)sub_80039FD4();
    uint32 record = r_u32(0x80089C94) + (uint32)r_u8(object + 21) * 32;
    sint32 count = r_s8(record + 14);
    sint32 frame = !count ? random : count == -1 ? 0 : random % count;
    material = r_u8(object + 21);
    w_u8(object + 6, frame);
    record = r_u32(0x80089C94) + material * 32;
    uint32 timer = r_s8(record + 14) >= 2 ? r_u8(record + 15) : 0xFFFFFFFF;
    w_u8(object + 7, timer);
    random = (sint32)sub_80039FD4();
    w_u8(object + 20, random % 2);
    sub_80039154(object);
    w_u8(object + 27, 44);
    record = r_u32(0x80089C94) + (uint32)r_u8(object + 21) * 32;
    if (!r_s8(record + 12))
        w_u8(object + 27, 46);
    uint32 intensity = sub_80012388(r_u32(position), r_u32(position + 8)) * 17;
    w_u8(object + 24, intensity);
    w_u8(object + 25, intensity);
    w_u8(object + 26, intensity);
    x = r_u32(position);
    y = r_u32(position + 4);
    z = r_u32(position + 8);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    return object - 20;
}

uint32 sub_80039490(uint32 object)
{
    FUNCTION_MARKER(0x80039490, "SCUS_942.49");
    sint32 x = r_s16(object), y = r_s16(object + 2), z = r_s16(object + 4);
    sint32 dx = r_s16(object + 8), dy = r_s16(object + 10), dz = r_s16(object + 12);
    w_u16(object, x + dx);
    uint32 growing = r_u8(object + 14);
    w_u16(object + 2, y + dy);
    w_u16(object + 4, z + dz);
    if (growing)
    {
        w_u16(object + 18, r_u16(object + 18) + 129);
        uint32 width = r_u16(object + 16) + 257;
        sint32 height = r_s16(object + 18);
        w_u16(object + 16, width);
        if (height >= 1280)
            w_u8(object + 14, 0);
    }
    else
    {
        uint32 material = r_u32(0x80089C94) + (uint32)r_u8(object + 21) * 32;
        if (!r_s8(material + 12))
        {
            uint32 red = r_u8(object + 24);
            if (red <= 14)
                return sub_8004A570(object);
            w_u8(object + 24, red - 14);
            uint32 green = r_u8(object + 25), blue = r_u8(object + 26);
            w_u8(object + 25, green - 14);
            w_u8(object + 26, blue - 14);
        }
        else
        {
            sint32 height = r_s16(object + 18) >> 2;
            sint32 width = r_s16(object + 16) >> 2;
            w_u16(object + 18, height);
            w_u16(object + 16, width);
            if (!height || !width)
                return sub_8004A570(object);
        }
    }
    sint32 timer = r_s8(object + 7);
    uint32 result = (uint32)r_u8(object + 7) - 1;
    if (timer == -1)
        return result;
    w_u8(object + 7, result);
    result <<= 24;
    if ((sint32)result >= 0)
        return result;
    uint32 material = r_u32(0x80089C94) + (uint32)r_u8(object + 21) * 32;
    uint32 frame = r_u8(object + 6) + 1;
    uint32 reset = r_u8(material + 15);
    w_u8(object + 6, frame);
    w_u8(object + 7, reset);
    material = r_u32(0x80089C94) + (uint32)r_u8(object + 21) * 32;
    if ((sint8)(uint8)frame >= r_s8(material + 14))
        w_u8(object + 6, 0);
    return sub_80039154(object);
}

void sub_80039634(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end)
{
    FUNCTION_MARKER(0x80039634, "SCUS_942.49");
    if (*cursor + 40 >= end)
        return;
    sub_8005B8D4();
    SVECTOR corners[4] = {0};
    MATRIX matrix = {0};
    uint32 flags;
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
    uint32 flags_address = DRAFT_LOCAL_ADDRESS(&flags, sizeof(flags));
    sint32 left = -r_s16(object + 16) / 32;
    corners[2].vx = left;
    corners[0].vx = left;
    sint32 right = r_s16(object + 16) / 32;
    corners[3].vx = right;
    corners[1].vx = right;
    sint32 top = -r_s16(object + 18) / 16;
    corners[1].vy = top;
    corners[0].vy = top;
    sub_80014128(&matrix);
    sub_8005C3C4(object, matrix_address + 20, flags_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 packet = *cursor;
    for (uint32 word = 0; word < 6; ++word)
    {
        uint32 packed;
        memcpy(&packed, (const uint8 *)corners + word * 4, sizeof(packed));
        xport_gte_write_data(word, packed);
    }
    xport_gte_execute(0x4A280030);
    w_u32(packet + 12, r_u32(object + 28));
    w_u32(packet + 20, r_u32(object + 32));
    w_u32(packet + 8, xport_gte_read_data(12));
    w_u32(packet + 16, xport_gte_read_data(13));
    w_u32(packet + 24, xport_gte_read_data(14));
    sint32 depth = xport_gte_read_data(19);
    uint32 packed;
    memcpy(&packed, &corners[3], sizeof(packed));
    xport_gte_write_data(0, packed);
    memcpy(&packed, (const uint8 *)&corners[3] + 4, sizeof(packed));
    xport_gte_write_data(1, packed);
    xport_gte_execute(0x4A180001);
    w_u16(packet + 28, r_u16(object + 36));
    w_u16(packet + 36, r_u16(object + 38));
    if (depth > 0)
    {
        w_u32(packet + 32, xport_gte_read_data(14));
        sint32 bucket = (depth >> 2) - 24;
        if (bucket < 0)
            bucket = 0;
        if (bucket < r_s32(0x80089DD0))
        {
            uint32 entry = ordering_table + ((uint32)bucket << 2);
            w_u32(packet + 4, r_u32(object + 24));
            w_u32(packet, (r_u32(entry) & 0xFFFFFF) | 0x09000000);
            uint32 link = packet & 0xFFFFFF;
            packet += 40;
            w_u32(entry, link);
        }
    }
    sub_8005B978();
    *cursor = packet;
}

uint32 sub_8003E698(void)
{
    FUNCTION_MARKER(0x8003E698, "SCUS_942.49");
    PadStartCom();
    return 1;
}

void sub_8003E6B8(void)
{
    FUNCTION_MARKER(0x8003E6B8, "SCUS_942.49");
    PadStopCom();
}

uint32 sub_80040088(void)
{
    FUNCTION_MARKER(0x80040088, "SCUS_942.49");
    asset_read_state = 0;
    return 2;
}

uint32 sub_800400D8(void)
{
    FUNCTION_MARKER(0x800400D8, "SCUS_942.49");
    return 1;
}

uint32 sub_80040120(uint32 descriptor, uint32 destination)
{
    FUNCTION_MARKER(0x80040120, "SCUS_942.49");
    asset_read_state = -1;
    uint32 minute = r_u8(descriptor);
    uint32 second = r_u8(descriptor + 1);
    uint32 frame = r_u8(descriptor + 2);
    if ((minute & 15) > 9 || (minute >> 4) > 9 || (second & 15) > 9 || (second >> 4) > 5 || (frame & 15) > 9 || (frame >> 4) > 7)
        return 0;
    minute = (minute >> 4) * 10 + (minute & 15);
    second = (second >> 4) * 10 + (second & 15);
    frame = (frame >> 4) * 10 + (frame & 15);
    if (frame >= 75)
        return 0;
    sint32 absolute = (sint32)((minute * 60 + second) * 75 + frame) - 150;
    if (absolute < 0)
        return 0;
    uint32 sector = (uint32)absolute;
    uint32 bytes = r_u32(descriptor + 4);
    uint32 sectors = (bytes + 2048) >> 11;
    if (sectors > PSX_DRAM_SIZE / 2048 || bytes > sectors * 2048)
        return 0;
    const AssetFile *asset = NULL;
    uint32 offset = 0;
    for (uint32 index = 0; index < sizeof(asset_files) / sizeof(asset_files[0]); ++index)
    {
        const AssetFile *candidate = &asset_files[index];
        if (sector < candidate->sector)
            continue;
        uint64 relative = (uint64)(sector - candidate->sector) * 2048;
        if (relative <= candidate->bytes && bytes <= candidate->bytes - relative)
        {
            asset = candidate;
            offset = (uint32)relative;
            break;
        }
    }
    if (!asset)
        return 0;
    FILE *stream = xport_fopen(asset->path, "rb");
    if (!stream)
        return 0;
    if (fseek(stream, 0, SEEK_END) != 0)
    {
        fclose(stream);
        return 0;
    }
    long length = ftell(stream);
    if (length < 0 || (uint32)length != asset->bytes || fseek(stream, (long)offset, SEEK_SET) != 0)
    {
        fclose(stream);
        return 0;
    }
    uint32 capacity = sectors * 2048;
    uint8 *output = (uint8 *)psx_addr(destination, capacity);
    size_t received = xport_fread(output, 1, bytes, stream);
    int close_result = fclose(stream);
    if (received != bytes || close_result != 0)
        return 0;
    memset(output + bytes, 0, capacity - bytes);
    asset_read_state = 1;
    w_u32(0x800D1FE0, 0);
    return 0x800D0000;
}

uint32 sub_800401BC(uint32 descriptor, uint32 destination)
{
    FUNCTION_MARKER(0x800401BC, "SCUS_942.49");
    uint32 polls = r_u32(0x800D1FE0) + 1;
    w_u32(0x800D1FE0, polls);
    if (asset_read_state < 0 || polls >= 481)
    {
        sub_80040088();
        sub_80040120(descriptor, destination);
        return 0;
    }
    return asset_read_state == 1;
}

uint32 sub_80040544(sint32 sample, uint32 channel, uint16 pitch, sint32 left_first, sint32 right_first, sint32 left_second, sint32 right_second)
{
    FUNCTION_MARKER(0x80040544, "SCUS_942.49");
    if (sample >= r_s32(0x80089830))
        return 0;
    uint32 first_voice = (uint32)1 << ((channel << 1) & 31);
    uint32 second_voice = (uint32)1 << (((channel << 1) + 1) & 31);
    uint32 voices = first_voice | second_voice;
    sub_80061574(0, voices);
    SpuVoiceAttr attr = {0};
    uint32 volume = r_u32(0x8008982C);
    uint32 product = (uint32)left_first * volume;
    attr.mask = 147;
    attr.voice = first_voice;
    attr.pitch = pitch;
    attr.addr = r_u32(0x800D1FE8 + (uint32)sample * 16);
    sint32 left = (sint32)product / 16;
    product = (uint32)right_first * volume;
    attr.volume.left = left;
    attr.volume.right = (sint32)product / 16;
    SpuSetVoiceAttr(&attr);
    volume = r_u32(0x8008982C);
    product = (uint32)left_second * volume;
    attr.voice = second_voice;
    attr.addr = r_u32(0x800D1FE8 + ((uint32)sample + 1) * 16);
    left = (sint32)product / 16;
    product = (uint32)right_second * volume;
    attr.volume.left = left;
    attr.volume.right = (sint32)product / 16;
    SpuSetVoiceAttr(&attr);
    return sub_80061574(1, voices);
}

uint32 sub_800406A4(sint32 sample, uint32 channel, sint32 left_first, sint32 right_first, sint32 left_second, sint32 right_second)
{
    FUNCTION_MARKER(0x800406A4, "SCUS_942.49");
    uint16 pitch = r_u16(0x800D1FEC + (uint32)sample * 16);
    return sub_80040544(sample, channel, pitch, left_first, right_first, left_second, right_second);
}

uint32 sub_80040764(uint32 voice, uint32 pitch, uint32 left, uint32 right)
{
    FUNCTION_MARKER(0x80040764, "SCUS_942.49");
    sub_800406F0(voice, pitch);
    return sub_80040710(voice, left, right);
}

void sub_80040870(void)
{
    FUNCTION_MARKER(0x80040870, "SCUS_942.49");
    sub_800407B0();
    sub_800614D4();
}

uint32 sub_80041484(void)
{
    FUNCTION_MARKER(0x80041484, "SCUS_942.49");
    uint8 status[24];
    uint32 status_address = DRAFT_LOCAL_ADDRESS(status, sizeof(status));
    sub_800619E8(status_address);
    SpuVoiceAttr attr = {0};
    attr.mask = 3;
    attr.volume.left = 0;
    attr.volume.right = 0;
    sub_80040804(0);
    for (uint32 voice = 0; voice < 24; ++voice)
    {
        if (status[voice] != 3)
        {
            attr.voice = (uint32)1 << voice;
            SpuSetVoiceAttr(&attr);
        }
    }
    return 0;
}

uint32 sub_80041518(void)
{
    FUNCTION_MARKER(0x80041518, "SCUS_942.49");
    uint8 status[24];
    uint32 status_address = DRAFT_LOCAL_ADDRESS(status, sizeof(status));
    sub_800619E8(status_address);
    SpuVoiceAttr attr = {0};
    attr.mask = 3;
    attr.volume.left = 1;
    attr.volume.right = 1;
    for (uint32 voice = 0; voice < 24; ++voice)
    {
        if (status[voice] != 3)
        {
            attr.voice = (uint32)1 << voice;
            SpuSetVoiceAttr(&attr);
        }
    }
    return 0;
}

void sub_80042614(uint32 frame, uint32 ordering_table, uint32 player_index)
{
    FUNCTION_MARKER(0x80042614, "SCUS_942.49");
    uint32 player = r_u32(0x800D1E28 + player_index * 108);
    if (!player)
        return;
    uint32 packets = frame + player_index * 1728 + 0x21C88;
    uint32 text_storage[8];
    uint32 text = DRAFT_LOCAL_ADDRESS(text_storage, sizeof(text_storage));
    uint32 font = 0x8007F24C;
    sub_800496E0(text, 0x80089844, r_u32(player + 0xFD0));
    uint32 red, green, blue;
    if (r_u32(player + 0xF68))
    {
        red = 160;
        green = 80;
        blue = 0;
    }
    else
    {
        red = 28;
        green = 112;
        blue = 128;
    }
    sub_80049284(text, font, 28, (uint32)r_u16(0x80089E02) - 24, frame, ordering_table, 26, red, green, blue, 1u, 1u);
    if (!r_u32(0x800D2F2C))
    {
        sub_800496E0(text, 0x80089844, r_u32(0x800D300C + player_index * 144));
        sub_80049284(text, font, 28, (uint32)r_u16(0x80089E02) - 48, frame, ordering_table, 26, 128u, 128u, 0u, 1u, 1u);
    }
    uint32 product = r_u32(player + 0xFFC) * 99;
    sint32 divisor = r_s32(player + 0x1000);
    sint32 percentage = divisor ? (sint32)((sint64)(sint32)product / divisor) : ((sint32)product < 0 ? 1 : -1);
    sub_800496E0(text, 0x80089844, (uint32)percentage);
    sub_80049284(text, font, 28, (uint32)r_u16(0x80089E02) - 40, frame, ordering_table, 26, 64u, 128u, 0u, 1u, 1u);
    product = r_u32(player + 0xFEC) * 99;
    divisor = r_s32(player + 0xFF0);
    percentage = divisor ? (sint32)((sint64)(sint32)product / divisor) : ((sint32)product < 0 ? 1 : -1);
    sub_800496E0(text, 0x80089844, (uint32)percentage);
    sub_80049284(text, font, 28, (uint32)r_u16(0x80089E02) - 32, frame, ordering_table, 24, 1u, 1u);
    sint32 ammunition = r_s16(player + r_u32(player + 0xF80) * 16 + 0x1018);
    if (!ammunition)
        sub_800496E0(text, 0x80089850, 0);
    else
    {
        if (ammunition > 0)
        {
            sub_800496E0(text, 0x80089844, (uint32)ammunition);
            sub_80049284(text, font, (uint32)r_u16(0x80089E00) - 16, (uint32)r_u16(0x80089E02) - 32, frame, ordering_table, 24, 1u, 1u);
        }
        if (sub_80033CFC(player))
        {
            if (sub_80039FC8() & 16)
            {
                text_storage[0] = r_u32(0x80088244);
                text_storage[1] = r_u32(0x80088248);
                ((uint8 *)text_storage)[8] = r_u8(0x8008824C);
            }
            else
            {
                uint16 blank = r_u16(0x80089848);
                memcpy(text_storage, &blank, sizeof(blank));
            }
        }
        else
            sub_800496E0(text, 0x8008984C, r_u32(0x8007E130 + r_u32(player + 0xF80) * 20));
    }
    sub_80049284(text, font, (uint32)r_u16(0x80089E00) - 16, (uint32)r_u16(0x80089E02) - 24, frame, ordering_table, 24, 1u, 1u);
    product = r_u32(player + 0xFF4) * 99;
    divisor = r_s32(player + 0xFF8);
    percentage = divisor ? (sint32)((sint64)(sint32)product / divisor) : ((sint32)product < 0 ? 1 : -1);
    sub_800496E0(text, 0x80089844, (uint32)percentage);
    sub_80049284(text, font, (uint32)r_u16(0x80089E00) - 16, (uint32)r_u16(0x80089E02) - 40, frame, ordering_table, 26, 80u, 80u, 128u, 1u, 1u);
    uint32 target = r_u32(player + 0xE64);
    if (!sub_800470DC(target))
        target = 0;
    uint32 target_name = 0x80088250;
    if (target)
    {
        product = r_u32(target + 0xFFC) * 99;
        divisor = r_s32(target + 0x1000);
        percentage = divisor ? (sint32)((sint64)(sint32)product / divisor) : ((sint32)product < 0 ? 1 : -1);
        target_name = r_u32(0x8007FE8C + r_u32(target + 0xF58) * 4);
        sub_800496E0(text, 0x80089844, (uint32)percentage);
        sub_80049284(text, font, 28, 32, frame, ordering_table, 26, 64u, 128u, 0u, 1u, 1u);
    }
    sub_80049284(target_name, font, 16, 24, frame, ordering_table, 16, 1u, 1u);
    uint32 count = sub_800468F4(player_index);
    sub_800496E0(text, 0x80089844, count);
    sub_80049284(text, font, 28, 40, frame, ordering_table, 24, 1u, 1u);
    sub_80042250(player, target, packets, ordering_table);
    uint32 link = packets + 0x63C;
    uint32 head = r_u32(ordering_table);
    w_u32(link, (r_u32(link) & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_table);
    w_u32(ordering_table, (head & 0xFF000000) | (link & 0xFFFFFF));
}

uint32 sub_80043C0C(uint32 state, uint32 player_index, sint32 style)
{
    FUNCTION_MARKER(0x80043C0C, "SCUS_942.49");
    uint32 data = state + player_index * 144 + 260 + (uint32)style * 38;
    if (style == 1)
    {
        w_u16(data + 2, 0x8000);
        w_u16(data + 4, 0x2000);
        w_u16(data + 8, 0x4000);
        w_u16(data + 14, 32);
        w_u16(data + 18, 8);
        w_u16(data + 20, 4);
        w_u16(data + 22, 4096);
        w_u16(data, 0);
        w_u16(data + 6, 0);
        w_u16(data + 10, 0);
        w_u16(data + 24, 0);
        w_u16(data + 12, 16);
        w_u16(data + 16, 0);
        for (uint32 corner = 0; corner < 4; ++corner)
        {
            w_u8(data + 26 + corner * 3, 128);
            w_u8(data + 27 + corner * 3, 16);
            w_u8(data + 28 + corner * 3, 116);
        }
        return 116;
    }
    if (style == 0)
    {
        w_u16(data + 2, 0x8000);
        w_u16(data + 4, 0x2000);
        w_u16(data + 8, 0x4000);
        w_u16(data + 10, 64);
        w_u16(data + 24, 32);
        w_u16(data + 14, 8);
        w_u16(data + 16, 4);
        w_u16(data + 18, 2);
        w_u16(data + 22, 4096);
        w_u8(data + 28, 116);
        w_u16(data, 0);
        w_u16(data + 6, 128);
        w_u16(data + 12, 16);
        w_u16(data + 20, 1);
        w_u8(data + 26, 128);
        w_u8(data + 27, 16);
        w_u8(data + 29, 0);
        w_u8(data + 30, 0);
        w_u8(data + 31, 255);
        w_u8(data + 32, 0);
        w_u8(data + 33, 0);
        w_u8(data + 34, 255);
        w_u8(data + 35, 0);
        w_u8(data + 36, 0);
        w_u8(data + 37, 255);
        return 255;
    }
    if (style == 2)
    {
        w_u16(data + 2, 0x8000);
        w_u16(data + 4, 0x2000);
        w_u16(data + 8, 0x4000);
        w_u16(data + 10, 64);
        w_u16(data + 24, 544);
        w_u16(data + 12, 1040);
        w_u16(data + 14, 8);
        w_u16(data + 16, 4);
        w_u16(data + 22, 4096);
        w_u16(data, 0);
        w_u16(data + 6, 128);
        w_u16(data + 18, 2);
        w_u16(data + 20, 1);
        for (uint32 corner = 0; corner < 4; ++corner)
        {
            w_u8(data + 26 + corner * 3, 128);
            w_u8(data + 27 + corner * 3, 32);
            w_u8(data + 28 + corner * 3, 116);
        }
        return 116;
    }
    return 0x8000;
}

uint32 sub_800443D0(uint32 value)
{
    FUNCTION_MARKER(0x800443D0, "SCUS_942.49");
    w_u32(0x800D2F1C, value);
    return 0x800D0000;
}

uint32 sub_800447A0(void)
{
    FUNCTION_MARKER(0x800447A0, "SCUS_942.49");
    return r_u32(0x800D2F2C) == 1 ? r_u32(0x800D2F88) : 1;
}

sint32 sub_80044AE0(void)
{
    FUNCTION_MARKER(0x80044AE0, "SCUS_942.49");
    for (;;)
    {
        sint32 candidate = (sint32)sub_80039FD4() % 16;
        uint32 index = 0;
        while (index < 8 && candidate != r_s8(0x8007EA1B + index * 8))
            ++index;
        if (index == 8)
            return candidate;
    }
}

void sub_80045314(uint32 destination, uint32 value)
{
    FUNCTION_MARKER(0x80045314, "SCUS_942.49");
    w_u32(destination, value);
}

uint32 sub_80045A20(uint32 frame, uint32 font, uint32 lines, sint32 count, uint32 x, uint32 y, uint32 flags)
{
    FUNCTION_MARKER(0x80045A20, "SCUS_942.49");
    uint32 palette = r_u32(0x80089CBC);
    uint32 red = r_u8(palette + 3);
    uint32 green = r_u8(palette + 4);
    uint32 blue = r_u8(palette + 5);
    if (flags & 2)
    {
        uint32 scale = r_u32(0x80089E20);
        red = (sint32)(scale * red) >> 12;
        green = (sint32)(scale * green) >> 12;
        blue = (sint32)(scale * blue) >> 12;
    }
    for (sint32 index = 0; index < count; ++index)
    {
        uint32 text = r_u32(lines);
        if (text)
            sub_80049284(text, font, x, y, frame, frame + 88, flags | 0x12, red, green, blue, 2u, 2u);
        uint32 height = r_u8(font + 20);
        y += height + (height >> 1);
        lines += 4;
    }
    return y;
}

uint32 sub_8004664C(uint32 value)
{
    FUNCTION_MARKER(0x8004664C, "SCUS_942.49");
    w_u32(0x800D2F28, value);
    w_u32(0x800D2F30, 0);
    return sub_8004A294(12, 120, 0x800443D0, 1, 1);
}

uint32 sub_8004689C(uint32 owner)
{
    FUNCTION_MARKER(0x8004689C, "SCUS_942.49");
    sint32 count = r_s32(0x800D340C);
    uint32 different = 0;
    for (sint32 index = 0; index < count; ++index)
    {
        uint32 player = r_u32(0x800D3418 + (uint32)index * 4);
        if (r_u32(player + 0xF54) != owner)
            ++different;
    }
    return different;
}

uint32 sub_80047128(uint32 object)
{
    FUNCTION_MARKER(0x80047128, "SCUS_942.49");
    uint32 outgoing = sub_800474AC() == 2 ? 44 : 0;
    uint32 incoming = sub_800474AC() != 2 ? 44 : 0;
    uint32 data = object + 172;
    return sub_80047630(data, outgoing, data, incoming);
}

uint32 sub_80047190(uint32 object)
{
    FUNCTION_MARKER(0x80047190, "SCUS_942.49");
    uint32 outgoing = sub_800474AC() == 2 ? 44 : 0;
    uint32 incoming = sub_800474AC() != 2 ? 44 : 0;
    uint32 data = object + 216;
    if (sub_80047630(data, outgoing, data, incoming) != 1)
        return 0;
    outgoing = sub_800474AC() == 2 ? 4 : 0;
    incoming = sub_800474AC() != 2 ? 4 : 0;
    data = object + 20;
    if (sub_80047630(data, outgoing, data, incoming) != 1)
        return 0;
    outgoing = sub_800474AC() == 2 ? 4 : 0;
    incoming = sub_800474AC() != 2 ? 4 : 0;
    data = object + 12;
    if (sub_80047630(data, outgoing, data, incoming) != 1)
        return 0;
    if (r_u32(object + 228) != 2)
        return 1;
    outgoing = 0;
    if (sub_800474AC() == 2)
        outgoing = r_u32(object + 12) << 2;
    incoming = 0;
    if (sub_800474AC() != 2)
        incoming = r_u32(object + 12) << 2;
    uint32 local = r_u32(object);
    uint32 remote = r_u32(object + 4);
    data = object + ((local + remote) << 2) + 24;
    return sub_80047630(data, outgoing, data, incoming) == 1;
}

uint32 sub_80047314(uint32 object)
{
    FUNCTION_MARKER(0x80047314, "SCUS_942.49");
    uint32 kind = r_u32(object + 164);
    if (!kind)
        return sub_80047128(object);
    if (kind == 1)
        return sub_80047190(object);
    return 1;
}

uint32 sub_80047394(void)
{
    FUNCTION_MARKER(0x80047394, "SCUS_942.49");
    uint32 clock = r_u32(0x800D3464);
    uint32 start = r_u32(0x800D3468);
    uint32 now = r_u32(clock);
    sint32 limit = r_s32(0x800D346C);
    return limit >= (sint32)(now - start);
}

uint32 sub_80047C44(uint32 token, uint32 immediate)
{
    FUNCTION_MARKER(0x80047C44, "SCUS_942.49");
    /* unavailable serial devices cannot enter the peer handshake */
    if (r_s32(0x800D3458) < 0 || r_s32(0x800D345C) < 0)
        return 0;
    uint32 origin = r_u32(r_u32(0x800D3464));
    uint32 token_address = DRAFT_LOCAL_ADDRESS(&token, sizeof(token));
    uint32 previous_role, peer_role, peer_token;
    uint32 previous_address = DRAFT_LOCAL_ADDRESS(&previous_role, sizeof(previous_role));
    uint32 peer_role_address = DRAFT_LOCAL_ADDRESS(&peer_role, sizeof(peer_role));
    uint32 peer_token_address = DRAFT_LOCAL_ADDRESS(&peer_token, sizeof(peer_token));
    uint32 display_environment[5];
    uint32 display_address = DRAFT_LOCAL_ADDRESS(display_environment, sizeof(display_environment));
    for (;;)
    {
        uint32 waited = 0;
        w_u32(0x800D3468, origin);
        for (;;)
        {
            if (!draft_indirect(r_u32(0x800D3460), 0))
                return 0;
            if (sub_80047480())
                break;
            waited = 1;
        }
        if (waited)
        {
            do
                sub_8005FA24(0);
            while (r_u32(r_u32(0x800D3464)) & 7);
        }
        uint32 role;
        if (sub_80063304(3, 1, 0))
        {
            sub_80063304(3, 0, 1);
            role = 1;
        }
        else
        {
            sub_80063304(3, 0, 1);
            w_u32(0x800D3468, origin);
            if (!waited)
                w_u32(0x800D3468, origin + 8);
            for (;;)
            {
                if (!draft_indirect(r_u32(0x800D3460), 0))
                {
                    sub_80063304(3, 0, 0);
                    return 0;
                }
                if (sub_80063304(3, 1, 0))
                    break;
            }
            role = 2;
        }
        sub_8005FA24(0);
        sub_80063304(3, 0, 0);
        previous_role = r_u32(0x800D3470);
        w_u32(0x800D3470, role);
        if (!sub_80047630(previous_address, 4, peer_role_address, 4) || !sub_80047630(token_address, 4, peer_token_address, 4))
        {
            w_u32(0x800D3470, previous_role);
            continue;
        }
        if (token && token != peer_token)
            continue;
        uint32 index = previous_role * 9 + peer_role * 3 + role;
        w_u32(0x800D3470, r_u32(0x800D3474 + index * 4));
        if (immediate)
            return 1;
        sub_80057750(0);
        SetDispMask(0);
        sub_80058478(display_address);
        w_u32(0x800D3468, origin + 1);
        if (!waited)
            w_u32(0x800D3468, origin + 9);
        sub_80063304(3, 0, 1);
        for (;;)
        {
            if (!draft_indirect(r_u32(0x800D3460), 0))
            {
                sub_80063304(3, 0, 0);
                sub_8005FA24(0);
                sub_8005FA24(0);
                SetDispMask(1);
                sub_8005FA24(0);
                sub_8005FA24(0);
                return 0;
            }
            if (sub_80063304(3, 1, 0))
                break;
        }
        sub_80063304(5, 0, 0);
        sub_8005FA24(0);
        sub_8005FA24(0);
        sub_80057F80(display_address);
        sub_8005FA24(0);
        sub_8005FA24(0);
        SetDispMask(1);
        sub_8005FA24(0);
        sub_8005FA24(0);
        sub_80063304(3, 0, 0);
        sub_8005FA24(0);
        sub_8005FA24(0);
        return 1;
    }
}

uint32 sub_80047F90(uint32 first, const uint16 *second)
{
    FUNCTION_MARKER(0x80047F90, "SCUS_942.49");
    uint32 value = r_u16(first);
    if (!value)
        return second[0] == 0;
    while (value)
    {
        uint32 other = second[0];
        if (!other || value != other)
            break;
        first += 2;
        value = r_u16(first);
        ++second;
    }
    if (r_u16(first))
        return 0;
    return second[0] == 0;
}

uint32 sub_80048094(uint32 index)
{
    FUNCTION_MARKER(0x80048094, "SCUS_942.49");
    w_u32(0x8007EBC4 + index * 8, 0);
    return 0x8007EBC0;
}

uint32 sub_800480AC(uint32 index)
{
    FUNCTION_MARKER(0x800480AC, "SCUS_942.49");
    w_u32(0x8007EBC4 + index * 8, 1);
    return 1;
}

uint32 sub_800480C8(uint32 text)
{
    FUNCTION_MARKER(0x800480C8, "SCUS_942.49");
    uint32 entry = 0x8007EBC0;
    for (uint32 index = 0; index < 30; ++index)
    {
        if (sub_80047FF8((const uint16 *)psx_addr(text, 12), r_u32(entry)))
        {
            w_u32(entry + 4, 1);
            return index;
        }
        entry += 8;
    }
    return 0xFFFFFFFF;
}

uint32 sub_8004835C(uint32 image)
{
    FUNCTION_MARKER(0x8004835C, "SCUS_942.49");
    uint16 rectangle[4];
    uint32 rectangle_address = DRAFT_LOCAL_ADDRESS(rectangle, sizeof(rectangle));
    for (uint32 component = 0; component < 4; ++component)
        rectangle[component] = r_u16(image + component * 2);
    uint32 pixel = image + 8;
    uint32 index = 0;
    sint32 count = (sint32)((uint32)r_u16(image + 4) * r_u16(image + 6));
    if (count > 0)
    {
        do
        {
            w_u16(pixel, r_u16(pixel) | 0x8000);
            count = (sint32)((uint32)r_u16(image + 4) * r_u16(image + 6));
            ++index;
            pixel += 2;
        } while ((sint32)index < count);
    }
    sub_800579FC(rectangle_address, image + 8);
    return sub_80057750(0);
}

uint32 sub_80048A40(uint32 state)
{
    FUNCTION_MARKER(0x80048A40, "SCUS_942.49");
    sub_80048448(state);
    sint16 rectangle[4] = {320, 0, 320, 240};
    uint32 rectangle_address = DRAFT_LOCAL_ADDRESS(rectangle, sizeof(rectangle));
    sub_80057ABC(rectangle_address, 0, 240);
    sub_80057750(0);
    return 0;
}

uint32 sub_800491F8(uint32 output, uint32 font, uint32 text, uint32 right)
{
    FUNCTION_MARKER(0x800491F8, "SCUS_942.49");
    uint32 width = sub_80049130(font, text);
    w_u32(output, right - width);
    return width;
}

uint32 sub_8004A8F4(uint32 effect)
{
    FUNCTION_MARKER(0x8004A8F4, "SCUS_942.49");
    return sub_8004A874(effect - 48) == 0;
}

uint32 sub_8004B6E0(uint32 effect, uint32 parameters)
{
    FUNCTION_MARKER(0x8004B6E0, "SCUS_942.49");
    sub_8004B500(effect, 0);
    uint32 amount = r_u16(parameters + 50);
    uint32 owner = r_u32(parameters);
    sub_800239C0(effect, owner, amount, 0, 0);
    return 1;
}

void sub_8004B85C(uint32 trigger, uint32 vehicle)
{
    FUNCTION_MARKER(0x8004B85C, "SCUS_942.49");
    if (r_s16(trigger + 46) > 0)
        return;
    if (!sub_800470DC(vehicle) || r_s8(vehicle + 0xD00) != 1)
        return;
    uint32 amount = r_u32(vehicle + 0x1000);
    w_u16(vehicle + 0x1108, 8);
    sub_800239C0(vehicle, 0, 0 - amount, 0, 0);
    sub_8004A294(22, 32, 0);
}

uint32 sub_8004B8D8(uint32 projectile, uint32 trigger)
{
    FUNCTION_MARKER(0x8004B8D8, "SCUS_942.49");
    if (r_s16(trigger + 46) == 255)
        return 0;
    sint32 first_y = r_s16(projectile - 18);
    sint32 first_z = r_s16(projectile - 16);
    sint32 first_x = r_s16(projectile - 20);
    sint32 second_x = r_s16(trigger - 20);
    sint32 second_y = r_s16(trigger - 18);
    sint32 second_z = r_s16(trigger - 16);
    sint32 radius = r_s32(trigger - 24);
    sint32 delta[3] = {first_x - second_x, first_y - second_y, first_z - second_z};
    if ((sint32)sub_80013D64((const uint32 *)delta) >= radius)
        return 0;
    sint32 current = r_s16(trigger + 46);
    uint32 amount = r_u16(projectile + 104);
    uint32 reduction = current < (sint32)amount ? (uint32)current : amount;
    uint32 previous = r_u16(trigger + 46);
    w_u16(trigger + 46, previous - reduction);
    sub_8004A570(projectile);
    sub_8004B85C(trigger, r_u32(projectile + 160));
    return 1;
}

uint32 sub_8004B9CC(uint32 effect, uint32 trigger)
{
    FUNCTION_MARKER(0x8004B9CC, "SCUS_942.49");
    if (r_s16(trigger + 46) == 255)
        return 0;
    sint32 first_y = r_s16(effect - 18);
    sint32 first_z = r_s16(effect - 16);
    sint32 first_x = r_s16(effect - 20);
    sint32 second_x = r_s16(trigger - 20);
    sint32 second_y = r_s16(trigger - 18);
    sint32 second_z = r_s16(trigger - 16);
    sint32 radius = r_s32(trigger - 24);
    sint32 delta[3] = {first_x - second_x, first_y - second_y, first_z - second_z};
    if ((sint32)sub_80013D64((const uint32 *)delta) >= radius)
        return 0;
    sint32 current = r_s16(trigger + 46);
    uint32 reduction = current < 10 ? (uint32)current : 10;
    uint32 previous = r_u16(trigger + 46);
    w_u16(trigger + 46, previous - reduction);
    sub_8004B85C(trigger, r_u32(effect + 24));
    sub_8004A570(effect);
    return 1;
}

uint32 sub_8004D1A8(uint32 source, uint32 destination, uint32 x_offset, uint32 y_offset)
{
    FUNCTION_MARKER(0x8004D1A8, "SCUS_942.49");
    POLY_F3 *packet = (POLY_F3 *)psx_addr(destination, sizeof(POLY_F3));
    setPolyF3(packet);
    w_u8(destination + 4, 0);
    w_u8(destination + 5, 0);
    w_u8(destination + 6, 0);
    uint32 last_y = 0;
    for (uint32 corner = 0; corner < 3; ++corner)
    {
        w_u16(destination + 8 + corner * 4, (uint32)r_u16(source + 8 + corner * 8) + x_offset);
        last_y = (uint32)r_u16(source + 10 + corner * 8) + y_offset;
        w_u16(destination + 10 + corner * 4, last_y);
    }
    return last_y;
}

uint32 sub_8004D260(uint32 source, uint32 destination, uint32 x_offset, uint32 y_offset)
{
    FUNCTION_MARKER(0x8004D260, "SCUS_942.49");
    POLY_F4 *packet = (POLY_F4 *)psx_addr(destination, sizeof(POLY_F4));
    setPolyF4(packet);
    setSemiTrans(packet, 1);
    w_u8(destination + 4, 0);
    w_u8(destination + 5, 0);
    w_u8(destination + 6, 0);
    uint32 last_y = 0;
    for (uint32 corner = 0; corner < 4; ++corner)
    {
        w_u16(destination + 8 + corner * 4, (uint32)r_u16(source + 8 + corner * 8) + x_offset);
        last_y = (uint32)r_u16(source + 10 + corner * 8) + y_offset;
        w_u16(destination + 10 + corner * 4, last_y);
    }
    return last_y;
}

uint32 sub_8004EC18(uint32 controller, uint32 selection, uint32 item_count, sint32 layout)
{
    FUNCTION_MARKER(0x8004EC18, "SCUS_942.49");
    uint32 stride = (uint32)layout;
    uint32 up = 0x1000, down = 0x4000, left = 0x8000, right = 0x2000;
    if (layout < 0)
    {
        up = 0x8000;
        down = 0x2000;
        left = 0x1000;
        right = 0x4000;
        stride = 0 - stride;
        uint32 numerator = item_count - 1 + stride;
        stride = (uint32)(sint32)((sint64)(sint32)numerator / (sint32)stride);
    }
    uint32 input = 0x800D1D08 + controller * 24;
    if (r_u16(input) & left)
    {
        sint32 remainder = stride ? (sint32)((sint64)(sint32)selection % (sint32)stride) : (sint32)selection;
        if (remainder)
            --selection;
        else
        {
            uint32 last = item_count - 1;
            sint32 difference = (sint32)(selection + stride - last);
            selection = last + (difference < 0 ? (uint32)difference : 0);
        }
        sub_8004A294(22, 18, 0);
    }
    if (r_u16(input) & right)
    {
        uint32 next = selection + 1;
        sint32 remainder = stride ? (sint32)((sint64)(sint32)next % (sint32)stride) : (sint32)next;
        if (remainder && selection != item_count - 1)
            selection = next;
        else
        {
            remainder = stride ? (sint32)((sint64)(sint32)selection % (sint32)stride) : (sint32)selection;
            selection -= (uint32)remainder;
        }
        sub_8004A294(22, 18, 0);
    }
    if (r_u16(input) & up)
    {
        sint32 quotient = stride ? (sint32)((sint64)(sint32)selection / (sint32)stride) : ((sint32)selection < 0 ? 1 : -1);
        if (!quotient)
        {
            selection += stride;
            while ((sint32)(item_count - 1) >= (sint32)selection)
                selection += stride;
        }
        selection -= stride;
        sub_8004A294(22, 18, 0);
    }
    if (r_u16(input) & down)
    {
        selection += stride;
        if ((sint32)(item_count - 1) < (sint32)selection)
        {
            sint32 remainder = stride ? (sint32)((sint64)(sint32)selection % (sint32)stride) : (sint32)selection;
            selection = (uint32)remainder;
        }
        sub_8004A294(22, 18, 0);
    }
    return selection;
}

uint32 sub_8004EE6C(uint32 index, uint32 text)
{
    FUNCTION_MARKER(0x8004EE6C, "SCUS_942.49");
    uint32 descriptor = 0x8007ED34 + index * 8;
    uint32 bytes = (r_u32(descriptor + 4) + 2047) & 0xFFFFF800;
    uint32 image = sub_8004A000(bytes);
    if (!image)
        return 0;
    sub_80040238(descriptor, image, 0);
    sub_80057750(0);
    sub_8004840C(image, 0, 0, 0, 0);
    sub_80048448(image);
    sub_8004840C(image, 320, 0, 0, 0);
    sub_80048448(image);
    sub_8004A0F8(image);
    if (text)
    {
        DRAWENV environment;
        uint32 environment_address = DRAFT_LOCAL_ADDRESS(&environment, sizeof(environment));
        for (uint32 page = 0; page < 2; ++page)
        {
            sub_800572E4(environment_address, page * 320, 0, 320, 240);
            sub_80057DB4(environment_address);
            uint32 frame = sub_8003DB80(0x8008ACC8);
            for (uint32 item = 0; item < 3; ++item)
            {
                uint32 packet = frame + 0x20BC4 + item * 4;
                uint32 tag = r_u32(packet);
                uint32 head = r_u32(frame + 88);
                w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
                head = r_u32(frame + 88);
                w_u32(frame + 88, (head & 0xFF000000) | (packet & 0xFFFFFF));
            }
            sub_8004D344(frame, text);
            sub_80057D44(frame + 0x2054);
            sub_80057750(0);
        }
    }
    return 1;
}

void sub_8004F028(void)
{
    FUNCTION_MARKER(0x8004F028, "SCUS_942.49");
    sub_800407B0();
    sub_8005FA24(2);
    sub_80040508(17, 0, 0x3FFF, 0x3FFF);
    uint32 page = 0;
    for (;;)
    {
        if (!sub_8004EE6C(page + 6, 0x800899E4))
        {
            uint32 input = 0x800D1D0A + r_u32(0x80089BEC) * 24;
            w_u16(input, r_u16(input) | 0x40);
            return;
        }
        for (;;)
        {
            /* advance host input while waiting on the static credits page */
            VSync(0);
            sub_8003EDC0(0x800D1D00, 8);
            uint32 buttons = r_u16(0x800D1D08 + r_u32(0x80089BEC) * 24);
            if (buttons & 0x10)
            {
                --page;
                break;
            }
            if (buttons & 0x40)
                break;
        }
        uint32 offset = r_u32(0x80089BEC) * 24;
        if (r_u16(0x800D1D08 + offset) & 0x40)
            ++page;
        if (page < 15)
            continue;
        if (r_u16(0x800D1D08 + offset) & 0x40)
        {
            do
            {
                VSync(0);
                sub_8003EDC0(0x800D1D00, 8);
            } while (!(r_u16(0x800D1D0A + r_u32(0x80089BEC) * 24) & 0x40));
        }
        sub_800407B0();
        uint32 duration = r_u32(0x800D2F20) == 2 ? 8 : r_u32(0x800D2E9C);
        sub_800435FC(1, 0x8003A048, duration);
        w_u32(0x80089BFC, 0);
        return;
    }
}

void sub_8004F1EC(void)
{
    FUNCTION_MARKER(0x8004F1EC, "SCUS_942.49");
    sub_800407B0();
    sub_8005FA24(2);
    sub_80040508(17, 0, 0x3FFF, 0x3FFF);
    uint32 menu = r_u32(0x80089BE4);
    uint32 category = sub_8004C6C0(r_u32(menu + 12));
    uint32 index;
    if (category == 1)
        index = r_u32(0x80089BEC);
    else
    {
        uint32 first_count = r_u32(0x800D28B8);
        uint32 second_count = r_u32(0x800D28BC);
        index = first_count + second_count + r_u32(0x80089BF0);
    }
    uint32 selected_type = r_u32(0x800D28D0 + index * 4);
    uint32 image_type = selected_type;
    if (selected_type == 4 && sub_80048078(23))
        image_type = 14;
    if (!sub_8004EE6C(image_type + 21, 0x800899BC))
    {
        uint32 input = 0x800D1D08 + r_u32(0x80089BEC) * 24;
        w_u16(input, r_u16(input) | 0x10);
        return;
    }
    uint32 duration = r_u32(0x800D2F20) == 2 ? 8 : r_u32(0x800D2E9C);
    uint32 phase = sub_800435F0();
    sub_800435FC(2, 0x8003A014, phase + selected_type - 24, duration);
    do
    {
        /* service host events and interrupt-owned pad state while this screen waits */
        VSync(0);
        sub_8003EDC0(0x800D1D00, 8);
    } while (!(r_u16(0x800D1D08 + r_u32(0x80089BEC) * 24) & 0x10));
    sub_800407B0();
    duration = r_u32(0x800D2F20) == 2 ? 8 : r_u32(0x800D2E9C);
    sub_800435FC(1, 0x8003A048, duration);
    w_u32(0x80089BFC, 0);
}

uint32 sub_8004F3C4(void)
{
    FUNCTION_MARKER(0x8004F3C4, "SCUS_942.49");
    uint32 controller = r_u32(0x80089BEC);
    if (!(r_u16(0x800D1D08 + controller * 24) & 0x10))
        return 0x800D0000;
    uint32 destination = 0x800D29BC + controller * 144;
    uint32 source = 0x800D2F8C + controller * 144;
    for (uint32 block = 0; block < 8; ++block)
    {
        uint32 first = r_u32(source);
        uint32 second = r_u32(source + 4);
        uint32 third = r_u32(source + 8);
        uint32 fourth = r_u32(source + 12);
        w_u32(destination, first);
        w_u32(destination + 4, second);
        w_u32(destination + 8, third);
        w_u32(destination + 12, fourth);
        source += 16;
        destination += 16;
    }
    return source;
}

uint32 sub_8004F454(void)
{
    FUNCTION_MARKER(0x8004F454, "SCUS_942.49");
    uint32 controller = r_u32(0x80089BEC);
    if (!(r_u16(0x800D1D0A + controller * 24) & 0x40))
        return 0x800D0000;
    uint32 destination = 0x800D2F8C + controller * 144;
    uint32 source = 0x800D29BC + controller * 144;
    for (uint32 block = 0; block < 8; ++block)
    {
        uint32 first = r_u32(source);
        uint32 second = r_u32(source + 4);
        uint32 third = r_u32(source + 8);
        uint32 fourth = r_u32(source + 12);
        w_u32(destination, first);
        w_u32(destination + 4, second);
        w_u32(destination + 8, third);
        w_u32(destination + 12, fourth);
        source += 16;
        destination += 16;
    }
    return source;
}

void sub_8004C620(uint32 action)
{
    FUNCTION_MARKER(0x8004C620, "SCUS_942.49");
    w_u32(0x80089BE8, action);
}

void sub_8004F4E8(uint32 capturing)
{
    /* TODO: Route public entry 8004F4E4 with capturing loaded from 80089C18 */
    if (capturing)
    {
        uint32 menu = r_u32(0x80089BE4);
        uint32 controller = r_u32(0x80089BEC);
        w_u32(menu + 32, 0x80089B4C);
        uint32 input = 0x800D1D00 + controller * 24;
        uint32 released = r_u16(input + 10);
        if (released && !(released & 0x900))
        {
            uint32 preset = r_u8(input + 13);
            uint32 selection = r_u32(0x80089E48);
            w_u32(0x80089C18, 0);
            uint32 binding = 0x800D29BE + controller * 144 + (preset * 19 + selection) * 2;
            w_u16(binding, r_u16(binding) | released);
            sub_8004C620(1);
        }
        return;
    }
    uint32 controller = r_u32(0x80089BEC);
    uint32 selection = r_u32(0x80089E48);
    uint32 menu = r_u32(0x80089BE4);
    w_u32(menu + 32, 0x80089B0C);
    selection = sub_8004EC18(controller, selection, 12, -2);
    controller = r_u32(0x80089BEC);
    uint32 input = 0x800D1D00 + controller * 24;
    uint32 released = r_u16(input + 10);
    w_u32(0x80089E48, selection);
    if (released & 0x800)
    {
        uint32 preset = r_u8(input + 13);
        w_u16(0x800D29BE + controller * 144 + (preset * 19 + selection) * 2, 0);
    }
    controller = r_u32(0x80089BEC);
    input = 0x800D1D00 + controller * 24;
    if (r_u16(input + 10) & 0x40)
    {
        w_u32(0x80089C18, 1);
        sub_8004C620(0);
    }
    controller = r_u32(0x80089BEC);
    input = 0x800D1D00 + controller * 24;
    if (r_u16(input + 10) & 8)
    {
        sub_80043E2C(0x800D28B8, controller, r_u8(input + 13));
        controller = r_u32(0x80089BEC);
    }
    input = 0x800D1D00 + controller * 24;
    if ((r_u16(input) & 3) == 3)
        sub_80043C0C(0x800D28B8, controller, r_u8(input + 13));
}
