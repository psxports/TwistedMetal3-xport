#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);


/* Original SCUS_942.49 0x8001B100, complete MIPS and pseudocode reviewed */
uint32 vehicle_choose_attack(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001B100, "SCUS_942.49");
    uint8 hit_flags[12] = {0};
    uint32 total_weight = 0;
    TARGET_RECORD *record = vehicle->vehicle.nearest;
    while (record)
    {
        sint32 limit = vehicle->vehicle.profile->attack_angle[0];
        sint32 angle = record->angle;
        uint32 group;
        if (-limit < angle && angle < limit)
            group = 0;
        else
        {
            limit = vehicle->vehicle.profile->attack_angle[1];
            angle = record->angle;
            if (-limit < angle && angle < limit)
                group = 3;
            else
            {
                angle = record->angle;
                limit = vehicle->vehicle.profile->attack_angle[2];
                if (angle > limit || angle < -limit)
                    group = 6;
                else
                {
                    limit = vehicle->vehicle.profile->attack_angle[3];
                    if (angle <= limit && angle >= -limit)
                        goto next_record;
                    group = 9;
                }
            }
        }
        sint32 distance = record->distance;
        sint32 near_limit = vehicle->vehicle.profile->attack_range[0];
        uint32 band;
        if (distance < near_limit)
            band = 0;
        else
        {
            sint32 middle_limit = vehicle->vehicle.profile->attack_range[1];
            if (distance < middle_limit)
                band = 1;
            else
            {
                sint32 far_limit = vehicle->vehicle.profile->attack_range[2];
                if (distance >= far_limit)
                    goto next_record;
                band = 2;
            }
        }
        hit_flags[group + band] = 1;
        total_weight += vehicle->vehicle.action_groups[group + band].weight;
    next_record:
        record = record->next;
    }
    vehicle->vehicle.input.fire_guns = hit_flags[0] || hit_flags[1];
    if (hit_flags[0] || hit_flags[1] || hit_flags[2] || hit_flags[6] || hit_flags[7] || hit_flags[8])
    {
        if (vehicle->vehicle.command_range >= 0)
        {
            uint32 remaining = (uint16)vehicle->vehicle.command_timer - 1;
            vehicle->vehicle.command_timer = (sint16)remaining;
            if ((sint16)remaining < 0)
            {
                vehicle->vehicle.input.command = COMMAND_JUMP;
                sint32 random = match_random();
                sint32 divisor = vehicle->vehicle.command_range;
                sint32 remainder = divisor ? random % divisor : random;
                vehicle->vehicle.command_timer = (sint16)remainder;
                return random;
            }
        }
        if (vehicle->vehicle.alternate_range >= 0)
        {
            uint32 remaining = (uint16)vehicle->vehicle.alternate_timer - 1;
            vehicle->vehicle.alternate_timer = (sint16)remaining;
            if ((sint16)remaining < 0)
            {
                vehicle->vehicle.input.command = COMMAND_INVISIBILITY;
                sint32 random = match_random();
                sint32 divisor = vehicle->vehicle.alternate_range;
                sint32 remainder = divisor ? random % divisor : random;
                vehicle->vehicle.alternate_timer = (sint16)(remainder + 225);
                return random;
            }
        }
    }
    if (r_u32(vehicle + 4208))
    {
        sint32 timer = vehicle->vehicle.remote_timer;
        uint32 timer_bits = (uint16)vehicle->vehicle.remote_timer;
        if (timer >= 0)
        {
            sint32 target_x = vehicle->vehicle.remote_location[0];
            sint32 own_x = vehicle->vehicle.location[0];
            sint32 target_z = vehicle->vehicle.remote_location[1];
            sint32 own_z = vehicle->vehicle.location[1];
            if (timer)
                vehicle->vehicle.remote_timer = (sint16)(timer_bits - 1);
            sint32 distance = sub_80015724(target_x - own_x, target_z - own_z);
            sint32 limit = vehicle->vehicle.profile->attack_zone[0];
            if (limit < distance)
            {
                uint32 blocked = 1;
                if (timer)
                {
                    const NAV_LAYER *model = vehicle->vehicle.remote_layer;
                    sint32 radius = vehicle->vehicle.profile->attack_zone[1];
                    blocked = vehicle_near_opponent(vehicle, model, vehicle->vehicle.remote_location, radius);
                }
                if (blocked)
                {
                    vehicle->vehicle.input.weapon = 5;
                    vehicle->vehicle.input.fire_weapon = 1;
                    vehicle->vehicle.remote_timer = -1;
                    return -1;
                }
            }
        }
    }
    else
        vehicle->vehicle.remote_timer = -1;
    sint16 point[2];
    uint32 target = r_u32(vehicle + 4256);
    if (target)
    {
        point[0] = r_u16(target + 8);
        target = r_u32(vehicle + 4256);
        point[1] = r_u16(target + 12);
        sint32 own_x = vehicle->vehicle.location[0];
        sint32 own_z = vehicle->vehicle.location[1];
        sint32 distance = sub_80015724((sint16)point[0] - own_x, (sint16)point[1] - own_z);
        sint32 limit = vehicle->vehicle.profile->attack_zone[2];
        if (limit < distance)
        {
            const NAV_LAYER *model = vehicle->vehicle.layer;
            sint32 radius = vehicle->vehicle.profile->attack_zone[3];
            if (vehicle_near_opponent(vehicle, model, point, radius))
            {
                vehicle->vehicle.input.weapon = 8;
                vehicle->vehicle.input.fire_weapon = 1;
                return 1;
            }
        }
    }
    target = r_u32(vehicle + 4368);
    if (target && vehicle->vehicle.type == 11)
    {
        point[0] = r_u16(target + 8);
        target = r_u32(vehicle + 4368);
        point[1] = r_u16(target + 12);
        sint32 own_x = vehicle->vehicle.location[0];
        sint32 own_z = vehicle->vehicle.location[1];
        sint32 distance = sub_80015724((sint16)point[0] - own_x, (sint16)point[1] - own_z);
        sint32 limit = vehicle->vehicle.profile->attack_zone[4];
        if (limit < distance)
        {
            const NAV_LAYER *model = vehicle->vehicle.layer;
            sint32 radius = vehicle->vehicle.profile->attack_zone[5];
            if (vehicle_near_opponent(vehicle, model, point, radius))
            {
                vehicle->vehicle.input.weapon = 15;
                vehicle->vehicle.input.fire_weapon = 1;
                return 1;
            }
        }
    }
    uint32 remaining = vehicle->vehicle.action_timer - 1;
    vehicle->vehicle.action_timer = (uint16)remaining;
    uint32 result = remaining << 16;
    if ((sint32)result >= 0)
        return result;
    GAME_OBJECT *opponent = vehicle->vehicle.target;
    if (opponent && (uint8)opponent->vehicle.role < 2)
        result = vehicle->vehicle.action_delay;
    else
        result = vehicle->vehicle.alternate_delay;
    vehicle->vehicle.action_timer = (uint16)result;
    if ((sint32)total_weight <= 0)
        return result;
    sint32 random = match_random();
    sint32 selection = random % (sint32)total_weight;
    uint32 cumulative = 0;
    uint32 group = 0;
    for (sint32 index = 11; index >= 0; --index)
    {
        if (hit_flags[index])
        {
            cumulative += vehicle->vehicle.action_groups[index].weight;
            if ((sint32)cumulative >= selection)
            {
                group = index;
                break;
            }
        }
    }
    random = match_random();
    uint32 action_selection = random % 100;
    cumulative = 0;
    uint32 action = 0;
    for (sint32 index = 15; index >= 0; --index)
    {
        cumulative += vehicle->vehicle.action_groups[group].actions[index];
        if (cumulative >= action_selection)
        {
            action = index;
            break;
        }
    }

    switch (action)
    {
        case 0:
            vehicle->vehicle.input.weapon = 0;
            break;
        case 1:
            vehicle->vehicle.input.weapon = 1;
            break;
        case 2:
            vehicle->vehicle.input.weapon = 2;
            if (group >= 6)
            {
                vehicle->vehicle.input.command = COMMAND_REAR_ATTACK;
                return 0;
            }
            break;
        case 3:
            vehicle->vehicle.input.weapon = 3;
            break;
        case 4:
        case 6:
            vehicle->vehicle.input.weapon = 4;
            break;
        case 5:
            if (r_u32(vehicle + 4208))
                return 5;
            vehicle->vehicle.input.weapon = 5;
            vehicle->vehicle.input.fire_weapon = 1;
            vehicle->vehicle.remote_timer = 75;
            vehicle->vehicle.remote_location[0] = vehicle->vehicle.location[0];
            vehicle->vehicle.remote_location[1] = vehicle->vehicle.location[1];
            vehicle->vehicle.remote_layer = vehicle->vehicle.layer;
            return 1;
        case 7:
            vehicle->vehicle.input.weapon = 7;
            break;
        case 8:
            if (r_u32(vehicle + 4256))
                return 8;
            vehicle->vehicle.input.weapon = 8;
            break;
        case 9:
            vehicle->vehicle.input.weapon = 9;
            break;
        case 15:
            if (vehicle->vehicle.type == 11 && r_u32(vehicle + 4368))
                return 15;
            vehicle->vehicle.input.weapon = 15;
            break;
        default:
            return 0x8001B954;
    }
    if (group < 6)
    {
        vehicle->vehicle.input.fire_weapon = 1;
        return 1;
    }
    vehicle->vehicle.input.command = COMMAND_REAR_ATTACK;
    return 2;
}

uint32 game_format_args(char *output, uint32 capacity, const char *format, va_list *arguments)
{
    FUNCTION_MARKER(0x80049710, "SCUS_942.49");
    uint32 written = 0;
    char number[64];
    if (!capacity)
        draft_unimplemented("Missing text output buffer");
    uint32 character = (uint8)*format;
    while (character != 0)
    {
        uint32 flags, width, precision, length, value;
        const char *digits;
        const char *string = NULL;
        char *data = number + sizeof(number);
        if (character != '%')
        {
            if (written >= capacity - 1)
                draft_unimplemented("Text output overflow");
            output[written] = (char)character;
            ++written;
            goto next_character;
        }
        flags = 0;
        width = 0;
        precision = 0;
        for (;;)
        {
            character = (uint8)*++format;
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
            width = va_arg(*arguments, uint32);
            if ((sint32)width < 0)
            {
                width = 0 - width;
                flags |= 1;
            }
            character = (uint8)*++format;
        }
        else
        {
            while (character - 48 < 10)
            {
                ++format;
                width = width * 10 - 48 + character;
                character = (uint8)*format;
            }
        }
        if (character == '.')
        {
            character = (uint8)*++format;
            if (character == '*')
            {
                precision = va_arg(*arguments, uint32);
                character = (uint8)*++format;
            }
            else
            {
                while (character - 48 < 10)
                {
                    ++format;
                    precision = precision * 10 - 48 + character;
                    character = (uint8)*format;
                }
            }
            if ((sint32)precision >= 0)
                flags |= 0x10;
        }
        if ((flags & 1) != 0)
            flags &= 0xFFFFFFF7;
        while (character == 'h' || character == 'l' || character == 'L')
        {
            flags |= character == 'h' ? 0x20 : character == 'l' ? 0x40 : 0x80;
            character = (uint8)*++format;
        }
        if (character != 's' && character != 'c' && character != 'n' &&
            ((sint32)precision > (sint32)sizeof(number) - 2 ||
                ((flags & 8) && (sint32)width > (sint32)sizeof(number) - 2)))
            draft_unimplemented("Numeric field exceeds conversion buffer");
        switch (character)
        {
            case 'd':
            case 'i':
                value = va_arg(*arguments, uint32);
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
                value = va_arg(*arguments, uint32);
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
                    *data = (char)(digit + 48);
                }
                while ((sint32)length < (sint32)precision)
                {
                    *--data = '0';
                    ++length;
                }
                if (((flags >> 8) & 0xFF) != 0)
                {
                    *--data = (char)(flags >> 8);
                    ++length;
                }
                break;
            case 'o':
                value = va_arg(*arguments, uint32);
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
                    *--data = (char)((value & 7) + 48);
                    value >>= 3;
                    ++length;
                }
                if ((flags & 4) != 0 && length != 0 && (uint8)*data != 48)
                {
                    *--data = '0';
                    ++length;
                }
                while ((sint32)length < (sint32)precision)
                {
                    *--data = '0';
                    ++length;
                }
                break;
            case 'p':
                precision = 8;
                flags |= 0x50;
                digits = "0123456789ABCDEF";
                goto hexadecimal;
            case 'X':
                digits = "0123456789ABCDEF";
                goto hexadecimal;
            case 'x':
                digits = "0123456789abcdef";
            hexadecimal:
                value = va_arg(*arguments, uint32);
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
                    digit = digits[digit];
                    ++length;
                    *data = (char)(digit);
                }
                while ((sint32)length < (sint32)precision)
                {
                    *--data = '0';
                    ++length;
                }
                if ((flags & 4) != 0)
                {
                    *--data = (char)(character);
                    --data;
                    length += 2;
                    *data = '0';
                }
                break;
            case 'c':
                --data;
                value = va_arg(*arguments, uint32) & 255;
                length = 1;
                *data = (char)(value);
                break;
            case 's':
                string = va_arg(*arguments, const char *);
                if ((flags & 4) != 0)
                {
                    length = (uint8)*string++;
                    if ((flags & 0x10) != 0 && precision < length)
                        length = precision;
                }
                else
                {
                    length = 0;
                    while (((flags & 0x10) == 0 || length < precision) && string[length])
                    {
                        ++length;
                    }
                }
                break;
            case 'n':
                if ((flags & 0x20) != 0)
                    *va_arg(*arguments, uint16 *) = (uint16)written;
                else
                    *va_arg(*arguments, uint32 *) = written;
                goto next_character;
            default:
                if (character != '%')
                    goto complete;
                if (written >= capacity - 1)
                    draft_unimplemented("Text output overflow");
                output[written] = (char)character;
                ++written;
                goto next_character;
        }
        if ((sint32)length < (sint32)width && (flags & 1) == 0)
        {
            do
            {
                if (written >= capacity - 1)
                    draft_unimplemented("Text output overflow");
                output[written] = ' ';
                --width;
                ++written;
            } while ((sint32)length < (sint32)width);
        }
        if (length >= capacity - written)
            draft_unimplemented("Text field overflow");
        memcpy(output + written, string ? string : data, length);
        written += length;
        while ((sint32)length < (sint32)width)
        {
            if (written >= capacity - 1)
                draft_unimplemented("Text output overflow");
            output[written] = ' ';
            ++length;
            ++written;
        }
    next_character:
        character = (uint8)*++format;
    }
complete:
    output[written] = 0;
    return written;
}

/* Unverified decompiler-derived draft */
uint32 sub_80023F94(uint32 groups, uint32 *ordering, uint32 **cursor, uint32 *limit, uint32 model, uint32 level)
{
    uint32 model_slot = model + (level << 2);
    uint32 geometry = r_u32(model_slot);
    uint32 face_capacity = r_u32(geometry + 4);
    uint32 *packet = *cursor;
    uint32 records, primitives, vertices, color, triangle_color, semitransparent, variant;
    uint32 remaining_groups, last_matrix = 0, result;
    FUNCTION_MARKER(0x80023F94, "SCUS_942.49");
    if ((uint32)(limit - packet) <= face_capacity * 10 + 2)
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
                {
                    words[i] = r_u32(matrix + block * 16 + i * 4);
                }
                for (uint32 i = 0; i < 4; ++i)
                {
                    xport_gte_write_control(block * 4 + i, words[i]);
                }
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
            {
                xport_gte_write_data(i, r_u32(vertex + i * 4));
            }
            xport_gte_execute(0x4A280030);
            for (uint32 i = 0; i < 3; ++i)
            {
                w_u32(projected + i * 4, xport_gte_read_data(12 + i));
            }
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
                    {
                        indices[i] = r_u8(face + 16 + i);
                    }
                    for (uint32 i = 0; i < 3; ++i)
                    {
                        xport_gte_write_data(12 + i, r_u32(0x1F8000E0 + 4 * indices[i]));
                    }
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
                uint32 *current_packet = packet;
                for (uint32 i = 0; i < count; ++i)
                {
                    indices[i] = r_u8(face + 16 + i);
                }
                for (uint32 i = 0; i < count; ++i)
                {
                    xy[i] = r_u32(0x1F8000E0 + 4 * indices[i]);
                }
                if (count == 4)
                    current_packet[8] = xy[3];
                current_packet[2] = xy[0];
                current_packet[4] = xy[1];
                current_packet[6] = xy[2];
                uint32 uv0 = r_u32(face + 4);
                uint32 uv1 = r_u32(face + 8);
                sint16 uv2 = r_s16(face + 12);
                sint16 uv3;
                if (count == 4)
                    uv3 = r_s16(face + 14);
                current_packet[1] = count == 3 ? triangle_color : color | (command << 24);
                current_packet[3] = uv0;
                current_packet[5] = uv1;
                current_packet[7] = (current_packet[7] & 0xFFFF0000u) | (uint16)uv2;
                if (count == 4)
                    current_packet[9] = (current_packet[9] & 0xFFFF0000u) | (uint16)uv3;
                setlen(current_packet, count == 3 ? 7 : 9);
                AddPrim(ordering, current_packet);
                packet += count == 3 ? 8 : 10;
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
        setlen(packet, 1);
        result = match_settings.options.dither;
        packet[1] = result ? 0xE1000260 : 0xE1000060;
        packet += 2;
    }
    *cursor = packet;
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_8004AAD4(GAME_OBJECT *vehicle, GAME_OBJECT *projectile)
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
    const VEHICLE_BOX *bounds = &vehicle->vehicle.bounds;
    for (uint32 face = 0;; ++face)
    {
        const CollisionPolygon *plane = &bounds->faces[face];
        if ((sint32)collision_intersect_segment(plane, (const uint32 *)previous, 0, (uint32 *)intersection) >= 0 || (sint32)collision_intersect_segment(plane, (const uint32 *)current, 0, (uint32 *)intersection) >= 0)
            break;
        sint32 *inside = 0;
        if (bounds->minimum[0] < previous[0] && previous[0] < bounds->maximum[0] && bounds->minimum[2] < previous[2] && previous[2] < bounds->maximum[2] && bounds->minimum[1] < previous[1] && previous[1] < bounds->maximum[1])
            inside = previous;
        else if (bounds->minimum[0] < current[0] && current[0] < bounds->maximum[0] && bounds->minimum[2] < current[2] && current[2] < bounds->maximum[2] && bounds->minimum[1] < current[1] && current[1] < bounds->maximum[1])
            inside = current;
        if (inside != 0)
        {
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                intersection[axis] = (sint32)((uint32)inside[axis] << 12);
            }
            break;
        }
        if (face >= 5)
            return 0;
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        point[axis] = (sint16)((sint32)((uint32)intersection[axis] + 2048) >> 12);
    }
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
    if (vehicle->vehicle.role == 1)
        pad_player_feedback(vehicle->vehicle.player, 15);
    return 1;
}
