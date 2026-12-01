#include "game_draft_signatures.h"

/* Unverified drafts, pending guest buffers and original ABI integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_80089BE8 DRAFT_U32(0x80089BE8u)
#define byte_8007F004 DRAFT_U8(0x8007F004u)
#define byte_8007F264 DRAFT_U8(0x8007F264u)
#define byte_8007F270 DRAFT_U8(0x8007F270u)
#define byte_8007F018 DRAFT_U8(0x8007F018u)
#define dword_80089DAC DRAFT_U32(0x80089DACu)
#define dword_80089828 DRAFT_U32(0x80089828u)
#define dword_80089DD0 DRAFT_U32(0x80089DD0u)
#define dword_80086A30 DRAFT_U32(0x80086A30u)
#define dword_80086A10 DRAFT_U32(0x80086A10u)
#define dword_80086A0C DRAFT_U32(0x80086A0Cu)
#define dword_80086A2C DRAFT_U32(0x80086A2Cu)
#define dword_80086A1C DRAFT_U32(0x80086A1Cu)
#define dword_80086A04 DRAFT_U32(0x80086A04u)
#define dword_80086A14 DRAFT_U32(0x80086A14u)
#define dword_80086A18 DRAFT_U32(0x80086A18u)
#define dword_80086A20 DRAFT_U32(0x80086A20u)
#define dword_80086A24 DRAFT_U32(0x80086A24u)
#define dword_80086A28 DRAFT_U32(0x80086A28u)
#define dword_800869F8 DRAFT_U32(0x800869F8u)
#define dword_80089C94 DRAFT_U32(0x80089C94u)
#define dword_80089E04 DRAFT_U32(0x80089E04u)
#define dword_80089858 DRAFT_U32(0x80089858u)
#define dword_80089CBC DRAFT_U32(0x80089CBCu)
#define dword_80089C00 DRAFT_U32(0x80089C00u)
#define dword_80089D14 DRAFT_U32(0x80089D14u)
#define byte_80089D20 DRAFT_U8(0x80089D20u)
#define byte_80089D21 DRAFT_U8(0x80089D21u)
#define byte_80089D22 DRAFT_U8(0x80089D22u)
#define dword_80089838 DRAFT_U32(0x80089838u)
#define dword_80089CE8 DRAFT_U32(0x80089CE8u)
#define dword_80087E10 DRAFT_U32(0x80087E10u)
#define dword_80087E0C DRAFT_U32(0x80087E0Cu)
#define dword_80089768 DRAFT_U32(0x80089768u)
#define dword_8008976C DRAFT_U32(0x8008976Cu)

/* Unverified decompiler-derived draft */
uint32 sub_8004D344(uint32 frame, uint32 help)
{
    FUNCTION_MARKER(0x8004D344, "SCUS_942.49");
    uint32 controller = r_u32(0x80089BEC);
    uint32 disconnected = r_u32(0x800D1D14 + 24 * controller);
    if (disconnected)
        return sub_80049284(0x80088A58, 0x8007F004, 160, 208, frame, frame + 0x20BC8, 20, 1u, 1u);

    uint32 width = 0;
    uint32 index = 0;
    uint32 count = r_u32(help);
    uint32 row = help;
    if ((sint32)count > 0)
    {
        do
        {
            uint32 string = r_u32(row + 4);
            if (string)
                width += sub_80049130(0x8007F264, string) + 4;
            string = r_u32(row + 8);
            if (string)
                width += sub_80049130(0x8007F004, string) + 8;
            count = r_u32(help);
            ++index;
            row += 8;
        } while ((sint32)index < (sint32)count);
    }

    uint32 x = (uint32)((sint32)(328 - width) / 2);
    count = r_u32(help);
    if ((sint32)count <= 0)
        return count;

    uint8 text_storage[32];
    uint32 text = draft_local_address(text_storage, sizeof(text_storage));
    index = 0;
    row = help;
    do
    {
        uint32 string = r_u32(row + 4);
        if (string)
        {
            uint32 length = 0;
            uint32 fits = 1;
            uint8 next = r_u8(string);
            if (next)
            {
                do
                {
                    /* original icon extent repair: TM3-HELP-ICON-001 */
                    if (length >= sizeof(text_storage) - 1)
                    {
                        fits = 0;
                        break;
                    }
                    controller = r_u32(0x80089BEC);
                    uint8 type = r_u8(0x800D1D0D + 24 * controller);
                    string = r_u32(row + 4);
                    uint8 character = r_u8(string + length);
                    if (type == 1)
                    {
                        if (character == 'h')
                            character = 'a';
                        else if (character == 'c')
                            character = 'f';
                    }
                    text_storage[length] = character;
                    string = r_u32(help + 8 * index + 4);
                    ++length;
                    next = r_u8(string + length);
                } while (next);
            }
            if (fits)
            {
                text_storage[length] = 0;
                uint32 icon_height = r_u8(0x8007F270);
                uint32 font_height = r_u8(0x8007F018);
                sint32 height_difference = (sint32)(icon_height - font_height);
                uint32 y = 208 - (uint32)(height_difference / 2);
                x = sub_80049284(text, 0x8007F264, x, y, frame, frame + 88, 0) + 4;
            }
            else
                x += sub_80049130(0x8007F264, r_u32(row + 4)) + 4;
        }
        string = r_u32(row + 8);
        if (string)
        {
            string = r_u32(row + 8);
            x = sub_80049284(string, 0x8007F004, x, 208, frame, frame + 88, 16, 1u, 1u) + 8;
        }
        count = r_u32(help);
        ++index;
        row += 8;
    } while ((sint32)index < (sint32)count);
    return 0;
}

/* Unverified decompiler-derived draft */
uint32 sub_8003DCCC(void)
{
    FUNCTION_MARKER(0x8003DCCC, "SCUS_942.49");
    uint32 paused = r_u32(0x80089DCC);
    uint32 current;
    uint32 previous;
    uint32 order_cursor;
    uint32 packet_cursor;
    uint32 player;
    uint32 players;
    uint32 limit;
    uint32 difference;
    uint32 end;
    uint32 camera;
    uint32 view;
    uint32 player_offset;
    uint32 tag;
    uint32 head;
    if (paused)
        return paused;
    players = r_u32(0x800D2E88);
    if (sub_8003DCA8(players - 1))
    {
        sub_80041C94(r_u32(0x80089DB0));
        previous = r_u32(0x80089DB4);
        current = r_u32(0x80089DB0);
        tag = r_u32(previous + 24);
        head = r_u32(current + 88);
        w_u32(previous + 24, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(current + 88);
        w_u32(current + 88, (head & 0xFF000000) | ((previous + 24) & 0xFFFFFF));
    }
    current = r_u32(0x80089DB0);
    player = r_u32(0x80089DB8);
    players = r_u32(0x800D2E88);
    order_cursor = current + 84;
    packet_cursor = current + 8280;
    limit = player + 2;
    difference = limit - players;
    end = (sint32)difference < 0 ? limit : players;
    player_offset = player * 1728;
    camera = 0x800D1DFC + player * 108;
    view = 0x800D1DC0 + player * 108;
    while ((sint32)player < (sint32)end)
    {
        uint32 ordering_table = order_cursor + 4;
        uint32 ordering_count = r_u32(0x80089DD0);
        uint32 packet_count = r_u32(0x80089DBC);
        uint32 packet_begin = packet_cursor;
        uint32 draw_environment;
        sint32 face_budget;
        uint32 old_camera;
        sint32 parity;
        uint32 display_buffer;
        uint8 display_phase;
        w_u32(0x80089828, player);
        order_cursor += ordering_count * 4;
        packet_cursor += packet_count * 52;
        SetRotMatrix((MATRIX *)psx_addr(camera, sizeof(MATRIX)));
        SetTransMatrix((MATRIX *)psx_addr(camera, sizeof(MATRIX)));
        sub_80042BCC(r_u32(0x80089DB0), ordering_table, player);
        previous = r_u32(0x80089DB4);
        draw_environment = previous + player_offset + 138440;
        tag = r_u32(draw_environment);
        head = r_u32(ordering_table);
        w_u32(draw_environment, (tag & 0xFF000000) | (head & 0xFFFFFF));
        ordering_count = r_u32(0x80089DD0);
        head = r_u32(ordering_table);
        face_budget = r_s32(0x80089DC0);
        w_u32(ordering_table, (head & 0xFF000000) | (draw_environment & 0xFFFFFF));
        sub_80010B1C(ordering_table, packet_begin, ordering_count, packet_cursor, face_budget, view);
        old_camera = camera;
        camera += 108;
        parity = (sint32)player % 2;
        current = r_u32(0x80089DB0);
        view += 108;
        display_phase = r_u8(current) + 2 * parity;
        sub_8003E21C(order_cursor, old_camera, display_phase);
        ++player;
        previous = r_u32(0x80089DB4);
        head = r_u32(order_cursor);
        display_buffer = previous + player_offset + 138376;
        tag = r_u32(display_buffer);
        w_u32(display_buffer, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(order_cursor);
        w_u32(order_cursor, (head & 0xFF000000) | (display_buffer & 0xFFFFFF));
        player_offset += 1728;
    }
    return 0;
}

/* Original SCUS_942.49 0x8002A47C, complete MIPS and pseudocode reviewed */
uint32 sub_8002A47C(uint32 position, uint32 width, uint32 height, uint32 color, uint32 texture, uint32 ordering, uint32 *cursor, uint32 blend, uint32 limit)
{
    FUNCTION_MARKER(0x8002A47C, "SCUS_942.49");
    if (*cursor + 48 >= limit)
        return 0;
    sub_8005B8D4();
    MATRIX matrix = {0};
    VECTOR translated;
    sint32 flags;
    RotTrans((SVECTOR *)psx_addr(position, sizeof(SVECTOR)), &translated, &flags);
    matrix.t[0] = translated.vx;
    matrix.t[1] = translated.vy;
    matrix.t[2] = translated.vz;
    uint32 negative_width = 0 - width;
    sint32 left = (sint32)(negative_width + (negative_width >> 31)) >> 1;
    sint32 right = (sint32)(width + (width >> 31)) >> 1;
    uint32 negative_height = 0 - height;
    sint32 top = (sint32)(negative_height + (negative_height >> 31)) >> 1;
    sint32 bottom = (sint32)(height + (height >> 31)) >> 1;
    SVECTOR corners[4] = {0};
    corners[0].vx = left;
    corners[0].vy = top;
    corners[1].vx = right;
    corners[1].vy = top;
    corners[2].vx = left;
    corners[2].vy = bottom;
    corners[3].vx = right;
    corners[3].vy = bottom;
    matrix.m[0][0] = 4096;
    matrix.m[1][1] = 4096;
    matrix.m[2][2] = 4096;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    uint32 xy0 = *cursor + 8;
    uint32 xy1 = *cursor + 16;
    uint32 xy2 = *cursor + 24;
    uint32 xy3 = *cursor + 32;
    sint32 projection;
    sint32 depth = RotTransPers4(&corners[0], &corners[1], &corners[2], &corners[3], (sint32 *)psx_addr(xy0, 4), (sint32 *)psx_addr(xy1, 4), (sint32 *)psx_addr(xy2, 4), (sint32 *)psx_addr(xy3, 4), &projection, &flags);
    uint32 result = 1;
    if (depth >= 9)
    {
        w_u32(*cursor + 4, color);
        uint32 packet = *cursor;
        uint32 word = r_u32(texture);
        w_u32(packet + 12, word);
        packet = *cursor;
        word = r_u32(texture + 4);
        w_u32(packet + 20, word);
        packet = *cursor;
        uint32 halfword = r_u16(texture + 8);
        w_u16(packet + 28, halfword);
        packet = *cursor;
        halfword = r_u16(texture + 10);
        w_u16(packet + 36, halfword);
        w_u8(*cursor + 3, 9);
        w_u8(*cursor + 7, 0x2C);
        if (blend)
        {
            packet = *cursor;
            halfword = r_u16(packet + 22);
            w_u16(packet + 22, halfword & 0xFF9F);
            if (blend != 4)
            {
                packet = *cursor;
                halfword = r_u16(packet + 22);
                w_u16(packet + 22, halfword | (blend << 5));
            }
            packet = *cursor;
            uint32 code = r_u8(packet + 7);
            w_u8(packet + 7, code | 2);
        }
        packet = *cursor;
        uint32 old_link = r_u32(ordering);
        uint32 tag = r_u32(packet);
        w_u32(packet, (tag & 0xFF000000) | (old_link & 0xFFFFFF));
        old_link = r_u32(ordering);
        packet = *cursor;
        w_u32(ordering, (old_link & 0xFF000000) | (packet & 0xFFFFFF));
        result = *cursor + 40;
        *cursor = result;
    }
    sub_8005B978();
    return result;
}

/* Original SCUS_942.49 0x8002FAF8, complete MIPS and pseudocode reviewed */
uint32 sub_8002FAF8(uint32 object)
{
    FUNCTION_MARKER(0x8002FAF8, "SCUS_942.49");
    uint32 angular_speed = r_u32(object + 44);
    if (angular_speed <= 0x1FFFFF)
        w_u32(object + 44, angular_speed + 16384);
    SVECTOR rotation = {0};
    rotation.vy = r_u16(object + 36);
    uint32 rotation_address = draft_local_address(&rotation, sizeof(rotation));
    sub_8005C5F4(rotation_address, object);
    angular_speed = r_u32(object + 44);
    uint32 angle = r_u16(object + 36) + ((angular_speed + 2048) >> 12);
    uint16 wrapped_angle = angle;
    w_u16(object + 36, angle);
    if (wrapped_angle > 4096)
        w_u16(object + 36, angle - 4096);
    sint32 coefficient = r_s16(object + 4);
    sint32 magnitude = coefficient < 0 ? -coefficient : coefficient;
    uint32 red = (magnitude - 1) / 16;
    coefficient = r_s16(object + 16);
    magnitude = coefficient < 0 ? -coefficient : coefficient;
    uint32 green = (magnitude - 1) / 16;
    uint32 products[9];
    coefficient = r_s16(object);
    uint32 scale = r_u32(object + 40);
    products[0] = coefficient * scale;
    for (uint32 index = 1; index < 6; ++index)
        products[index] = r_s16(object + index * 2) * scale;
    coefficient = r_s16(object + 12);
    scale = r_u32(object + 40);
    products[6] = coefficient * scale;
    w_u32(object + 80, (red << 16) | (green << 8));
    w_u16(object, (products[0] + 2048) >> 12);
    products[7] = r_s16(object + 14) * scale;
    for (uint32 index = 1; index < 5; ++index)
        w_u16(object + index * 2, (products[index] + 2048) >> 12);
    products[8] = r_s16(object + 16) * scale;
    uint16 age = r_u16(object + 34) + 1;
    w_u16(object + 10, (products[5] + 2048) >> 12);
    w_u16(object + 34, age);
    for (uint32 index = 6; index < 9; ++index)
        w_u16(object + index * 2, (products[index] + 2048) >> 12);
    if (age >= 181)
    {
        sub_80028A3C(object + 52);
        return sub_8004A570(object);
    }
    scale = r_u32(object + 40);
    if (scale < 0x7F80)
        w_u32(object + 40, scale + 128);
    sub_80028B0C(object + 52);
    uint32 enhanced = sub_80048078(12);
    sint32 limit = enhanced ? 19998 : 9999;
    uint32 step = enhanced ? 80 : 40;
    sint32 volume = r_s16(object + 74);
    uint32 next_volume = r_u16(object + 74) + step;
    if (volume < limit)
    {
        sint32 sound = r_s16(object + 72);
        w_u16(object + 74, next_volume);
        uint32 handle = sub_80040DA8(object, sound);
        if (handle)
            return sub_80038AFC(handle, r_s16(object + 74));
        return handle;
    }
    return next_volume;
}

/* Original SCUS_942.49 0x8002D110, complete MIPS and pseudocode reviewed */
uint32 sub_8002D110(void)
{
    FUNCTION_MARKER(0x8002D110, "SCUS_942.49");
    uint32 minimum = 0x7FFFFFFF;
    uint32 maximum = 0;
    for (uint32 row = 0; row < 24; ++row)
    {
        uint32 first = r_u32(0x8008A6A8 + row * 4);
        uint32 mask = (sint32)first >> 31;
        uint32 magnitude = (first ^ mask) - mask;
        if (magnitude < minimum)
            minimum = magnitude;
        if (magnitude > maximum)
            maximum = magnitude;
        uint32 second = r_u32(0x8008A920 + row * 4);
        mask = (sint32)second >> 31;
        magnitude = (second ^ mask) - mask;
        if (magnitude < minimum)
            minimum = magnitude;
        if (magnitude > maximum)
            maximum = magnitude;
    }
    uint32 step = (maximum - minimum) / 6;
    for (uint32 i = 0; i < 6; ++i)
        w_u32(0x8008A690 + i * 4, (i + 1) * step);
    for (uint32 bucket = 0; bucket < 5; ++bucket)
    {
        uint32 threshold = 0x8008A690 + bucket * 4;
        for (;;)
        {
            uint32 count = 0;
            uint32 lower = 0;
            for (uint32 row = 0; row < 24; ++row)
            {
                uint32 duplicate = 0;
                for (uint32 column = 0; column < 2; ++column)
                {
                    uint32 source = column ? 0x8008A6A8 : 0x8008A920;
                    uint32 value = r_u32(source + row * 4);
                    uint32 mask = (sint32)value >> 31;
                    uint32 magnitude = (value ^ mask) - mask;
                    lower = bucket ? r_u32(threshold - 4) : 0;
                    uint32 upper = r_u32(threshold);
                    if (magnitude < upper && lower < magnitude)
                    {
                        for (uint32 i = 0; i < count; ++i)
                        {
                            if (r_u32(0x8008A490 + i * 4) == magnitude)
                            {
                                duplicate = 1;
                                break;
                            }
                        }
                        if (!duplicate)
                        {
                            w_u32(0x8008A490 + count * 4, magnitude);
                            ++count;
                        }
                    }
                }
            }
            if (count < 9)
                break;
            uint32 upper = r_u32(threshold);
            uint32 difference = upper - lower;
            sint32 half = (sint32)(difference + (difference >> 31)) >> 1;
            w_u32(threshold, upper - (uint32)half);
        }
    }
    return 0;
}

/* Unverified decompiler-derived draft */
uint32 sub_8003992C(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x8003992C, "SCUS_942.49");
    uint32 kind = payload[2];
    uint32 point = payload[0];
    uint32 velocity = payload[1];
    w_u8(object + 27, kind);
    sint32 random = sub_80039FD4();
    kind = r_u8(object + 27);
    uint32 types = r_u32(0x80089C94);
    sint32 divisor = r_s8(types + (kind << 5) + 28);
    sint32 frame = divisor ? random % divisor : random;
    kind = r_u8(object + 27);
    w_u8(object + 6, frame);
    types = r_u32(0x80089C94);
    uint32 type = types + (kind << 5);
    sint32 count = r_s8(type + 28);
    uint32 timer = 0xFFFFFFFF;
    if (count >= 2)
        timer = r_u8(type + 29);
    w_u8(object + 7, timer);
    random = sub_80039FD4();
    w_u8(object + 26, random % 2);
    sub_8003983C(object);
    uint32 x = r_u32(point);
    uint32 y = r_u32(point + 4);
    uint32 z = r_u32(point + 8);
    w_u16(object, x);
    w_u16(object + 2, y);
    w_u16(object + 4, z);
    sub_80014AD4((uint16 *)psx_addr(object + 8, 6), (const uint32 *)psx_addr(velocity, 12), 8738, 18);
    sub_80014A3C((uint16 *)psx_addr(object + 8, 6), (const uint16 *)psx_addr(object + 8, 6), 2048, 12);
    uint32 length = sub_80013D64((const uint32 *)psx_addr(velocity, 12));
    uint32 scaled = (sint32)(1365 * length + 2048) >> 12;
    uint32 value = -((sint32)(136 * scaled + 2048) >> 12);
    w_u16(object + 10, value);
    if ((sint16)value < -24)
        w_u16(object + 10, -24);
    random = sub_80039FD4();
    sint32 base_size = (sint32)((length << 6) + 2048) >> 12;
    value = base_size + random % 16 - 8;
    w_u16(object + 22, value);
    if ((sint16)value < 16)
        w_u16(object + 22, 16);
    else if ((sint16)value >= 33)
        w_u16(object + 22, 32);
    random = sub_80039FD4();
    value = base_size + random % 16 - 8;
    w_u16(object + 14, value);
    if ((sint16)value < 16)
        w_u16(object + 14, 16);
    else if ((sint16)value >= 33)
        w_u16(object + 14, 32);
    w_u8(object + 31, 44);
    x = r_u32(point);
    z = r_u32(point + 8);
    uint32 color = sub_80012388(x, z);
    color = (color << 4) + color;
    w_u8(object + 28, color);
    w_u8(object + 29, color);
    w_u8(object + 30, color);
    x = r_u32(point);
    y = r_u32(point + 4);
    z = r_u32(point + 8);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    return object - 20;
}

/* Unverified decompiler-derived draft */
uint32 sub_800435FC(uint32 count, uint32 callback, ...)
{
    FUNCTION_MARKER(0x800435FC, "SCUS_942.49");
    va_list arguments;
    uint32 result;
    uint32 index = 0;
    uint32 entry = 0x800D2708;
    va_start(arguments, callback);
    w_u32(0x80089E14, callback);
    CdControl(8, NULL, NULL);
    CdReadyCallbackPSX(0);
    result = r_u32(0x80089858) - 1;
    if ((sint32)result <= 0)
    {
        va_end(arguments);
        return result;
    }
    w_u32(0x800D2720, count);
    w_u32(0x800D2724, 0);
    if ((sint32)count > 0)
    {
        do
        {
            uint32 theme = va_arg(arguments, uint32);
            uint32 track = theme + 2;
            uint32 following = theme + 3;
            sint32 divisor = r_u32(0x80089858) + 1;
            uint32 start_index = divisor ? (sint64)(sint32)track % divisor : track;
            divisor = r_u32(0x80089858) + 1;
            uint32 end_index = divisor ? (sint64)(sint32)following % divisor : following;
            w_u32(entry, track);
            uint32 location = r_u32(0x800D2728 + start_index * 4);
            w_u32(entry + 4, location);
            location = r_u32(0x800D2728 + end_index * 4);
            w_u32(entry + 8, location);
            uint32 packed = r_u8(entry + 5);
            sint32 seconds = 10 * (packed >> 4) + (packed & 15) - 1;
            if (seconds == -1)
            {
                packed = r_u8(entry + 4);
                sint32 minutes = 10 * (packed >> 4) + (packed & 15) - 1;
                w_u8(entry + 4, (minutes / 10) * 16 + minutes % 10);
                seconds = 59;
            }
            ++index;
            w_u8(entry + 5, (seconds / 10) * 16 + seconds % 10);
            count = r_u32(0x800D2720);
            entry += 12;
        } while ((sint32)index < (sint32)count);
    }
    va_end(arguments);
    callback = r_u32(0x80089E14);
    if (callback)
        draft_indirect(callback, 1, r_u32(0x800D2724));
    index = r_u32(0x800D2724);
    sint32 start = CdPosToInt((CdlLOC *)psx_addr(0x800D270C + index * 12, sizeof(CdlLOC)));
    index = r_u32(0x800D2724);
    sint32 end = CdPosToInt((CdlLOC *)psx_addr(0x800D2710 + index * 12, sizeof(CdlLOC)));
    return sub_80043B74(start, end);
}

/* Relocate model CLUT, texture-page and UV coordinates */
uint32 sub_80026C08(uint32 asset, uint32 old_x, uint32 old_y, uint32 new_x, uint32 new_y)
{
    FUNCTION_MARKER(0x80026C08, "SCUS_942.49");
    uint32 dx = (uint16)new_x - (uint16)old_x;
    uint32 dy = (uint16)new_y - (uint16)old_y;
    uint32 lod;
    for (lod = 0; lod < 3; ++lod)
    {
        uint32 offset = r_u32(asset + 4 + lod * 4);
        uint32 next_offset = r_u32(asset + 8 + lod * 4);
        if (offset != next_offset)
        {
            uint32 block = asset + offset;
            uint32 geometry = block + r_u32(block);
            uint32 mesh_count = r_u32(geometry);
            sint32 polygon_count = r_s32(geometry + 4);
            uint32 polygon = geometry + mesh_count * 24 + 36;
            uint32 index = 0;
            if (polygon_count > 0)
            {
                do
                {
                    uint32 clut = r_u16(polygon + 6);
                    uint32 relocated_clut = sub_8005AD74(((clut & 63) << 4) + dx, (clut >> 6) + dy);
                    uint32 page = r_u16(polygon + 10);
                    uint32 u0;
                    uint32 v0;
                    uint32 u1;
                    uint32 v1;
                    uint32 u2;
                    uint32 v2;
                    uint32 u3;
                    uint32 v3;
                    uint32 page_x;
                    uint32 page_y;
                    uint32 shifted_y;
                    uint16 relocated_page;
                    uint32 new_page_x;
                    uint32 new_page_y;
                    w_u16(polygon + 6, relocated_clut);
                    u0 = r_u8(polygon + 4);
                    v0 = r_u8(polygon + 5);
                    page_x = (page << 6) & 0x7C0;
                    page_y = ((page << 4) & 0x100) | ((page >> 2) & 0x200);
                    shifted_y = page_y + dy;
                    relocated_page = (page & 0x1E0) | ((shifted_y & 0x100) >> 4) | (((page_x + dx) & 0x3FF) >> 6) | ((shifted_y & 0x200) << 2);
                    w_u16(polygon + 10, relocated_page);
                    new_page_x = (relocated_page << 6) & 0x7C0;
                    u1 = r_u8(polygon + 8);
                    w_u8(polygon + 4, page_x + u0 + dx - new_page_x);
                    new_page_y = ((relocated_page << 4) & 0x100) | ((relocated_page >> 2) & 0x200);
                    v1 = r_u8(polygon + 9);
                    w_u8(polygon + 5, page_y + v0 + dy - new_page_y);
                    w_u8(polygon + 8, page_x + u1 + dx - new_page_x);
                    u2 = r_u8(polygon + 12);
                    w_u8(polygon + 9, page_y + v1 + dy - new_page_y);
                    v2 = r_u8(polygon + 13);
                    w_u8(polygon + 12, page_x + u2 + dx - new_page_x);
                    u3 = r_u8(polygon + 14);
                    v3 = r_u8(polygon + 15);
                    w_u8(polygon + 13, page_y + v2 + dy - new_page_y);
                    w_u8(polygon + 14, page_x + u3 + dx - new_page_x);
                    w_u8(polygon + 15, page_y + v3 + dy - new_page_y);
                    polygon_count = r_s32(geometry + 4);
                    ++index;
                    polygon += 20;
                } while ((sint32)index < polygon_count);
            }
        }
    }
    return 0;
}

/* Unverified decompiler-derived draft */
uint32 sub_80038C00(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x80038C00, "SCUS_942.49");
    uint32 position = payload[0];
    sint32 size = (sint32)payload[1];
    uint32 kind = payload[2];
    uint32 x = r_u32(position);
    uint32 y = r_u32(position + 4);
    uint32 z = r_u32(position + 8);
    w_u16(object, x);
    w_u16(object + 2, y);
    w_u16(object + 4, z);
    x = r_u32(position);
    z = r_u32(position + 8);
    uint32 color = sub_80012388(x, z);
    color = (color << 4) + color;
    w_u8(object + 16, color);
    w_u8(object + 17, color);
    w_u8(object + 18, color);
    w_u16(object + 8, size);
    if ((sint16)size < 128)
        w_u16(object + 8, 128);
    sint32 height = size / 4;
    w_u16(object + 10, height);
    if ((sint16)height < 512)
        w_u16(object + 10, 512);
    if (r_s16(object + 8) >= 769)
        w_u16(object + 8, 768);
    if (r_s16(object + 10) >= 1281)
        w_u16(object + 10, 1280);
    sint32 growth = size / 8 + 40;
    w_u16(object + 14, growth);
    if ((sint16)growth >= 161)
        w_u16(object + 14, 160);
    w_u8(object + 13, kind);
    sint32 random = sub_80039FD4();
    kind = r_u8(object + 13);
    uint32 types = r_u32(0x80089C94);
    sint32 frame_count = r_s8(types + (kind << 5) + 21);
    sint32 frame = frame_count ? random % frame_count : random;
    kind = r_u8(object + 13);
    w_u8(object + 6, frame);
    types = r_u32(0x80089C94);
    uint32 type = types + (kind << 5);
    sint32 count = r_s8(type + 21);
    uint32 timer = 0xFFFFFFFF;
    if (count >= 2)
        timer = r_u8(type + 22);
    w_u8(object + 7, timer);
    random = sub_80039FD4();
    w_u8(object + 12, random % 2);
    sub_80038B10(object);
    kind = r_u8(object + 13);
    types = r_u32(0x80089C94);
    type = types + (kind << 5);
    sint32 sound_count = r_s8(type + 24);
    if (sound_count > 0)
    {
        sint32 first_sound = r_s8(type + 23);
        random = sub_80039FD4();
        sint32 sound = first_sound + random % sound_count;
        y = r_u32(position + 4);
        z = r_u32(position + 8);
        x = r_u32(position);
        sub_8004A294(22, (uint32)sound, 2, x, y, z);
    }
    x = r_u32(position);
    y = r_u32(position + 4);
    z = r_u32(position + 8);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    return object - 20;
}

/* Unverified decompiler-derived draft */
uint32 sub_8004D628(uint32 text, uint32 x, uint32 y, uint32 item, uint32 selected, uint32 button_mask, uint32 enabled, uint32 font, uint32 frame)
{
    FUNCTION_MARKER(0x8004D628, "SCUS_942.49");
    uint32 palette;
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 pressed = 0;
    uint32 shadow;
    uint32 flags;

    if (item != selected)
    {
        palette = r_u32(0x80089CBC);
        red = r_u8(palette + 3);
        green = r_u8(palette + 4);
        blue = r_u8(palette + 5);
        return sub_80049284(text, font, x, y, frame, frame + 0x20BC8, 18, red, green, blue, 1, 1);
    }
    {
        uint32 mode = r_u32(0x800D2F20);
        uint32 phase = r_u32(0x80089C10);
        uint32 sine;
        uint32 factor;
        uint32 product;
        if (mode == 2)
            phase += 409;
        else
            phase += 273;
        w_u32(0x80089C10, phase);
        sine = sub_8005AF24(phase);
        factor = (sint32)sine / 2 + 4096;
        palette = r_u32(0x80089CBC);
        product = r_u8(palette + 3) * factor;
        red = (sint32)product >> 12;
        product = r_u8(palette + 4) * factor;
        green = (sint32)product >> 12;
        product = r_u8(palette + 5) * factor;
        blue = (sint32)product >> 12;
    }
    if (enabled)
    {
        uint32 controller = r_u32(0x80089BEC);
        uint32 buttons = r_u16(0x800D1D00 + 24 * controller);
        if ((buttons & (uint16)button_mask) != 0)
            pressed = selected != 0xFFFFFFFF;
    }
    if (pressed)
    {
        x += 1;
        y += 1;
        shadow = 0;
        flags = 2;
    }
    else
    {
        x -= 2;
        y -= 2;
        shadow = 3;
        flags = 18;
    }
    return sub_80049284(text, font, x, y, frame, frame + 0x20BC8, flags, red, green, blue, shadow, shadow);
}

/* Claim a trigger when the vehicle intersects its selected box face */
uint32 sub_800220D4(uint32 vehicle, uint32 target)
{
    FUNCTION_MARKER(0x800220D4, "SCUS_942.49");
    if (r_s32(target + 4392) <= 0)
        return 0;
    uint32 owner = r_u32(target + 4396);
    if (owner)
        return owner == vehicle ? 3 : 0;
    sint32 maximum_x = r_s16(target + 944);
    sint32 maximum_y = r_s16(target + 946);
    sint32 minimum_x = r_s16(target + 936);
    sint32 maximum_z = r_s16(target + 948);
    sint32 minimum_z = r_s16(target + 940);
    sint32 minimum_y = r_s16(target + 938);
    sint16 sum_x = maximum_x + minimum_x;
    sint16 sum_y = maximum_y + minimum_y;
    sint16 sum_z = maximum_z + minimum_z;
    SVECTOR midpoint = {0};
    midpoint.vx = sum_x / 2;
    midpoint.vy = sum_y / 2;
    midpoint.vz = sum_z / 2;
    MATRIX inverse = {0};
    TransposeMatrix((MATRIX *)psx_addr(target + 1536, sizeof(MATRIX)), &inverse);
    uint32 vehicle_x = r_u32(vehicle + 1580);
    uint32 vehicle_y = r_u32(vehicle + 1584);
    uint32 target_x = r_u32(target + 1556);
    uint32 vehicle_z = r_u32(vehicle + 1588);
    uint32 target_y = r_u32(target + 1560);
    uint32 target_z = r_u32(target + 1564);
    SVECTOR relative = {0};
    relative.vx = vehicle_x - target_x;
    relative.vy = vehicle_y - target_y;
    relative.vz = vehicle_z - target_z;
    VECTOR rotated = {0};
    ApplyMatrix(&inverse, &relative, &rotated);
    VECTOR direction = {0};
    direction.vx = (uint32)rotated.vx - midpoint.vx;
    direction.vy = (uint32)rotated.vy - midpoint.vy;
    direction.vz = (uint32)rotated.vz - midpoint.vz;
    VectorNormal(&direction, &direction);
    VECTOR intersection = {0};
    sint16 face = sub_80021E44(&midpoint.vx, (const uint32 *)&direction.vx, (const sint16 *)psx_addr(target + 936, 6), (const sint16 *)psx_addr(target + 944, 6), (uint32 *)&intersection.vx);
    if (face != 2)
        return 0;
    w_u32(target + 4396, vehicle);
    return 3;
}

/* Unverified decompiler-derived draft */
uint32 sub_80030F2C(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    FUNCTION_MARKER(0x80030F2C, "SCUS_942.49");
    if (r_u8(object + 321) == 1)
        sub_8002E2D4(object, ordering_table, cursor, end);
    uint32 result = r_u16(object + 110);
    if (result)
        return result;
    uint32 geometry = r_u32(0x80089D14);
    sint32 width = r_s16(geometry + 74);
    sint32 height = r_s16(geometry + 76);
    uint32 sprite_texture = r_u32(geometry + 80);
    sub_8002A190(object + 8, width, height, 0xA00000, sprite_texture, ordering_table, cursor, 1, end);
    sub_8005B8D4();
    uint32 matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B614(view, object + 116, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 frame = r_u8(object + 329);
    uint32 textures = r_u32(object + 340);
    uint32 texture = r_u32(textures + frame * 4 + 8);
    SVECTOR vertices[4] = {{-70, 0, -400, 0}, {70, 0, -400, 0}, {-70, 0, 0, 0}, {70, 0, 0, 0}};
    sub_8002A72C(vertices, 0xA00000, texture, ordering_table, cursor, 1, end, 64);
    vertices[3].vx = 0;
    vertices[2].vx = 0;
    vertices[1].vx = 0;
    vertices[0].vx = 0;
    vertices[2].vy = 70;
    vertices[0].vy = 70;
    vertices[3].vy = -70;
    vertices[1].vy = -70;
    sub_8002A72C(vertices, 0xA00000, texture, ordering_table, cursor, 1, end, 64);
    sub_8005B978();
    result = r_u8(object + 335);
    if (result)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_80035F60(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end)
{
    FUNCTION_MARKER(0x80035F60u, "SCUS_942.49");
    if (r_u8(object + 10u) == 2u)
    {
        sint32 blend = r_s16(object + 8u);
        uint32 vertices = r_u32(object);
        uint32 color = r_u32(object + 16u);
        uint32 texture = r_u32(object + 20u);
        return sub_8002A72C((const SVECTOR *)psx_addr(vertices, 4 * sizeof(SVECTOR)), color, texture, ordering_table, cursor, blend, end, 0u);
    }
    SVECTOR vertices[4] = {{0}};
    sint32 width = r_s16(object + 4u);
    vertices[0].vx = vertices[2].vx = (sint16)(-width / 2);
    width = r_s16(object + 4u);
    vertices[1].vx = vertices[3].vx = (sint16)(width / 2);
    sint32 height = r_s16(object + 6u);
    vertices[0].vy = vertices[1].vy = (sint16)(-height / 2);
    height = r_s16(object + 6u);
    vertices[2].vy = vertices[3].vy = (sint16)(height / 2);
    sub_8005B8D4();
    SVECTOR position = {0};
    MATRIX matrix = {0};
    VECTOR translated;
    sint32 flags;
    position.vx = r_s16(object - 20u);
    position.vy = r_s16(object - 18u);
    position.vz = r_s16(object - 16u);
    RotTrans(&position, &translated, &flags);
    matrix.t[0] = translated.vx;
    matrix.t[1] = translated.vy;
    matrix.t[2] = translated.vz;
    matrix.m[0][0] = 4096;
    matrix.m[1][1] = 4096;
    matrix.m[2][2] = 4096;
    if (r_u32(0x800D2F14u) == 0u && r_u8(object + 10u) == 1u)
    {
        sub_80035E98(object, &position);
        sint32 angle = r_s16(object + 12u);
        RotMatrixZ(angle, &matrix);
    }
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    sint32 blend = r_s16(object + 8u);
    uint32 color = r_u32(object + 16u);
    uint32 texture = r_u32(object + 20u);
    uint32 result = sub_8002A72C(vertices, color, texture, ordering_table, cursor, blend, end, 0u);
    sub_8005B978();
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_80034560(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x80034560, "SCUS_942.49");
    w_u32(object, payload[0]);
    uint32 lifetime = payload[1];
    uint32 owner = r_u32(object);
    w_u32(object + 104, lifetime);
    uint32 radius = payload[3];
    uint32 position = payload[2];
    w_u32(object + 112, radius);
    w_u32(object + 116, payload[4]);
    uint32 mode = payload[5];
    w_u32(object + 4, 0);
    w_u32(object + 120, mode);
    if (owner)
    {
        for (uint32 offset = 0; offset < 32; offset += 16)
        {
            uint32 first = r_u32(owner + 1536 + offset);
            uint32 second = r_u32(owner + 1540 + offset);
            uint32 third = r_u32(owner + 1544 + offset);
            uint32 fourth = r_u32(owner + 1548 + offset);
            w_u32(object + 8 + offset, first);
            w_u32(object + 12 + offset, second);
            w_u32(object + 16 + offset, third);
            w_u32(object + 20 + offset, fourth);
        }
        uint32 x = r_u32(owner + 1556);
        uint32 y = r_u32(owner + 1560);
        uint32 z = r_u32(owner + 1564);
        w_u16(object - 20, x);
        w_u16(object - 18, y);
        w_u16(object - 16, z);
        uint32 resource = r_u32(owner + 4040);
        uint32 sound = r_u8(resource + 55);
        uint32 voice = sub_8004A294(22, sound, 5, owner, 1558);
        w_u32(object + 4, voice);
    }
    else
    {
        w_u32(object + 12, 0);
        w_u32(object + 20, 0);
        w_u32(object + 8, 4096);
        w_u32(object + 16, 4096);
        w_u16(object + 24, 4096);
        sint16 x = r_s16(position);
        sint16 y = r_s16(position + 2);
        sint16 z = r_s16(position + 4);
        w_u16(object - 20, x);
        w_u16(object - 18, y);
        w_u16(object - 16, z);
        sub_8004A294(22, 26, 0);
        w_u8(0x80089D20, 255);
        w_u8(0x80089D21, 255);
        w_u8(0x80089D22, 255);
        w_u32(0x80089838, 1);
    }
    for (uint32 index = 0; index < 16; ++index)
        w_u32(object + 100 - (index << 2), 0);
    w_u16(object + 124, -80);
    w_u16(object + 126, -80);
    w_u16(object + 128, 0);
    w_u16(object + 132, 80);
    w_u16(object + 134, -80);
    w_u16(object + 136, 0);
    w_u16(object + 140, -80);
    w_u16(object + 142, 80);
    w_u16(object + 144, 0);
    w_u16(object + 148, 80);
    w_u16(object + 150, 80);
    w_u16(object + 152, 0);
    mode = r_u32(object + 120);
    uint32 resource = r_u32(0x80089CE8);
    w_u16(object + 160, 0);
    w_u16(object + 162, 0);
    w_u32(object + 164, resource + 416);
    uint32 beam = sub_8004A294(24, object, 0, mode);
    w_u32(object + 40, beam);
    w_u16(object + 156, 1);
    w_u32(object + 108, 0);
    return 1;
}

/* Original SCUS_942.49 0x80032720, complete MIPS and pseudocode reviewed */
uint32 sub_80032720(uint32 vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80032720, "SCUS_942.49");
    /* Retain both reads in each aligned LWL/LWR pair */
    r_u32(0x80089768);
    uint32 xy = r_u32(0x80089768);
    r_u32(0x8008976C);
    uint32 zp = r_u32(0x8008976C);
    SVECTOR seed;
    seed.vx = xy;
    seed.vy = xy >> 16;
    seed.vz = zp;
    seed.pad = zp >> 16;
    MATRIX matrix = {0};
    SVECTOR position = {0};
    SVECTOR offset = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 seed_address = draft_local_address(&seed, sizeof(seed));
    uint32 offset_address = draft_local_address(&offset, sizeof(offset));
    uint32 target = sub_8002E964(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    sub_8005BB84(vehicle + 1536, seed_address, offset_address);
    offset.vx += position.vx;
    offset.vy += position.vy;
    offset.vz += position.vz;
    sub_8004A294(8, 3, 3, vehicle, target, offset_address, matrix_address, mode);
    sub_8004A294(8, 15, 19, vehicle, target, position_address, matrix_address, mode);
    sub_80026B88(vehicle, 0, &position);
    sub_8004A294(8, 15, 20, vehicle, target, position_address, matrix_address, mode);
    sub_80026B88(vehicle, 1, &position);
    sub_8004A294(8, 15, 20, vehicle, target, position_address, matrix_address, mode);
    uint32 resource = r_u32(vehicle + 4040);
    uint32 sound = r_u8(resource + 55);
    return sub_8004A294(22, sound, 5, vehicle, 1200);
}

void sub_800343BC(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    FUNCTION_MARKER(0x800343BC, "SCUS_942.49");
    uint32 matrix[8];
    SVECTOR corners[4] = {0};
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B8D4();
    sub_8005B614(view, object, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 index = 1;
    uint32 count = r_u16(object + 88);
    if (index < count)
    {
        do
        {
            uint32 point = object + 88 + 8 * index;
            sint32 first_x = r_s16(point);
            sint32 first_y = r_s16(point + 2);
            sint32 first_z = r_s16(point + 4);
            corners[0].vx = first_x;
            corners[0].vy = first_y;
            corners[0].vz = first_z;
            corners[1].vx = (sint16)(uint16)(first_x + (index == 1 ? 0 : 32));
            corners[1].vy = first_y;
            corners[1].vz = first_z;
            sint32 second_x = r_s16(point + 8);
            sint32 second_y = r_s16(point + 10);
            sint32 second_z = r_s16(point + 12);
            corners[2].vx = second_x;
            corners[2].vy = second_y;
            corners[2].vz = second_z;
            corners[3].vx = (sint16)(uint16)(second_x + 32);
            corners[3].vy = second_y;
            corners[3].vz = second_z;
            uint32 resource = r_u32(0x80089D14);
            uint32 texture = r_u32(resource + 392);
            sub_8002A72C(corners, 0x808080, texture, ordering_table, cursor, 1, end, 200);
            count = r_u16(object + 88);
            ++index;
        } while (index < count);
    }
    sub_8005B978();
}

/* Original SCUS_942.49 0x80046F1C, complete MIPS and pseudocode reviewed */
uint32 sub_80046F1C(uint32 vehicle)
{
    FUNCTION_MARKER(0x80046F1C, "SCUS_942.49");
    sint32 count = r_s32(0x800D340C);
    uint32 index = 0;
    if (count > 0)
    {
        do
        {
            uint32 entry = r_u32(0x800D3418 + (index << 2));
            if (entry == vehicle)
                goto found;
            ++index;
        } while ((sint32)index < count);
    }
    uint32 entry = r_u32(0x800D3418 + (index << 2));
    if (entry != vehicle)
        return entry;
found:
    for (uint32 i = 0; i < 5; ++i)
    {
        uint32 owner = 0x800D1DC0 + i * 108 + 104;
        if (r_u32(owner) == vehicle)
            w_u32(owner, 0);
    }
    if (r_u32(0x800D2F30))
    {
        uint32 mode = r_u32(0x800D2F2C);
        if (mode == 0)
        {
            uint32 actor_id = r_u32(vehicle + 3920);
            uint32 player = r_u32(vehicle + 3924);
            sub_80046AA8(actor_id, player);
        }
        else if (mode == 1)
        {
            uint32 actor_id = r_u32(vehicle + 3920);
            uint32 player = r_u32(vehicle + 3924);
            sub_80046ECC(actor_id, player);
        }
    }
    uint32 last = r_u32(0x800D340C) - 1;
    if ((sint32)index < (sint32)last)
    {
        do
        {
            uint32 next_index = index + 1;
            uint32 next = r_u32(0x800D3418 + (next_index << 2));
            w_u32(0x800D3418 + (index << 2), next);
            last = r_u32(0x800D340C) - 1;
            index = next_index;
        } while ((sint32)index < (sint32)last);
    }
    uint32 current_count = r_u32(0x800D340C);
    sint32 threshold = r_s32(0x800D2E90);
    w_u32(0x800D340C, current_count - 1);
    sint32 actor_id = r_s32(vehicle + 3920);
    uint32 result;
    if (actor_id < threshold)
    {
        result = r_u32(0x800D3414) - 1;
        w_u32(0x800D3414, result);
    }
    else
    {
        result = r_u32(0x800D3410) - 1;
        w_u32(0x800D3410, result);
    }
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_800150FC(MATRIX *matrix, uint32 fixed_column, uint32 other_column)
{
    FUNCTION_MARKER(0x800150FCu, "SCUS_942.49");
    sint16 other[3], cross[3], fixed[3];
    uint32 remaining_column, component;

    if (fixed_column == 0u)
        remaining_column = other_column == 1u ? 2u : 1u;
    else if (fixed_column == 1u)
        remaining_column = other_column == 0u ? 2u : 0u;
    else if (fixed_column == 2u)
        remaining_column = other_column == 0u ? 1u : 0u;
    else
    {
        /* original callers pass fixed 1 or 2 and other 0 */
        draft_unimplemented("150FC fixed column outside original call contract");
        return 0u;
    }

    for (component = 0u; component < 3u; ++component)
        other[component] = matrix->m[component][other_column];
    for (component = 0u; component < 3u; ++component)
        fixed[component] = matrix->m[component][fixed_column];
    VectorNormalSS((SVECTOR *)fixed, (SVECTOR *)fixed);
    sub_80013EC8(fixed, other, cross);
    VectorNormalSS((SVECTOR *)cross, (SVECTOR *)cross);
    sub_80013EC8(cross, fixed, other);

    for (component = 0u; component < 3u; ++component)
        matrix->m[component][other_column] = other[component];
    for (component = 0u; component < 3u; ++component)
        matrix->m[component][remaining_column] = cross[component];
    for (component = 0u; component < 3u; ++component)
        matrix->m[component][fixed_column] = fixed[component];
    return (uint16)fixed[2];
}
