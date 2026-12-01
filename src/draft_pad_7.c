#include "game_draft_support.h"
#include "game_draft_signatures.h"

/* Unverified draft; TODO items require later review */
uint32 sub_80053C40(uint32 frame, uint32 unused, uint32 y, uint32 player)
{
    FUNCTION_MARKER(0x80053C40, "SCUS_942.49");
    uint32 vehicle = r_u32(0x800D28D0 + 4 * player);
    uint32 text = r_u32(0x8007FE8C + 4 * vehicle);
    uint32 controller;
    uint32 buttons;
    uint32 object_slot;
    uint32 object;
    uint32 result;

    sub_80049284(text, 0x8007F004, 300, y, frame, frame + 0x20BC8, 24, 1, 1);
    if (r_u32(0x800D2F20) != 2)
        return 2;
    controller = r_u32(0x80089BEC);
    buttons = r_u16(0x800D1D00 + 24 * controller);
    if (!(buttons & 0x800) || (buttons & 4))
        w_u32(0x800D1E1C, r_u32(0x800D1E1C) + 25);
    else if (buttons & 8)
        w_u32(0x800D1E1C, r_u32(0x800D1E1C) - 25);
    object_slot = 0x800D3418 + 4 * vehicle;
    object = r_u32(object_slot);
    w_u32(0x800D1E20, 1);
    w_u32(0x800D1E24, 4);
    w_u32(0x800D1E28, object);
    object = r_u32(object_slot);
    w_u32(object + 0xF80, 15);
    result = sub_80033CFC(object);
    w_u32(object + 0xF70, result == 0);
    return result;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80040DC8(uint32 listener, uint32 sound)
{
    FUNCTION_MARKER(0x80040DC8, "SCUS_942.49");
    VECTOR relative;
    SVECTOR direction;
    SVECTOR velocity;
    uint32 x, y, z, previous_x, previous_y, previous_z;
    uint32 source_projection;
    uint32 listener_projection;
    uint32 ratio;
    sint32 numerator;
    sint32 denominator;
    sint32 pitch;

    /* shared normalization profile remains an integration dependency */
    x = r_s16(sound + 24);
    y = r_s16(sound + 26);
    previous_x = r_u32(listener + 48);
    z = r_s16(sound + 28);
    previous_z = r_u32(listener + 56);
    previous_y = r_u32(listener + 52);
    relative.vx = x - previous_x;
    relative.vz = z - previous_z;
    relative.vy = y - previous_y;
    relative.pad = 0;
    /* secondary GTE state is overwritten before a supported consumer */
    direction.pad = 0;
    VectorNormalS(&relative, &direction);
    x = r_s16(sound + 24);
    y = r_s16(sound + 26);
    previous_x = r_s16(sound + 16);
    z = r_s16(sound + 28);
    previous_y = r_s16(sound + 18);
    previous_z = r_s16(sound + 20);
    velocity.vx = x - previous_x;
    velocity.vy = y - previous_y;
    velocity.vz = z - previous_z;
    velocity.pad = 0;
    source_projection = sub_80013E5C(&velocity, &direction);
    x = r_u32(listener + 48);
    previous_x = r_u32(listener + 36);
    y = r_u32(listener + 52);
    z = r_u32(listener + 56);
    previous_z = r_u32(listener + 44);
    previous_y = r_u32(listener + 40);
    velocity.vx = x - previous_x;
    velocity.vz = z - previous_z;
    velocity.vy = y - previous_y;
    listener_projection = sub_80013E5C(&velocity, &direction);
    numerator = (listener_projection + 546) << 12;
    denominator = source_projection + 546;
    if (!denominator)
        ratio = numerator < 0 ? 1 : 0xFFFFFFFF;
    else if (numerator == (-2147483647 - 1) && denominator == -1)
        ratio = 0x80000000;
    else
        ratio = numerator / denominator;
    pitch = r_s16(sound + 40);
    if (ratio >= 8193)
        return pitch;
    return (sint32)(pitch * ratio + 2048) >> 12;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80040238(uint32 descriptor, uint32 destination, uint32 progress_callback)
{
    FUNCTION_MARKER(0x80040238u, "SCUS_942.49");
    if (!sub_80040120(descriptor, destination))
        draft_unimplemented("Required extracted asset read failed");
    /* Publish completion only after the requested bytes and padding exist */
    sub_8005FA24(0);
    if (progress_callback)
        draft_indirect(progress_callback, 1u, 4096u);
    return 1u;
}

/* Original SCUS_942.49 0x80030410, complete MIPS and pseudocode reviewed */
uint32 sub_80030410(uint32 object)
{
    FUNCTION_MARKER(0x80030410, "SCUS_942.49");
    uint32 vehicle = r_u32(object + 56);
    if (!sub_800470DC(vehicle))
        return 0;
    for (uint32 group = 0; group < 2; ++group)
    {
        uint32 source = vehicle + 1536 + group * 16;
        uint32 a = r_u32(source);
        uint32 b = r_u32(source + 4);
        uint32 c = r_u32(source + 8);
        uint32 d = r_u32(source + 12);
        uint32 destination = object + 24 + group * 16;
        w_u32(destination, a);
        w_u32(destination + 4, b);
        w_u32(destination + 8, c);
        w_u32(destination + 12, d);
    }
    sub_80026B88(vehicle, 2, (SVECTOR *)psx_addr(object + 8, sizeof(SVECTOR)));
    sint32 x = r_s16(vehicle + 1540);
    sint32 y = r_s16(vehicle + 1546);
    sint32 z = r_s16(vehicle + 1552);
    w_u16(object, x);
    w_u16(object + 2, y);
    w_u16(object + 4, z);
    uint32 velocity[3];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 a = r_u32(vehicle + 2408 + axis * 4);
        uint32 b = r_u32(vehicle + 2296 + axis * 4);
        velocity[axis] = (sint32)(a + b) / 2;
    }

    uint32 projection = sub_80013A90(velocity, (const uint16 *)psx_addr(object, 6));
    sint32 speed = ((sint32)(projection + 2048) >> 12) + 4000;
    sub_80013FB4(velocity, speed, (const sint16 *)psx_addr(object, 6));
    w_u16(object + 16, velocity[0]);
    w_u16(object + 18, velocity[1]);
    w_u16(object + 20, velocity[2]);
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80033D4C(uint32 vehicle, uint32 *force)
{
    FUNCTION_MARKER(0x80033D4C, "SCUS_942.49");
    if (sub_80048078(15))
    {
        uint32 x = force[0];
        uint32 z = force[2];
        force[0] = x << 1;
        uint32 y = force[1];
        force[2] = z << 1;
        force[1] = y << 1;
    }
    for (uint32 index = 0; index < 8; ++index)
    {
        uint32 node = vehicle + 1592 + index * 112;
        uint32 x = r_u32(node + 68);
        uint32 y = r_u32(node + 72);
        uint32 force_x = force[0];
        uint32 z = r_u32(node + 76);
        uint32 force_z = force[2];
        uint32 force_y = force[1];
        w_u32(node + 68, x + force_x);
        w_u32(node + 76, z + force_z);
        w_u32(node + 72, y + force_y);
    }
    sint32 rounded_force[3];
    rounded_force[0] = (sint32)(force[0] + 2048) >> 12;
    rounded_force[1] = (sint32)(force[1] + 2048) >> 12;
    rounded_force[2] = (sint32)(force[2] + 2048) >> 12;
    sint32 magnitude = sub_80013D64((const uint32 *)rounded_force);
    uint32 feedback = 1;
    for (uint32 index = 0; index < 6; ++index)
    {
        if (magnitude < r_s32(0x8008A690 + (index << 2)))
        {
            feedback += index;
            break;
        }
    }
    if (r_s8(vehicle + 3328) == 1)
        return sub_80047364(r_u32(vehicle + 3924), feedback);
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80031CDC(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    FUNCTION_MARKER(0x80031CDC, "SCUS_942.49");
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
    sub_8005B614(view, local_address, combined_address);
    sub_8005BD24(combined_address);
    sub_8005BDB4(combined_address);
    uint32 geometry = r_u32(0x80089D14);
    uint32 primitives = r_u32(geometry + 912);
    uint32 vertices = r_u32(geometry + 916);
    sub_80029660(geometry + 48, primitives, vertices, 0, ordering_table, cursor, end);
    sub_8005B978();
    uint32 result = r_u8(object + 335);
    if (result)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8002BDF0(uint32 object, uint32 ordering_table, uint32 *packets, uint32 packet_end, uint32 camera)
{
    uint32 matrix_words[8];
    uint32 x, y, z, matrix, geometry, descriptor, primitives, vertices;
    uint32 result, bucket_word;
    sint32 depth, bucket_limit;
    FUNCTION_MARKER(0x8002BDF0, "SCUS_942.49");
    result = r_u8(object + 1);
    if (result != 2)
        return result;
    x = r_u32(object + 32);
    y = r_u32(object + 36);
    z = r_u32(object + 40);
    w_u16(0x1F800000, x);
    w_u16(0x1F800002, y);
    w_u16(0x1F800004, z);
    xport_gte_write_data(0, r_u32(0x1F800000));
    xport_gte_write_data(1, r_u32(0x1F800004));
    xport_gte_execute(0x480012);
    depth = (sint32)xport_gte_read_data(27);
    if (depth < 21)
        return 1;
    bucket_word = depth >> 2;
    bucket_limit = r_s32(0x80089DD0);
    if ((sint32)bucket_word >= bucket_limit)
        bucket_word = (uint32)bucket_limit - 1;
    sub_8005B8D4();
    matrix = DRAFT_LOCAL_ADDRESS(matrix_words, sizeof(matrix_words));
    sub_8001434C(r_u16(object + 6), (MATRIX *)psx_addr(object + 12, 32));
    sub_8005B614(camera, object + 12, matrix);
    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    geometry = r_u32(0x80089CF8);
    descriptor = r_u32(object + 44);
    primitives = r_u32(geometry + 144);
    vertices = r_u32(geometry + 148);
    result = sub_80029ED8(descriptor, primitives, vertices, ordering_table + (bucket_word << 2), packets, packet_end);
    sub_8005B978();
    return result;
}

/* Original SCUS_942.49 0x80014EDC, complete MIPS and pseudocode reviewed */
uint32 sub_80014EDC(const uint32 *origin, const sint16 *axis, uint32 angle, MATRIX *matrix)
{
    FUNCTION_MARKER(0x80014EDC, "SCUS_942.49");
    sub_80014EA8(axis, angle, matrix);
    sint32 coefficient = matrix->m[0][0];
    sint32 origin_x = (sint32)origin[0];
    uint32 product_x = (sint64)coefficient * origin_x;
    coefficient = matrix->m[0][1];
    sint32 origin_y = (sint32)origin[1];
    uint32 product_y = (sint64)coefficient * origin_y;
    coefficient = matrix->m[0][2];
    sint32 origin_z = (sint32)origin[2];
    uint32 product_z = (sint64)coefficient * origin_z;
    uint32 projection = (sint32)(product_x + product_y + product_z + 2048) >> 12;
    coefficient = matrix->m[1][0];
    matrix->t[0] = (uint32)origin_x - projection;

    origin_x = (sint32)origin[0];
    product_x = (sint64)coefficient * origin_x;
    coefficient = matrix->m[1][1];
    origin_y = (sint32)origin[1];
    product_y = (sint64)coefficient * origin_y;
    coefficient = matrix->m[1][2];
    origin_z = (sint32)origin[2];
    product_z = (sint64)coefficient * origin_z;
    projection = (sint32)(product_x + product_y + product_z + 2048) >> 12;
    matrix->t[1] = (uint32)origin_y - projection;

    coefficient = matrix->m[2][0];
    origin_x = (sint32)origin[0];
    product_x = (sint64)coefficient * origin_x;
    coefficient = matrix->m[2][1];
    origin_y = (sint32)origin[1];
    product_y = (sint64)coefficient * origin_y;
    coefficient = matrix->m[2][2];
    origin_z = (sint32)origin[2];
    product_z = (sint64)coefficient * origin_z;
    projection = (sint32)(product_x + product_y + product_z + 2048) >> 12;
    matrix->t[2] = (uint32)origin_z - projection;
    return projection;
}

/* Original SCUS_942.49 0x8002BF14, complete MIPS and Ghidra pseudocode reviewed */
uint32 sub_8002BF14(uint32 vehicle, uint32 pickup)
{
    FUNCTION_MARKER(0x8002BF14, "SCUS_942.49");
    uint32 units = r_u16(pickup + 2);
    uint32 product = r_u32(vehicle + 4096) * units;
    sint64 magic_product = (sint64)(sint32)product * 0x51EB851F;
    sint32 high_product = magic_product >> 32;
    sint32 amount = (high_product >> 5) - ((sint32)product >> 31);
    uint32 difference = 1 - r_u32(0x800D340C);
    uint32 mask = (sint32)difference >> 31;
    uint32 divisor = 1 - (difference & mask);
    uint32 mode = r_u32(0x800D2F10);
    uint32 settings = r_u32(0x80089CBC);
    uint32 descriptor = r_u32(pickup + 48);
    sint32 scale = r_s16(settings + (mode == 2 ? 272 : 268));
    uint32 lifetime = r_u8(descriptor + 13);
    uint32 scaled = scale * lifetime;
    scaled *= r_u32(0x800D2E98);
    sint32 numerator = scaled;
    sint32 denominator = divisor;
    uint32 quotient;
    /* Preserve the original unguarded MIPS signed DIV results */
    if (denominator == 0)
        quotient = numerator < 0 ? 1 : 0xFFFFFFFF;
    else if (numerator == (-2147483647 - 1) && denominator == -1)
        quotient = 0x80000000;
    else
        quotient = numerator / denominator;
    uint32 duration = (sint32)(quotient + 2048) >> 12;
    duration &= 0xFFFF;
    w_u16(pickup + 8, duration * 30);
    sub_800239C0(vehicle, 0, 0 - (uint32)amount, 0, 0);
    return 1;
}

/* Original SCUS_942.49 0x80028B60, complete MIPS and pseudocode reviewed */
uint32 sub_80028B60(uint32 position, uint32 size)
{
    FUNCTION_MARKER(0x80028B60, "SCUS_942.49");
    uint32 vertical_range = size << 2;
    uint32 delta = vertical_range - 128;
    uint32 mask = (sint32)delta >> 31;
    vertical_range -= delta & mask;
    sint32 horizontal_range = (sint32)size / 2;
    if (horizontal_range < 32)
        horizontal_range = 32;
    sint32 random = sub_80039FD4();
    sint32 vertical_divisor = (sint32)vertical_range >> 1;
    sint32 remainder = random % vertical_divisor;
    sint16 direction[3];
    direction[0] = 0;
    direction[2] = 0;
    uint32 vertical = remainder;
    vertical -= vertical_range;
    direction[1] = vertical;
    random = sub_80039FD4();
    remainder = random % horizontal_range;
    sint32 half_range = horizontal_range / 2;
    sint32 x = r_s16(position);
    sint32 y = r_s16(position + 2);
    sint32 offset = remainder - half_range;
    sint32 z = r_s16(position + 4);
    sint16 point[3];
    point[0] = x + offset;
    point[1] = y + offset / 4;
    point[2] = z + offset;
    uint32 point_address = draft_local_address(point, sizeof(point));
    uint32 direction_address = draft_local_address(direction, sizeof(direction));
    return sub_8004A294(4, 5, point_address, direction_address, size, 0, 0xFFFFFFFE, 30);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80048A90(uint32 asset, uint32 result)
{
    FUNCTION_MARKER(0x80048A90, "SCUS_942.49");
    uint32 data = asset + r_u32(asset);
    uint32 first_count = r_u32(data);
    uint32 second_count = r_u32(data + 4);
    uint32 start = data + 28;
    uint32 next = start + first_count * 8;
    w_u32(0x80089E8C, data);
    w_u32(data + 24, start);
    w_u32(data + 12, next);
    w_u32(data + 16, next + second_count * 20);
    for (uint32 index = 0; index < 16; ++index)
    {
        uint32 offset, colors, image;
        uint32 packed_clut, packed_page, u, v, x, y;
        if (index == 14 || index == 15)
            continue;
        offset = r_u32(asset + 4 + index * 4);
        colors = r_u32(0x80089E70);
        image = asset + offset;
        w_u32(0x800D3D80 + index * 4, image);
        packed_clut = r_u16(colors + 2);
        packed_page = r_u16(colors + 6);
        u = r_u8(colors);
        v = r_u8(colors + 1);
        x = ((packed_page << 6) & 0x7C0) + (u >> 1);
        y = ((packed_page << 4) & 0x100) | ((packed_page >> 2) & 0x200) | v;
        sub_8004840C(image, x, y, (packed_clut & 63) << 4, packed_clut >> 6);
    }
    return result;
}

/* Original SCUS_942.49 0x8002F9F8, complete MIPS and pseudocode reviewed */
uint32 sub_8002F9F8(uint32 effect, const uint32 *parameters)
{
    FUNCTION_MARKER(0x8002F9F8, "SCUS_942.49");
    uint32 owner = parameters[0];
    const sint16 *position = (const sint16 *)psx_addr(parameters[1], 6);
    w_u32(effect + 48, owner);
    w_u32(effect + 4, 0);
    w_u32(effect + 12, 0);
    w_u32(effect, 4096);
    w_u32(effect + 8, 4096);
    w_u16(effect + 16, 4096);
    w_u32(effect + 20, position[0]);
    sint32 x = position[0];
    sint32 y = position[1];
    sint32 z = position[2];
    uint32 height = sub_80013420(x, y, z);
    w_u32(effect + 24, height);
    z = position[2];
    uint32 stored_x = r_u32(effect + 20);
    uint32 stored_y = r_u32(effect + 24);
    w_u16(effect - 20, stored_x);
    w_u32(effect + 28, z);
    w_u16(effect - 18, stored_y);
    w_u16(effect - 16, z);
    w_u32(effect - 24, 2048);
    w_u32(effect + 40, 512);
    w_u32(effect + 44, 40960);
    w_u16(effect + 74, 1200);
    w_u16(effect + 72, 4);
    sint32 duration = r_s16(effect + 74);
    w_u16(effect + 34, 0);
    w_u16(effect + 36, 0);
    sub_8004A294(22, 4, 13, effect, duration, 255);
    w_u16(effect + 76, 0);
    w_u32(effect + 80, 0);
    return sub_800288AC(effect + 52, position, effect);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80047534(void)
{
    FUNCTION_MARKER(0x80047534, "SCUS_942.49");
    uint32 initialized, descriptor;
    w_u32(0x800D3470, 0);
    sub_800473BC(0, 8);
    initialized = r_u32(0x80089878);
    if (initialized != 0)
        return initialized;
    w_u32(0x80089878, 1);
    sub_80062D0C();
    sub_80063304(1, 3, 2073600);
    sub_80063304(1, 4, 4);
    descriptor = sub_80056464(0x8008987C, 2);
    w_u32(0x800D345C, descriptor);
    descriptor = sub_80056464(0x8008987C, 1);
    w_u32(0x800D3458, descriptor);
    w_u32(0x800D347C, 2);
    w_u32(0x800D3478, 1);
    w_u32(0x800D3494, 1);
    w_u32(0x800D3490, 1);
    w_u32(0x800D3488, 2);
    w_u32(0x800D3484, 2);
    w_u32(0x800D34C4, 2);
    w_u32(0x800D34C0, 2);
    w_u32(0x800D34DC, 2);
    w_u32(0x800D34D8, 1);
    w_u32(0x800D34D0, 2);
    w_u32(0x800D34CC, 2);
    w_u32(0x800D34A0, 1);
    w_u32(0x800D349C, 1);
    w_u32(0x800D34B8, 1);
    w_u32(0x800D34B4, 1);
    w_u32(0x800D34AC, 2);
    w_u32(0x800D34A8, 1);
    return 2;
}

/* Original SCUS_942.49 0x80032D5C, complete MIPS and pseudocode reviewed */
uint32 sub_80032D5C(uint32 vehicle)
{
    FUNCTION_MARKER(0x80032D5C, "SCUS_942.49");
    uint32 x = r_u32(vehicle + 1556);
    uint32 y = r_u32(vehicle + 1560);
    uint32 z = r_u32(vehicle + 1564);
    SVECTOR position = {0};
    position.vx = x;
    position.vy = y;
    position.vz = z;
    SVECTOR velocity = {0};
    uint32 color = 0x808080;
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 velocity_address = draft_local_address(&velocity, sizeof(velocity));
    uint32 color_address = draft_local_address(&color, sizeof(color));
    sub_80032C64(vehicle, velocity_address);
    uint32 geometry = r_u32(0x80089D14);
    uint32 finish = r_u32(0x80089D3C);
    position.vy -= 20;
    uint32 texture = r_u32(geometry + 496);
    uint32 start = r_u32(0x80089D38);
    sub_8004A294(9, position_address, color_address, 40, 0, 200, 15, vehicle, velocity_address, vehicle + 1536, texture, 1, start, finish, 0);
    uint32 resource = r_u32(vehicle + 4040);
    uint32 sound = r_u8(resource + 55);
    return sub_8004A294(22, sound, 5, vehicle, 940);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80051C04(void)
{
    FUNCTION_MARKER(0x80051C04, "SCUS_942.49");
    uint32 limit;
    if (r_u32(0x800D295C) == 1)
        limit = 4;
    else
    {
        if (r_s32(0x800D28BC) >= 2)
            w_u32(0x800D28BC, 1);
        limit = 2 - r_u32(0x800D28BC);
    }
    if ((sint32)limit <= 0)
        limit = 1;
    if ((sint32)limit < r_s32(0x800D28B8))
        w_u32(0x800D28B8, limit);
    sint32 available = 0;
    while (available < 4)
    {
        if (r_u32(0x800D1D14 + 24 * available))
            break;
        ++available;
    }
    if (r_s32(0x800D28B8) >= available + 1)
        w_u32(0x800D28B8, available ? available : 1);
    if (r_u32(0x800D295C) != 1)
        return 1;
    uint32 players = r_u32(0x800D28B8);
    uint32 others = r_u32(0x800D28BC);
    uint32 result = (sint32)(players + others) < 2;
    if (!result)
        w_u32(0x800D28C4, 0);
    return result;
}

/* Unverified draft; TODO items require later review */
static uint32 player_message(sint32 player, uint32 format, uint32 arguments, va_list *native_arguments)
{
    uint32 record;
    uint32 count;
    uint32 capacity;
    if (player >= 4)
        return 0;
    if (player >= r_s32(0x800D2E88))
        return 0x800D0000;
    record = 0x800D23E8 + (uint32)player * 200;
    count = r_u32(record);
    capacity = r_u32(0x80089DFC);
    if (count == capacity)
    {
        sub_800415A8(player);
        w_u32(record + 4, 60);
    }
    else if (!count)
        w_u32(record + 4, 60);
    count = r_u32(record);
    if (native_arguments != NULL)
        format_native(record + 8 + (count << 6), format, native_arguments, 0, 0);
    else
        sub_80049710(record + 8 + (count << 6), format, arguments);
    count = r_u32(record) + 1;
    w_u32(record, count);
    return count;
}

uint32 sub_800416A0(sint32 player, uint32 format, uint32 arguments)
{
    FUNCTION_MARKER(0x800416A0, "SCUS_942.49");
    return player_message(player, format, arguments, NULL);
}

uint32 player_message_native(sint32 player, uint32 format, va_list *arguments)
{
    return player_message(player, format, 0, arguments);
}

/* Unverified draft; TODO items require later review */
uint32 sub_8002F1C0(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view_matrix)
{
    FUNCTION_MARKER(0x8002F1C0, "SCUS_942.49");
    if (r_u8(object + 321) == 1)
        sub_8002E2D4(object, ordering_table, cursor, end);
    uint32 result = r_u16(object + 110);
    if (result)
        return result;
    sub_8005B8D4();
    uint32 matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B614(view_matrix, object + 116, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 geometry = r_u32(0x80089D14);
    uint32 primitives = r_u32(geometry + 912);
    uint32 vertices = r_u32(geometry + 916);
    sub_80029660(geometry, primitives, vertices, 0, ordering_table, cursor, end);
    sub_8005B978();
    result = r_u8(object + 335);
    if (result)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004B500(uint32 vehicle, uint32 effect)
{
    FUNCTION_MARKER(0x8004B500, "SCUS_942.49");
    uint32 active = r_u32(vehicle + 0xFD4);
    w_u32(vehicle + 0xFD8, 1);
    if (active)
    {
        if (active == effect)
            return 0;
        w_u8(active + 8, 0);
        w_u8(active + 9, 0);
        sub_8001A7AC(vehicle);
        return 1;
    }

    EFFECT_DESCRIPTOR descriptor;

    sint32 x = r_s16(vehicle - 20);
    sint32 y = r_s16(vehicle - 18);
    sint32 z = r_s16(vehicle - 16);
    descriptor.kind = 6;
    descriptor.scale = 128;
    descriptor.lifetime = 20;
    descriptor.material = 3;
    descriptor.sound = 4;
    descriptor.flags = 0;
    descriptor.x = x;
    descriptor.radius = 120;
    descriptor.height = 120;
    descriptor.appearance = 0;
    descriptor.z = z;
    descriptor.y = y;
    uint32 parameters = DRAFT_LOCAL_ADDRESS(&descriptor, sizeof(descriptor));
    uint32 created = sub_8004A294(6, parameters);
    w_u32(vehicle + 0xFD4, created);
    return 1;
}

/* Original SCUS_942.49 0x8001B010, complete MIPS and pseudocode reviewed */
uint32 sub_8001B010(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001B010, "SCUS_942.49");
    uint32 remaining = r_u16(vehicle + 3430) - 1;
    w_u16(vehicle + 3430, remaining);
    if ((sint16)remaining >= 0)
        return 0;
    uint32 random = sub_80039FD4();
    uint32 jitter = random % 300 / 4;
    uint32 base_delay = r_u16(vehicle + 3428);
    w_u16(vehicle + 3430, base_delay + jitter);
    random = sub_80039FD4();
    uint32 route_length = random % 4 + 2;
    if (!sub_8001BF10(vehicle, route_length))
        return 0;
    sub_8001A8C4(vehicle, 0, 0);
    w_u8(vehicle + 3329, 5);
    return 0x8001CA04;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8003AEBC(void)
{
    FUNCTION_MARKER(0x8003AEBC, "SCUS_942.49");
    uint32 world = r_u32(0x80089C98);
    uint32 count = r_u16(world + 10288);
    if (!count)
        return world;
    uint32 index = r_u8(0x80089794);
    if (index >= count)
        w_u8(0x80089794, 0);
    index = r_u8(0x80089794);
    uint32 stream = r_u32(0x80089DA4);
    uint32 offset = r_u32(stream + (index << 2));
    uint32 animation = stream + offset;
    uint32 frame_address = 0x8008978C + index;
    sint32 frame = r_u8(frame_address);
    sint32 frame_count = r_s32(animation + 32);
    if (frame >= frame_count)
        w_u8(frame_address, 0);
    index = r_u8(0x80089794);
    frame = r_u8(0x8008978C + index);
    uint32 relative_pixels = r_u32(animation + 36 + (frame << 2));
    uint32 pixels = r_u32(0x80089DA8) + (relative_pixels & 0xFFFFFF);
    PSX_RECT *rectangle = (PSX_RECT *)psx_addr(animation + 20, sizeof(PSX_RECT));
    uint32 source_bytes = 1;
    if (rectangle->w > 0 && rectangle->h > 0)
        source_bytes = rectangle->w * rectangle->h * 2;
    LoadImagePSX(rectangle, (uint32 *)psx_addr(pixels, source_bytes));
    index = r_u8(0x80089794);
    frame_address = 0x8008978C + index;
    frame = r_u8(frame_address) + 1;
    w_u8(frame_address, frame);
    index = r_u8(0x80089794) + 1;
    w_u8(0x80089794, index);
    return index;
}

/* Install a vehicle pose and reset particle and wheel motion */
uint32 sub_80023EC0(uint32 vehicle, const MATRIX *matrix)
{
    FUNCTION_MARKER(0x80023EC0, "SCUS_942.49");
    uint32 words[4];
    uint32 block;
    uint32 index;
    for (block = 0; block < 2; ++block)
    {
        memcpy(words, (const uint8 *)matrix + block * 16, sizeof(words));
        for (index = 0; index < 4; ++index)
            w_u32(vehicle + 1536 + block * 16 + index * 4, words[index]);
    }
    sub_80023B38(vehicle);
    for (index = 0; index < 8; ++index)
    {
        uint32 particle = vehicle + 1592 + index * 112;
        sint16 x = r_s16(particle + 12);
        sint16 y = r_s16(particle + 14);
        sint16 z = r_s16(particle + 16);
        w_u16(particle + 4, x);
        w_u16(particle + 6, y);
        w_u16(particle + 8, z);
        w_u32(particle + 32, 0);
        w_u32(particle + 36, 0);
        w_u32(particle + 40, 0);
    }
    for (index = 0; index < 4; ++index)
    {
        uint32 wheel = vehicle + index * 80;
        w_u32(wheel + 96, 0);
        w_u32(wheel + 108, 0);
    }
    return 0;
}

/* Original SCUS_942.49 0x8001441C, complete MIPS and pseudocode reviewed */
uint32 sub_8001441C(uint32 pitch, uint32 yaw, uint32 matrix)
{
    FUNCTION_MARKER(0x8001441C, "SCUS_942.49");
    sint32 signed_pitch = pitch;
    sint32 pitch_sign = signed_pitch >> 31;
    if (pitch == 0x80000000)
        xport_mips_overflow_exception(0x8001442C);
    uint32 pitch_index = ((signed_pitch + pitch_sign) ^ pitch_sign) & 0xFFF;
    uint32 pitch_pair = r_u32(0x80081E38 + pitch_index * 4);
    sint32 signed_yaw = yaw;
    sint32 yaw_sign = signed_yaw >> 31;
    if (yaw == 0x80000000)
        xport_mips_overflow_exception(0x80014448);
    uint32 yaw_index = ((signed_yaw + yaw_sign) ^ yaw_sign) & 0xFFF;
    uint32 yaw_pair = r_u32(0x80081E38 + yaw_index * 4);
    sint32 pitch_cosine = (sint32)pitch_pair >> 16;
    sint32 pitch_sine = (sint16)pitch_pair;
    pitch_sine = (pitch_sine + pitch_sign) ^ pitch_sign;
    sint32 yaw_cosine = (sint32)yaw_pair >> 16;
    sint32 yaw_sine = (sint16)yaw_pair;
    xport_gte_write_data(8, yaw_cosine);
    xport_gte_write_data(9, pitch_sine);
    xport_gte_write_data(10, pitch_cosine);
    yaw_sine = (yaw_sine + yaw_sign) ^ yaw_sign;
    xport_gte_execute(0x198003D);
    uint32 negative_pitch_sine = -pitch_sine;
    uint32 pitch_word = (negative_pitch_sine << 16) | (uint16)pitch_cosine;
    uint32 first_sine = xport_gte_read_data(9);
    uint32 first_cosine = xport_gte_read_data(10);
    xport_gte_write_data(8, yaw_sine);
    xport_gte_write_data(9, pitch_sine);
    xport_gte_write_data(10, pitch_cosine);
    uint32 negative_yaw_sine = (uint16)(-yaw_sine);
    xport_gte_execute(0x198003D);
    w_u32(matrix + 8, pitch_word);
    w_u32(matrix + 12, negative_yaw_sine | (first_sine << 16));
    w_u16(matrix + 16, first_cosine);
    uint32 second_sine = xport_gte_read_data(9);
    uint32 second_cosine = xport_gte_read_data(10);
    w_u32(matrix, (uint16)yaw_cosine | (second_sine << 16));
    w_u32(matrix + 4, (uint16)second_cosine);
    return matrix;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80038B10(uint32 object)
{
    FUNCTION_MARKER(0x80038B10, "SCUS_942.49");
    uint32 kind = r_u8(object + 13);
    uint32 types = r_u32(0x80089C94);
    sint32 first_frame = r_s8(types + (kind << 5) + 20);
    sint32 frame = r_s8(object + 6);
    uint32 frame_offset = (uint32)(first_frame + frame) << 3;
    uint32 textures = r_u32(0x80089CB8);
    uint32 flipped = r_u8(object + 12);
    uint32 texture = textures + frame_offset;
    w_u16(object + 22, r_u16(texture + 2));
    w_u16(object + 26, r_u16(texture + 6));
    uint32 u = r_u8(texture + (flipped ? 4 : 0));
    w_u8(object + 28, u);
    w_u8(object + 20, u);
    textures = r_u32(0x80089CB8);
    u = r_u8(textures + frame_offset + (flipped ? 0 : 4));
    w_u8(object + 30, u);
    w_u8(object + 24, u);
    textures = r_u32(0x80089CB8);
    uint32 v = r_u8(textures + frame_offset + 1);
    w_u8(object + 25, v);
    w_u8(object + 21, v);
    textures = r_u32(0x80089CB8);
    v = r_u8(textures + frame_offset + 5);
    w_u8(object + 31, v);
    w_u8(object + 29, v);
    return v;
}

/* Original SCUS_942.49 0x8002F938, complete MIPS and pseudocode reviewed */
uint32 sub_8002F938(uint32 object)
{
    FUNCTION_MARKER(0x8002F938, "SCUS_942.49");
    SVECTOR position = {0};
    position.vx = r_s16(object - 20);
    position.vy = r_s16(object - 18);
    position.vz = r_s16(object - 16);
    uint32 color = 0x400000;
    uint32 start = r_u32(0x80089D68);
    uint32 finish = r_u32(0x80089D6C);
    position.vy -= 100;
    uint32 owner = r_u32(object + 48);
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 color_address = draft_local_address(&color, sizeof(color));
    sub_8004A294(9, position_address, color_address, 48, 1024, 384, 15, owner, 0, 0, 0, 1, start, finish, 1);
    position.vy -= 100;
    return sub_8002F2A8(position_address);
}

/* Original SCUS_942.49 0x8002F584, complete MIPS and pseudocode reviewed */
uint32 sub_8002F584(uint32 effect, const uint32 *parameters)
{
    FUNCTION_MARKER(0x8002F584, "SCUS_942.49");
    uint32 mode = parameters[0];
    uint32 owner = parameters[1];
    const sint16 *position = (const sint16 *)psx_addr(parameters[2], 6);
    w_u16(effect + 32, mode);
    w_u32(effect + 36, owner);
    w_u32(effect + 4, 0);
    w_u32(effect + 12, 0);
    w_u32(effect, 4096);
    w_u32(effect + 8, 4096);
    w_u16(effect + 16, 4096);
    w_u32(effect + 20, position[0]);
    sint32 x = position[0];
    sint32 y = position[1];
    sint32 z = position[2];
    uint32 height = sub_80013420(x, y, z);
    w_u32(effect + 24, height);
    z = position[2];
    uint32 stored_x = r_u32(effect + 20);
    uint32 stored_y = r_u32(effect + 24);
    w_u16(effect - 20, stored_x);
    w_u32(effect + 28, z);
    w_u16(effect - 18, stored_y);
    w_u16(effect - 16, z);
    w_u32(effect - 24, 28);
    sub_8004A294(22, 20, 13, effect, 870, 0x3FFF);
    return 1;
}

/* Original SCUS_942.49 0x80030348, complete MIPS and pseudocode reviewed */
uint32 sub_80030348(uint32 object)
{
    FUNCTION_MARKER(0x80030348, "SCUS_942.49");
    if (!sub_80030410(object))
        return sub_8004A570(object);
    uint32 age = r_u32(object + 68);
    sint32 lifetime = r_s32(object + 60);
    if ((sint32)age >= lifetime)
        return sub_8004A570(object);
    w_u32(object + 68, age + 1);
    uint32 frame = r_u32(object + 72);
    uint32 animation = r_u32(object + 76);
    frame += 1;
    w_u32(object + 72, frame);
    sint32 frame_count = r_s16(animation);
    if ((sint32)frame >= frame_count)
        w_u32(object + 72, 0);
    frame = r_u32(object + 72);
    animation = r_u32(object + 76);
    uint32 model = r_u32(animation + (frame << 2) + 8);
    uint32 owner = r_u32(object + 56);
    return sub_8004A294(29, owner, model, object + 24, object + 8, object + 16, 100, 40, 15);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80048FF0(uint32 sprite, uint32 font, uint32 character)
{
    FUNCTION_MARKER(0x80048FF0, "SCUS_942.49");
    uint32 glyph, right, left, bottom, top, base, spacing;
    character &= 0xFF;
    if (character == 32)
        return 0 - r_u8(font + 18);
    character = sub_800564E4(character) & 0xFF;
    glyph = font + ((character - 32) << 2);
    right = r_u8(glyph + 23);
    left = r_u8(glyph + 21);
    w_u16(sprite + 16, right - left + 1);
    bottom = r_u8(glyph + 24);
    top = r_u8(glyph + 22);
    w_u16(sprite + 18, bottom - top + 1);
    left = r_u8(glyph + 21);
    base = r_u8(font);
    w_u8(sprite + 12, left + base);
    top = r_u8(glyph + 22);
    base = r_u8(font + 1);
    w_u8(sprite + 13, top + base);
    right = r_u8(glyph + 23);
    left = r_u8(glyph + 21);
    spacing = r_u8(font + 19);
    return right - left + spacing;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80049130(uint32 font, uint32 text)
{
    FUNCTION_MARKER(0x80049130, "SCUS_942.49");
    uint32 width = 0;
    for (;;)
    {
        const uint8 *character_data = (const uint8 *)psx_addr(text, 1);
        if (*character_data == 0)
            break;
        if (r_u32(font + 8) == 0)
            width += r_u8(font + 13);
        else if (*character_data == 32)
            width += r_u8(font + 18);
        else
        {
            uint32 character = *character_data;
            uint32 glyph, right, left, spacing;
            character = sub_800564E4(character) & 0xFF;
            glyph = font + ((character - 32) << 2);
            right = r_u8(glyph + 23);
            left = r_u8(glyph + 21);
            spacing = r_u8(font + 19);
            width += right - left + spacing;
        }
        ++text;
    }
    return width;
}

/* Unverified draft; TODO items require later review */
/* Original SCUS_942.49 0x8002E560, complete MIPS and pseudocode reviewed */
uint32 sub_8002E560(uint32 object, uint32 target)
{
    FUNCTION_MARKER(0x8002E560, "SCUS_942.49");
    uint32 kind = r_u8(object + 326);
    uint32 size = r_u16(0x8008A7D8 + kind * 2);
    sub_800276AC(object + 8, 0, size, 0, 0, 0xFFFFFFFF);
    sint16 direction[3];
    direction[0] = r_s16(object + 120);
    direction[1] = r_s16(object + 126);
    direction[2] = r_s16(object + 132);
    uint32 impulse[3];

    uint32 force = r_u16(object + 114);
    sub_80013F78(impulse, force, direction);
    kind = r_u8(object + 326);
    uint32 vertical = r_u32(0x8008A850 + kind * 4);
    impulse[1] -= vertical << 12;
    return sub_80033D4C(target, impulse);
}

uint32 sub_80012B64(void)
{
    FUNCTION_MARKER(0x80012B64, "SCUS_942.49");
    uint32 result = r_u32(r_u32(0x80089C98) + 10280);
    uint32 index = 0;
    if (result)
    {
        uint32 offset = 0;
        do
        {
            uint32 object = r_u32(0x80089CA4) + offset;
            uint8 selected = r_u8(object + 1);
            w_u16(object + 4, 0);
            w_u8(object + 2, 0);
            w_u32(object + 296, 0);
            if (selected)
            {
                sub_80012A20(object, selected, 0);
                sub_80012AC8(object, 0);
                w_u8(object + 1, 0);
                sub_80012A20(object, 0, 1);
                sub_80012AC8(object, 1);
            }
            uint32 count = r_u32(r_u32(0x80089C98) + 10280);
            ++index;
            result = index < count;
            offset += 316;
        } while (result);
    }
    return result;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80035E98(uint32 object, const SVECTOR *position)
{
    FUNCTION_MARKER(0x80035E98u, "SCUS_942.49");
    sint32 angle = r_s16(object + 12u);
    uint32 angle_word = r_u16(object + 12u);
    if (angle != 0)
    {
        uint32 sum = angle_word + r_u8(object + 11u);
        sint16 narrowed = (sint16)sum;
        uint32 result = narrowed < 4097;
        w_u16(object + 12u, sum);
        if (narrowed >= 4097)
        {
            result = sum - 4096u;
            w_u16(object + 12u, result);
        }
        return result;
    }
    uint32 viewer = r_u32(0x80089828u);
    uint32 camera = 0x800D1DC0u + 108u * viewer;
    sint32 x = position->vx;
    uint32 camera_x = r_u32(camera + 48u);
    sint32 z = position->vz;
    uint32 camera_z = r_u32(camera + 56u);
    uint32 dx = (uint32)x - camera_x;
    uint32 dz = (uint32)z - camera_z;
    uint32 absolute_x = (sint32)dx < 0 ? 0u - dx : dx;
    uint32 absolute_z = (sint32)dz < 0 ? 0u - dz : dz;
    uint32 difference = absolute_x - absolute_z;
    uint32 selected = difference & (uint32)((sint32)difference >> 31);
    uint32 larger = absolute_x - selected;
    uint32 smaller = selected + absolute_z;
    sint32 half = (sint32)smaller / 2;
    w_u16(object + 12u, larger + (uint32)half);
    return (uint32)half;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80041BE0(void)
{
    FUNCTION_MARKER(0x80041BE0, "SCUS_942.49");
    uint32 paused = r_u32(0x800D2F14);
    uint32 phase;
    sint32 player_count;
    uint32 player = 0;
    uint32 record = 0x800D23E8;
    if (paused)
        return paused;
    phase = r_u32(0x80089DF8);
    player_count = r_s32(0x800D2E88);
    phase = (phase + 68) & 0xFFF;
    w_u32(0x80089DF8, phase);
    if (player_count <= 0)
        return phase;
    do
    {
        if (r_u32(record))
        {
            uint32 remaining = r_u32(record + 4) - 1;
            w_u32(record + 4, remaining);
            if ((sint32)remaining <= 0)
            {
                sub_800415A8(player);
                w_u32(record + 4, 60);
            }
        }
        player_count = r_s32(0x800D2E88);
        ++player;
        record += 200;
    } while ((sint32)player < player_count);
    return 0;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8002F880(uint32 vehicle)
{
    FUNCTION_MARKER(0x8002F880, "SCUS_942.49");
    uint32 effect = r_u32(vehicle + 4208);
    if (effect)
    {
        sub_8004A570(effect);
        w_u32(vehicle + 4208, 0);
    }
    else
    {
        sint16 position[4];
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            sint32 first = r_s16(vehicle + 2164 + axis * 2);
            sint32 second = r_s16(vehicle + 2052 + axis * 2);
            position[axis] = (first + second) / 2;
        }
        sint32 kind = r_s16(vehicle + 4202);
        sint32 parameter = r_s16(vehicle + 4204);
        uint32 position_address = DRAFT_LOCAL_ADDRESS(position, sizeof(position));
        /* slot 5 supplies mode, owner and position to constructor 10 */
        effect = sub_8004A294(kind, (uint32)parameter, vehicle, position_address);
        w_u32(vehicle + 4208, effect);
    }
    return r_u32(vehicle + 4208);
}

/* Original SCUS_942.49 0x80032B74, complete MIPS and pseudocode reviewed */
uint32 sub_80032B74(uint32 vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80032B74, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 target = sub_8002E964(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    sub_8004A294(8, 15, 18, vehicle, target, position_address, matrix_address, mode);
    uint32 resource = r_u32(vehicle + 4040);
    uint32 sound = r_u8(resource + 55);
    return sub_8004A294(22, sound, 5, vehicle, 1200);
}

/* Original SCUS_942.49 0x800163A0, complete MIPS and pseudocode reviewed */
uint32 sub_800163A0(uint32 model, uint32 node, uint32 origin, const sint16 *delta, uint32 output)
{
    FUNCTION_MARKER(0x800163A0, "SCUS_942.49");
    uint32 query[7];
    query[0] = model;
    uint32 upper = r_u32((origin + 3) & ~3);
    uint32 lower = r_u32(origin & ~3);
    uint32 shift = (origin & 3) * 8;
    query[1] = shift ? (upper << (32 - shift)) | (lower >> shift) : lower;
    uint32 start_x = r_u16(origin);
    uint32 delta_x_bits = (uint16)delta[0];
    uint32 end_x = (uint16)(start_x + delta_x_bits);
    uint32 start_y = r_u16(origin + 2);
    uint32 delta_y_bits = (uint16)delta[1];
    uint32 end_y = (uint16)(start_y + delta_y_bits);
    query[2] = end_x | (end_y << 16);
    sint32 delta_x = delta[0];
    query[3] = delta_x;
    sint32 delta_y = delta[1];
    query[5] = output;
    query[4] = delta_y;
    query[6] = (delta_y < 0 ? 2 : 0) | (delta_x >= 0 ? 1 : 0);
    return sub_80016458(node, 999, query);
}

/* Unverified draft; TODO items require later review */
uint32 sub_8003EFF0(uint32 camera)
{
    FUNCTION_MARKER(0x8003EFF0, "SCUS_942.49");
    VECTOR negative_position;
    VECTOR translation;
    sint32 x = r_s16(camera);
    sint32 z = r_s16(camera + 4);
    sint32 y;
    uint32 position_x;
    uint32 position_y;
    uint32 position_z;
    w_u16(camera + 60, x);
    y = r_s16(camera + 2);
    w_u16(camera + 64, z);
    w_u16(camera + 62, y);
    x = r_s16(camera + 8);
    y = r_s16(camera + 10);
    z = r_s16(camera + 12);
    w_u16(camera + 66, x);
    w_u16(camera + 68, y);
    w_u16(camera + 70, z);
    x = r_s16(camera + 16);
    y = r_s16(camera + 18);
    z = r_s16(camera + 20);
    w_u16(camera + 72, x);
    w_u16(camera + 74, y);
    w_u16(camera + 76, z);
    position_x = r_u32(camera + 48);
    position_y = r_u32(camera + 52);
    position_z = r_u32(camera + 56);
    negative_position.vx = 0 - position_x;
    negative_position.vy = 0 - position_y;
    negative_position.vz = 0 - position_z;
    negative_position.pad = 0;
    ApplyMatrixLV((MATRIX *)psx_addr(camera + 60, sizeof(MATRIX)), &negative_position, &translation);
    w_u32(camera + 80, translation.vx);
    w_u32(camera + 84, translation.vy);
    w_u32(camera + 88, translation.vz);
    return camera + 80;
}

/* Original SCUS_942.49 0x800148DC, complete MIPS and pseudocode reviewed */
uint32 sub_800148DC(uint32 *output, const uint16 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x800148DC, "SCUS_942.49");
    sint32 components[3];
    uint32 previous[3];
    components[0] = (sint16)input[0];
    components[1] = (sint16)input[1];
    components[2] = (sint16)input[2];
    previous[0] = output[0];
    previous[1] = output[1];
    previous[2] = output[2];
    uint32 high_shift = 32 - shift;
    uint32 low_shift = (shift - 1) & 31;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> low_shift;
        uint32 high = (uint32)(product >> 32) << (high_shift & 31);
        uint32 rounded = ((low >> 1) | high) + (low & 1);
        output[(index * 4) / 4] = previous[index] + rounded;
    }
    return high_shift;
}

uint32 sub_80053E90(uint32 context, uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x80053E90u, "SCUS_942.49");
    return sub_80053C40(context, x, y, r_u32(0x80089BECu));
}

void sub_8002BD84(uint32 object)
{
    FUNCTION_MARKER(0x8002BD84u, "SCUS_942.49");
    if (DRAFT_U8(object + 1u) == 1u)
    {
        uint32 previous = DRAFT_U16(object + 4u);
        DRAFT_U16(object + 4u) = previous + 1u;
        uint32 delay = DRAFT_U16(object + 8u);
        if (previous >= delay && delay != 255u)
        {
            DRAFT_U8(object + 1u) = 2u;
            DRAFT_U16(object + 4u) = 0u;
        }
    }
    else
    {
        DRAFT_U16(object + 6u) = (DRAFT_U16(object + 6u) + 200u) & 0xFFFu;
    }
}

/* Original SCUS_942.49 0x8002BCE4, complete MIPS and pseudocode reviewed */
uint32 sub_8002BCE4(uint32 object)
{
    FUNCTION_MARKER(0x8002BCE4, "SCUS_942.49");
    uint32 index = r_u32(r_u32(object + 48) + 16);
    uint32 result = index << 2;
    if ((sint32)index >= 0)
    {
        result = r_u32(0x80089CA4) + index * 316;
        uint32 buffer = r_u32(result + 296);
        if (buffer)
        {
            sub_8004A0F8(buffer);
            index = r_u32(r_u32(object + 48) + 16);
            result = r_u32(0x80089CA4) + index * 316;
            w_u32(result + 296, 0);
        }
    }
    return result;
}
