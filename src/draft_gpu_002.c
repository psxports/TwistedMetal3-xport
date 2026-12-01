#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_80089888 DRAFT_U32(0x80089888u)
#define dword_8007ED54 DRAFT_U32(0x8007ED54u)
#define dword_8008988C DRAFT_U32(0x8008988Cu)
#define dword_8007ED4C DRAFT_U32(0x8007ED4Cu)
#define dword_80089E04 DRAFT_U32(0x80089E04u)
#define dword_8007EE54 DRAFT_U32(0x8007EE54u)
#define dword_8007EED4 DRAFT_U32(0x8007EED4u)
#define dword_8007EF2C DRAFT_U32(0x8007EF2Cu)
#define dword_8007ED5C DRAFT_U32(0x8007ED5Cu)
#define dword_80089DD0 DRAFT_U32(0x80089DD0u)
#define dword_80089C98 DRAFT_U32(0x80089C98u)
#define dword_8007BCE4 DRAFT_U32(0x8007BCE4u)
#define dword_80089CA0 DRAFT_U32(0x80089CA0u)
#define dword_80089E70 DRAFT_U32(0x80089E70u)
#define dword_80089CB8 DRAFT_U32(0x80089CB8u)
#define dword_8007BAD0 DRAFT_U32(0x8007BAD0u)
#define dword_80089CBC DRAFT_U32(0x80089CBCu)
#define dword_80089CF8 DRAFT_U32(0x80089CF8u)
#define dword_80089CE8 DRAFT_U32(0x80089CE8u)
#define dword_80089CF0 DRAFT_U32(0x80089CF0u)
#define dword_80089D14 DRAFT_U32(0x80089D14u)
#define dword_8007EA18 DRAFT_U32(0x8007EA18u)
#define dword_80089C80 DRAFT_U32(0x80089C80u)
#define dword_80089EA0 DRAFT_U32(0x80089EA0u)
#define dword_80089EC0 DRAFT_U32(0x80089EC0u)
#define dword_80089EBC DRAFT_U32(0x80089EBCu)
#define dword_80089E98 DRAFT_U32(0x80089E98u)

/* Unverified decompiler-derived draft */
uint32 sub_80049284(uint32 text, uint32 font, uint32 input_x, uint32 input_y, uint32 frame, uint32 ordering_table, uint32 flags, ...)
{
    FUNCTION_MARKER(0x80049284, "SCUS_942.49");
    uint32 x = input_x;
    uint32 y = input_y;
    uint32 mode_cursor = frame + 0x20A3C;
    uint32 sprite_cursor = frame + 0x20738;
    uint32 rgb[3], shadow_rgb[3], shadow_x, shadow_y;
    uint32 packet, head, tag, code, page, dither;
    va_list arguments;

    if (r_u32(mode_cursor) >= mode_cursor)
        return x;
    va_start(arguments, flags);
    if ((flags & 2) != 0)
    {
        rgb[0] = va_arg(arguments, uint32);
        rgb[1] = va_arg(arguments, uint32);
        rgb[2] = va_arg(arguments, uint32);
    }
    if ((flags & 8) != 0)
        x -= sub_80049130(font, text);
    else if ((flags & 4) != 0)
    {
        uint32 width = sub_80049130(font, text);
        sint32 half_width = (sint32)width / 2;
        x -= half_width;
    }
    if ((flags & 0x40) != 0)
        y -= r_u8(font + 20) >> 1;
    if ((flags & 0x10) != 0)
    {
        shadow_x = va_arg(arguments, uint32);
        shadow_y = va_arg(arguments, uint32);
    }
    if ((flags & 0x20) != 0)
    {
        shadow_rgb[0] = va_arg(arguments, uint32);
        shadow_rgb[1] = va_arg(arguments, uint32);
        shadow_rgb[2] = va_arg(arguments, uint32);
    }
    va_end(arguments);
    for (uint32 character = text;; ++character)
    {
        const uint8 *character_data = (const uint8 *)psx_addr(character, 1);
        if (*character_data == 0)
            break;
        uint32 advance;
        packet = r_u32(sprite_cursor);
        if (packet >= sprite_cursor)
            break;
        if (r_u32(font + 8) != 0)
            advance = sub_80048FF0(packet, font, *character_data);
        else
            advance = sub_800490BC(packet, font, *character_data);
        if ((sint32)advance < 0)
        {
            x -= advance;
            continue;
        }
        packet = r_u32(sprite_cursor);
        w_u16(packet + 8, x);
        packet = r_u32(sprite_cursor);
        w_u16(packet + 10, y);
        packet = r_u32(sprite_cursor);
        page = r_u16(font + 4);
        w_u16(packet + 14, page);
        packet = r_u32(sprite_cursor);
        code = r_u8(packet + 7);
        code = (flags & 1) != 0 ? code | 2 : code & 0xFD;
        w_u8(packet + 7, code);
        if ((flags & 2) != 0)
        {
            packet = r_u32(sprite_cursor);
            w_u8(packet + 4, rgb[0]);
            packet = r_u32(sprite_cursor);
            w_u8(packet + 5, rgb[1]);
            packet = r_u32(sprite_cursor);
            w_u8(packet + 6, rgb[2]);
            packet = r_u32(sprite_cursor);
            code = r_u8(packet + 7) & 0xFE;
        }
        else
        {
            packet = r_u32(sprite_cursor);
            code = r_u8(packet + 7) | 1;
        }
        w_u8(packet + 7, code);
        packet = r_u32(sprite_cursor);
        head = r_u32(ordering_table);
        tag = r_u32(packet);
        w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_table);
        packet = r_u32(sprite_cursor);
        w_u32(ordering_table, (head & 0xFF000000) | (packet & 0xFFFFFF));
        packet = r_u32(sprite_cursor);
        x += advance;
        w_u32(sprite_cursor, packet + 20);
    }
    packet = r_u32(mode_cursor);
    w_u8(packet + 3, 1);
    page = r_u16(font + 2);
    dither = r_u32(0x800D2EF0);
    packet = r_u32(mode_cursor);
    code = 0xE1000000 | (page & 0x9FF);
    if (dither != 0)
        code |= 0x200;
    w_u32(packet + 4, code);
    packet = r_u32(mode_cursor);
    head = r_u32(ordering_table);
    tag = r_u32(packet);
    w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_table);
    packet = r_u32(mode_cursor);
    w_u32(ordering_table, (head & 0xFF000000) | (packet & 0xFFFFFF));
    packet = r_u32(mode_cursor);
    w_u32(mode_cursor, packet + 8);
    if ((flags & 0x10) != 0)
    {
        uint32 red = 0, green = 0, blue = 0;
        if ((flags & 0x20) != 0)
        {
            red = shadow_rgb[0];
            green = shadow_rgb[1];
            blue = shadow_rgb[2];
        }
        sub_80049284(text, font, input_x + shadow_x, input_y + shadow_y, frame, ordering_table, (flags | 2) & 0xFFFFFFCF, red, green, blue);
    }
    return x;
}

/* Unverified decompiler-derived draft */
uint32 sub_80048BAC(void)
{
    FUNCTION_MARKER(0x80048BAC, "SCUS_942.49");
    DRAWENV draw_environment;
    DISPENV display_environment;
    /* at most 20 requests from 16 selections, common data and stage data */
    uint32 requests[32][2];
    sint32 last = -1;
    uint32 draw = DRAFT_LOCAL_ADDRESS(&draw_environment, sizeof(draw_environment));
    uint32 display = DRAFT_LOCAL_ADDRESS(&display_environment, sizeof(display_environment));
    /* native tag: PutDrawEnv replaces the length byte and sets all link bits */
    draw_environment.dr_env.tag = 0;
    sub_800572E4(draw, 0, 0, 320, 240);
    sub_80057398(display, 0, 0, 320, 240);
    uint32 screen_x = r_u16(0x800D2EE0);
    uint32 screen_y = r_u16(0x800D2EE4);
    display_environment.screen.w = 256;
    display_environment.screen.h = 256;
    display_environment.screen.x = (sint16)screen_x;
    display_environment.screen.y = (sint16)screen_y;
    sub_80057F80(display);
    sub_80057DB4(draw);
    if (r_u32(0x800D2F20) == 2)
    {
        if (!r_u32(0x80089888))
        {
            last = 0;
            w_u32(0x80089888, 1);
            requests[0][0] = 0x8007ED54;
            w_u32(0x8008988C, 0);
            requests[0][1] = 0x80048510;
        }
    }
    else if (!r_u32(0x8008988C))
    {
        last = 0;
        w_u32(0x8008988C, 1);
        requests[0][0] = 0x8007ED4C;
        w_u32(0x80089888, 0);
        requests[0][1] = 0x80048510;
    }
    sub_80040AD8();
    sint32 participants = r_s32(0x800D2E98);
    w_u32(0x80089E34, 0);
    sint32 selections;
    if (participants < 16 && r_u32(0x800D2EA0 + (uint32)participants * 4) < 16)
        selections = (sint32)((uint32)participants + 1);
    else
        selections = r_s32(0x800D2E98);
    uint32 selection = 0x800D2EA0;
    for (sint32 item = 0; item < selections; ++item, selection += 4)
    {
        sint32 count = r_s32(0x80089E34);
        sint32 found = 0;
        uint32 add = 1;
        if (count > 0)
        {
            uint32 kind = r_u32(selection);
            uint32 row = 0x8008A3E8;
            do
            {
                if (r_u32(row) == kind)
                    break;
                ++found;
                row += 8;
            } while (found < count);
            add = found >= r_s32(0x80089E34);
        }
        if (add)
        {
            ++last;
            uint32 count_word = r_u32(0x80089E34);
            uint32 kind = r_u32(selection);
            uint32 row = 0x8008A3E8 + count_word * 8;
            w_u32(row, kind);
            w_u32(row + 4, 0);
            w_u32(0x80089E34, count_word + 1);
            kind = r_u32(selection);
            requests[last][1] = 0x80048590;
            requests[last][0] = 0x8007EE54 + kind * 8;
        }
    }
    sint32 count = r_s32(0x80089E34);
    while (count < 16)
    {
        uint32 row = 0x8008A3E8 + (uint32)count * 8;
        ++count;
        w_u32(row, 0xFFFFFFFF);
        w_u32(row + 4, 0);
        w_u32(0x80089E34, count);
    }
    uint32 mode = r_u32(0x800D2F20);
    w_u32(0x80089E34, 0);
    uint32 stage = 8;
    if (mode != 2)
    {
        uint32 special = r_u32(0x800D2F2C);
        stage = r_u32(0x800D2E9C);
        if (special == 1)
        {
            for (uint32 item = 0; item < 3; ++item)
                if (sub_80048078(item))
                    stage = item + 8;
        }
    }
    ++last;
    requests[last][0] = 0x8007EED4 + stage * 8;
    requests[last][1] = 0x80048530;
    ++last;
    requests[last][1] = 0x8004864C;
    requests[last][0] = 0x8007EF2C + stage * 8;
    if (r_u32(0x800D2F20) == 2)
    {
        ++last;
        requests[last][0] = 0x8007ED5C;
        requests[last][1] = 0x80048A90;
    }
    w_u32(0x80089E30, 0);
    sint32 request_count = last + 1;
    for (sint32 item = 0; item < request_count; ++item)
    {
        uint32 file = requests[item][0];
        uint32 total = r_u32(0x80089E30);
        uint32 size = r_u32(file + 4);
        w_u32(0x80089E30, total + size);
    }
    w_u32(0x80089E2C, 0);
    w_u32(0x80089E28, 0);
    uint32 position = sub_80049EE8();
    for (sint32 item = 0; item < request_count; ++item)
    {
        uint32 file = requests[item][0];
        uint32 destination = position;
        uint32 completed = r_u32(0x80089E2C);
        uint32 previous_size = r_u32(0x80089E28);
        uint32 size = r_u32(file + 4);
        w_u32(0x80089E2C, completed + previous_size);
        w_u32(0x80089E28, size);
        sub_80040238(file, destination, 0x800481E8);
        uint32 callback = requests[item][1];
        if (callback)
        {
            file = requests[item][0];
            size = r_u32(file + 4);
            uint32 consumed = draft_indirect(callback, 2, position, size);
            position += consumed;
        }
        else
        {
            file = requests[item][0];
            position += r_u32(file + 4);
        }
        sub_80049F50(&position);
    }
    return sub_80049F24(position);
}

/* Original SCUS_942.49 0x80029660, complete MIPS and pseudocode reviewed */
uint32 sub_80029660(uint32 geometry, uint32 primitives, uint32 vertices, uint32 texture_index, uint32 ordering_table, uint32 *packet_pointer, uint32 packet_end)
{
    FUNCTION_MARKER(0x80029660, "SCUS_942.49");
    uint32 face_count = r_u8(geometry + 1);
    uint32 packet = *packet_pointer;
    if (packet + face_count * 52 >= packet_end)
        return 0;
    sint32 remaining = r_u8(geometry);
    uint32 primitive = primitives + r_u32(geometry + 4);
    uint32 vertex = vertices + (r_u16(geometry + 2) << 3);
    uint32 projected = 0x1F800000;
    uint32 depths = 0x1F800200;
    while (remaining > 0)
    {
        for (uint32 word = 0; word < 6; ++word)
            xport_gte_write_data(word, r_u32(vertex + (word << 2)));
        xport_gte_execute(0x4A280030);
        for (uint32 index = 0; index < 3; ++index)
            w_u32(projected + (index << 2), xport_gte_read_data(12 + index));
        for (uint32 index = 0; index < 3; ++index)
            w_u32(depths + (index << 2), xport_gte_read_data(17 + index));
        remaining -= 3;
        vertex += 24;
        projected += 12;
        depths += 12;
    }
    if (!r_u8(geometry + 1))
        return 1;
    uint32 texture_offset = texture_index * 12;
    uint32 face = 0;
    do
    {
        uint32 opcode = r_u8(primitive + 3);
        uint32 quad = opcode == 0x2C || opcode == 0x2E;
        if (!quad && opcode != 0x24 && opcode != 0x26)
            return 0;
        uint32 double_sided = r_u8(primitive + 1);
        uint32 index0 = r_u8(primitive + 4);
        uint32 index1 = r_u8(primitive + 5);
        uint32 texture = r_u32(primitive + 8) + texture_offset;
        uint32 index2 = r_u8(primitive + 6);
        uint32 screen0 = 0x1F800000 + (index0 << 2);
        uint32 screen1 = 0x1F800000 + (index1 << 2);
        uint32 screen2 = 0x1F800000 + (index2 << 2);
        xport_gte_write_data(12, r_u32(screen0));
        xport_gte_write_data(13, r_u32(screen1));
        xport_gte_write_data(14, r_u32(screen2));
        w_u32(packet + 12, r_u32(texture));
        w_u32(packet + 20, r_u32(texture + 4));
        xport_gte_execute(0x4B400006);
        sint32 depth;
        uint32 size;
        if (quad)
        {
            w_u32(packet + 8, r_u32(screen0));
            w_u32(packet + 16, r_u32(screen1));
            w_u32(packet + 24, r_u32(screen2));
            sint32 first_area = xport_gte_read_data(24);
            uint32 index3 = r_u8(primitive + 7);
            uint32 screen3 = 0x1F800000 + (index3 << 2);
            xport_gte_write_data(12, r_u32(screen3));
            w_u16(packet + 28, r_u16(texture + 8));
            w_u16(packet + 36, r_u16(texture + 10));
            xport_gte_execute(0x4B400006);
            uint32 depth0 = r_u32(0x1F800200 + (index0 << 2));
            uint32 depth1 = r_u32(0x1F800200 + (index1 << 2));
            uint32 sum = depth0 + depth1;
            uint32 depth2 = r_u32(0x1F800200 + (index2 << 2));
            uint32 depth3 = r_u32(0x1F800200 + (index3 << 2));
            sum += depth2;
            sum += depth3;
            depth = (sint32)sum >> 4;
            sint32 second_area = xport_gte_read_data(24);
            if ((!double_sided && second_area > 0 && first_area <= 0) || depth < 41)
            {
                primitive += 12;
                ++face;
                continue;
            }
            uint32 gray = r_u8(primitive);
            w_u8(packet + 6, gray);
            w_u8(packet + 5, gray);
            w_u8(packet + 4, gray);
            uint32 last_screen = r_u32(screen3);
            w_u8(packet + 7, opcode);
            w_u32(packet + 32, last_screen);
            size = 40;
        }
        else
        {
            uint32 depth0 = r_u32(0x1F800200 + (index0 << 2));
            uint32 depth1 = r_u32(0x1F800200 + (index1 << 2));
            uint32 depth2 = r_u32(0x1F800200 + (index2 << 2));
            uint32 sum = depth0 + depth1 + depth2 + depth0;
            depth = (sint32)sum >> 4;
            sint32 area = xport_gte_read_data(24);
            w_u16(packet + 28, r_u16(texture + 8));
            if ((!double_sided && area <= 0) || depth < 41)
            {
                primitive += 12;
                ++face;
                continue;
            }
            w_u32(packet + 8, r_u32(screen0));
            w_u32(packet + 16, r_u32(screen1));
            w_u32(packet + 24, r_u32(screen2));
            uint32 gray = r_u8(primitive);
            w_u8(packet + 7, opcode);
            w_u8(packet + 6, gray);
            w_u8(packet + 5, gray);
            w_u8(packet + 4, gray);
            size = 32;
        }
        uint32 limit = r_u32(0x80089DD0);
        if (depth >= (sint32)limit)
            depth = limit - 1;
        primitive += 12;
        uint32 bucket = ordering_table + ((uint32)depth << 2);
        uint32 old_link = r_u32(bucket);
        uint32 tag = (old_link & 0xFFFFFF) | ((size == 40 ? 9 : 7) << 24);
        uint32 link = packet & 0xFFFFFF;
        w_u32(packet, tag);
        packet += size;
        w_u32(bucket, link);
        *packet_pointer = packet;
        ++face;
    } while (face < r_u8(geometry + 1));
    return 1;
}

/* Unverified decompiler-derived draft */
uint32 sub_80033F18(uint32 object)
{
    FUNCTION_MARKER(0x80033F18, "SCUS_942.49");
    uint32 source = r_u32(object + 64);
    sint16 source_x = r_s16(source - 20);
    sint16 source_y = r_s16(source - 18);
    sint16 source_z = r_s16(source - 16);
    w_u16(object + 72, source_x);
    w_u16(object + 74, source_y);
    w_u16(object + 76, source_z);
    uint32 target = r_u32(object + 68);
    if (target && sub_800470DC(target))
    {
        sint16 x = r_s16(target - 20);
        sint16 y = r_s16(target - 18);
        sint16 z = r_s16(target - 16);
        w_u16(object + 80, x);
        w_u16(object + 82, y);
        w_u16(object + 84, z);
    }
    else
    {
        SVECTOR offset, rotated;
        uint32 cosine = rcos((sint32)(r_u32(object + 92) << 7));
        offset.vx = (sint32)((cosine << 10) + 2048) >> 12;
        offset.vy = 64;
        uint32 sine = rsin((sint32)(r_u32(object + 92) << 7));
        offset.vz = (sint32)((sine << 10) + 2048) >> 12;
        offset.pad = 0;
        ApplyMatrixSV((MATRIX *)psx_addr(source + 8, sizeof(MATRIX)), &offset, &rotated);
        sint16 x = source_x + rotated.vx;
        sint16 y = source_y + rotated.vy;
        sint16 z = source_z + rotated.vz;
        w_u16(object + 80, x);
        w_u16(object + 82, y);
        w_u16(object + 84, z);
    }
    sint32 end_x = r_s16(object + 80);
    sint32 start_x = r_s16(object + 72);
    sint32 start_y = r_s16(object + 74);
    sint32 start_z = r_s16(object + 76);
    sint32 delta_start_x = r_s16(object + 72);
    w_u16(object + 88, 0);
    w_u32(object + 20, start_x);
    w_u32(object + 24, start_y);
    w_u32(object + 28, start_z);
    sint32 end_y = r_s16(object + 82);
    sint32 end_z = r_s16(object + 84);
    sint32 delta_start_y = r_s16(object + 74);
    sint32 delta_start_z = r_s16(object + 76);
    VECTOR direction;
    direction.vx = end_x - delta_start_x;
    direction.vy = end_y - delta_start_y;
    direction.vz = end_z - delta_start_z;
    sint32 length = sub_80013D64((const uint32 *)&direction.vx);
    sint32 spread = length / 2;
    if (spread < 40)
        spread = 40;
    w_u16(object + (r_u16(object + 88) << 3) + 96, 0);
    w_u16(object + (r_u16(object + 88) << 3) + 98, 0);
    w_u16(object + (r_u16(object + 88) << 3) + 100, 0);
    sint32 minimum_step = length / 16;
    if (minimum_step < 40)
        minimum_step = 40;
    uint16 next_count = r_u16(object + 88) + 1;
    w_u16(object + 88, next_count);
    uint32 distance = 0;
    while (next_count < 15 && (sint32)distance < length)
    {
        sint32 random = sub_80039FD4();
        sint32 step = random % spread;
        if (step < minimum_step)
            step = minimum_step;
        distance += step;
        if ((sint32)distance >= length)
        {
            w_u16(object + (r_u16(object + 88) << 3) + 96, 0);
            distance = length;
            w_u16(object + (r_u16(object + 88) << 3) + 100, 0);
        }
        else
        {
            random = sub_80039FD4();
            uint32 point = object + (r_u16(object + 88) << 3);
            sint32 jitter_divisor = spread / 8;
            w_u16(point + 96, random % jitter_divisor);
            random = sub_80039FD4();
            point = object + (r_u16(object + 88) << 3);
            w_u16(point + 100, random % jitter_divisor);
        }
        w_u16(object + (r_u16(object + 88) << 3) + 98, distance);
        next_count = r_u16(object + 88) + 1;
        w_u16(object + 88, next_count);
    }
    VectorNormal(&direction, &direction);
    w_u16(object + 2, direction.vx);
    w_u16(object + 8, direction.vy);
    w_u16(object + 14, direction.vz);
    w_u16(object + 6, 0);
    w_u16(object, direction.vz);
    w_u16(object + 12, 0u - direction.vx);
    sub_800150FC((MATRIX *)psx_addr(object, 18), 1, 0);
    sint16 x = r_s16(object + 80);
    sint16 y = r_s16(object + 82);
    sint16 z = r_s16(object + 84);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    uint32 frame = r_u32(object + 92) + 1;
    w_u32(object + 92, frame);
    return frame;
}

/* Unverified decompiler-derived draft */
uint32 sub_800443DC(uint32 id, uint32 explicit_spawn, uint32 x, uint32 y, uint32 z, uint32 axis_x, uint32 axis_y, uint32 axis_z)
{
    FUNCTION_MARKER(0x800443DC, "SCUS_942.49");
    uint32 role = 2;
    uint32 selected = 0;
    uint32 slot = id;
    sint16 position[3];
    sint16 direction[3];
    if (r_u32(0x800D2F18) != 1)
    {
        uint32 setting = r_u32(0x800D2F2C);
        uint32 players = r_u32(0x800D2E90);
        uint32 eligible;
        if (!setting)
        {
            uint32 maximum = players + r_u32(0x800D2F38);
            eligible = (sint32)id < (sint32)maximum;
        }
        else
            eligible = (sint32)id < (sint32)players;
        if (eligible)
            role = (sint32)id < r_s32(0x800D2E90);
    }
    if (explicit_spawn)
    {
        position[0] = x;
        position[1] = y;
        position[2] = z;
        direction[0] = axis_x;
        direction[1] = axis_y;
        direction[2] = axis_z;
    }
    else
    {
        if (r_u32(0x800D340C))
        {
            sint32 farthest = 0;
            for (uint32 index = 0; index < 64; ++index)
            {
                uint32 spawn = r_u32(0x80089C98) + 0x2000 + index * 16;
                if (!r_s16(spawn) && !r_s16(spawn + 4))
                    continue;
                sint32 nearest = 0x7FFFFFFF;
                uint32 other = 0;
                sint32 count = r_s32(0x800D340C);
                if (count > 0)
                {
                    do
                    {
                        uint32 vehicle = r_u32(0x800D3418 + other * 4);
                        sint32 vx = r_s16(vehicle - 20);
                        sint32 vy = r_s16(vehicle - 18);
                        uint32 world = r_u32(0x80089C98);
                        sint32 vz = r_s16(vehicle - 16);
                        spawn = world + 0x2000 + index * 16;
                        sint32 sx = r_s16(spawn);
                        sint32 sy = r_s16(spawn + 2);
                        sint32 sz = r_s16(spawn + 4);
                        sint16 dx = vx - sx;
                        sint16 dy = vy - sy;
                        sint16 dz = vz - sz;
                        sint32 distance = sub_80015764(dx, dy, dz);
                        if (distance < nearest)
                            nearest = distance;
                        count = r_s32(0x800D340C);
                        ++other;
                    } while ((sint32)other < count);
                }
                if (farthest < nearest)
                {
                    farthest = nearest;
                    selected = index;
                }
            }
        }
        else
        {
            uint32 spawn;
            do
            {
                sint32 random = sub_80039FD4();
                selected = random % 64;
                spawn = r_u32(0x80089C98) + 0x2000 + selected * 16;
            } while (!r_s16(spawn) && !r_s16(spawn + 4));
        }
        uint32 spawn = r_u32(0x80089C98) + 0x2000 + selected * 16;
        position[0] = r_u16(spawn);
        position[2] = r_u16(spawn + 4);
        uint32 ground = sub_800133FC(position[0], position[2]);
        spawn = r_u32(0x80089C98) + 0x2000 + selected * 16;
        position[1] = ground - 96;
        direction[0] = r_s16(spawn + 8);
        direction[2] = r_s16(spawn + 12);
        direction[1] = 0;
    }
    if (r_u32(0x800D2E8C) && sub_800474AC() == 1)
    {
        sint32 players = r_s32(0x800D2E90);
        if ((sint32)id < players)
        {
            slot = id + r_u32(0x800D2E88);
            if ((sint32)slot >= players)
                slot = id - r_u32(0x800D2E8C);
        }
    }
    uint32 type = r_u32(0x800D2EA0 + slot * 4);
    return sub_8004A294(0, type, id, slot, role, (const sint16 *)position, (const sint16 *)direction);
}

/* Original SCUS_942.49 0x80016458, complete MIPS and pseudocode reviewed */
uint32 sub_80016458(uint32 node, uint32 excluded, const uint32 *query)
{
    FUNCTION_MARKER(0x80016458, "SCUS_942.49");
    for (;;)
    {
        if (r_u8(node + 2))
        {
            uint32 child_number;
            for (child_number = 0; child_number < 4; ++child_number)
            {
                uint32 order = (uint8)query[6];
                uint32 slot = r_u8(0x8007BCE4 + order * 4 + child_number);
                sint32 child_index = r_s16(node + 12 + slot * 2);
                uint32 model = query[0];
                uint32 children = r_u32(model + 36);
                uint32 child = children + child_index * 28;
                if (child == excluded)
                    continue;
                sint32 side = 65536 >> (r_u8(child + 3) & 31);
                sint32 enter = 0;
                sint32 exit = 4096;
                uint32 intersects = 1;
                uint32 slab;
                for (slab = 0; slab < 4; ++slab)
                {
                    uint32 coordinate_offset = slab < 2 ? 4 : 6;
                    uint32 delta_offset = slab < 2 ? 12 : 16;
                    sint32 direction;
                    sint32 distance;
                    if (slab & 1)
                    {
                        uint32 reversed = 0 - query[delta_offset / 4];
                        direction = reversed;
                        sint32 bound = r_s16(child + coordinate_offset);
                        sint32 origin = (sint16)(query[1] >> (coordinate_offset == 4 ? 0 : 16));
                        distance = origin - (bound + side);
                    }
                    else
                    {
                        sint32 bound = r_s16(child + coordinate_offset);
                        sint32 origin = (sint16)(query[1] >> (coordinate_offset == 4 ? 0 : 16));
                        direction = (sint32)query[delta_offset / 4];
                        distance = bound - origin;
                    }
                    if (direction < 0)
                    {
                        sint32 parameter = (distance * 4096) / direction;
                        if (parameter < enter)
                        {
                            intersects = 0;
                            break;
                        }
                        if (slab < 3 && parameter < exit)
                            exit = parameter;
                    }
                    else if (direction > 0)
                    {
                        sint32 parameter = (distance * 4096) / direction;
                        if (parameter > exit)
                        {
                            intersects = 0;
                            break;
                        }
                        if (slab < 3 && parameter > enter)
                            enter = parameter;
                    }
                    else if (distance > 0)
                    {
                        intersects = 0;
                        break;
                    }
                }
                if (intersects)
                {
                    uint32 result = sub_80016458(child, 0, query);
                    if (result)
                        return result;
                }
            }
        }
        else
        {
            sint32 edge_number = r_u8(node) - 1;
            while (edge_number >= 0)
            {
                uint32 indices = r_u32(node + 20);
                uint32 model = query[0];
                uint32 edge_index = r_u16(indices + (uint32)edge_number * 2);
                uint32 edges = r_u32(model + 32);
                uint32 edge = edges + edge_index * 8;
                if (r_u8(edge) && sub_80015FB8(edge, query))
                    return edge;
                --edge_number;
            }
        }
        sint32 parent_index = r_s16(node + 10);
        if (parent_index < 0 || !excluded)
            return 0;
        excluded = node;
        uint32 model = query[0];
        uint32 children = r_u32(model + 36);
        node = children + parent_index * 28;
    }
}

/* Unverified decompiler-derived draft */
uint32 sub_8004864C(uint32 asset, uint32 result)
{
    FUNCTION_MARKER(0x8004864C, "SCUS_942.49");
    static const uint32 pointer_offsets[8] = {0x188, 0x50, 0xB8, 0x120, 0x1F0, 0x258, 0x2C0, 0x328};
    uint32 offset, next_offset, data, colors, count, start, end, extra;
    uint32 table, geometry, pointer, value, relocation_base;
    uint32 index, group, column;

    offset = r_u32(asset);
    sub_80012EB4(asset + offset);
    offset = r_u32(asset + 4);
    w_u32(0x80089CA0, asset + offset);
    if (r_u32(0x800D2F20) == 2 || (r_u32(0x800D2F2C) == 1 && sub_80048078(0) != 0))
    {
        data = r_u32(0x80089CA0);
        colors = data + 216;
        w_u32(0x80089E70, data + 200);
    }
    else
        colors = r_u32(0x80089CA0) + 200;
    w_u32(0x80089CB8, colors);
    if (r_u32(0x800D2F2C) == 1)
    {
        for (index = 0; index < 3; ++index)
        {
            if (sub_80048078(index) != 0)
                sub_80048094(index);
        }
    }
    offset = r_u32(asset + 8);
    next_offset = r_u32(asset + 12);
    colors = offset == next_offset ? 0x8007BAD0 : asset + offset;
    w_u32(0x80089CBC, colors);
    offset = r_u32(asset + 12);
    sub_8001590C(asset + offset);
    offset = r_u32(asset + 16);
    next_offset = r_u32(asset + 20);
    sub_8003E0FC(offset == next_offset ? 0 : asset + offset);
    data = asset + r_u32(asset + 20);
    count = r_u32(data + 0x88);
    start = data + 0x9C;
    w_u32(data + 0x90, start);
    w_u32(data + 0x94, start + count * 20);
    offset = r_u32(asset + 24);
    w_u32(0x80089CF8, data);
    table = asset + offset;
    w_u32(0x80089CE8, table);
    w_u32(table + 0x270, table + 0x274);
    for (group = 0; group < 6; ++group)
    {
        for (column = 0; column < 24; ++column)
        {
            pointer = table + group * 104 + column * 4 + 8;
            value = r_u32(pointer);
            if ((value & 0x80000000) == 0)
            {
                relocation_base = r_u32(table + 0x270);
                w_u32(pointer, value + relocation_base);
            }
        }
    }
    table = r_u32(0x80089CE8);
    offset = r_u32(asset + 28);
    w_u32(0x80089CF0, table);
    geometry = asset + offset;
    count = r_u32(geometry + 0x388);
    start = geometry + 0x39C;
    w_u32(geometry + 0x390, start);
    end = start + count * 12;
    extra = r_u32(geometry + 0x38C);
    count = r_u32(geometry + 0x388);
    w_u32(0x80089D14, geometry);
    w_u32(geometry + 0x394, end);
    w_u32(geometry + 0x398, end + extra * 8);
    index = 0;
    if (count != 0)
    {
        do
        {
            start = r_u32(geometry + 0x390);
            pointer = start + index * 12 + 8;
            value = r_u32(pointer);
            if ((value & 0x80000000) == 0)
            {
                relocation_base = r_u32(geometry + 0x398);
                w_u32(pointer, value + relocation_base);
            }
            count = r_u32(geometry + 0x388);
            ++index;
        } while (index < count);
    }
    geometry = r_u32(0x80089D14);
    for (index = 0; index < 24; ++index)
    {
        for (column = 0; column < 8; ++column)
        {
            pointer = geometry + index * 4 + pointer_offsets[column];
            value = r_u32(pointer);
            if ((value & 0x80000000) == 0)
            {
                relocation_base = r_u32(geometry + 0x398);
                w_u32(pointer, value + relocation_base);
            }
        }
    }
    return result;
}

/* Unverified decompiler-derived draft */
/* Original SCUS_942.49 0x8002EAE0, complete MIPS and pseudocode reviewed */
uint32 sub_8002EAE0(uint32 object)
{
    FUNCTION_MARKER(0x8002EAE0, "SCUS_942.49");
    if (r_u16(object + 110))
    {
        if (r_u8(object + 321) == 1)
            sub_8002DF70(object);
        uint32 age = r_u32(object + 148) + 1;
        uint16 countdown = r_u16(object + 110) - 1;
        w_u16(object + 110, countdown);
        w_u32(object + 148, age);
        return countdown ? age : sub_8004A570(object);
    }
    uint32 radius = r_u16(object + 104);
    uint32 moving = sub_80026F98(object, object, radius, radius);
    sint32 x = r_s16(object + 8);
    sint32 y = r_s16(object + 10);
    sint32 z = r_s16(object + 12);
    w_u32(object + 136, x);
    w_u32(object + 140, y);
    w_u32(object + 144, z);
    if (!moving)
        return sub_8002DEA4(object);
    uint32 target = r_u32(object + 164);
    uint32 strength = r_u16(object + 108);
    if (target && !sub_800470DC(target))
        target = 0;
    if (strength && target)
    {
        sint32 target_y = r_s16(target - 18);
        sint32 target_z = r_s16(target - 16);
        sint32 target_x = r_s16(target - 20);
        uint32 position_x = r_u32(object + 136);
        uint32 position_y = r_u32(object + 140);
        uint32 position_z = r_u32(object + 144);
        uint32 delta[3];
        delta[0] = target_x - position_x;
        delta[1] = target_y - position_y;
        delta[2] = target_z - position_z;
        sint16 direction[4] = {0};
        sint16 desired[4] = {0};

        uint32 desired_address = draft_local_address(desired, sizeof(desired));
        VectorNormalSS((SVECTOR *)psx_addr(object + 16, sizeof(SVECTOR)), (SVECTOR *)direction);
        VectorNormalS((VECTOR *)delta, (SVECTOR *)desired);
        if (r_u16(object + 322))
        {
            uint32 age = r_u32(object + 148);
            uint32 period = r_u16(object + 322);
            uint32 difference = (age << 1) - period;
            uint32 mask = (sint32)difference >> 31;
            uint32 magnitude = 0 - (difference & mask);
            if (magnitude)
            {
                sint32 random = sub_80039FD4();
                sint32 divisor = magnitude;
                sint32 remainder = random % divisor;
                uint32 angle = magnitude + remainder;
                if (angle & 1)
                    angle = 0 - angle;
                sub_80031B90(desired_address, angle);
            }
        }
        uint32 weight;
        if (r_u8(object + 334))
            weight = 4096;
        else
        {
            uint32 dot = 0;
            for (uint32 i = 0; i < 3; ++i)
            {
                uint32 product = direction[i] * desired[i];
                dot += product;
            }
            sint32 projection = (sint32)(dot + 2048) >> 12;
            uint32 negative = -projection;
            uint32 mask = (sint32)negative >> 31;
            weight = 0 - (negative & mask);
        }
        uint32 scaled = (sint32)(weight * strength + 2048) >> 12;
        uint32 adjustment[3];

        sub_80013FB4(adjustment, scaled, desired);
        direction[0] = direction[0] + adjustment[0];
        direction[2] = direction[2] + adjustment[2];
        direction[1] = direction[1] + adjustment[1];
        VectorNormalSS((SVECTOR *)direction, (SVECTOR *)direction);
        uint32 velocity[3];

        uint32 speed = r_u16(object + 112);
        sub_80013FB4(velocity, speed, direction);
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
    }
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

/* Original SCUS_942.49 0x8002DF70, complete MIPS and pseudocode reviewed */
uint32 sub_8002DF70(uint32 object)
{
    FUNCTION_MARKER(0x8002DF70, "SCUS_942.49");
    uint32 kind = r_u8(object + 321);
    if (kind == 2 || kind == 3)
    {
        SVECTOR velocity = {0};
        velocity.vx = r_s16(object + 16) / 4;
        velocity.vy = kind == 2 ? -256 : -64;
        velocity.vz = r_s16(object + 20) / 4;
        uint32 effect_kind = kind == 2 ? 2 : 5;
        uint32 size = r_u16(object + 266);
        uint32 velocity_address = draft_local_address(&velocity, sizeof(velocity));
        return sub_800276AC(object + 8, effect_kind, size, 0, velocity_address, 0xFFFFFFFE);
    }
    uint32 interval = r_u8(object + 317);
    uint32 age = r_u32(object + 148);
    uint32 remainder = interval ? age % interval : age;
    if (!remainder)
    {
        uint32 previous = r_u16(object + 216);
        sint32 count = r_u8(object + 316);
        uint16 next = previous + 1;
        w_u16(object + 216, next);
        if ((sint16)next >= count)
            w_u16(object + 216, 0);
    }
    SVECTOR axis = {0};
    uint32 axis_address = draft_local_address(&axis, sizeof(axis));
    uint32 result = 0;
    for (uint32 vertex = 0; vertex < 3; ++vertex)
    {
        uint32 size = r_u16(object + 266);
        if (vertex == 0)
        {
            axis.vx = -(sint32)size;
            axis.vy = 0;
        }
        else if (vertex == 1)
        {
            axis.vx = size;
            axis.vy = 0;
        }
        else
        {
            axis.vx = 0;
            axis.vy = size;
        }
        axis.vz = -(sint32)size;
        uint32 offset = 168 + vertex * 50;
        sint32 index = r_s16(object + 216);
        uint32 output = object + index * 6 + offset;
        sub_8005BB84(object + 116, axis_address, output);
        for (uint32 component = 0; component < 3; ++component)
        {
            index = r_s16(object + 216);
            uint32 position = r_u16(object + 136 + component * 4);
            result = object + index * 6;
            uint32 point_address = result + offset + component * 2;
            uint32 point = r_u16(point_address);
            w_u16(point_address, point + position);
        }
    }
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_8004531C(void)
{
    FUNCTION_MARKER(0x8004531C, "SCUS_942.49");
    sint32 living = sub_80046840();
    uint32 world = r_u32(0x80089CBC);
    sint32 threshold = r_u8(world + 299);
    if (threshold >= living && !r_u32(0x800D2F50))
    {
        uint32 capacity = r_u8(world + 298);
        uint32 players = r_u32(0x800D2E90);
        uint32 others = r_u32(0x800D2F38);
        uint32 total = r_u32(0x800D2E98);
        if ((sint32)(capacity + players + others) < (sint32)total)
        {
            w_u32(0x800D2F48, 1);
            sub_8004A294(12, 90, 0x80045314, 2, 0x800D2F48, 0);
            world = r_u32(0x80089CBC);
            w_u32(0x800D2F50, 1);
            capacity = r_u8(world + 298);
            players = r_u32(0x800D2E90);
            others = r_u32(0x800D2F38);
            total = r_u32(0x800D2E98);
            uint32 index = capacity + players + others;
            if ((sint32)index < (sint32)total)
            {
                do
                {
                    sub_800443DC(index, 0, 0, 0, 0, 0, 0, 0);
                    total = r_u32(0x800D2E98);
                    ++index;
                } while ((sint32)index < (sint32)total);
            }
            living = sub_80046840();
        }
    }
    uint32 active = r_u32(0x800D3414);
    if (active && living)
    {
        uint32 pending = r_u32(0x800D2F54);
        if (!pending)
            return 0;
        if (living > 0)
        {
            w_u32(0x800D2F54, 0);
            w_u32(0x800D2F58, 1);
        }
        return 1;
    }
    uint32 next_mode;
    if (!living)
    {
        uint32 total = r_u32(0x800D2E98);
        if ((sint32)total < 16 && r_u32(0x800D2EA0 + total * 4) < 16)
        {
            uint32 pending = r_u32(0x800D2F54);
            if (pending)
                return pending;
            if (!r_u32(0x800D2F58))
            {
                w_u32(0x800D2F54, 1);
                sub_8004A294(12, 240, 0x800443DC, 8, total, 0, 0, 0, 0, 0, 0, 0);
                uint32 tracks = sub_800435F0();
                uint32 stage = r_u32(0x800D2E9C);
                uint32 offset = r_u32(0x8007EA1C + stage * 8);
                stage = r_u32(0x800D2E9C);
                return sub_8004A294(12, 120, 0x800435FC, 4, 2, 0x8003A014, tracks - (offset + 24), stage);
            }
            w_u32(0x800D2F58, 0);
        }
        next_mode = 3;
        if (r_u32(0x800D2E9C) == 7)
        {
            next_mode = r_u32(0x800D2EF4) ? 1 : 4;
            uint32 players = r_u32(0x800D2E90);
            uint32 others = r_u32(0x800D2F38);
            if (players + others == 1 && r_u32(0x800D2F10))
                w_u32(0x800D2F5C, r_u32(0x800D2EA0) + 2);
            w_u32(0x800D2F40, 1);
        }
        else
            w_u32(0x800D2F44, 1);
    }
    else
    {
        uint32 players = r_u32(0x800D2E90);
        uint32 others = r_u32(0x800D2F38);
        uint32 total = players + others;
        uint32 finished = 1;
        for (uint32 index = 0; (sint32)index < (sint32)total; ++index)
            if (!r_u32(0x800D3018 + index * 144))
                finished = 0;
        if (!finished)
            return 0x800D0000;
        next_mode = r_u32(0x800D2EF4) ? 1 : 4;
    }
    sub_8004A294(12, 120, 0x800443D0, 1, next_mode);
    w_u32(0x800D2F30, 0);
    return 0x800D0000;
}

/* Unverified decompiler-derived draft */

/* Unverified decompiler-derived draft */
void sub_80045684(void)
{
    FUNCTION_MARKER(0x80045684, "SCUS_942.49");
    if (r_u32(0x800D2F78))
    {
        if (!r_u32(0x800D2F7C))
            return;
        sint32 count = r_s32(0x800D2E90);
        uint32 pressed = 0;
        for (uint32 index = 0; (sint32)index < count; ++index)
            if (r_u16(0x800D1D08 + index * 24) & 64)
                pressed = 1;
        if (pressed)
        {
            uint32 next = r_u32(0x800D2F78);
            sub_8004A294(12, 60, 0x800443D0, 1, next);
            sub_8004A294(22, 17, 0);
            w_u32(0x800D2F74, 0);
            w_u32(0x800D2F30, 0);
        }
        return;
    }
    uint32 active = r_u32(0x800D3414);
    if (active)
    {
        if (active != 1 || r_u32(0x800D3410))
            return;
    }
    if (active == 1 && r_u32(0x800D2E90) == 1 && !r_u32(0x800D2E94))
        return;
    uint32 winner = 0xFFFFFFFF;
    sint32 count = r_s32(0x800D340C);
    for (uint32 index = 0; (sint32)index < count; ++index)
    {
        uint32 vehicle = r_u32(0x800D3418 + index * 4);
        if (r_s8(vehicle + 3328) == 1)
            winner = r_u32(vehicle + 3924);
    }
    if (r_u32(0x800D3414) == 1)
    {
        uint32 address = 0x800D3010 + winner * 144;
        w_u32(0x800D2F70, winner);
        uint32 wins = r_u32(address);
        w_u32(address, wins + 1);
    }
    uint32 index = 0;
    count = r_s32(0x800D2E90);
    if (count > 0)
    {
        do
        {
            if (index != winner)
            {
                uint32 address = 0x800D3014 + index * 144;
                uint32 losses = r_u32(address);
                w_u32(address, losses + 1);
            }
            count = r_s32(0x800D2E90);
            ++index;
        } while ((sint32)index < count);
    }
    uint32 rounds = r_u32(0x800D2F80);
    w_u32(0x800D2F74, 1);
    w_u32(0x800D2F80, rounds + 1);
    sub_8004A294(12, 150, 0x80045314, 2, 0x800D2F7C, 1);
    if (r_u32(0x800D2F18) == 1)
    {
        uint32 next = r_u32(0x800D2EF4) ? 1 : 4;
        sub_8004A294(12, 120, 0x800443D0, 1, next);
        w_u32(0x800D2F30, 0);
        return;
    }
    uint32 win_limit = r_u32(0x800D2F64);
    w_u32(0x800D2F78, 3);
    if (!win_limit)
    {
        uint32 limit = r_u32(0x800D2F68);
        if (!limit)
            return;
        rounds = r_u32(0x800D2F80);
        if (rounds == limit)
        {
            uint32 next = r_u32(0x800D2EF4) ? 1 : 4;
            w_u32(0x800D2F78, next);
        }
        return;
    }
    count = r_s32(0x800D2E90);
    if (count > 0)
    {
        uint32 limit = r_u32(0x800D2F68);
        for (index = 0; (sint32)index < count; ++index)
        {
            if (r_u32(0x800D3010 + index * 144) == limit)
            {
                uint32 next = r_u32(0x800D2EF4) ? 1 : 4;
                w_u32(0x800D2F78, next);
            }
        }
    }
}
