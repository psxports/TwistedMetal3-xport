#include "game_draft_signatures.h"

uint32 sub_800312F0(uint32 object, const uint32 *parameters)
{
    FUNCTION_MARKER(0x800312F0, "SCUS_942.49");
    const sint16 *position = (const sint16 *)psx_addr(parameters[0], 6);
    sint32 x = position[0];
    sint32 y = position[1];
    sint32 z = position[2];
    w_u16(object + 40, x);
    w_u16(object + 42, y);
    w_u16(object + 44, z);
    x = position[0];
    y = position[1];
    z = position[2];
    w_u16(object + 32, x);
    w_u16(object + 34, y);
    w_u16(object + 36, z);
    const sint16 *velocity = (const sint16 *)psx_addr(parameters[1], 6);
    x = velocity[0];
    y = velocity[1];
    z = velocity[2];
    w_u16(object + 48, x);
    uint32 resource = r_u32(0x80089CF0);
    w_u16(object + 50, y);
    w_u16(object + 52, z);
    w_u16(object + 46, 800);
    w_u32(object - 24, 100);
    w_u32(object + 56, 0);
    w_u16(object + 62, 0);
    w_u16(object + 60, 0);
    w_u32(object + 64, resource + 312);
    return 1;
}

/* Unverified drafts, pending guest buffers and original ABI integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_8007F2A0 DRAFT_U32(0x8007F2A0u)
#define dword_80089898 DRAFT_U32(0x80089898u)
#define dword_80089894 DRAFT_U32(0x80089894u)
#define dword_800896A0 DRAFT_U32(0x800896A0u)
#define dword_80089EF8 DRAFT_U32(0x80089EF8u)
#define dword_80089F00 DRAFT_U32(0x80089F00u)
#define dword_80089F10 DRAFT_U32(0x80089F10u)
#define dword_800896A4 DRAFT_U32(0x800896A4u)
#define dword_80089760 DRAFT_U32(0x80089760u)
#define dword_80089764 DRAFT_U32(0x80089764u)
#define dword_80089D14 DRAFT_U32(0x80089D14u)
#define dword_8008989C DRAFT_U32(0x8008989Cu)
#define dword_80089C94 DRAFT_U32(0x80089C94u)
#define dword_80089DAC DRAFT_U32(0x80089DACu)
#define dword_80089CF0 DRAFT_U32(0x80089CF0u)
#define dword_8008982C DRAFT_U32(0x8008982Cu)
#define dword_80089CB8 DRAFT_U32(0x80089CB8u)
#define dword_80089890 DRAFT_U32(0x80089890u)
#define dword_8007EA0C DRAFT_U32(0x8007EA0Cu)

/* Original SCUS_942.49 0x800288AC, complete MIPS and pseudocode reviewed */
uint32 sub_800288AC(uint32 links, const sint16 *position, uint32 owner)
{
    FUNCTION_MARKER(0x800288AC, "SCUS_942.49");
    sint16 point[3];
    uint32 lifetime = 2949;
    uint32 point_address = draft_local_address(point, sizeof(point));
    uint32 lifetime_address = draft_local_address(&lifetime, sizeof(lifetime));
    uint32 success = 1;
    w_u32(links, 0);
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 x = (uint16)position[0];
        if (index < 2)
            x += 1024;
        else
            x -= 1024;
        point[0] = x;
        point[1] = (uint16)position[1];
        uint32 z = (uint16)position[2];
        if (index == 0 || index == 3)
            z += 1024;
        else
            z -= 1024;
        point[2] = z;
        uint32 child = sub_8004A294(16, point_address, lifetime_address, owner);
        w_u32(links + 4 + (index << 2), child);
        if (!child)
            success = 0;
    }
    if (!success)
    {
        for (uint32 index = 0; index < 4; ++index)
        {
            uint32 child = r_u32(links + 4 + (index << 2));
            if (child)
                sub_8004A570(child);
        }
    }
    return success;
}

/* Original SCUS_942.49 0x80031A10, complete MIPS and pseudocode reviewed */
uint32 sub_80031A10(uint32 object)
{
    FUNCTION_MARKER(0x80031A10, "SCUS_942.49");
    SVECTOR normal = {0};
    normal.vx = r_s16(object + 120);
    normal.vy = r_s16(object + 126);
    normal.vz = r_s16(object + 132);
    uint32 velocity[3];
    velocity[0] = r_s16(object + 16);
    velocity[1] = r_s16(object + 18);
    velocity[2] = r_s16(object + 20);

    sint32 projection = sub_80013A90(velocity, (const uint16 *)&normal.vx);
    sub_80013FB4(velocity, projection / 8, &normal.vx);
    SVECTOR emission = {0};
    uint32 emission_address = draft_local_address(&emission, sizeof(emission));
    uint32 angle = 682;
    for (uint32 index = 0; index < 6; ++index)
    {
        uint32 cosine = sub_8005AFF4(angle);
        uint32 x = (sint32)(cosine * 768 + 2048) >> 12;
        uint32 sine = sub_8005AF24(angle);
        uint32 z = (sint32)(sine * 768 + 2048) >> 12;
        angle += 682;
        emission.vx = x + velocity[0];
        emission.vz = z + velocity[2];
        emission.vy = velocity[1] - 1536;
        sub_8004A294(17, object + 8, emission_address);
    }
    uint32 owner = r_u32(object + 160);
    uint32 result = sub_800470DC(owner);
    if (result)
        return sub_80033E94(owner, r_u8(object + 327));
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_8004A294(uint32 kind, ...)
{
    FUNCTION_MARKER(0x8004A294, "SCUS_942.49");
    uint32 row = 0x8007F2A0 + 20 * kind;
    uint32 size = r_u32(row);
    uint32 header = sub_8004A000(size + 48);
    if (!header)
        return 0;

    w_u32(header + 12, 0);
    w_u32(header + 16, 0);
    w_u32(header + 20, 0);
    w_u32(header, kind);
    uint32 update = r_u32(row + 8);
    w_u32(header + 40, update);
    uint32 render = r_u32(row + 12);
    w_u32(header + 24, 0xFFFFFFFF);
    w_u16(header + 28, 0);
    w_u32(header + 44, render);
    w_u16(header + 30, 0);
    w_u16(header + 32, 0);
    w_u32(header + 36, 0);
    for (uint32 index = 0; index < 31; ++index)
    {
        if (sub_8004A248(r_u32(header), index))
        {
            w_u32(header + 36, 1);
            break;
        }
    }

    uint32 constructor = r_u32(row + 4);
    if (constructor)
    {
        va_list payload;
        uint32 initialized;
        va_start(payload, kind);
        uint32 word_count = 0;
        switch (constructor)
        {
            case 0x80028C74:
            case 0x80035D74:
            case 0x8002B914:
            case 0x8002C2B4:
            case 0x800354BC:
            case 0x80034CF4:
                word_count = 1;
                break;
            case 0x800293BC:
            case 0x8002F584:
            case 0x8003431C:
            case 0x800302CC:
            case 0x800392C8:
            case 0x80027B74:
            case 0x80038C00:
            case 0x8003992C:
            case 0x8002886C:
                word_count = 3;
                break;
            case 0x800384BC:
            case 0x80026E28:
            case 0x80036BBC:
                word_count = 4;
                break;
            case 0x8002F9F8:
            case 0x800312F0:
                word_count = 2;
                break;
            case 0x80034560:
            case 0x80036374:
                word_count = 6;
                break;
            case 0x800277CC:
            case 0x800379E0:
            case 0x8002D624:
            case 0x80028F40:
                word_count = 7;
                break;
            case 0x8002FE44:
                word_count = 8;
                break;
            case 0x80027FE0:
                word_count = 14;
                break;
        }
        if (constructor == 0x80017C30)
        {
            uint32 words[4];
            for (uint32 index = 0; index < 4; ++index)
                words[index] = va_arg(payload, uint32);
            const sint16 *position = va_arg(payload, const sint16 *);
            const sint16 *heading = va_arg(payload, const sint16 *);
            initialized = sub_80017C30(header + 48, words, position, heading);
        }
        else if (constructor == 0x800387BC)
            initialized = sub_800387BC(header + 48, 0, &payload);
        else if (constructor == 0x8003614C)
        {
            uint32 delay = va_arg(payload, uint32);
            uint32 callback = va_arg(payload, uint32);
            uint32 count = va_arg(payload, uint32);
            uint32 extra = (sint32)count > 0 ? count : 0;
            if (extra > 0x3FFFFFFC)
                draft_unimplemented("Timer arguments exceed the 32-bit buffer span");
            uint32 bytes = (extra + 3) * sizeof(uint32);
            uint32 *words = malloc(bytes);
            if (!words)
                draft_unimplemented("Timer argument buffer allocation");
            words[0] = delay;
            words[1] = callback;
            words[2] = count;
            for (uint32 index = 0; index < extra; ++index)
                words[index + 3] = va_arg(payload, uint32);
            initialized = draft_indirect(constructor, 2, header + 48, (const uint32 *)words);
            free(words);
        }
        else if (word_count)
        {
            uint32 words[14];
            for (uint32 index = 0; index < word_count; ++index)
                words[index] = va_arg(payload, uint32);
            initialized = draft_indirect(constructor, 2, header + 48, (const uint32 *)words);
        }
        else
        {
            draft_unimplemented("Unreviewed object constructor argument format");
        }
        va_end(payload);
        if (!initialized)
        {
            sub_8004A0F8(header);
            return 0;
        }
    }
    sub_8004A1CC(header, kind == 22 ? 0x80089898 : 0x80089894);
    return header + 48;
}

/* Original SCUS_942.49 0x80028354, complete MIPS and pseudocode reviewed */
void sub_80028354(uint32 effect)
{
    FUNCTION_MARKER(0x80028354, "SCUS_942.49");
    sint32 lifetime = r_s32(effect + 136);
    uint32 color = r_u32(effect + 268);
    uint32 fade = r_u32(effect + 132);
    uint32 age_word = r_u16(effect + 128) + 1;
    w_u16(effect + 128, age_word);
    sint16 age = age_word;
    w_u32(effect + 268, color - fade);
    uint32 radius = r_u16(effect + 130);
    uint32 step;
    if (age < lifetime / 4)
        step = r_u16(effect + 144);
    else
        step = r_u16(effect + 146);
    w_u16(effect + 130, radius + step);
    sint32 signed_radius = r_s16(effect + 130);
    sint32 velocity_x = r_s16(effect + 252);
    sint32 velocity_y = r_s16(effect + 254);
    uint32 y = r_u32(effect + 300);
    w_u32(effect - 24, signed_radius);
    uint32 x = r_u32(effect + 296);
    w_u32(effect + 300, y + velocity_y);
    sint32 velocity_z = r_s16(effect + 256);
    w_u32(effect + 296, x + velocity_x);
    uint32 z = r_u32(effect + 304);
    x = r_u32(effect + 296);
    uint32 next_z = z + velocity_z;
    y = r_u32(effect + 300);
    w_u16(effect - 20, x);
    w_u32(effect + 304, next_z);
    w_u16(effect - 16, next_z);
    w_u16(effect - 18, y);
    sint32 current_age = r_s16(effect + 128);
    lifetime = r_s32(effect + 136);
    if (lifetime < current_age)
    {
        sub_80028A3C(effect + 228);
        sub_8004A570(effect);
        return;
    }
    if (r_s16(effect + 258))
    {
        sint16 point[3];
        sint32 point_y = r_s16(effect - 18);
        point[0] = r_s16(effect - 20);
        point[1] = point_y;
        point[2] = next_z;
        sub_80028A3C(effect + 228);
        uint32 result = sub_800288AC(effect + 228, point, effect);
        if (!result)
            sub_8004A570(effect);
        return;
    }
    sub_80028B0C(effect + 228);
}

/* Original SCUS_942.49 0x80017A48, complete MIPS and pseudocode reviewed */
uint32 sub_80017A48(uint32 object)
{
    FUNCTION_MARKER(0x80017A48, "SCUS_942.49");
    if (!r_u32(0x800896A0))
        return 0;
    sint32 selected = -1;
    sint32 minimum = 999999;
    sint32 index = r_u16(0x80089EFA) - 1;
    if (index >= 0)
    {
        uint32 offset = index * 28;
        do
        {
            uint32 point = r_u32(0x80089F00) + offset;
            uint32 model_id = r_u8(point + 10);
            uint32 model = 0x8008A010 + model_id * 40;
            sint32 upper = r_s16(model + 16);
            sint32 height = r_s32(object + 36);
            if (height < upper)
            {
                sint32 lower = r_s16(model + 18);
                if (height >= lower)
                {
                    uint32 point_x = r_s16(point);
                    uint32 object_x = r_u32(object + 32);
                    uint32 delta_x = point_x - object_x;
                    uint32 point_z = r_s16(point + 2);
                    uint32 object_z = r_u32(object + 40);
                    uint32 delta_z = point_z - object_z;
                    sint32 distance = sub_8005B124(delta_x * delta_x + delta_z * delta_z);
                    if (distance < minimum)
                    {
                        minimum = distance;
                        selected = index;
                    }
                }
            }
            --index;
            offset -= 28;
        } while (index >= 0);
    }
    if (selected < 0)
        return 0x80090000;
    uint32 count = r_u32(0x800896A8);
    uint32 entry = 0x80089F10 + (count << 3);
    w_u16(entry + 4, selected);
    w_u32(entry, object);
    w_u32(0x800896A8, count + 1);
    return 0x80089F10;
}

/* Original SCUS_942.49 0x80030CD8, complete MIPS and IDA pseudocode reviewed */
uint32 sub_80030CD8(uint32 object, uint32 mode)
{
    FUNCTION_MARKER(0x80030CD8, "SCUS_942.49");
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
    SVECTOR position = {0};
    position.vx = r_s16(object + 8);
    position.vy = r_s16(object + 10);
    position.vz = r_s16(object + 12);
    uint32 color = 0x202020;
    uint32 axis_address = draft_local_address(&axis, sizeof(axis));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    sub_800274E0(object + 8, 0, 160, 8, 3, 768, mode, axis_address, 0xFFFFFFFF);
    axis.vx = 0;
    axis.vy = 0;
    axis.vz = 0;
    sub_800276AC(position_address, 1, 768, mode, axis_address, 0xFFFFFFFF);
    uint32 start = r_u32(0x80089D48);
    uint32 finish = r_u32(0x80089D4C);
    position.vy -= 96;
    uint32 owner = r_u32(object + 160);
    uint32 color_address = draft_local_address(&color, sizeof(color));
    return sub_8004A294(9, position_address, color_address, 32, 1024, 384, 15, owner, 0, 0, 0, 1, start, finish, 1);
}

/* Original SCUS_942.49 0x80046944, complete MIPS and pseudocode reviewed */
uint32 sub_80046944(uint32 vehicle)
{
    FUNCTION_MARKER(0x80046944, "SCUS_942.49");
    uint32 count = r_u32(0x800D340C);
    w_u32(0x800D3418 + (count << 2), vehicle);
    count = r_u32(0x800D340C);
    sint32 threshold = r_s32(0x800D2E90);
    w_u32(0x800D340C, count + 1);
    sint32 actor_id = r_s32(vehicle + 3920);
    if (actor_id < threshold)
    {
        uint32 classified = r_u32(0x800D3414);
        w_u32(0x800D3414, classified + 1);
    }
    else
    {
        uint32 classified = r_u32(0x800D3410);
        w_u32(0x800D3410, classified + 1);
    }
    uint32 player = r_u32(vehicle + 3924);
    sint32 player_count = r_s32(0x800D2E88);
    if ((sint32)player >= player_count)
        return 0;
    uint32 mode = r_u32(0x800D2F20);
    uint32 camera = 0x800D1DC0 + player * 108;
    if (mode == 2)
    {
        w_u32(camera + 104, 0);
        w_u32(camera + 48, 0);
        w_u32(camera + 52, 0);
        w_u32(camera + 56, 0);
    }
    else
    {
        w_u32(camera + 96, 1);
        w_u32(camera + 104, vehicle);
        uint32 x = r_u32(vehicle + 1580);
        uint32 y = r_u32(vehicle + 1584);
        uint32 z = r_u32(vehicle + 1588);
        w_u32(camera + 48, x);
        w_u32(camera + 52, y);
        w_u32(camera + 56, z);
    }
    uint32 x = r_u32(camera + 48);
    uint32 y = r_u32(camera + 52);
    uint32 z = r_u32(camera + 56);
    w_u32(camera + 36, x);
    w_u32(camera + 40, y);
    w_u32(camera + 44, z);
    return camera + 36;
}

/* Unverified decompiler-derived draft */
uint32 sub_8003163C(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    uint32 matrix_words[8];
    SVECTOR vertices[4] = {{-70, 0, -400, 0}, {70, 0, -400, 0}, {-70, 0, 0, 0}, {70, 0, 0, 0}};
    uint32 geometry, billboard_texture, texture_table, texture, matrix, result;
    uint16 frame;
    sint16 width, height;
    FUNCTION_MARKER(0x8003163C, "SCUS_942.49");
    geometry = r_u32(0x80089D14);
    width = r_s16(geometry + 74);
    height = r_s16(geometry + 76);
    billboard_texture = r_u32(geometry + 80);
    sub_8002A190(object + 40, width, height, 0x80808080, billboard_texture, ordering_table, cursor, 1, end);
    sub_8005B8D4();
    matrix = DRAFT_LOCAL_ADDRESS(matrix_words, sizeof(matrix_words));
    sub_8005B614(view, object, matrix);
    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    frame = r_u16(object + 60);
    texture_table = r_u32(object + 64);
    texture = r_u32(texture_table + 4 * frame + 8);
    result = sub_8002A72C(vertices, 0x808080, texture, ordering_table, cursor, 1, end, 64);
    sub_8005B978();
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_80040C04(sint32 distance, uint16 scale, sint32 lateral, sint32 forward, sint16 *left_output, sint16 *right_output)
{
    FUNCTION_MARKER(0x80040C04, "SCUS_942.49");
    uint32 attenuation;
    uint32 gain;
    uint32 magnitude;
    uint32 product;
    sint32 pan;
    sint32 left;
    sint32 right;
    if (distance < 1024)
        attenuation = (uint32)distance << 3;
    else
    {
        uint32 excess = (uint32)distance - 1023;
        attenuation = excess + excess / 2 + 8184;
    }
    if ((sint32)attenuation >= 24576)
        attenuation = 24575;
    gain = 24575 - attenuation;
    if (scale)
    {
        product = gain * scale;
        gain = (sint32)product / 256;
        if ((sint32)gain >= 24576)
            gain = 24575;
    }
    magnitude = forward;
    if (forward < 0)
        magnitude = 0 - magnitude;
    pan = ratan2(lateral, (sint32)magnitude / 8);
    product = gain * (1024 - (uint32)pan);
    left = (sint32)product / 2048;
    product = gain * ((uint32)pan + 1024);
    right = (sint32)product / 2048;
    if (left >= 24576)
        left = 24575;
    if (right >= 24576)
        right = 24575;
    if (forward < 0)
    {
        if (right < left)
            left = -left;
        else
            right = -right;
    }
    *left_output = left;
    *right_output = right;
    return gain;
}

/* Unverified decompiler-derived draft */
void sub_8004A734(void)
{
    FUNCTION_MARKER(0x8004A734, "SCUS_942.49");
    uint32 cell = r_u32(0x8008989C);

    while (cell != 0)
    {
        uint32 first = r_u32(cell + 16);
        while (first != 0)
        {
            uint32 second = r_u32(first + 16);
            uint32 neighbor = 0;
            for (;;)
            {
                while (second != 0)
                {
                    sint32 first_x = r_s16(first + 28);
                    sint32 first_y = r_s16(first + 30);
                    sint32 first_z = r_s16(first + 32);
                    sint32 second_x = r_s16(second + 28);
                    sint32 second_y = r_s16(second + 30);
                    uint32 second_radius = r_u32(second + 24);
                    sint32 delta_x = first_x - second_x;
                    sint32 delta_y = first_y - second_y;
                    sint32 second_z = r_s16(second + 32);
                    uint32 first_radius = r_u32(first + 24);
                    sint32 delta_z = first_z - second_z;
                    uint32 radius_sum = first_radius + second_radius;
                    uint32 radius_squared = radius_sum * radius_sum;

                    xport_gte_write_data(9, delta_x);
                    xport_gte_write_data(10, delta_y);
                    xport_gte_write_data(11, delta_z);
                    xport_gte_execute(0xA00428);
                    if ((sint32)first_radius >= 0 && (sint32)second_radius >= 0)
                    {
                        uint32 square_x = xport_gte_read_data(25);
                        uint32 square_y = xport_gte_read_data(26);
                        uint32 square_z = xport_gte_read_data(27);
                        uint32 distance_squared = square_x + square_y + square_z;
                        if ((sint32)distance_squared < (sint32)radius_squared)
                            sub_8004A6AC(first, second);
                    }
                    second = r_u32(second + 16);
                }
                if (neighbor >= 4)
                    break;
                {
                    uint32 adjacent = r_u32(cell + 24 + 4 * neighbor);
                    second = 0;
                    if (adjacent != 0)
                        second = r_u32(adjacent + 16);
                }
                ++neighbor;
            }
            first = r_u32(first + 16);
        }
        cell = r_u32(cell + 20);
    }
}

/* Unverified decompiler-derived draft */
uint32 sub_80035D74(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x80035D74, "SCUS_942.49");
    uint32 descriptor = payload[0];
    sint16 x = r_s16(descriptor + 4);
    sint16 y = r_s16(descriptor + 6);
    sint16 z = r_s16(descriptor + 8);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    sint32 end_x = r_s16(descriptor + 20);
    sint32 end_y = r_s16(descriptor + 22);
    sint32 start_x = r_s16(descriptor + 12);
    sint32 end_z = r_s16(descriptor + 24);
    sint32 start_y = r_s16(descriptor + 14);
    sint32 start_z = r_s16(descriptor + 16);
    sint32 delta[3];
    delta[0] = end_x - start_x;
    delta[1] = end_y - start_y;
    delta[2] = end_z - start_z;
    uint32 first_length = sub_80013D64((const uint32 *)delta);
    w_u16(object + 4, first_length);
    end_x = r_s16(descriptor + 28);
    end_y = r_s16(descriptor + 30);
    start_x = r_s16(descriptor + 12);
    end_z = r_s16(descriptor + 32);
    start_z = r_s16(descriptor + 16);
    start_y = r_s16(descriptor + 14);
    delta[0] = end_x - start_x;
    delta[2] = end_z - start_z;
    delta[1] = end_y - start_y;
    uint32 second_length = sub_80013D64((const uint32 *)delta);
    w_u16(object + 6, second_length);
    w_u32(object, descriptor + 12);
    w_u32(object + 20, r_u32(descriptor + 52));
    w_u16(object + 8, r_u16(descriptor + 44));
    w_u8(object + 10, r_u8(descriptor + 46));
    w_u32(object + 16, r_u32(descriptor + 48));
    uint32 mode = r_u8(descriptor + 47);
    w_u16(object + 12, 0);
    w_u8(object + 11, mode);
    return 1;
}

/* Original SCUS_942.49 0x80031FE8, complete MIPS and pseudocode reviewed */
uint32 sub_80031FE8(uint32 object, uint32 mode)
{
    FUNCTION_MARKER(0x80031FE8, "SCUS_942.49");
    sint32 y = r_s16(object + 10);
    sint32 z = r_s16(object + 12);
    sint32 x = r_s16(object + 8);
    SVECTOR position = {0};
    position.vx = x;
    position.vy = y;
    position.vz = z;
    uint32 color = 48;
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 color_address = draft_local_address(&color, sizeof(color));
    sub_800276AC(position_address, 0, 1024, mode, 0, 0xFFFFFFFF);
    sub_800276AC(position_address, 1, 1024, mode, 0, 0xFFFFFFFF);
    uint32 geometry = r_u32(0x80089D14);
    uint32 finish = r_u32(0x80089D2C);
    position.vy -= 32;
    uint32 owner = r_u32(object + 160);
    uint32 texture = r_u32(geometry + 80);
    uint32 start = r_u32(0x80089D28);
    return sub_8004A294(9, position_address, color_address, 80, 1024, 384, 10, owner, 0, 0, texture, 1, start, finish, 1);
}

/* Measure the selected mesh radius and width */
uint32 sub_80026008(uint32 model, uint32 tag, uint32 radius_out, uint32 width_out)
{
    FUNCTION_MARKER(0x80026008, "SCUS_942.49");
    uint32 mesh;
    w_u16(radius_out, 0);
    w_u16(width_out, 0);
    mesh = sub_80025F98(model, 0, tag);
    if (mesh)
    {
        sint32 first_vertex = r_s16(mesh + 4);
        uint32 vertices = r_u32(model + 24);
        sint32 count = r_s16(mesh + 6);
        uint32 vertex = vertices + ((uint32)first_vertex << 3);
        uint32 index = 0;
        if (count > 0)
        {
            do
            {
                sint32 z = r_s16(vertex + 4);
                sint32 radius = r_s16(radius_out);
                sint32 magnitude = z < 0 ? -z : z;
                sint32 y;
                sint32 x;
                if (radius < magnitude)
                    w_u16(radius_out, magnitude);
                y = r_s16(vertex + 2);
                radius = r_s16(radius_out);
                magnitude = y < 0 ? -y : y;
                if (radius < magnitude)
                    w_u16(radius_out, magnitude);
                x = r_s16(vertex);
                {
                    sint32 width = r_s16(width_out);
                    magnitude = x < 0 ? -x : x;
                    if (width < magnitude)
                        w_u16(width_out, magnitude);
                }
                count = r_s16(mesh + 6);
                ++index;
                vertex += 8;
            } while ((sint32)index < count);
        }
        {
            uint32 diameter = (uint32)r_s16(width_out) << 1;
            w_u16(width_out, diameter);
            return diameter;
        }
    }
    return 0;
}

/* Original SCUS_942.49 0x80039BA8, complete MIPS and pseudocode reviewed */
uint32 sub_80039BA8(uint32 object)
{
    FUNCTION_MARKER(0x80039BA8, "SCUS_942.49");
    uint32 collision_words[8];
    sint32 x = r_s16(object);
    sint32 y = r_s16(object + 2);
    sint32 z = r_s16(object + 4);
    w_u16(object + 16, x);
    w_u16(object + 18, y);
    w_u16(object + 20, z);
    x = r_s16(object);
    y = r_s16(object + 2);
    uint32 fall_speed = r_u16(object + 10);
    z = r_s16(object + 4);
    sint32 dx = r_s16(object + 8);
    w_u16(object + 10, fall_speed + 2);
    sint32 dy = r_s16(object + 10);
    sint32 dz = r_s16(object + 12);
    w_u16(object, x + dx);
    w_u16(object + 4, z + dz);
    w_u16(object + 2, y + dy);
    if (sub_80013484((const sint16 *)psx_addr(object + 16, 6), (const sint16 *)psx_addr(object, 6), 3, collision_words) == 1)
        sub_8004A570(object);
    sint32 timer = r_s8(object + 7);
    uint32 result = r_u8(object + 7);
    result -= 1;
    if (timer == -1)
        return result;
    w_u8(object + 7, result);
    result <<= 24;
    if ((sint32)result < 0)
    {
        uint32 animation = r_u8(object + 27);
        uint32 animations = r_u32(0x80089C94);
        uint32 frame = r_u8(object + 6);
        uint32 delay = r_u8(animations + animation * 32 + 29);
        ++frame;
        w_u8(object + 6, frame);
        w_u8(object + 7, delay);
        animation = r_u8(object + 27);
        animations = r_u32(0x80089C94);
        sint32 frame_count = r_s8(animations + animation * 32 + 28);
        if ((sint8)frame >= frame_count)
            w_u8(object + 6, 0);
        return sub_8003983C(object);
    }
    return result;
}

uint32 sub_8003DB80(uint32 base)
{
    FUNCTION_MARKER(0x8003DB80, "SCUS_942.49");
    if (r_u32(0x80089DCC) != 2)
    {
        uint32 phase = r_u32(0x80089DB8);
        sint32 players = r_s32(0x800D2E88);
        phase += 2;
        w_u32(0x80089DB8, phase);
        if ((sint32)phase >= players)
        {
            uint32 previous = r_u32(0x80089DB4);
            uint32 index = r_u32(previous) ^ 1;
            w_u32(0x80089DB8, 0);
            w_u32(0x80089DB4, base + 145288 * index);
        }
        uint32 current = r_u32(0x80089DB0);
        uint32 index = r_u32(current) ^ 1;
        uint32 frame = base + 145288 * index;
        w_u32(0x80089DB0, frame);
        w_u32(frame + 133692, frame + 132924);
        w_u32(frame + 132920, frame + 122680);
        sub_80057C3C(frame + 88, 2048);
        if (r_u32(0x80089DCC) == 2)
            w_u32(0x80089DCC, 0);
    }
    else
        w_u32(0x80089DCC, 0);
    if (r_u32(0x80089DCC) == 1)
        w_u32(0x80089DCC, 2);
    return r_u32(0x80089DB0);
}

/* Original SCUS_942.49 0x80028C74, complete MIPS and pseudocode reviewed */
uint32 sub_80028C74(uint32 effect, const uint32 *parameters)
{
    FUNCTION_MARKER(0x80028C74, "SCUS_942.49");
    const EFFECT_DESCRIPTOR *descriptor = (const EFFECT_DESCRIPTOR *)psx_addr(parameters[0], sizeof(*descriptor));
    w_u16(effect, (uint16)descriptor->x);
    w_u16(effect + 2, (uint16)descriptor->y);
    sint32 x = r_s16(effect);
    uint32 z = (uint16)descriptor->z;
    sint32 y = r_s16(effect + 2);
    w_u16(effect - 20, x);
    w_u16(effect + 4, z);
    w_u16(effect - 18, y);
    w_u16(effect - 16, z);
    w_u8(effect + 6, 0);
    uint32 flags = descriptor->sound;
    w_u8(effect + 10, 10);
    w_u8(effect + 11, 10);
    w_u8(effect + 8, 0);
    w_u8(effect + 9, 0);
    w_u8(effect + 13, 20);
    w_u8(effect + 7, flags);
    uint32 kind = descriptor->material;
    uint32 animations = r_u32(0x80089CF0);
    w_u32(effect + 24, animations + kind * 104);
    w_u16(effect + 14, descriptor->radius);
    uint32 height = descriptor->height;
    w_u8(effect + 18, 128);
    w_u8(effect + 19, 128);
    w_u8(effect + 20, 128);
    w_u8(effect + 21, 0);
    w_u16(effect + 16, height);
    uint32 appearance = descriptor->appearance;
    uint32 radius_word = r_u16(effect + 14);
    w_u8(effect + 12, appearance);
    sint16 radius = radius_word;
    w_u32(effect - 24, radius / 2);
    uint32 sound = r_u8(effect + 11);
    sub_8004A294(22, sound, 5, effect, 1400);
    return 1;
}

/* Unverified decompiler-derived draft */
uint32 sub_8004B75C(uint32 vehicle, uint32 source)
{
    MATRIX matrix;
    sint32 player;
    FUNCTION_MARKER(0x8004B75C, "SCUS_942.49");
    matrix.t[0] = r_s16(source);
    matrix.t[1] = r_s16(source + 2);
    matrix.t[2] = r_s16(source + 4);
    matrix.m[0][2] = r_u16(source + 8);
    matrix.m[1][2] = r_u16(source + 10);
    matrix.m[2][2] = r_u16(source + 12);
    uint32 axis_x = r_u16(source + 12);
    matrix.m[1][0] = 0;
    matrix.m[0][0] = axis_x;
    uint32 axis_z = r_u16(source + 8);
    matrix.m[2][0] = 0 - axis_z;
    sub_800150FC(&matrix, 2, 0);
    /* established consumers discard matrix padding */
    memset((uint8 *)&matrix + 18, 0, 2);
    sub_80023EC0(vehicle, &matrix);
    player = r_s32(vehicle + 3924);
    if (player < r_s32(0x800D2E88))
        w_u32(0x800D1DC0 + 108 * (uint32)player + 96, 1);
    sub_8001A728(vehicle);
    sub_8004A294(22, 11, 5, vehicle, 1600);
    return 1;
}

/* Original SCUS_942.49 0x80032C64, complete MIPS and pseudocode reviewed */
uint32 sub_80032C64(uint32 vehicle, uint32 output)
{
    FUNCTION_MARKER(0x80032C64, "SCUS_942.49");
    uint32 velocity[3];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 first = r_u32(vehicle + 2408 + axis * 4);
        uint32 second = r_u32(vehicle + 2296 + axis * 4);
        velocity[axis] = (sint32)(first + second) / 2;
    }
    SVECTOR direction = {0};
    direction.vx = r_s16(vehicle + 1540);
    direction.vy = r_s16(vehicle + 1546);
    direction.vz = r_s16(vehicle + 1552);

    uint32 projection = sub_80013A90(velocity, (const uint16 *)&direction.vx);
    sint32 speed = (sint32)(projection + 2048) >> 12;
    sub_80013FB4(velocity, speed, &direction.vx);
    direction.vx = velocity[0];
    direction.vy = velocity[1];
    direction.vz = velocity[2];
    w_u16(output + 4, 0);
    w_u16(output + 2, 0);
    w_u16(output, 0);
    sub_800140C8((sint16 *)psx_addr(output, 6), 136, &direction.vx, (const sint16 *)psx_addr(output, 6));
    return output;
}

/* Unverified decompiler-derived draft */
uint32 sub_80031104(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    FUNCTION_MARKER(0x80031104, "SCUS_942.49");
    if (r_u8(object + 321) == 1)
        sub_8002E2D4(object, ordering_table, cursor, end);
    uint32 result = r_u16(object + 110);
    if (result)
        return result;
    sub_8005B8D4();
    uint32 matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B614(view, object + 116, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 geometry = r_u32(0x80089D14);
    uint32 primitives = r_u32(geometry + 912);
    uint32 vertices = r_u32(geometry + 916);
    sub_80029660(geometry + 32, primitives, vertices, 0, ordering_table, cursor, end);
    sub_8005B978();
    result = r_u8(object + 335);
    if (result)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

/* Original SCUS_942.49 0x80018B0C, complete MIPS and pseudocode reviewed */
uint32 sub_80018B0C(uint32 vehicle, uint32 direction_mode)
{
    FUNCTION_MARKER(0x80018B0C, "SCUS_942.49");
    sint32 axis_x = r_s16(vehicle + 1540);
    sint32 axis_y = r_s16(vehicle + 1546);
    sint32 axis_z = r_s16(vehicle + 1552);
    w_u32(vehicle + 4388, direction_mode);
    sint16 axis[4] = {0};
    axis[0] = axis_x;
    axis[1] = axis_y;
    axis[2] = axis_z;
    if (r_u32(vehicle + 4388) == 1)
    {
        axis[0] = -axis_x;
        axis[1] = -axis_y;
        axis[2] = -axis_z;
    }
    uint32 impulse[3];
    sub_80013F78(impulse, 4096, axis);
    for (uint32 i = 0; i < 8; ++i)
    {
        uint32 point = vehicle + 1592 + i * 112;
        uint32 x = r_u32(point + 44);
        uint32 y = r_u32(point + 48);
        uint32 z = r_u32(point + 52);
        w_u32(point + 44, x + impulse[0]);
        w_u32(point + 52, z + impulse[2]);
        w_u32(point + 48, y + impulse[1]);
    }
    uint32 resource = r_u32(vehicle + 4040);
    w_u32(vehicle + 4384, 60);
    uint32 sound_id = r_u8(resource + 55);
    return sub_8004A294(22, sound_id, 1, vehicle);
}

/* Unverified decompiler-derived draft */
uint32 sub_800403DC(uint32 sample, uint32 position, uint32 channel, uint32 pitch, uint32 left, uint32 right)
{
    FUNCTION_MARKER(0x800403DC, "SCUS_942.49");
    SpuVoiceAttr attr = {0};
    uint32 voice = (uint32)1 << (channel & 31);
    uint32 descriptor = 0x800D1FE8 + sample * 16;
    uint32 length;
    uint32 volume;
    uint32 base;
    uint32 product;
    sint32 offset;

    sub_80061574(0, voice);
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA;
    attr.voice = voice;
    attr.pitch = pitch;
    length = r_u32(descriptor + 12);
    volume = r_u32(0x8008982C);
    base = r_u32(descriptor);
    product = length * position + 2048;
    offset = (sint32)product >> 12;
    attr.addr = base + ((uint32)offset << 3);
    product = left * volume;
    attr.volume.left = (sint32)product / 16;
    product = right * volume;
    attr.volume.right = (sint32)product / 16;
    return sub_80061734(draft_local_address(&attr, sizeof(attr)));
}

/* Original SCUS_942.49 0x8001AF24, complete MIPS and pseudocode reviewed */
uint32 sub_8001AF24(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001AF24, "SCUS_942.49");
    sint32 state = r_s8(vehicle + 3329);
    if (state == 1 || state == 3 || state == 4 || state == 5)
    {
        sint32 health = r_s16(vehicle + 3344);
        sint32 threshold = r_s16(vehicle + 3916);
        if (threshold < health)
            return 0;
        uint32 target = r_u32(vehicle + 3684);
        if (target && r_s16(target + 3344) < health)
            return 0;
        if (!sub_8001C0AC(vehicle))
            return 0;
        sub_8001A8C4(vehicle, 0, 0);
        w_u8(vehicle + 3329, 2);
        return 0x8001CA04;
    }
    if (state == 2)
    {
        sint32 health = r_s16(vehicle + 3344);
        sint32 threshold = r_s16(vehicle + 3916);
        if (threshold < health && sub_8001C23C(vehicle))
            return 0x8001CA04;
    }
    return 0;
}

/* Unverified decompiler-derived draft */
uint32 sub_80038E30(uint32 object)
{
    FUNCTION_MARKER(0x80038E30, "SCUS_942.49");
    uint32 height = r_u16(object + 10);
    uint32 growth = r_u16(object + 14);
    sint32 signed_growth = r_s16(object + 14);
    uint32 sum = height + growth;
    w_u16(object + 10, sum);
    if (signed_growth >= 0)
    {
        uint32 width = r_u16(object + 8) + 129;
        w_u16(object + 8, width);
    }
    else if ((sint32)(sum << 16) < 0)
        return sub_8004A570(object);
    growth = r_u16(object + 14);
    w_u16(object + 14, growth - 16);
    sint32 signed_timer = r_s8(object + 7);
    uint32 timer = r_u8(object + 7);
    uint32 result = timer - 1;
    if (signed_timer == -1)
        return result;
    w_u8(object + 7, result);
    result <<= 24;
    if ((sint32)result >= 0)
        return result;
    uint32 kind = r_u8(object + 13);
    uint32 types = r_u32(0x80089C94);
    uint32 type = types + (kind << 5);
    uint32 frame = r_u8(object + 6);
    uint32 period = r_u8(type + 22);
    ++frame;
    w_u8(object + 6, frame);
    w_u8(object + 7, period);
    kind = r_u8(object + 13);
    types = r_u32(0x80089C94);
    sint32 frame_count = r_s8(types + (kind << 5) + 21);
    if ((sint8)frame >= frame_count)
        w_u8(object + 6, 0);
    return sub_80038B10(object);
}

/* Unverified decompiler-derived draft */
uint32 sub_80040B30(uint32 bank)
{
    FUNCTION_MARKER(0x80040B30, "SCUS_942.49");
    SpuVoiceAttr attr = {0};
    uint32 count;
    SpuInit();
    sub_80062454(0x3FFF, 0x3FFF);
    sub_80062494(1);
    SpuSetTransferMode(0);
    if (bank)
    {
        sint16 loaded = sub_800408DC(bank, 0);
        w_u32(0x80089830, loaded);
    }
    else
        w_u32(0x80089830, 0);
    attr.voice = 0xFFFFFF;
    count = r_u32(0x80089830);
    attr.mask = 0xFF93;
    attr.volume.left = 0x1FFF;
    attr.volume.right = 0x1FFF;
    attr.pitch = 0xF00;
    attr.a_mode = 1;
    attr.s_mode = 1;
    attr.r_mode = 3;
    attr.addr = 0;
    attr.ar = 0;
    attr.dr = 0;
    attr.sr = 0;
    attr.rr = 0;
    attr.sl = 15;
    w_u32(0x80089834, count);
    SpuSetVoiceAttr(&attr);
    return r_u32(0x80089830);
}

/* Unverified decompiler-derived draft */
uint32 sub_80032AA4(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    FUNCTION_MARKER(0x80032AA4, "SCUS_942.49");
    uint32 result = r_u16(object + 110);
    if (result)
        return result;
    sub_8005B8D4();
    uint32 matrix_words[8];
    uint32 matrix = DRAFT_LOCAL_ADDRESS(matrix_words, sizeof(matrix_words));
    sub_8005B614(view, object + 116, matrix);
    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    uint32 geometry = r_u32(0x80089D14);
    uint32 primitives = r_u32(geometry + 912);
    uint32 vertices = r_u32(geometry + 916);
    sub_80029660(geometry + 8, primitives, vertices, 0, ordering_table, cursor, end);
    sub_8005B978();
    result = r_u8(object + 335);
    if (result)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

/* Original SCUS_942.49 0x80013D08 including its shared 0x80013C00 tail */
uint32 sub_80013D08(const uint32 *vector)
{
    FUNCTION_MARKER(0x80013D08, "SCUS_942.49");
    uint64 sum = 0;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        sint64 component = (sint32)vector[(index * 4) / 4];
        sum += component * component;
    }
    uint32 high = sum >> 32;
    uint32 low = sum;
    xport_gte_write_data(30, high);
    uint32 leading_pairs = xport_gte_read_data(31) >> 1;
    uint32 remaining = 32 - leading_pairs;
    uint32 shift = leading_pairs * 2;
    /* Keep masked shifts, including the original shift-by-zero case */
    high = (high << (shift & 31)) | (low >> ((32 - shift) & 31));
    low <<= shift & 31;
    uint32 root = 0;
    uint32 remainder = 0;
    do
    {
        remainder |= high >> 30;
        high = (high << 2) | (low >> 30);
        low <<= 2;
        root <<= 1;
        uint32 trial = (root << 1) + 1;
        --remaining;
        if ((sint32)remainder >= (sint32)trial)
        {
            remainder -= trial;
            ++root;
        }
        remainder <<= 2;
    } while (remaining);
    return root;
}

/* Original SCUS_942.49 0x8003983C, complete MIPS and pseudocode reviewed */
uint32 sub_8003983C(uint32 object)
{
    FUNCTION_MARKER(0x8003983C, "SCUS_942.49");
    uint32 animation = r_u8(object + 27);
    uint32 animations = r_u32(0x80089C94);
    sint32 first_frame = r_s8(animations + animation * 32 + 27);
    sint32 frame = r_s8(object + 6);
    uint32 offset = (uint32)(first_frame + frame) * 8;
    uint32 textures = r_u32(0x80089CB8);
    uint32 flipped = r_u8(object + 26);
    uint32 texture = textures + offset;
    uint32 clut = r_u16(texture + 2);
    w_u16(object + 34, clut);
    uint32 page = r_u16(texture + 6);
    w_u16(object + 38, page);
    uint32 u;
    if (flipped)
    {
        u = r_u8(texture + 4);
        w_u8(object + 40, u);
        w_u8(object + 32, u);
        textures = r_u32(0x80089CB8);
        u = r_u8(textures + offset);
    }
    else
    {
        u = r_u8(texture);
        w_u8(object + 40, u);
        w_u8(object + 32, u);
        textures = r_u32(0x80089CB8);
        u = r_u8(textures + offset + 4);
    }
    w_u8(object + 42, u);
    w_u8(object + 36, u);
    textures = r_u32(0x80089CB8);
    uint32 v = r_u8(textures + offset + 1);
    w_u8(object + 37, v);
    w_u8(object + 33, v);
    textures = r_u32(0x80089CB8);
    v = r_u8(textures + offset + 5);
    w_u8(object + 43, v);
    w_u8(object + 41, v);
    return v;
}

/* Unverified decompiler-derived draft */
uint32 sub_8003E888(uint32 slot, uint32 start, uint32 target, sint32 duration)
{
    FUNCTION_MARKER(0x8003E888, "SCUS_942.49");
    uint32 record = 0x800D1C20 + slot * 28;
    uint32 enabled = r_u8(record + 2);
    uint32 now;
    uint32 deadline;
    if (!enabled)
        return 0;
    w_u8(record + 1, start);
    w_u16(record + 24, start);
    if (duration > 0)
    {
        uint32 numerator = (target - start) << 12;
        sint32 rate = (sint32)numerator / duration;
        w_u32(record + 20, rate);
    }
    else
        w_u32(record + 20, 0);
    now = sub_80039FC8();
    w_u32(record + 12, now);
    if (duration >= 2)
    {
        now = sub_80039FC8();
        w_u32(record + 8, now + 1);
        deadline = sub_80039FC8() + duration;
        w_u32(record + 16, deadline);
    }
    else
    {
        deadline = sub_80039FC8() + duration;
        w_u32(record + 16, deadline);
        w_u32(record + 8, deadline);
    }
    return deadline;
}

/* Unverified decompiler-derived draft */
void sub_8004A0F8(uint32 allocation)
{
    FUNCTION_MARKER(0x8004A0F8, "SCUS_942.49");
    uint32 head = r_u32(0x80089890);
    uint32 block = allocation - 8;
    uint32 previous, next;
    if (head == 0)
    {
        w_u32(0x80089890, block);
        w_u32(block, 0);
        return;
    }
    if (block < head)
    {
        sub_8004A0BC(block, head);
        w_u32(0x80089890, block);
        return;
    }
    previous = head;
    next = r_u32(head);
    if (next != 0)
    {
        for (;;)
        {
            if (previous < block)
            {
                next = r_u32(previous);
                if (block < next)
                    break;
            }
            previous = r_u32(previous);
            next = r_u32(previous);
            if (next == 0)
                break;
        }
        next = r_u32(previous);
        if (next != 0)
            sub_8004A0BC(block, next);
        else
            w_u32(block, 0);
    }
    else
        w_u32(block, 0);
    sub_8004A0BC(previous, block);
}

/* Original SCUS_942.49 0x8001C91C, complete MIPS and pseudocode reviewed */
uint32 sub_8001C91C(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001C91C, "SCUS_942.49");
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
    uint32 resource = r_u32(vehicle + 4040);
    sint32 maximum = r_u8(resource + 84);
    sint32 acceleration = maximum * ratio / 4096;
    w_u8(vehicle + 3331, acceleration);
    w_u8(vehicle + 3332, 0);
    return acceleration;
}

/* Unverified decompiler-derived draft */
void sub_8004A410(uint32 object)
{
    FUNCTION_MARKER(0x8004A410, "SCUS_942.49");
    uint32 kind = r_u32(object);
    uint32 cleanup = r_u32(0x8007F2B0 + 20 * kind);
    if (cleanup)
        draft_indirect(cleanup, 1, object + 48);
    if (r_u32(object) == 22)
        sub_8004A1EC(object, 0x80089898);
    else
    {
        sub_8004A1EC(object, 0x80089894);
        uint32 sound = r_u32(0x80089898);
        while (sound)
        {
            uint32 owner = r_u32(sound + 52);
            uint32 next = r_u32(sound + 8);
            if (owner - 48 == object)
                sub_8004A410(sound);
            sound = next;
        }
    }
    sub_8004A0F8(object);
}

/* Original SCUS_942.49 0x8002F2A8, complete MIPS and pseudocode reviewed */
uint32 sub_8002F2A8(uint32 position)
{
    FUNCTION_MARKER(0x8002F2A8, "SCUS_942.49");
    uint32 size = 32;
    uint32 lifetime = 36;
    /* Aligned LWL/LWR pairs read each source word twice */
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
    sub_800276AC(position, 0, 1200, 0, axis_address, 0xFFFFFFFF);
    axis.vx = 0;
    axis.vy = 0;
    axis.vz = 0;
    sub_800276AC(position, 1, 1200, 0, axis_address, 0xFFFFFFFF);
    uint32 size_address = draft_local_address(&size, sizeof(size));
    uint32 lifetime_address = draft_local_address(&lifetime, sizeof(lifetime));
    return sub_8004A294(5, position, size_address, lifetime_address);
}

/* Unverified decompiler-derived draft */
uint32 sub_80028E84(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end)
{
    FUNCTION_MARKER(0x80028E84u, "SCUS_942.49");
    uint32 animation = r_u32(object + 24u);
    uint32 frame = r_u8(object + 21u);
    sint32 frame_count = r_s16(animation);
    if ((sint32)frame >= frame_count)
        return 0u;
    SVECTOR position = {0};
    position.vx = r_s16(object - 20u);
    uint32 texture = r_u32(animation + 4u * frame + 8u);
    position.vy = r_s16(object - 18u);
    position.vz = r_s16(object - 16u);
    sint32 center_height = r_s16(object + 16u);
    position.vy = (sint16)(position.vy - center_height / 2);
    sint32 width = r_s16(object + 14u);
    sint32 height = r_s16(object + 16u);
    uint32 position_address = DRAFT_LOCAL_ADDRESS(&position, sizeof(position));
    return sub_8002A190(position_address, width, height, 0x303030u, texture, ordering_table, cursor, 1u, end);
}

/* Unverified decompiler-derived draft */
uint32 sub_80039EC0(uint32 output, uint32 options)
{
    FUNCTION_MARKER(0x80039EC0, "SCUS_942.49");
    sub_8004352C();
    if (r_u32(0x800D2E8C))
        sub_800473BC(0, 2);
    if (!r_u32(0x800D2F14))
        w_u32(0x800D2F14, 1);
    DrawSync(0);
    uint32 player = r_u32(0x800D2F14) - 1;
    uint32 result = sub_8003B2A0(output, player, options);
    DrawSync(0);
    uint32 mode = r_u32(0x800D2E8C);
    w_u32(0x800D2F14, 0);
    if (mode)
        sub_800473BC(1, 0x8007EA0C, 5);
    sub_800434F0();
    return result;
}

/* Original SCUS_942.49 0x80032118, complete MIPS and pseudocode reviewed */
uint32 sub_80032118(uint32 vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80032118, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 target = sub_8002E964(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    uint32 projectile = sub_8004A294(8, 15, 15, vehicle, target, position_address, matrix_address, mode);
    if (projectile)
        w_u32(projectile + 84, 0);
    uint32 resource = r_u32(vehicle + 4040);
    uint32 sound = r_u8(resource + 55);
    return sub_8004A294(22, sound, 5, vehicle, 1200);
}

/* Unverified decompiler-derived draft */
void sub_8004A9B0(uint32 head)
{
    FUNCTION_MARKER(0x8004A9B0, "SCUS_942.49");
    uint32 node = head;
    while (node)
    {
        if (!r_u32(node + 20))
        {
            uint32 update = r_u32(node + 40);
            if (update)
                draft_indirect(update, 1, node + 48);
        }
        node = r_u32(node + 8);
    }
    node = head;
    while (node)
    {
        uint32 removed = r_u32(node + 20);
        uint32 next = r_u32(node + 8);
        if (removed)
            sub_8004A410(node);
        else if (r_u32(node + 44) || r_u32(node + 36))
            sub_8004A914(node);
        node = next;
    }
}

/* Unverified decompiler-derived draft */
uint32 sub_800384BC(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x800384BC, "SCUS_942.49");
    uint32 position = payload[0];
    uint32 axis = payload[1];
    uint32 width = payload[2];
    uint32 subtype = payload[3];
    sub_80038444(object, position, axis, width);
    /* Each aligned LWL/LWR and SWL/SWR pair accesses the same word twice */
    r_u32(object + 4);
    uint32 first = r_u32(object + 4);
    r_u32(object + 8);
    uint32 second = r_u32(object + 8);
    w_u32(object + 20, first);
    w_u32(object + 20, first);
    w_u32(object + 24, second);
    w_u32(object + 24, second);
    r_u32(object + 12);
    first = r_u32(object + 12);
    r_u32(object + 16);
    second = r_u32(object + 16);
    w_u32(object + 28, first);
    w_u32(object + 28, first);
    w_u32(object + 32, second);
    w_u32(object + 32, second);
    w_u32(object, 0);
    uint32 x = r_u32(position);
    uint32 z = r_u32(position + 8);
    uint32 color = sub_80012388(x, z);
    color = (color << 4) + color;
    w_u8(object + 36, color);
    w_u8(object + 37, color);
    w_u8(object + 38, subtype);
    x = r_u32(position);
    uint32 y = r_u32(position + 4);
    z = r_u32(position + 8);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    return x;
}

/* Original SCUS_942.49 0x80031DFC, complete MIPS and pseudocode reviewed */
uint32 sub_80031DFC(uint32 vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80031DFC, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 target = sub_8002E964(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    sub_8004A294(8, 15, 17, vehicle, target, position_address, matrix_address, mode);
    uint32 resource = r_u32(vehicle + 4040);
    uint32 sound = r_u8(resource + 55);
    return sub_8004A294(22, sound, 5, vehicle, 1000);
}

/* Unverified decompiler-derived draft */
uint32 sub_80038398(uint32 first, uint32 second, uint32 position, uint32 axis, uint32 width)
{
    FUNCTION_MARKER(0x80038398, "SCUS_942.49");
    uint32 x = r_u32(position);
    uint32 y = r_u32(position + 4);
    uint32 z = r_u32(position + 8);
    sint32 half_width = (sint32)width / 2;
    w_u16(first, x);
    w_u16(first + 2, y);
    w_u16(first + 4, z);
    sub_8001477C(first, axis, half_width, 12);
    uint32 reverse_width = 0 - width;
    half_width = (sint32)reverse_width / 2;
    x = r_u32(position);
    y = r_u32(position + 4);
    z = r_u32(position + 8);
    w_u16(second, x);
    w_u16(second + 2, y);
    w_u16(second + 4, z);
    return sub_8001477C(second, axis, half_width, 12);
}

/* Original SCUS_942.49 0x80033754, complete MIPS and pseudocode reviewed */
uint32 sub_80033754(uint32 vehicle, uint32 weapon, uint32 mode)
{
    FUNCTION_MARKER(0x80033754, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 target = sub_8002E964(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    sint32 kind = r_s16(vehicle + (weapon << 4) + 4124);
    return sub_8004A294(8, weapon, (uint32)kind, vehicle, target, position_address, matrix_address, mode);
}

/* Original SCUS_942.49 0x80027A58, complete MIPS and pseudocode reviewed */
uint32 sub_80027A58(uint32 effect)
{
    FUNCTION_MARKER(0x80027A58, "SCUS_942.49");
    uint32 timer = r_u16(effect + 14);
    uint32 interval = r_u16(effect + 6);
    if (timer >= interval)
    {
        uint32 frame = r_u8(effect + 27) + 1;
        uint32 animation = r_u32(effect + 28);
        w_u8(effect + 27, frame);
        sint32 frame_count = r_s16(animation);
        frame &= 255;
        if ((sint32)frame >= frame_count)
            sub_8004A570(effect);
        w_u16(effect + 14, 0);
    }
    timer = r_u16(effect + 14);
    sint32 x = r_s16(effect + 8);
    w_u16(effect + 14, timer + 1);
    sint32 y = r_s16(effect + 10);
    sint32 velocity_x = r_s16(effect);
    sint32 z = r_s16(effect + 12);
    sint32 velocity_y = r_s16(effect + 2);
    w_u16(effect + 8, x + velocity_x);
    sint32 velocity_z = r_s16(effect + 4);
    w_u16(effect + 10, y + velocity_y);
    w_u16(effect + 12, z + velocity_z);
    return velocity_y;
}

/* Original SCUS_942.49 0x8001498C, complete MIPS and pseudocode reviewed */
uint32 sub_8001498C(uint32 *output, const uint32 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x8001498C, "SCUS_942.49");
    sint32 components[3];
    components[0] = (sint32)input[0];
    components[1] = (sint32)input[1];
    components[2] = (sint32)input[2];
    uint32 previous[3];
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

/* Unverified decompiler-derived draft */
uint32 sub_80038A40(uint32 object)
{
    FUNCTION_MARKER(0x80038A40, "SCUS_942.49");
    if (r_s32(object + 36) > 0)
    {
        uint32 age = r_u32(object + 32);
        sint32 lifetime = r_s32(object + 36);
        ++age;
        w_u32(object + 32, age);
        if (lifetime < (sint32)age)
            return sub_8004A570(object);
    }
    uint32 result = r_u32(object + 12) & 32;
    if (result)
    {
        sint16 old_x = r_s16(object + 24);
        sint16 old_y = r_s16(object + 26);
        sint16 old_z = r_s16(object + 28);
        w_u16(object + 16, old_x);
        w_u16(object + 18, old_y);
        w_u16(object + 20, old_z);
        uint32 owner = r_u32(object + 4);
        sint32 x = r_s16(owner - 20);
        sint16 y = r_s16(owner - 18);
        sint16 z = r_s16(owner - 16);
        w_u16(object + 24, x);
        w_u16(object + 26, y);
        w_u16(object + 28, z);
        result = x;
    }
    return result;
}
