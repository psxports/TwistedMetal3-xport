#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Unverified listing-derived control flow */
uint32 sub_800522BC(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800522BC, "SCUS_942.49");
    uint32 selected = r_u32(0x800D295C);
    return sub_8004E9B8(frame, y, 0x800522BC, 2, 0x80089918, selected, 3, 0);
}

/* Original leaf constructor omitted from the IDA function exports */
uint32 sub_8002886C(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x8002886C, "SCUS_942.49");
    const sint16 *position = (const sint16 *)psx_addr(payload[0], 6);
    const uint32 *parameter = (const uint32 *)psx_addr(payload[1], 4);
    uint32 owner = payload[2];
    sint32 x = position[0];
    sint32 y = position[1];
    sint32 z = position[2];
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    uint32 value = *parameter;
    w_u32(object + 4, owner);
    w_u32(object - 24, value);
    return 1;
}

/* Original leaf constructor omitted from the IDA function exports */
uint32 sub_8002C2B4(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x8002C2B4, "SCUS_942.49");
    uint32 record = payload[0];
    sint32 x = r_s16(record + 4);
    sint32 y = r_s16(record + 6);
    sint32 z = r_s16(record + 8);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    uint32 flags = r_u16(record + 2);
    w_u32(object - 24, flags);
    y = r_s16(record + 14);
    z = r_s16(record + 16);
    x = r_s16(record + 12);
    w_u16(object + 4, z);
    w_u16(object, x);
    w_u16(object + 2, y);
    x = r_s16(record + 20);
    y = r_s16(record + 22);
    z = r_s16(record + 24);
    w_u16(object + 8, x);
    w_u16(object + 10, y);
    w_u16(object + 12, z);
    w_u8(object + 7, 0);
    return 1;
}

/* Vehicle destruction pieces, blast effects and retirement */
uint32 sub_80023628(uint32 object, uint32 origin)
{
    FUNCTION_MARKER(0x80023628, "SCUS_942.49");
    uint32 position[4];
    uint32 velocity[4];
    uint32 color = 0x808080;
    uint32 flags;
    SVECTOR effect_position = {0};
    uint32 position_address = draft_local_address(position, sizeof(position));
    uint32 velocity_address = draft_local_address(velocity, sizeof(velocity));
    uint32 color_address = draft_local_address(&color, sizeof(color));
    uint32 flags_address = draft_local_address(&flags, sizeof(flags));
    uint32 effect_address = draft_local_address(&effect_position, sizeof(effect_position));
    uint32 matrix = object + 1536;
    uint32 model;
    uint32 offset = 36;
    uint32 index = 0;
    uint32 radius;
    uint32 origin_x;
    uint32 origin_y;
    uint32 origin_z;
    uint32 effect_resource;

    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    model = r_u32(object);
    while ((sint32)index < r_s32(model))
    {
        uint32 piece_x;
        uint32 piece_y;
        uint32 piece_z;
        uint32 random_x;
        uint32 random_y;
        uint32 random_z;
        uint32 position_x;
        uint32 position_y;
        uint32 position_z;
        uint32 old_x;
        uint32 old_y;
        uint32 old_z;
        uint32 delta_x;
        uint32 delta_y;
        uint32 delta_z;
        uint32 mesh;
        uint32 texture;
        uint32 material;
        sub_8005C3C4(model + offset + 16, position_address, flags_address);
        origin_x = r_u32(origin);
        origin_z = r_u32(origin + 8);
        origin_y = r_u32(origin + 4);
        velocity[0] = position[0] - origin_x;
        velocity[2] = position[2] - origin_z;
        velocity[1] = position[1] - origin_y;
        if ((sint32)velocity[1] > 0)
            velocity[1] = 0 - velocity[1];
        velocity[1] <<= 2;
        VectorNormal((VECTOR *)velocity, (VECTOR *)velocity);
        random_x = sub_80039FD4();
        piece_x = velocity[0] * ((sint32)random_x % 1024 + 512);
        random_y = sub_80039FD4();
        piece_y = velocity[1] * ((sint32)random_y % 1024 + 512);
        random_z = sub_80039FD4();
        piece_z = velocity[2] * ((sint32)random_z % 1024 + 512);
        velocity[0] = piece_x;
        velocity[1] = piece_y;
        velocity[2] = piece_z;
        position_x = r_u32(object + 1556);
        position_y = r_u32(object + 1560);
        old_x = r_u32(object + 1568);
        position_z = r_u32(object + 1564);
        old_y = r_u32(object + 1572);
        old_z = r_u32(object + 1576);
        delta_x = position_x - old_x;
        delta_y = position_y - old_y;
        delta_z = position_z - old_z;
        velocity[0] += ((delta_x << 4) - delta_x) << 13;
        velocity[1] += ((delta_y << 4) - delta_y) << 13;
        velocity[2] += ((delta_z << 4) - delta_z) << 13;
        mesh = r_u32(object) + offset;
        texture = r_u32(object + 12);
        material = r_u32(object + 24);
        sub_8004A294(13, position_address, velocity_address, matrix, mesh, texture, material);
        model = r_u32(object);
        ++index;
        offset += 24;
    }
    radius = r_u32(object - 24) << 1;
    origin_x = r_u32(origin);
    origin_y = r_u32(origin + 4);
    origin_z = r_u32(origin + 8);
    effect_position.vx = origin_x;
    effect_position.vy = origin_y;
    effect_position.vz = origin_z;
    sub_800276AC(effect_address, 0, radius, 0, 0, 0xFFFFFFFF);
    effect_resource = r_u32(0x80089D14);
    effect_resource = r_u32(effect_resource + 600);
    sub_8004A294(9, effect_address, color_address, 80, 0x555, 128, 30, 0, 0, 0, effect_resource, 1, 512, 512, 1);
    effect_position.vy = (uint32)(uint16)effect_position.vy - ((sint32)radius >> 1);
    sub_800276AC(effect_address, 2, radius, 0, 0, 0xFFFFFFFE);
    sub_8004A294(22, 21, 4, 1100);
    if (r_s8(object + 3328) == 1)
        sub_80047364(r_u32(object + 3924), 17);
    return sub_8004A570(object);
}

/* Initialize a detached vehicle fragment */
uint32 sub_80036374(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x80036374, "SCUS_942.49");
    const uint32 *position = (const uint32 *)psx_addr(payload[0], 12);
    const uint32 *velocity = (const uint32 *)psx_addr(payload[1], 12);
    uint32 matrix = payload[2];
    uint32 x = position[0];
    uint32 y = position[1];
    uint32 z = position[2];
    w_u16(object + 2, y);
    w_u16(object + 4, z);
    w_u16(object, x);
    sint32 stored_x = r_s16(object);
    uint32 gravity = r_u32(0x80089CE0);
    w_u32(object + 8, (uint32)stored_x << 12);
    sint32 stored_y = r_s16(object + 2);
    w_u32(object + 16, (sint32)(z << 16) >> 4);
    w_u32(object + 12, (uint32)stored_y << 12);
    uint32 velocity_x = velocity[0];
    uint32 velocity_y = velocity[1];
    uint32 velocity_z = velocity[2];
    gravity <<= 12;
    w_u32(object + 20, velocity_x);
    w_u32(object + 24, velocity_y);
    w_u32(object + 28, velocity_z);
    w_u32(object + 32, gravity);
    gravity = sub_80015684(gravity, 8738, 18);
    w_u32(object + 32, gravity);
    gravity = sub_80015684(gravity, 8738, 18);
    w_u32(object + 32, gravity);
    sub_80014C04((uint32 *)psx_addr(object + 20, 12), (const uint32 *)psx_addr(object + 20, 12), 8738, 18);
    for (uint32 offset = 0; offset < 32; offset += 16)
    {
        uint32 first = r_u32(matrix + offset);
        uint32 second = r_u32(matrix + offset + 4);
        uint32 third = r_u32(matrix + offset + 8);
        uint32 fourth = r_u32(matrix + offset + 12);
        w_u32(object + 68 + offset, first);
        w_u32(object + 72 + offset, second);
        w_u32(object + 76 + offset, third);
        w_u32(object + 80 + offset, fourth);
    }
    stored_x = r_s16(object);
    stored_y = r_s16(object + 2);
    sint32 stored_z = r_s16(object + 4);
    w_u32(object + 88, stored_x);
    w_u32(object + 92, stored_y);
    w_u32(object + 96, stored_z);
    sint32 random_x = sub_80039FD4();
    sint32 random_y = sub_80039FD4();
    sint32 random_z = sub_80039FD4();
    SVECTOR axis;
    axis.vx = random_x % 128 - 64;
    axis.vy = random_y % 128 - 64;
    axis.vz = random_z % 128 - 64;
    VectorNormalSS(&axis, &axis);
    sint32 random = sub_80039FD4();
    sub_80014EA8(&axis.vx, random % 409, (MATRIX *)psx_addr(object + 36, 32));
    random = sub_80039FD4();
    w_u32(object + 100, random % 4 + 1);
    w_u32(object + 104, payload[3]);
    w_u32(object + 108, payload[4]);
    w_u32(object + 112, payload[5]);
    return 1;
}

/* Original SCUS_942.49 0x800365E8, complete MIPS and pseudocode reviewed */
uint32 sub_800365E8(uint32 object)
{
    FUNCTION_MARKER(0x800365E8, "SCUS_942.49");
    uint32 collision_words[8];
    sint16 point[4], effect[4];
    uint32 effect_address = DRAFT_LOCAL_ADDRESS(effect, sizeof(effect));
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
    x = r_u32(object + 8) + 2048;
    z = r_u32(object + 16) + 2048;
    w_u32(object + 88, (sint32)x >> 12);
    y = r_u32(object + 12) + 2048;
    w_u32(object + 96, (sint32)z >> 12);
    w_u32(object + 92, (sint32)y >> 12);
    sub_8005BA24(object + 68, object + 36);
    uint32 result = r_u32(object + 100) - 1;
    w_u32(object + 100, result);
    if ((sint32)result > 0)
        return result;
    w_u32(object + 100, 4);
    x = r_u32(object + 88);
    y = r_u32(object + 92);
    z = r_u32(object + 96);
    point[0] = (sint16)x;
    point[1] = (sint16)y;
    point[2] = (sint16)z;
    if (sub_80013484((const sint16 *)psx_addr(object, 6), point, 0, collision_words) == 1)
    {
        uint32 descriptor = r_u32(object + 104);
        uint32 vertices = r_u32(object + 112);
        uint32 radius = sub_8002612C(descriptor, vertices);
        uint32 diameter = radius << 1;
        x = collision_words[0] + 2048;
        y = collision_words[1] + 2048;
        effect[0] = (sint16)((sint32)x >> 12);
        z = collision_words[2] + 2048;
        effect[1] = (sint16)((sint32)y >> 12);
        effect[2] = (sint16)((sint32)z >> 12);
        uint32 material = collision_words[5];
        uint32 animations = r_u32(0x80089C94);
        sint32 texture = r_s8(animations + material * 32);
        sub_800276AC(effect_address, 0, diameter, texture, 0, 0xFFFFFFFF);
        uint32 effect_y = (uint16)effect[1];
        effect[1] = effect_y - radius;
        material = collision_words[5];
        animations = r_u32(0x80089C94);
        texture = r_s8(animations + material * 32);
        sub_800276AC(effect_address, 2, diameter, texture, 0, 0xFFFFFFFE);
        return sub_8004A570(object);
    }
    sint32 point_x = point[0];
    uint32 point_y = (uint16)point[1];
    uint32 point_z = (uint16)point[2];
    w_u16(object, point_x);
    w_u16(object + 2, point_y);
    w_u16(object + 4, point_z);
    sub_80015298((MATRIX *)psx_addr(object + 68, 18));
    point_x = point[0];
    sint32 signed_y = point[1];
    sint32 signed_z = point[2];
    w_u16(object - 20, point_x);
    w_u16(object - 18, signed_y);
    w_u16(object - 16, signed_z);
    return object - 20;
}

/* Original SCUS_942.49 0x8002612C, complete MIPS and pseudocode reviewed */
uint32 sub_8002612C(uint32 descriptor, uint32 vertices)
{
    FUNCTION_MARKER(0x8002612C, "SCUS_942.49");
    sint32 center[3] = {0, 0, 0};
    sint32 difference[4];
    uint32 difference_address = DRAFT_LOCAL_ADDRESS(difference, sizeof(difference));
    uint32 point = vertices;
    sint32 index = 0;
    while (index < r_s16(descriptor + 6))
    {
        sint32 x = r_s16(point);
        sint32 y = r_s16(point + 2);
        sint32 z = r_s16(point + 4);
        center[0] += x;
        center[1] += y;
        center[2] += z;
        ++index;
        point += 8;
    }
    uint32 axis;
    for (axis = 0; axis < 3; ++axis)
    {
        sint32 count = r_s16(descriptor + 6);
        if (count == 0)
            center[axis] = center[axis] < 0 ? 1 : -1;
        else
            center[axis] /= count;
    }
    point = vertices;
    index = 0;
    sint32 maximum = 0;
    while (index < r_s16(descriptor + 6))
    {
        sint32 x = r_s16(point);
        sint32 y = r_s16(point + 2);
        sint32 z = r_s16(point + 4);
        difference[0] = x - center[0];
        difference[2] = z - center[2];
        difference[1] = y - center[1];
        sub_8005C0FC(difference_address, difference_address);
        uint32 x_squared = difference[0];
        uint32 y_squared = difference[1];
        uint32 z_squared = difference[2];
        uint32 sum = x_squared + y_squared + z_squared;
        if (maximum < (sint32)sum)
            maximum = sum;
        ++index;
        point += 8;
    }
    return sub_8005B124(maximum);
}

/* Schedule vehicle respawn and account for remaining lives */
void sub_80046AA8(uint32 id, uint32 player)
{
    FUNCTION_MARKER(0x80046AA8, "SCUS_942.49");
    uint32 players, extra, total, index, record, lives;
    uint32 donor = 0xFFFFFFFF;

    if (id == r_u32(0x800D2E98))
        return;
    players = r_u32(0x800D2E90);
    extra = r_u32(0x800D2F38);
    total = players + extra;
    if ((sint32)id >= (sint32)total)
    {
        for (index = 0; index < 128; ++index)
        {
            uint32 marker = r_u32(0x80089C98) + index * 8;
            uint32 sector_index, sector;
            sint32 capacity, occupied;
            SVECTOR axis;
            uint32 axis_address;
            sint32 x, y, z;
            if (r_u8(marker + 0x2406) != 4)
                continue;
            sector_index = r_u8(marker + 0x2407);
            sector = r_u32(0x80089CA4) + sector_index * 316;
            capacity = r_u8(sector);
            occupied = r_u8(sector + 1);
            if (occupied >= capacity - 1)
                continue;
            axis.vx = (sint32)sub_80039FD4() % 128 - 64;
            axis.vy = (sint32)sub_80039FD4() % 128 - 64;
            axis.vz = (sint32)sub_80039FD4() % 128 - 64;
            axis_address = draft_local_address(&axis, sizeof(axis));
            VectorNormalSS(&axis, &axis);
            marker = r_u32(0x80089C98) + index * 8;
            x = r_s16(marker + 0x2400);
            y = r_s16(marker + 0x2402);
            z = r_s16(marker + 0x2404);
            sub_8004A294(12, 150, 0x800443DC, 8, id, 1, (uint32)x, (uint32)y, (uint32)z, (uint32)(sint32)axis.vx, (uint32)(sint32)axis.vy, (uint32)(sint32)axis.vz);
        }
        return;
    }
    if ((sint32)id >= (sint32)players)
    {
        uint32 count = r_u32(0x800D2E88);
        index = 0;
        while ((sint32)index < (sint32)count)
        {
            sub_8004179C(index, 0x800883D8);
            count = r_u32(0x800D2E88);
            ++index;
        }
    }
    if (r_u32(0x800D2F34) == 0)
    {
        record = 0x800D2E88 + player * 144;
        lives = r_u32(record + 0x184);
        if ((sint32)lives <= 0)
        {
            sub_8004179C(player, 0x80088408);
            w_u32(record + 0x190, 1);
            return;
        }
        if ((sint32)lives >= 2)
            sub_8004179C(player, 0x800883EC, lives);
        else
            sub_8004179C(player, 0x800883FC, lives);
        record = 0x800D2E88 + player * 144;
        lives = r_u32(record + 0x184);
        w_u32(record + 0x184, lives - 1);
    }
    else
    {
        lives = 0;
        players = r_u32(0x800D2E90);
        extra = r_u32(0x800D2F38);
        total = players + extra;
        for (index = 0; (sint32)index < (sint32)total; ++index)
        {
            uint32 available = r_u32(0x800D300C + index * 144);
            lives += available;
            if ((sint32)available > 0 && index != player && donor == 0xFFFFFFFF)
                donor = index;
        }
        if ((sint32)lives <= 0)
        {
            sub_8004179C(player, 0x80088408);
            record = 0x800D2E88 + player * 144;
            w_u32(record + 0x190, 1);
            return;
        }
        if ((sint32)lives >= 2)
            sub_8004179C(player, 0x800883EC, lives);
        else
            sub_8004179C(player, 0x800883FC, lives);
        record = 0x800D2E88 + player * 144;
        lives = r_u32(record + 0x184);
        if ((sint32)lives > 0)
            w_u32(record + 0x184, lives - 1);
        else
        {
            record = 0x800D2E88 + donor * 144;
            lives = r_u32(record + 0x184);
            w_u32(record + 0x184, lives - 1);
        }
    }
    sub_8004A294(12, 150, 0x800443DC, 8, id, 0, 0, 0, 0, 0, 0, 0);
}

uint32 sub_800415A8(uint32 player)
{
    FUNCTION_MARKER(0x800415A8, "SCUS_942.49");
    uint32 record = 0x800D23E8 + player * 200;
    uint32 index = 1;
    uint32 destination_offset = 0;
    uint32 count;
    if (r_s32(record) > 1)
    {
        do
        {
            sub_800567F4(record + 8 + destination_offset, record + 8 + (index << 6));
            ++index;
            destination_offset += 64;
        } while ((sint32)index < r_s32(record));
    }
    count = r_u32(record) - 1;
    w_u32(record, count);
    return count;
}

uint32 sub_800512BC(uint32 seed, uint32 level, uint32 vehicle, uint16 *output)
{
    FUNCTION_MARKER(0x800512BC, "SCUS_942.49");
    uint32 result;
    seed += 3 * level + 24 * vehicle;
    do
    {
        sub_800511CC(output, seed);
        seed += 384;
        result = sub_80048140(output);
    } while (result != 0);
    return result;
}

uint32 sub_80047FF8(const uint16 *input, uint32 expected)
{
    FUNCTION_MARKER(0x80047FF8, "SCUS_942.49");
    uint32 value = input[0];
    if (value != 0)
    {
        do
        {
            uint32 reference = r_u16(expected);
            uint32 swapped;
            if (reference == 0)
                break;
            swapped = ((value & 0xAAAA) >> 1) | ((value & 0x5555) << 1);
            reference = r_u16(expected);
            if (swapped != reference)
                break;
            ++input;
            value = input[0];
            expected += 2;
        } while (value != 0);
        if (input[0] != 0)
            return 0;
    }
    return r_u16(expected) == 0;
}

uint32 sub_80048140(const uint16 *input)
{
    FUNCTION_MARKER(0x80048140, "SCUS_942.49");
    for (uint32 index = 0; index < 30; ++index)
    {
        uint32 expected = r_u32(0x8007EBC0 + index * 8);
        if (sub_80047FF8(input, expected) != 0)
            return 1;
    }
    return 0;
}

uint32 sub_8004F6E0(uint32 mask, uint32 mode)
{
    FUNCTION_MARKER(0x8004F6E0, "SCUS_942.49");
    for (uint32 index = 0; index < 18; ++index)
    {
        uint32 record = 0x80080C1C + 12 * index;
        if ((r_u16(record) & mask) == 0)
            continue;
        uint32 kind = r_u8(record + 8);
        if (mode == 1)
        {
            if (kind - 104 < 2)
                continue;
        }
        else if (kind == 97 || kind == 102)
            continue;
        return record;
    }
    return 0;
}

uint32 sub_8004F78C(uint32 mask, uint32 mode)
{
    FUNCTION_MARKER(0x8004F78C, "SCUS_942.49");
    uint32 record = sub_8004F6E0(mask & 0xFFFF, mode);
    return record ? r_u32(record + 4) : 0;
}
