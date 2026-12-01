#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_8007F294 DRAFT_U32(0x8007F294u)
#define dword_8007F298 DRAFT_U32(0x8007F298u)
#define dword_8007F29C DRAFT_U32(0x8007F29Cu)
#define dword_80089F00 DRAFT_U32(0x80089F00u)
#define dword_800896B4 DRAFT_U32(0x800896B4u)
#define dword_8007BC74 DRAFT_U32(0x8007BC74u)
#define dword_8007BCB4 DRAFT_U32(0x8007BCB4u)

/* Original SCUS_942.49 0x8001B100, complete MIPS and pseudocode reviewed */
uint32 sub_8001B100(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001B100, "SCUS_942.49");
    uint8 hit_flags[12] = {0};
    uint32 total_weight = 0;
    uint32 record = r_u32(vehicle + 3692);
    while (record)
    {
        uint32 resource = r_u32(vehicle + 4040);
        sint32 limit = r_s16(resource + 120);
        sint32 angle = r_s16(record + 6);
        uint32 group;
        if (-limit < angle && angle < limit)
            group = 0;
        else
        {
            limit = r_s16(resource + 122);
            angle = r_s16(record + 6);
            if (-limit < angle && angle < limit)
                group = 3;
            else
            {
                resource = r_u32(vehicle + 4040);
                angle = r_s16(record + 6);
                limit = r_s16(resource + 124);
                if (angle > limit || angle < -limit)
                    group = 6;
                else
                {
                    limit = r_s16(resource + 126);
                    if (angle <= limit && angle >= -limit)
                        goto next_record;
                    group = 9;
                }
            }
        }
        sint32 distance = r_s16(record + 4);
        sint32 near_limit = r_s16(resource + 128);
        uint32 band;
        if (distance < near_limit)
            band = 0;
        else
        {
            sint32 middle_limit = r_s16(resource + 130);
            if (distance < middle_limit)
                band = 1;
            else
            {
                sint32 far_limit = r_s16(resource + 132);
                if (distance >= far_limit)
                    goto next_record;
                band = 2;
            }
        }
        hit_flags[group + band] = 1;
        total_weight += r_u32(vehicle + 3444 + 20 * (group + band));
    next_record:
        record = r_u32(record + 12);
    }
    w_u32(vehicle + 3956, hit_flags[0] || hit_flags[1]);
    if (hit_flags[0] || hit_flags[1] || hit_flags[2] || hit_flags[6] || hit_flags[7] || hit_flags[8])
    {
        if (r_s16(vehicle + 3420) >= 0)
        {
            uint32 remaining = r_u16(vehicle + 3422) - 1;
            w_u16(vehicle + 3422, remaining);
            if ((sint16)remaining < 0)
            {
                w_u32(vehicle + 3996, 0);
                sint32 random = sub_80039FD4();
                sint32 divisor = r_s16(vehicle + 3420);
                sint32 remainder = divisor ? random % divisor : random;
                w_u16(vehicle + 3422, remainder);
                return random;
            }
        }
        if (r_s16(vehicle + 3424) >= 0)
        {
            uint32 remaining = r_u16(vehicle + 3426) - 1;
            w_u16(vehicle + 3426, remaining);
            if ((sint16)remaining < 0)
            {
                w_u32(vehicle + 3996, 3);
                sint32 random = sub_80039FD4();
                sint32 divisor = r_s16(vehicle + 3424);
                sint32 remainder = divisor ? random % divisor : random;
                w_u16(vehicle + 3426, remainder + 225);
                return random;
            }
        }
    }
    if (r_u32(vehicle + 4208))
    {
        sint32 timer = r_s16(vehicle + 3414);
        uint32 timer_bits = r_u16(vehicle + 3414);
        if (timer >= 0)
        {
            sint32 target_x = r_s16(vehicle + 3432);
            sint32 own_x = r_s16(vehicle + 3348);
            sint32 target_z = r_s16(vehicle + 3434);
            sint32 own_z = r_s16(vehicle + 3350);
            if (timer)
                w_u16(vehicle + 3414, timer_bits - 1);
            sint32 distance = sub_80015724(target_x - own_x, target_z - own_z);
            uint32 resource = r_u32(vehicle + 4040);
            sint32 limit = r_s16(resource + 380);
            if (limit < distance)
            {
                uint32 blocked = 1;
                if (timer)
                {
                    uint32 model = r_u32(vehicle + 3436);
                    sint32 radius = r_s16(resource + 382);
                    blocked = sub_8001BC78(vehicle, model, vehicle + 3432, radius);
                }
                if (blocked)
                {
                    w_u32(vehicle + 3968, 5);
                    w_u32(vehicle + 3952, 1);
                    w_u16(vehicle + 3414, -1);
                    return -1;
                }
            }
        }
    }
    else
        w_u16(vehicle + 3414, -1);
    uint16 point[2];
    uint32 target = r_u32(vehicle + 4256);
    if (target)
    {
        point[0] = r_u16(target + 8);
        target = r_u32(vehicle + 4256);
        point[1] = r_u16(target + 12);
        sint32 own_x = r_s16(vehicle + 3348);
        sint32 own_z = r_s16(vehicle + 3350);
        sint32 distance = sub_80015724((sint16)point[0] - own_x, (sint16)point[1] - own_z);
        uint32 resource = r_u32(vehicle + 4040);
        sint32 limit = r_s16(resource + 384);
        if (limit < distance)
        {
            uint32 model = r_u32(vehicle + 3396);
            sint32 radius = r_s16(resource + 386);
            uint32 point_address = draft_local_address(point, sizeof(point));
            if (sub_8001BC78(vehicle, model, point_address, radius))
            {
                w_u32(vehicle + 3968, 8);
                w_u32(vehicle + 3952, 1);
                return 1;
            }
        }
    }
    target = r_u32(vehicle + 4368);
    if (target && r_u32(vehicle + 3928) == 11)
    {
        point[0] = r_u16(target + 8);
        target = r_u32(vehicle + 4368);
        point[1] = r_u16(target + 12);
        sint32 own_x = r_s16(vehicle + 3348);
        sint32 own_z = r_s16(vehicle + 3350);
        sint32 distance = sub_80015724((sint16)point[0] - own_x, (sint16)point[1] - own_z);
        uint32 resource = r_u32(vehicle + 4040);
        sint32 limit = r_s16(resource + 388);
        if (limit < distance)
        {
            uint32 model = r_u32(vehicle + 3396);
            sint32 radius = r_s16(resource + 390);
            uint32 point_address = draft_local_address(point, sizeof(point));
            if (sub_8001BC78(vehicle, model, point_address, radius))
            {
                w_u32(vehicle + 3968, 15);
                w_u32(vehicle + 3952, 1);
                return 1;
            }
        }
    }
    uint32 remaining = r_u16(vehicle + 3412) - 1;
    w_u16(vehicle + 3412, remaining);
    uint32 result = remaining << 16;
    if ((sint32)result >= 0)
        return result;
    target = r_u32(vehicle + 3684);
    if (target && r_u8(target + 3328) < 2)
        result = r_u16(vehicle + 3408);
    else
        result = r_u16(vehicle + 3410);
    w_u16(vehicle + 3412, result);
    if ((sint32)total_weight <= 0)
        return result;
    sint32 random = sub_80039FD4();
    sint32 selection = random % (sint32)total_weight;
    uint32 cumulative = 0;
    uint32 group = 0;
    for (sint32 index = 11; index >= 0; --index)
    {
        if (hit_flags[index])
        {
            cumulative += r_u32(vehicle + 3444 + 20 * index);
            if ((sint32)cumulative >= selection)
            {
                group = index;
                break;
            }
        }
    }
    random = sub_80039FD4();
    uint32 action_selection = random % 100;
    cumulative = 0;
    uint32 action = 0;
    for (sint32 index = 15; index >= 0; --index)
    {
        cumulative += r_u8(vehicle + 3448 + 20 * group + index);
        if (cumulative >= action_selection)
        {
            action = index;
            break;
        }
    }
    result = r_u32(0x80087F54 + 4 * action);
    switch (action)
    {
        case 0:
            w_u32(vehicle + 3968, 0);
            break;
        case 1:
            w_u32(vehicle + 3968, 1);
            break;
        case 2:
            w_u32(vehicle + 3968, 2);
            if (group >= 6)
            {
                w_u32(vehicle + 3996, 2);
                return 0;
            }
            break;
        case 3:
            w_u32(vehicle + 3968, 3);
            break;
        case 4:
        case 6:
            w_u32(vehicle + 3968, 4);
            break;
        case 5:
            if (r_u32(vehicle + 4208))
                return 5;
            w_u32(vehicle + 3968, 5);
            w_u32(vehicle + 3952, 1);
            w_u16(vehicle + 3414, 75);
            result = r_u32(vehicle + 3348);
            w_u32(vehicle + 3432, result);
            result = r_u32(vehicle + 3396);
            w_u32(vehicle + 3436, result);
            return result;
        case 7:
            w_u32(vehicle + 3968, 7);
            break;
        case 8:
            if (r_u32(vehicle + 4256))
                return 8;
            w_u32(vehicle + 3968, 8);
            break;
        case 9:
            w_u32(vehicle + 3968, 9);
            break;
        case 15:
            if (r_u32(vehicle + 3928) == 11 && r_u32(vehicle + 4368))
                return 15;
            w_u32(vehicle + 3968, 15);
            break;
        default:
            return result;
    }
    if (group < 6)
    {
        w_u32(vehicle + 3952, 1);
        return 1;
    }
    w_u32(vehicle + 3996, 2);
    return 2;
}

/* Unverified decompiler-derived draft */
typedef struct
{
    uint32 guest;
    uint32 first;
    uint32 first_pending;
    va_list *native;
} FormatArguments;

static uint32 format_argument(FormatArguments *arguments, uint32 byte_only)
{
    uint32 value;
    if (arguments->native != NULL)
    {
        if (arguments->first_pending != 0)
        {
            value = arguments->first;
            arguments->first_pending = 0;
        }
        else
            value = va_arg(*arguments->native, uint32);
        if (byte_only != 0)
            value &= 0xFF;
    }
    else
    {
        value = byte_only != 0 ? r_u8(arguments->guest) : r_u32(arguments->guest);
        arguments->guest += 4;
    }
    return value;
}

static uint32 format_read(uint32 output, uint32 format, FormatArguments *arguments)
{
    uint32 written = 0;
    uint32 character = r_u8(format);
    while (character != 0)
    {
        uint32 flags, width, precision, data, length, value, digits;
        if (character != '%')
        {
            *(uint8 *)psx_addr(output + written, 1) = character;
            ++written;
            goto next_character;
        }
        flags = r_u32(0x8007F294);
        width = r_u32(0x8007F298);
        precision = r_u32(0x8007F29C);
        for (;;)
        {
            character = r_u8(++format);
            if (character == '-')
                flags |= 1;
            else if (character == '+')
                flags |= 2;
            else if (character == ' ')
                flags = (flags & 0xFFFF00FF) | 0x2000;
            else if (character == '#')
                flags |= 4;
            else if (character == '0')
                flags |= 8;
            else
                break;
        }
        if (character == '*')
        {
            width = format_argument(arguments, 0);
            if ((sint32)width < 0)
            {
                width = 0 - width;
                flags |= 1;
            }
            character = r_u8(++format);
        }
        else
        {
            while (character - 48 < 10)
            {
                ++format;
                width = width * 10 - 48 + character;
                character = r_u8(format);
            }
        }
        if (character == '.')
        {
            character = r_u8(++format);
            if (character == '*')
            {
                precision = format_argument(arguments, 0);
                character = r_u8(++format);
            }
            else
            {
                while (character - 48 < 10)
                {
                    ++format;
                    precision = precision * 10 - 48 + character;
                    character = r_u8(format);
                }
            }
            if ((sint32)precision >= 0)
                flags |= 0x10;
        }
        data = 0x800D36E0;
        if ((flags & 1) != 0)
            flags &= 0xFFFFFFF7;
        while (character == 'h' || character == 'l' || character == 'L')
        {
            flags |= character == 'h' ? 0x20 : character == 'l' ? 0x40 : 0x80;
            character = r_u8(++format);
        }
        switch (character)
        {
            case 'd':
            case 'i':
                value = format_argument(arguments, 0);
                if ((flags & 0x20) != 0)
                    value = (sint16)value;
                if ((sint32)value < 0)
                {
                    value = 0 - value;
                    flags = (flags & 0xFFFF00FF) | 0x2D00;
                }
                else if ((flags & 2) != 0)
                    flags = (flags & 0xFFFF00FF) | 0x2B00;
                goto decimal;
            case 'u':
                value = format_argument(arguments, 0);
                if ((flags & 0x20) != 0)
                    value &= 0xFFFF;
                flags &= 0xFFFF00FF;
            decimal:
                if ((flags & 0x10) == 0)
                {
                    if ((flags & 8) != 0)
                        precision = width - (((flags >> 8) & 0xFF) != 0);
                    if ((sint32)precision <= 0)
                        precision = 1;
                }
                length = 0;
                while (value != 0)
                {
                    uint32 quotient = value / 10;
                    uint32 digit = value - quotient * 10;
                    --data;
                    ++length;
                    value = quotient;
                    w_u8(data, digit + 48);
                }
                while ((sint32)length < (sint32)precision)
                {
                    w_u8(--data, 48);
                    ++length;
                }
                if (((flags >> 8) & 0xFF) != 0)
                {
                    w_u8(--data, flags >> 8);
                    ++length;
                }
                break;
            case 'o':
                value = format_argument(arguments, 0);
                if ((flags & 0x20) != 0)
                    value &= 0xFFFF;
                if ((flags & 0x10) == 0)
                {
                    if ((flags & 8) != 0)
                        precision = width;
                    if ((sint32)precision <= 0)
                        precision = 1;
                }
                length = 0;
                while (value != 0)
                {
                    w_u8(--data, (value & 7) + 48);
                    value >>= 3;
                    ++length;
                }
                if ((flags & 4) != 0 && length != 0 && r_u8(data) != 48)
                {
                    w_u8(--data, 48);
                    ++length;
                }
                while ((sint32)length < (sint32)precision)
                {
                    w_u8(--data, 48);
                    ++length;
                }
                break;
            case 'p':
                precision = 8;
                flags |= 0x50;
                digits = 0x80088468;
                goto hexadecimal;
            case 'X':
                digits = 0x80088468;
                goto hexadecimal;
            case 'x':
                digits = 0x8008847C;
            hexadecimal:
                value = format_argument(arguments, 0);
                if ((flags & 0x20) != 0)
                    value &= 0xFFFF;
                if ((flags & 0x10) == 0)
                {
                    if ((flags & 8) != 0)
                        precision = width - ((flags & 4) != 0 ? 2 : 0);
                    if ((sint32)precision <= 0)
                        precision = 1;
                }
                length = 0;
                while (value != 0)
                {
                    uint32 digit = value & 15;
                    --data;
                    value >>= 4;
                    digit = r_u8(digits + digit);
                    ++length;
                    w_u8(data, digit);
                }
                while ((sint32)length < (sint32)precision)
                {
                    w_u8(--data, 48);
                    ++length;
                }
                if ((flags & 4) != 0)
                {
                    w_u8(--data, character);
                    --data;
                    length += 2;
                    w_u8(data, 48);
                }
                break;
            case 'c':
                --data;
                value = format_argument(arguments, 1);
                length = 1;
                w_u8(data, value);
                break;
            case 's':
                data = format_argument(arguments, 0);
                if ((flags & 4) != 0)
                {
                    length = r_u8(data++);
                    if ((flags & 0x10) != 0 && (sint32)precision < (sint32)length)
                        length = precision;
                }
                else if ((flags & 0x10) == 0)
                    length = sub_80056844(data);
                else
                {
                    uint32 match = sub_80056554(data, 0, precision);
                    length = match != 0 ? match - data : precision;
                }
                break;
            case 'n':
                data = format_argument(arguments, 0);
                if ((flags & 0x20) != 0)
                    w_u16(data, written);
                else
                    w_u32(data, written);
                goto next_character;
            default:
                if (character != '%')
                    goto complete;
                *(uint8 *)psx_addr(output + written, 1) = character;
                ++written;
                goto next_character;
        }
        if ((sint32)length < (sint32)width && (flags & 1) == 0)
        {
            do
            {
                *(uint8 *)psx_addr(output + written, 1) = 32;
                --width;
                ++written;
            } while ((sint32)length < (sint32)width);
        }
        sub_80056634(output + written, data, length);
        written += length;
        while ((sint32)length < (sint32)width)
        {
            *(uint8 *)psx_addr(output + written, 1) = 32;
            ++length;
            ++written;
        }
    next_character:
        character = r_u8(++format);
    }
complete:
    *(uint8 *)psx_addr(output + written, 1) = 0;
    return written;
}

uint32 sub_80049710(uint32 output, uint32 format, uint32 arguments)
{
    FUNCTION_MARKER(0x80049710, "SCUS_942.49");
    FormatArguments input = {arguments, 0, 0, NULL};
    return format_read(output, format, &input);
}

uint32 format_native(uint32 output, uint32 format, va_list *arguments, uint32 first, uint32 first_pending)
{
    FormatArguments input = {0, first, first_pending, arguments};
    return format_read(output, format, &input);
}

/* Unverified decompiler-derived draft */
uint32 sub_80023F94(uint32 groups, uint32 ordering, uint32 *cursor, uint32 limit, uint32 model, uint32 level)
{
    uint32 model_slot = model + (level << 2);
    uint32 geometry = r_u32(model_slot);
    uint32 face_capacity = r_u32(geometry + 4);
    uint32 packet = *cursor;
    uint32 records, primitives, vertices, color, triangle_color, semitransparent, variant;
    uint32 remaining_groups, last_matrix = 0, result;
    FUNCTION_MARKER(0x80023F94, "SCUS_942.49");
    if (packet + face_capacity * 40 + 8 >= limit)
        return 0;
    result = r_u32(model + 56);
    records = geometry + 36;
    color = (result << 16) | (result << 8) | result;
    primitives = r_u32(model_slot + 12);
    semitransparent = r_u32(model + 64);
    vertices = r_u32(model_slot + 24);
    if (semitransparent)
        color |= 0x02000000;
    remaining_groups = r_u8(groups);
    variant = r_u32(model + 52);
    triangle_color = color | 0x24000000;
    ++groups;
    while (remaining_groups != 0)
    {
        uint32 record = records + 24 * r_u8(groups);
        sint32 kind = r_s8(record + 23);
        uint32 descriptor = record + (variant << 3);
        uint32 matrix = 0x1F800080;
        if (kind >= 0 && kind < 4)
        {
            uint32 part, destination;
            sint32 x, y, z, y_offset, angle, other_angle;
            if (kind == 0)
            {
                part = model + 68;
                destination = 0x1F800040;
            }
            else if (kind == 1)
            {
                part = model + 148;
                destination = 0x1F800000;
            }
            else if (kind == 2)
            {
                part = model + 308;
                destination = 0x1F800060;
            }
            else
            {
                part = model + 228;
                destination = 0x1F800020;
            }
            x = r_s16(record + 16);
            y = r_s16(record + 18);
            y_offset = r_s8(part + 19);
            z = r_s16(record + 20);
            w_u32(destination + 20, x);
            w_u32(destination + 24, y + y_offset);
            w_u32(destination + 28, z);
            angle = r_s16(part + 44);
            if (kind == 2)
                sub_800142E4(angle, destination);
            else
            {
                if (kind == 0 || kind == 1)
                {
                    other_angle = r_s16(part + 46);
                    if (kind == 1)
                    {
                        angle = -angle;
                        other_angle += 2048;
                    }
                }
                else
                {
                    angle = -angle;
                    other_angle = 2048;
                }
                sub_8001441C(angle, other_angle, destination);
            }
            sub_8005B614(0x1F800080, destination, destination);
            matrix = destination;
        }
        else if (kind >= 4)
        {
            uint32 callback = r_u32(model + 48);
            if (callback)
            {
                matrix = draft_indirect(callback, 3, model, (uint32)kind, record);
                if (!matrix)
                    goto next_group;
            }
        }
        if (matrix != last_matrix)
        {
            uint32 words[4];
            for (uint32 block = 0; block < 2; ++block)
            {
                for (uint32 i = 0; i < 4; ++i)
                    words[i] = r_u32(matrix + block * 16 + i * 4);
                for (uint32 i = 0; i < 4; ++i)
                    xport_gte_write_control(block * 4 + i, words[i]);
            }
            last_matrix = matrix;
        }
        sint32 first_vertex = r_s16(descriptor + 4);
        sint32 remaining_vertices = r_s16(descriptor + 6);
        uint32 vertex = vertices + (uint32)first_vertex * 8;
        uint32 projected = 0x1F8000E0;
        while (remaining_vertices > 0)
        {
            for (uint32 i = 0; i < 6; ++i)
                xport_gte_write_data(i, r_u32(vertex + i * 4));
            xport_gte_execute(0x4A280030);
            for (uint32 i = 0; i < 3; ++i)
                w_u32(projected + i * 4, xport_gte_read_data(12 + i));
            remaining_vertices -= 3;
            vertex += 24;
            projected += 12;
        }
        sint32 first_face = r_s16(descriptor);
        sint32 remaining_faces = r_s16(descriptor + 2);
        uint32 face = primitives + (uint32)first_face * 20;
        while (remaining_faces > 0)
        {
            uint32 code = r_u8(face + 3);
            uint32 command = code & 0x7F;
            if (command == 0x24 || command == 0x2C)
            {
                if (!(code & 0x80))
                {
                    uint32 indices[3];
                    for (uint32 i = 0; i < 3; ++i)
                        indices[i] = r_u8(face + 16 + i);
                    for (uint32 i = 0; i < 3; ++i)
                        xport_gte_write_data(12 + i, r_u32(0x1F8000E0 + 4 * indices[i]));
                    xport_gte_execute(0x4B400006);
                    sint32 area = xport_gte_read_data(24);
                    if (area <= 0)
                    {
                        if (command == 0x24)
                            goto next_face;
                        uint32 fourth = r_u8(face + 19);
                        xport_gte_write_data(12, r_u32(0x1F8000E0 + 4 * fourth));
                        xport_gte_execute(0x4B400006);
                        area = xport_gte_read_data(24);
                        if (area > 0)
                            goto next_face;
                    }
                }
                uint32 indices[4], xy[4];
                uint32 count = command == 0x24 ? 3 : 4;
                uint32 current_packet = packet;
                for (uint32 i = 0; i < count; ++i)
                    indices[i] = r_u8(face + 16 + i);
                for (uint32 i = 0; i < count; ++i)
                    xy[i] = r_u32(0x1F8000E0 + 4 * indices[i]);
                if (count == 4)
                    w_u32(current_packet + 32, xy[3]);
                w_u32(current_packet + 8, xy[0]);
                w_u32(current_packet + 16, xy[1]);
                w_u32(current_packet + 24, xy[2]);
                uint32 uv0 = r_u32(face + 4);
                uint32 uv1 = r_u32(face + 8);
                sint16 uv2 = r_s16(face + 12);
                sint16 uv3;
                if (count == 4)
                    uv3 = r_s16(face + 14);
                w_u32(current_packet + 4, count == 3 ? triangle_color : color | (command << 24));
                w_u32(current_packet + 12, uv0);
                w_u32(current_packet + 20, uv1);
                w_u16(current_packet + 28, uv2);
                if (count == 4)
                    w_u16(current_packet + 36, uv3);
                packet += count == 3 ? 32 : 40;
                uint32 old_link = r_u32(ordering);
                w_u32(current_packet, (old_link & 0xFFFFFF) | (count == 3 ? 0x07000000 : 0x09000000));
                w_u32(ordering, current_packet & 0xFFFFFF);
            }
        next_face:
            face += 20;
            --remaining_faces;
        }
    next_group:
        --remaining_groups;
        result = remaining_groups;
        ++groups;
    }
    if (semitransparent)
    {
        w_u8(packet + 3, 1);
        result = r_u32(0x800D2EF0);
        w_u32(packet + 4, result ? 0xE1000260 : 0xE1000060);
        packet += 8;
    }
    *cursor = packet;
    return result;
}

/* Original SCUS_942.49 0x80016EA8, complete MIPS and pseudocode reviewed */
uint32 sub_80016EA8(uint32 output, uint32 start, uint32 max_length)
{
    FUNCTION_MARKER(0x80016EA8, "SCUS_942.49");
    sint32 length_limit = (sint16)max_length;
    sint32 head = (sint16)start;
    sint32 last = -1;
    uint32 start_offset = head * 28;
    uint32 base = r_u32(0x80089F00);
    uint32 node = base + start_offset;
    if (!r_u8(node + 11))
        return 0;
    uint32 generation = r_u16(0x800896B6);
    w_u16(node + 14, 0);
    node = r_u32(0x80089F00) + start_offset;
    w_u16(0x800896B6, generation + 1);
    w_u8(node + 20, 0);
    node = r_u32(0x80089F00) + start_offset;
    generation = r_u16(0x800896B6);
    w_u16(node + 18, generation);
    node = r_u32(0x80089F00) + start_offset;
    w_u8(node + 21, 1);
    node = r_u32(0x80089F00) + start_offset;
    w_u16(node + 22, 0xFFFF);
    node = r_u32(0x80089F00) + start_offset;
    w_u16(node + 24, 0xFFFF);
    node = r_u32(0x80089F00) + start_offset;
    w_u16(node + 26, 0xFFFF);

    sint32 remaining = 4999;
    for (;;)
    {
        uint32 length;
        uint32 finish;
        if (head < 0)
        {
            if (last < 0)
                return 0;
            uint32 last_offset = last * 28;
            node = r_u32(0x80089F00) + last_offset;
            length = r_u8(node + 20) + 1;
            finish = 1;
        }
        else
        {
            uint32 head_offset = head * 28;
            base = r_u32(0x80089F00);
            node = base + head_offset;
            length = r_u8(node + 20) + 1;
            last = head;
            finish = (sint32)length >= length_limit;
        }
        if (finish)
        {
            if (length >= 101)
                length = 100;
            uint32 destination = output + (length - 1) * 2;
            sint32 path_id = last;
            do
            {
                uint32 path_offset = path_id * 28;
                w_u16(destination, path_id);
                base = r_u32(0x80089F00);
                path_id = r_s16(base + path_offset + 22);
                destination -= 2;
            } while (path_id >= 0);
            return length;
        }
        sint32 current = head;
        uint32 current_offset = current * 28;
        head = r_s16(node + 26);
        if (head >= 0)
            w_u16(base + head * 28 + 24, 0xFFFF);
        node = r_u32(0x80089F00) + current_offset;
        w_u8(node + 21, 2);

        node = r_u32(0x80089F00) + current_offset;
        sint32 edge_number = r_u8(node + 8) - 1;
        for (; edge_number >= 0; --edge_number)
        {
            base = r_u32(0x80089F00);
            uint32 current_node = base + current_offset;
            uint32 edge = r_u32(current_node + 4) + (uint32)edge_number * 4;
            sint32 neighbor_id = r_s16(edge + 2);
            uint32 neighbor_offset = neighbor_id * 28;
            uint32 neighbor = base + neighbor_offset;
            uint32 enabled = r_u8(neighbor + 11);
            uint32 neighbor_bits = r_u16(edge + 2);
            if (!enabled)
                continue;
            sint32 random = sub_80039FD4();
            base = r_u32(0x80089F00);
            current_node = base + current_offset;
            uint32 current_cost = r_u16(current_node + 14);
            neighbor = base + neighbor_offset;
            uint32 cost = current_cost + random % 4096;
            generation = r_u16(0x800896B6);
            uint32 seen_generation = r_u16(neighbor + 18);
            if (seen_generation == generation)
            {
                uint32 state = r_u8(neighbor + 21);
                if (state == 2)
                    continue;
                if (state == 1)
                {
                    uint32 previous_cost = r_u16(neighbor + 14);
                    if ((uint16)cost >= previous_cost)
                        continue;
                    w_u16(neighbor + 22, current);
                    neighbor = r_u32(0x80089F00) + neighbor_offset;
                    w_u16(neighbor + 14, cost);
                    base = r_u32(0x80089F00);
                    uint32 depth = r_u8(base + current_offset + 20);
                    w_u8(base + neighbor_offset + 20, depth + 1);
                    base = r_u32(0x80089F00);
                    neighbor = base + neighbor_offset;
                    sint32 previous = r_s16(neighbor + 24);
                    if (previous >= 0)
                    {
                        uint32 next = r_u16(neighbor + 26);
                        w_u16(base + previous * 28 + 26, next);
                    }
                    else
                        head = -1;
                    sint32 insert_id = (sint16)neighbor_bits;
                    uint32 insert_offset = insert_id * 28;
                    base = r_u32(0x80089F00);
                    neighbor = base + insert_offset;
                    sint32 next = r_s16(neighbor + 26);
                    if (next >= 0)
                    {
                        uint32 previous_bits = r_u16(neighbor + 24);
                        w_u16(base + next * 28 + 24, previous_bits);
                    }
                }
            }
            else
            {
                w_u16(neighbor + 18, generation);
                neighbor = r_u32(0x80089F00) + neighbor_offset;
                w_u16(neighbor + 14, cost);
                neighbor = r_u32(0x80089F00) + neighbor_offset;
                w_u16(neighbor + 22, current);
                base = r_u32(0x80089F00);
                uint32 depth = r_u8(base + current_offset + 20);
                w_u8(base + neighbor_offset + 20, depth + 1);
                neighbor = r_u32(0x80089F00) + neighbor_offset;
                w_u8(neighbor + 21, 1);
            }

            sint32 insert_id = (sint16)neighbor_bits;
            uint32 insert_offset = insert_id * 28;
            if (head < 0)
            {
                neighbor = r_u32(0x80089F00) + insert_offset;
                w_u16(neighbor + 26, 0xFFFF);
                neighbor = r_u32(0x80089F00) + insert_offset;
                head = insert_id;
                w_u16(neighbor + 24, 0xFFFF);
            }
            else
            {
                sint32 previous = -1;
                sint32 scan = head;
                base = r_u32(0x80089F00);
                neighbor = base + insert_offset;
                uint32 insertion_cost = r_u16(neighbor + 14);
                for (;;)
                {
                    uint32 scan_node = base + scan * 28;
                    uint32 scan_cost = r_u16(scan_node + 14);
                    if (scan_cost >= insertion_cost)
                        break;
                    previous = scan;
                    scan = r_s16(scan_node + 26);
                    if (scan < 0)
                        break;
                }
                if (previous >= 0)
                {
                    uint32 previous_offset = previous * 28;
                    uint32 next_bits = r_u16(base + previous_offset + 26);
                    w_u16(neighbor + 26, next_bits);
                    base = r_u32(0x80089F00);
                    neighbor = base + insert_offset;
                    sint32 next = r_s16(neighbor + 26);
                    if (next >= 0)
                        w_u16(base + next * 28 + 24, neighbor_bits);
                    base = r_u32(0x80089F00);
                    w_u16(base + previous_offset + 26, neighbor_bits);
                    base = r_u32(0x80089F00);
                    w_u16(base + insert_offset + 24, previous);
                }
                else
                {
                    w_u16(neighbor + 26, head);
                    neighbor = r_u32(0x80089F00) + insert_offset;
                    sint32 old_head = head;
                    head = insert_id;
                    w_u16(neighbor + 24, 0xFFFF);
                    base = r_u32(0x80089F00);
                    w_u16(base + old_head * 28 + 24, neighbor_bits);
                }
            }
        }
        if (remaining-- <= 0)
            return 0;
    }
}

uint32 sub_80011D5C(uint32 face, uint32 vertices, uint32 packet, uint32 ordering_slot)
{
    FUNCTION_MARKER(0x80011D5C, "SCUS_942.49");
    uint32 indices[4];
    for (uint32 index = 0; index < 4; ++index)
        indices[index] = r_u8(face + 4 + index);
    uint32 first = vertices + 8 * indices[0];
    uint32 second = vertices + 8 * indices[1];
    uint32 third = vertices + 8 * indices[2];
    uint32 fourth = vertices + 8 * indices[3];
    sint32 first_x = r_s16(first);
    sint32 second_x = r_s16(second);
    sint32 first_y = r_s16(first + 2);
    sint32 first_z = r_s16(first + 4);
    sint32 second_z = r_s16(second + 4);
    sint32 ab_x = (first_x + second_x) / 2;
    sint32 second_y = r_s16(second + 2);
    w_u16(0x1F8002AC, ab_x);
    sint32 ab_y = (first_y + second_y) / 2;
    sint32 ab_z = (first_z + second_z) / 2;
    w_u16(0x1F8002AE, ab_y);
    w_u16(0x1F8002B0, ab_z);
    sint32 third_x = r_s16(third);
    sint32 fourth_x = r_s16(fourth);
    sint32 fourth_y = r_s16(fourth + 2);
    sint32 third_z = r_s16(third + 4);
    sint32 fourth_z = r_s16(fourth + 4);
    sint32 third_y = r_s16(third + 2);
    w_u16(0x1F8002B4, (third_x + fourth_x) / 2);
    w_u16(0x1F8002B6, (third_y + fourth_y) / 2);
    w_u16(0x1F8002B8, (third_z + fourth_z) / 2);
    sint32 opposite_x = r_s16(0x1F8002B4);
    w_u16(0x1F8002BC, (ab_x + opposite_x) / 2);
    sint32 opposite_y = r_s16(0x1F8002B6);
    w_u16(0x1F8002BE, (ab_y + opposite_y) / 2);
    sint32 opposite_z = r_s16(0x1F8002B8);
    w_u16(0x1F8002C0, (ab_z + opposite_z) / 2);
    for (uint32 index = 0; index < 6; ++index)
        draft_gte_write_data(index, r_u32(0x1F8002AC + 4 * index));
    draft_gte_command(0x280030);
    first_x = r_s16(first);
    third_x = r_s16(third);
    third_y = r_s16(third + 2);
    first_z = r_s16(first + 4);
    third_z = r_s16(third + 4);
    first_y = r_s16(first + 2);
    w_u16(0x1F8002C4, (first_x + third_x) / 2);
    w_u16(0x1F8002C6, (first_y + third_y) / 2);
    w_u16(0x1F8002C8, (first_z + third_z) / 2);
    second_x = r_s16(second);
    fourth_x = r_s16(fourth);
    fourth_y = r_s16(fourth + 2);
    second_z = r_s16(second + 4);
    fourth_z = r_s16(fourth + 4);
    second_y = r_s16(second + 2);
    w_u16(0x1F8002CC, (second_x + fourth_x) / 2);
    w_u16(0x1F8002CE, (second_y + fourth_y) / 2);
    w_u16(0x1F8002D0, (second_z + fourth_z) / 2);
    w_u32(0x1F8002F4, draft_gte_read_data(12));
    w_u32(0x1F8002FC, draft_gte_read_data(13));
    w_u32(0x1F800304, draft_gte_read_data(14));
    /* Retain the center vector in GTE inputs 4 and 5 for the second RTPT */
    for (uint32 index = 0; index < 4; ++index)
        draft_gte_write_data(index, r_u32(0x1F8002C4 + 4 * index));
    draft_gte_command(0x280030);
    uint32 first_screen = r_u32(0x1F800000 + 4 * indices[0]);
    uint32 uv = r_u32(face + 12);
    w_u32(0x1F8002D4, first_screen);
    for (uint32 index = 1; index < 4; ++index)
        w_u32(0x1F8002D4 + 8 * index, r_u32(0x1F800000 + 4 * indices[index]));
    w_u32(0x1F80030C, draft_gte_read_data(12));
    w_u32(0x1F800314, draft_gte_read_data(13));
    w_u16(0x1F8002D8, r_u16(uv));
    uint32 second_uv = r_u16(uv + 4);
    uint32 u0 = r_u8(0x1F8002D8);
    w_u16(0x1F8002E0, second_uv);
    uint32 third_uv = r_u16(uv + 8);
    uint32 u1 = r_u8(0x1F8002E0);
    uint32 v1 = r_u8(0x1F8002E1);
    w_u16(0x1F8002E8, third_uv);
    uint32 fourth_uv = r_u16(uv + 10);
    uint32 v0 = r_u8(0x1F8002D9);
    w_u8(0x1F8002F8, (u0 + u1) >> 1);
    u0 = r_u8(0x1F8002D8);
    uint32 u2 = r_u8(0x1F8002E8);
    w_u8(0x1F8002F9, (v0 + v1) >> 1);
    v0 = r_u8(0x1F8002D9);
    w_u16(0x1F8002F0, fourth_uv);
    uint32 v2 = r_u8(0x1F8002E9);
    w_u8(0x1F800310, (u0 + u2) >> 1);
    u2 = r_u8(0x1F8002E8);
    uint32 u3 = r_u8(0x1F8002F0);
    w_u8(0x1F800311, (v0 + v2) >> 1);
    v2 = r_u8(0x1F8002E9);
    uint32 v3 = r_u8(0x1F8002F1);
    w_u8(0x1F800300, (u2 + u3) >> 1);
    uint32 ab_u = r_u8(0x1F8002F8);
    uint32 cd_v = (v2 + v3) >> 1;
    uint32 cd_u = r_u8(0x1F800300);
    w_u8(0x1F800301, cd_v);
    uint32 ab_v = r_u8(0x1F8002F9);
    w_u8(0x1F800308, (ab_u + cd_u) >> 1);
    u3 = r_u8(0x1F8002F0);
    u1 = r_u8(0x1F8002E0);
    w_u8(0x1F800309, (ab_v + cd_v) >> 1);
    w_u8(0x1F800318, (u1 + u3) >> 1);
    v1 = r_u8(0x1F8002E1);
    v3 = r_u8(0x1F8002F1);
    w_u8(0x1F800319, (v1 + v3) >> 1);
    uint32 color = r_u32(face);
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 table = 0x8007BC74 + 16 * index;
        uint32 records[4];
        for (uint32 vertex = 0; vertex < 4; ++vertex)
            records[vertex] = 0x1F8002D4 + (r_u32(table + 4 * vertex) << 3);
        for (uint32 vertex = 0; vertex < 4; ++vertex)
            w_u16(packet + 12 + 8 * vertex, r_u16(records[vertex] + 4));
        for (uint32 vertex = 0; vertex < 3; ++vertex)
            w_u32(packet + 8 + 8 * vertex, r_u32(records[vertex]));
        uint32 fourth_screen = r_u32(records[3]);
        w_u32(packet + 4, color);
        w_u8(packet + 7, 0x2C);
        w_u32(packet + 32, fourth_screen);
        w_u16(packet + 22, r_u16(uv + 6));
        w_u16(packet + 14, r_u16(uv + 2));
        uint32 previous = r_u32(ordering_slot);
        w_u32(packet, (previous & 0xFFFFFF) | 0x09000000);
        w_u32(ordering_slot, packet & 0xFFFFFF);
        packet += 40;
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 table = 0x8007BCB4 + 12 * index;
        uint32 records[3];
        for (uint32 vertex = 0; vertex < 3; ++vertex)
            records[vertex] = 0x1F8002D4 + (r_u32(table + 4 * vertex) << 3);
        for (uint32 vertex = 0; vertex < 3; ++vertex)
            w_u16(packet + 12 + 8 * vertex, r_u16(records[vertex] + 4));
        for (uint32 vertex = 0; vertex < 2; ++vertex)
            w_u32(packet + 8 + 8 * vertex, r_u32(records[vertex]));
        uint32 third_screen = r_u32(records[2]);
        w_u32(packet + 4, color);
        w_u8(packet + 7, 0x24);
        w_u32(packet + 24, third_screen);
        w_u16(packet + 22, r_u16(uv + 6));
        w_u16(packet + 14, r_u16(uv + 2));
        uint32 previous = r_u32(ordering_slot);
        w_u32(packet, (previous & 0xFFFFFF) | 0x07000000);
        w_u32(ordering_slot, packet & 0xFFFFFF);
        packet += 32;
    }
    return packet;
}

/* Original SCUS_942.49 0x8001682C, complete MIPS and pseudocode reviewed */
uint32 sub_8001682C(uint32 output, uint32 start, uint32 target)
{
    FUNCTION_MARKER(0x8001682C, "SCUS_942.49");
    sint32 target_id = (sint16)target;
    sint32 head = (sint16)start;
    uint32 base = r_u32(0x80089F00);
    uint32 target_offset = target_id * 28;
    if (!r_u8(base + target_offset + 11))
        return 0;
    uint32 start_offset = head * 28;
    uint32 node = base + start_offset;
    if (!r_u8(node + 11))
        return 0;
    uint32 generation = r_u16(0x800896B4);
    w_u16(node + 14, 0);
    node = r_u32(0x80089F00) + start_offset;
    w_u16(0x800896B4, generation + 1);
    w_u8(node + 20, 0);
    node = r_u32(0x80089F00) + start_offset;
    generation = r_u16(0x800896B4);
    w_u16(node + 18, generation);
    node = r_u32(0x80089F00) + start_offset;
    w_u8(node + 21, 1);
    node = r_u32(0x80089F00) + start_offset;
    w_u16(node + 22, 0xFFFF);
    node = r_u32(0x80089F00) + start_offset;
    w_u16(node + 24, 0xFFFF);
    node = r_u32(0x80089F00) + start_offset;
    w_u16(node + 26, 0xFFFF);

    sint32 remaining = 4999;
    for (;;)
    {
        if (head < 0)
            return 0;
        sint32 current = head;
        uint32 current_offset = current * 28;
        base = r_u32(0x80089F00);
        head = r_s16(base + current_offset + 26);
        if (head >= 0)
            w_u16(base + head * 28 + 24, 0xFFFF);
        node = r_u32(0x80089F00) + current_offset;
        w_u8(node + 21, 2);
        if (current == target_id)
        {
            node = r_u32(0x80089F00) + current_offset;
            uint32 length = r_u8(node + 20) + 1;
            if (length >= 101)
                length = 100;
            uint32 destination = output + (length - 1) * 2;
            sint32 path_id = current;
            do
            {
                uint32 path_offset = path_id * 28;
                w_u16(destination, path_id);
                base = r_u32(0x80089F00);
                path_id = r_s16(base + path_offset + 22);
                destination -= 2;
            } while (path_id >= 0);
            return length;
        }

        node = r_u32(0x80089F00) + current_offset;
        sint32 edge_number = r_u8(node + 8) - 1;
        for (; edge_number >= 0; --edge_number)
        {
            base = r_u32(0x80089F00);
            uint32 current_node = base + current_offset;
            uint32 edge = r_u32(current_node + 4) + (uint32)edge_number * 4;
            sint32 neighbor_id = r_s16(edge + 2);
            uint32 neighbor_offset = neighbor_id * 28;
            uint32 neighbor = base + neighbor_offset;
            uint32 enabled = r_u8(neighbor + 11);
            uint32 neighbor_bits = r_u16(edge + 2);
            if (!enabled)
                continue;
            uint32 current_cost = r_u16(current_node + 14);
            uint32 edge_cost = r_u16(edge);
            uint32 cost = current_cost + edge_cost;
            generation = r_u16(0x800896B4);
            uint32 seen_generation = r_u16(neighbor + 18);
            if (seen_generation == generation)
            {
                uint32 state = r_u8(neighbor + 21);
                if (state == 2)
                    continue;
                if (state == 1)
                {
                    uint32 previous_cost = r_u16(neighbor + 14);
                    if ((uint16)cost >= previous_cost)
                        continue;
                    w_u16(neighbor + 22, current);
                    neighbor = r_u32(0x80089F00) + neighbor_offset;
                    w_u16(neighbor + 14, cost);
                    base = r_u32(0x80089F00);
                    uint32 depth = r_u8(base + current_offset + 20);
                    w_u8(base + neighbor_offset + 20, depth + 1);
                    base = r_u32(0x80089F00);
                    neighbor = base + neighbor_offset;
                    sint32 previous = r_s16(neighbor + 24);
                    if (previous >= 0)
                    {
                        uint32 next = r_u16(neighbor + 26);
                        w_u16(base + previous * 28 + 26, next);
                    }
                    else
                        head = -1;
                    sint32 insert_id = (sint16)neighbor_bits;
                    uint32 insert_offset = insert_id * 28;
                    base = r_u32(0x80089F00);
                    neighbor = base + insert_offset;
                    sint32 next = r_s16(neighbor + 26);
                    if (next >= 0)
                    {
                        uint32 previous_bits = r_u16(neighbor + 24);
                        w_u16(base + next * 28 + 24, previous_bits);
                    }
                }
            }
            else
            {
                w_u16(neighbor + 18, generation);
                neighbor = r_u32(0x80089F00) + neighbor_offset;
                w_u16(neighbor + 14, cost);
                neighbor = r_u32(0x80089F00) + neighbor_offset;
                w_u16(neighbor + 22, current);
                base = r_u32(0x80089F00);
                uint32 depth = r_u8(base + current_offset + 20);
                w_u8(base + neighbor_offset + 20, depth + 1);
                neighbor = r_u32(0x80089F00) + neighbor_offset;
                w_u8(neighbor + 21, 1);
            }

            sint32 insert_id = (sint16)neighbor_bits;
            uint32 insert_offset = insert_id * 28;
            if (head < 0)
            {
                neighbor = r_u32(0x80089F00) + insert_offset;
                w_u16(neighbor + 26, 0xFFFF);
                neighbor = r_u32(0x80089F00) + insert_offset;
                head = insert_id;
                w_u16(neighbor + 24, 0xFFFF);
            }
            else
            {
                sint32 previous = -1;
                sint32 scan = head;
                base = r_u32(0x80089F00);
                neighbor = base + insert_offset;
                uint32 insertion_cost = r_u16(neighbor + 14);
                for (;;)
                {
                    uint32 scan_node = base + scan * 28;
                    uint32 scan_cost = r_u16(scan_node + 14);
                    if (scan_cost >= insertion_cost)
                        break;
                    previous = scan;
                    scan = r_s16(scan_node + 26);
                    if (scan < 0)
                        break;
                }
                if (previous >= 0)
                {
                    uint32 previous_offset = previous * 28;
                    uint32 next_bits = r_u16(base + previous_offset + 26);
                    w_u16(neighbor + 26, next_bits);
                    base = r_u32(0x80089F00);
                    neighbor = base + insert_offset;
                    sint32 next = r_s16(neighbor + 26);
                    if (next >= 0)
                        w_u16(base + next * 28 + 24, neighbor_bits);
                    base = r_u32(0x80089F00);
                    w_u16(base + previous_offset + 26, neighbor_bits);
                    base = r_u32(0x80089F00);
                    w_u16(base + insert_offset + 24, previous);
                }
                else
                {
                    w_u16(neighbor + 26, head);
                    neighbor = r_u32(0x80089F00) + insert_offset;
                    sint32 old_head = head;
                    head = insert_id;
                    w_u16(neighbor + 24, 0xFFFF);
                    base = r_u32(0x80089F00);
                    w_u16(base + old_head * 28 + 24, neighbor_bits);
                }
            }
        }
        if (remaining-- <= 0)
            return 0;
    }
}

/* Unverified decompiler-derived draft */
uint32 sub_8004AAD4(uint32 vehicle, uint32 projectile)
{
    FUNCTION_MARKER(0x8004AAD4, "SCUS_942.49");
    if (r_u32(projectile + 24) == vehicle)
        return 0;
    /* native padding is ignored by GTE rotation/vector register writes */
    sint32 inverse[8] = {0};
    SVECTOR delta = {0};
    sint32 previous[6];
    sint32 current[6];
    sint32 intersection[4];
    sint16 point[4] = {0};
    uint32 flags;
    uint32 inverse_address = DRAFT_LOCAL_ADDRESS(inverse, sizeof(inverse));
    sub_8005C5B4(vehicle + 1536, inverse_address);
    sub_8005BD24(inverse_address);
    sint32 x = r_s16(projectile + 8);
    sint32 y = r_s16(projectile + 10);
    uint32 vehicle_x = r_u32(vehicle + 1556);
    sint32 z = r_s16(projectile + 12);
    uint32 vehicle_y = r_u32(vehicle + 1560);
    uint32 vehicle_z = r_u32(vehicle + 1564);
    delta.vx = (sint16)(x - vehicle_x);
    delta.vy = (sint16)(y - vehicle_y);
    delta.vz = (sint16)(z - vehicle_z);
    sub_80013DC4(&delta, current);
    x = r_s16(projectile);
    y = r_s16(projectile + 2);
    vehicle_x = r_u32(vehicle + 1556);
    z = r_s16(projectile + 4);
    vehicle_z = r_u32(vehicle + 1564);
    vehicle_y = r_u32(vehicle + 1560);
    delta.vx = (sint16)(x - vehicle_x);
    delta.vz = (sint16)(z - vehicle_z);
    delta.vy = (sint16)(y - vehicle_y);
    sub_80013DC4(&delta, previous);
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        previous[axis + 3] = (sint32)((uint32)current[axis] - (uint32)previous[axis]);
        current[axis + 3] = (sint32)((uint32)previous[axis] - (uint32)current[axis]);
    }
    for (uint32 face = 0;; ++face)
    {
        uint32 plane = vehicle + 1024 + 76 * face;
        if ((sint32)sub_80014510((const CollisionPolygon *)psx_addr(plane, 76), (const uint32 *)previous, 0, (uint32 *)intersection) >= 0 || (sint32)sub_80014510((const CollisionPolygon *)psx_addr(plane, 76), (const uint32 *)current, 0, (uint32 *)intersection) >= 0)
            break;
        sint32 *inside = 0;
        if (r_s16(vehicle + 936) < previous[0] && previous[0] < r_s16(vehicle + 944) && r_s16(vehicle + 940) < previous[2] && previous[2] < r_s16(vehicle + 948) && r_s16(vehicle + 938) < previous[1] && previous[1] < r_s16(vehicle + 946))
            inside = previous;
        else if (r_s16(vehicle + 936) < current[0] && current[0] < r_s16(vehicle + 944) && r_s16(vehicle + 940) < current[2] && current[2] < r_s16(vehicle + 948) && r_s16(vehicle + 938) < current[1] && current[1] < r_s16(vehicle + 946))
            inside = current;
        if (inside != 0)
        {
            for (uint32 axis = 0; axis < 3; ++axis)
                intersection[axis] = (sint32)((uint32)inside[axis] << 12);
            break;
        }
        if (face >= 5)
            return 0;
    }
    for (uint32 axis = 0; axis < 3; ++axis)
        point[axis] = (sint16)((sint32)((uint32)intersection[axis] + 2048) >> 12);
    if (r_u32(projectile + 88) != 0)
    {
        uint32 old_x = r_u32(projectile + 92);
        x = r_s16(projectile);
        z = r_s16(projectile + 4);
        uint32 old_y = r_u32(projectile + 96);
        uint32 old_z = r_u32(projectile + 100);
        y = r_s16(projectile + 2);
        uint32 dx = old_x - x;
        uint32 dy = old_y - y;
        uint32 dz = old_z - z;
        uint32 old_distance = dx * dx + dy * dy + dz * dz;
        x = r_s16(projectile);
        y = r_s16(projectile + 2);
        z = r_s16(projectile + 4);
        dx = point[0] - x;
        dy = point[1] - y;
        dz = point[2] - z;
        uint32 new_distance = dx * dx + dy * dy + dz * dz;
        if ((sint32)new_distance >= (sint32)old_distance)
            return 0;
    }
    w_u32(projectile + 88, vehicle);
    sub_8005BD24(vehicle + 1536);
    sub_8005BDB4(vehicle + 1536);
    sub_8005C3C4(DRAFT_LOCAL_ADDRESS(point, sizeof(point)), projectile + 92, DRAFT_LOCAL_ADDRESS(&flags, sizeof(flags)));
    if (r_s8(vehicle + 3328) == 1)
        sub_80047364(r_u32(vehicle + 3924), 15);
    return 1;
}
