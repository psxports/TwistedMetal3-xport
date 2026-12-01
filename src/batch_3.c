#include "batch.h"

sint32 sub_8004F7C4(uint16 buttons, uint32 mode)
{
    FUNCTION_MARKER(0x8004F7C4, "SCUS_942.49");
    uint32 binding = sub_8004F6E0(buttons, mode);
    return binding ? r_s8(binding + 8) : -1;
}

uint32 sub_8004F7FC(uint32 frame)
{
    FUNCTION_MARKER(0x8004F7FC, "SCUS_942.49");
    uint32 controller = r_u32(0x80089BEC);
    uint32 input = 0x800D1D00 + controller * 24;
    uint32 disabled = r_u32(input + 20);
    if (disabled)
        return disabled;
    uint32 preset = r_u8(input + 13);
    uint32 binding = 0x800D29BE + controller * 144 + preset * 38;
    for (uint32 item = 0; item < 12; ++item)
    {
        uint32 mask = r_u16(binding);
        uint32 count = 0;
        for (uint32 bit = 0; bit < 16; ++bit)
            count += (mask >> bit) & 1;
        uint32 displayed_button = 0;
        if (count)
        {
            uint32 ordinal = (sub_80039FC8() / 10) % count + 1;
            mask = r_u16(binding);
            uint32 found = 0;
            for (uint32 bit = 0; bit < 16; ++bit)
            {
                found += (mask >> bit) & 1;
                if (found == ordinal)
                {
                    displayed_button = (uint32)1 << bit;
                    break;
                }
            }
        }
        uint32 column = item / 6;
        uint32 label_x = column * 160;
        if (!column)
            label_x += 16;
        uint32 primary_height = r_u8(0x8007F258);
        uint32 alternate_height = r_u8(0x8007F270);
        uint32 line_height = (primary_height < alternate_height ? alternate_height : primary_height) + 4;
        uint32 label_y = (item % 6) * line_height + 64;
        uint32 selected = r_u32(0x80089E48);
        uint32 tint = r_u32(0x80089C18) ? 0xFFFF : 0x840;
        sub_8004D628(r_u32(0x8007FEE4 + item * 4), label_x, label_y, item, selected, tint, 1, 0x8007F24C, frame);
        controller = r_u32(0x80089BEC);
        uint32 mode = r_u8(0x800D1D0D + controller * 24);
        uint32 name = sub_8004F78C(displayed_button, mode);
        uint32 font = name ? 0x8007F264 : 0x8007F004;
        uint32 half_width = ((uint32)r_u8(font + 13) + 16) >> 1;
        uint32 name_x = label_x - (column ? 16 : 32) + 160 - half_width;
        sint32 height = r_u8(font + 12);
        sint32 base_height = r_u8(0x8007F258);
        uint32 name_y = label_y - (uint32)((height - base_height) / 2);
        if (name)
            sub_80049284(name, font, name_x, name_y, frame, frame + 0x20BC8, 0);
        else
            sub_80049284(0x80089C54, font, name_x, name_y, frame, frame + 0x20BC8, 18, 128u, 128u, 0u, 1u, 1u);
        binding += 2;
    }
    return 0;
}

uint32 sub_8004FB4C(void)
{
    FUNCTION_MARKER(0x8004FB4C, "SCUS_942.49");
    uint32 controller = r_u32(0x80089BEC);
    uint32 value = r_u32(0x800D2A30 + controller * 144);
    value = sub_8004EB10(value, 0, 1, 1);
    controller = r_u32(0x80089BEC);
    w_u32(0x800D2A30 + controller * 144, value);
    return value;
}

uint32 sub_8004FC1C(void)
{
    FUNCTION_MARKER(0x8004FC1C, "SCUS_942.49");
    uint32 controller = r_u32(0x80089BEC);
    uint32 value = r_u32(0x800D2A34 + controller * 144);
    value = sub_8004EB10(value, 0, 1, 1);
    controller = r_u32(0x80089BEC);
    w_u32(0x800D2A34 + controller * 144, value);
    return value;
}

void sub_8004FBB4(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x8004FBB4, "SCUS_942.49");
    uint32 controller = r_u32(0x80089BEC);
    uint32 value = r_u32(0x800D2A30 + controller * 144);
    sub_8004E9B8(frame, y, 0x8004FBB4, 2, 0x800898B0, value, 3, 0);
}

void sub_8004FC84(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x8004FC84, "SCUS_942.49");
    uint32 controller = r_u32(0x80089BEC);
    uint32 value = r_u32(0x800D2A34 + controller * 144);
    sub_8004E9B8(frame, y, 0x8004FC84, 2, 0x800898B0, value, 3, 0);
}

uint32 sub_8005006C(uint32 text)
{
    FUNCTION_MARKER(0x8005006C, "SCUS_942.49");
    uint32 high = r_u8(text);
    uint32 low = r_u8(text + 1);
    return sub_800564A4((high << 8) | low);
}

uint32 sub_80050098(uint32 text, uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x80050098, "SCUS_942.49");
    uint32 characters = 0;
    uint16 rectangle[4];
    uint32 rectangle_address = DRAFT_LOCAL_ADDRESS(rectangle, sizeof(rectangle));
    for (uint32 strip = 0; strip < 4; ++strip)
    {
        sub_800566A4(0x800D3970, 0, 1024);
        for (uint32 column = 0; column < 8; ++column)
        {
            if (!r_u8(text))
                break;
            ++characters;
            uint32 glyph = sub_8005006C(text);
            if (glyph != 0xFFFFFFFF)
            {
                for (uint32 row = 0; row < 15; ++row)
                {
                    uint32 output = 0x800D3970 + column * 8 + row * 64;
                    for (sint32 bit = 7; bit > 0; bit -= 2)
                    {
                        uint32 value = (r_u16(glyph) >> bit) & 1;
                        w_u8(output, value);
                        if ((r_u16(glyph) >> (bit - 1)) & 1)
                            value |= 0x10;
                        w_u8(output++, value);
                    }
                    for (sint32 bit = 15; bit >= 9; bit -= 2)
                    {
                        uint32 value = (r_u16(glyph) >> bit) & 1;
                        w_u8(output, value);
                        if ((r_u16(glyph) >> (bit - 1)) & 1)
                            value |= 0x10;
                        w_u8(output++, value);
                    }
                    glyph += 2;
                }
            }
            text += 2;
        }
        rectangle[1] = (uint16)(y + strip * 16);
        rectangle[2] = 32;
        rectangle[0] = (uint16)x;
        rectangle[3] = 16;
        sub_800579FC(rectangle_address, 0x800D3970);
        sub_80057750(0);
    }
    return characters;
}

void sub_80051328(sint32 entered, uint32 menu)
{
    /* TODO: Route public entry 80051320 with the original count and menu loads */
    w_u32(menu + 28, 0);
    if (entered < 5)
    {
        sub_8004C620(0);
        uint32 controller = r_u32(0x80089BEC);
        uint32 input = 0x800D1D00 + controller * 24;
        uint32 pressed = r_u16(input + 8);
        if (pressed)
        {
            uint32 count = r_u32(0x80089C78);
            w_u16(0x800D3D70 + count * 2, pressed);
            uint32 held = r_u16(input);
            ++count;
            w_u32(0x80089C78, count);
            if ((held & 0x40) && count == 5)
                w_u32(0x80089C7C, 1);
        }
        return;
    }
    if (r_u32(0x80089C7C))
    {
        uint32 input = 0x800D1D00 + r_u32(0x80089BEC) * 24;
        uint32 released = r_u16(input + 10);
        if (released & 0x40)
        {
            w_u16(input + 10, released & 0xFFBF);
            w_u32(0x80089C7C, 0);
        }
        if (r_u32(0x80089C7C))
            return;
    }
    w_u16(0x800D3D7A, 0);
    uint32 sound = 11;
    if (sub_800480C8(0x800D3D70) == 0xFFFFFFFF)
    {
        uint32 matches = 0;
        uint16 candidate[8];
        for (uint32 seed = 0; seed < 3; ++seed)
        {
            for (uint32 level = 1; level < 8; ++level)
            {
                for (uint32 vehicle = 0; vehicle < 16; ++vehicle)
                {
                    if (vehicle >= 14)
                        continue;
                    sub_800512BC(seed, level, vehicle, candidate);
                    if (!sub_80047F90(0x800D3D70, candidate))
                        continue;
                    w_u32(0x800D28CC, level);
                    w_u32(0x800D28D0, vehicle);
                    w_u32(0x800D2940, seed);
                    w_u32(0x800D296C, 1);
                    w_u32(0x800D295C, 0);
                    w_u32(0x800D2968, 0);
                    w_u32(0x800D28B8, 1);
                    w_u32(0x800D28BC, 0);
                    uint32 root = r_u32(0x800804BC);
                    w_u32(root + 12, 0x8007FF14);
                    ++matches;
                    if (r_u8(r_u32(0x800804BC) + 20))
                    {
                        uint32 item = 0, offset = 0;
                        do
                        {
                            uint32 page = r_u32(r_u32(0x800804BC) + offset + 28);
                            uint32 category = sub_8004C6C0(page);
                            if (category || r_u32(r_u32(0x800804BC) + offset + 28) == 0x800D36E0)
                                w_u32(r_u32(0x800804BC) + offset + 28, 0x800D36E0);
                            ++item;
                            offset += 28;
                            if (item >= r_u8(r_u32(0x800804BC) + 20))
                                break;
                        } while (1);
                    }
                    root = r_u32(0x800804BC);
                    w_u32(root + 32, 0x80089AE4);
                    uint32 current_menu = r_u32(0x80089BE4);
                    root = r_u32(0x800804BC);
                    w_u32(current_menu + 28, root);
                    uint32 input = 0x800D1D0A + r_u32(0x80089BEC) * 24;
                    w_u16(input, r_u16(input) | 0x40);
                }
            }
        }
        sound = matches ? 0 : 21;
    }
    sub_8004A294(22, sound, 0);
    w_u32(0x80089C78, 0);
    sub_8004C620(1);
    uint32 input = 0x800D1D00 + r_u32(0x80089BEC) * 24;
    uint32 pressed = r_u16(input + 8);
    uint32 held = r_u16(input);
    w_u16(input + 8, pressed | 0x10);
    w_u16(input, held | 0x10);
}

uint32 sub_8005166C(uint32 frame)
{
    FUNCTION_MARKER(0x8005166C, "SCUS_942.49");
    uint32 x = 96;
    for (sint32 item = 0; item < 5; ++item)
    {
        uint32 controller = r_u32(0x80089BEC);
        uint32 buttons = r_u16(0x800D3D70 + (uint32)item * 2);
        uint32 mode = r_u8(0x800D1D0D + controller * 24);
        uint32 name = sub_8004F78C(buttons, mode);
        if (item < r_s32(0x80089C78) && name)
        {
            uint32 y = 120 - (r_u8(0x8007F270) >> 1);
            sub_80049284(name, 0x8007F264, x, y, frame, frame + 0x20BC8, 0);
        }
        else
        {
            uint32 y = 120 - (r_u8(0x8007F010) >> 1);
            sub_80049284(0x80089C54, 0x8007F004, x, y, frame, frame + 0x20BC8, 18, 128u, 128u, 0u, 1u, 1u);
        }
        x += 28;
    }
    return 0;
}

void sub_80051878(void)
{
    FUNCTION_MARKER(0x80051878, "SCUS_942.49");
    uint32 menu = r_u32(0x80089BE4);
    w_u32(menu + 28, 0);
    if (sub_80047C44(0x45, 1) == 1)
    {
        menu = r_u32(0x80089BE4);
        uint32 controller = r_u32(0x80089BEC);
        w_u32(menu + 28, 0x80080070);
        uint32 input = 0x800D1D0A + controller * 24;
        w_u16(input, r_u16(input) | 0x40);
    }
}

void sub_800518E8(void)
{
    FUNCTION_MARKER(0x800518E8, "SCUS_942.49");
    w_u32(r_u32(0x80089BE4) + 28, 0);
    if (sub_800474AC() == 2)
    {
        uint32 first = sub_8005FA24(0xFFFFFFFF);
        uint32 second = sub_8005FA24(0xFFFFFFFF);
        uint32 third = sub_8005FA24(0xFFFFFFFF);
        uint32 fourth = sub_8005FA24(0xFFFFFFFF);
        uint32 fifth = sub_8005FA24(0xFFFFFFFF);
        w_u32(0x800D293C, first * second * third * fourth * fifth);
    }
    if (sub_80047C44(0x47, 1) != 1)
        return;
    uint32 outgoing = sub_800474AC() == 2 ? 4 : 0;
    uint32 incoming = sub_800474AC() != 2 ? 4 : 0;
    if (sub_80047630(0x800D295C, outgoing, 0x800D295C, incoming) != 1)
        return;
    if (sub_80047630(0x800D28B8, 4, 0x800D28BC, 4) != 1)
        return;
    outgoing = sub_800474AC() == 2 ? 4 : 0;
    incoming = sub_800474AC() != 2 ? 4 : 0;
    if (sub_80047630(0x800D2940, outgoing, 0x800D2940, incoming) != 1)
        return;
    outgoing = sub_800474AC() == 2 ? 4 : 0;
    incoming = sub_800474AC() != 2 ? 4 : 0;
    if (sub_80047630(0x800D293C, outgoing, 0x800D293C, incoming) != 1)
        return;
    outgoing = r_u32(0x800D28B8) << 2;
    incoming = r_u32(0x800D28BC) << 2;
    if (sub_80047630(0x800D28D0, outgoing, 0x800D28D0 + outgoing, incoming) != 1)
        return;
    outgoing = r_u32(0x800D28B8) * 144;
    incoming = r_u32(0x800D28BC) * 144;
    if (sub_80047630(0x800D29BC, outgoing, 0x800D29BC + outgoing, incoming) != 1)
        return;
    if (sub_80047314(0x800D28B8) != 1)
        return;
    uint32 enabled;
    uint32 enabled_address = DRAFT_LOCAL_ADDRESS(&enabled, sizeof(enabled));
    for (uint32 feature = 0; feature < 30; ++feature)
    {
        enabled = sub_80048078(feature);
        outgoing = sub_800474AC() == 2 ? 4 : 0;
        incoming = sub_800474AC() != 2 ? 4 : 0;
        if (!sub_80047630(enabled_address, outgoing, enabled_address, incoming))
            return;
        if (sub_800474AC() == 1)
        {
            if (enabled)
                sub_800480AC(feature);
            else
                sub_80048094(feature);
        }
    }
    uint32 menu = r_u32(0x80089BE4);
    uint32 controller = r_u32(0x80089BEC);
    w_u32(menu + 28, 0x800D36E0);
    uint32 input = 0x800D1D0A + controller * 24;
    w_u16(input, r_u16(input) | 0x40);
}

uint32 sub_80052540(void)
{
    FUNCTION_MARKER(0x80052540, "SCUS_942.49");
    if (r_s32(0x800D28BC) >= 2)
        w_u32(0x800D28BC, 1);
    uint32 value = sub_8004EB10(r_u32(0x800D28BC), 0, 1, 1);
    w_u32(0x800D28BC, value);
    return value;
}

void sub_80052594(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80052594, "SCUS_942.49");
    uint32 value = r_u32(0x800D28BC);
    sub_8004E9B8(frame, y, 0x80052594, 2, 0x800898A0, value, 3, 0);
}

uint32 sub_80052A4C(void)
{
    FUNCTION_MARKER(0x80052A4C, "SCUS_942.49");
    uint32 value = sub_8004EB10(r_u32(0x800D28CC), 0, 7, 1);
    w_u32(0x800D28CC, value);
    return value;
}

uint32 sub_80052A88(uint32 group, uint32 model, uint32 vertices, uint32 ordering_entry, uint32 *cursor_address, uint32 end)
{
    FUNCTION_MARKER(0x80052A88, "SCUS_942.49");
    uint32 first_count = r_u8(group + 1);
    SVECTOR normals[256] = {0};
    uint32 faces = model + r_u32(group + 4);
    vertices += (uint32)r_u16(group + 2) * 8;
    sint32 first[4] = {0}, second[4] = {0}, cross[4] = {0};
    uint32 first_address = DRAFT_LOCAL_ADDRESS(first, sizeof(first));
    uint32 second_address = DRAFT_LOCAL_ADDRESS(second, sizeof(second));
    uint32 cross_address = DRAFT_LOCAL_ADDRESS(cross, sizeof(cross));
    if (first_count)
    {
        uint32 face = faces, index = 0;
        do
        {
            uint32 a = vertices + (uint32)r_u8(face + 4) * 8;
            uint32 b = vertices + (uint32)r_u8(face + 5) * 8;
            sint32 ax = r_s16(a), ay = r_s16(a + 2), bx = r_s16(b);
            sint32 az = r_s16(a + 4), by = r_s16(b + 2), bz = r_s16(b + 4);
            first[0] = ax - bx;
            first[1] = ay - by;
            first[2] = az - bz;
            a = vertices + (uint32)r_u8(face + 6) * 8;
            ++index;
            b = vertices + (uint32)r_u8(face + 5) * 8;
            ax = r_s16(a);
            ay = r_s16(a + 2);
            bx = r_s16(b);
            az = r_s16(a + 4);
            by = r_s16(b + 2);
            bz = r_s16(b + 4);
            second[0] = ax - bx;
            second[1] = ay - by;
            second[2] = az - bz;
            VectorNormal((VECTOR *)first, (VECTOR *)first);
            VectorNormal((VECTOR *)second, (VECTOR *)second);
            sub_8005C168(second_address, first_address, cross_address);
            VectorNormalS((VECTOR *)cross, &normals[index - 1]);
            face += 20;
        } while (index < r_u8(group + 1));
    }
    uint32 cursor = *cursor_address;
    uint32 capacity = (end - cursor) / 36;
    uint32 count = r_u8(group + 1);
    if (capacity < count)
        count = capacity;
    uint32 projection[3];
    uint32 projection_address = DRAFT_LOCAL_ADDRESS(projection, sizeof(projection));
    uint32 average[4] = {0};
    uint16 normal[4] = {0};
    uint32 normal_address = DRAFT_LOCAL_ADDRESS(normal, sizeof(normal));
    uint32 face = faces;
    for (uint32 index = 0; index < count; ++index, face += 20)
    {
        uint32 corners, bytes, projected;
        if (r_u8(face + 3) == 56)
        {
            uint32 unclipped = r_u8(face + 15);
            uint32 a = vertices + (uint32)r_u8(face + 4) * 8;
            uint32 b = vertices + (uint32)r_u8(face + 5) * 8;
            uint32 c = vertices + (uint32)r_u8(face + 6) * 8;
            uint32 d = vertices + (uint32)r_u8(face + 7) * 8;
            if (unclipped)
                projected = sub_8005C3F4(a, b, c, d, cursor + 8, cursor + 16, cursor + 24, cursor + 32, projection_address, projection_address + 4);
            else
                projected = sub_8005C504(a, b, c, d, cursor + 8, cursor + 16, cursor + 24, cursor + 32, projection_address, projection_address + 8, projection_address + 4);
            corners = 4;
            bytes = 36;
        }
        else
        {
            uint32 unclipped = r_u8(face + 15);
            uint32 a = vertices + (uint32)r_u8(face + 4) * 8;
            uint32 b = vertices + (uint32)r_u8(face + 5) * 8;
            uint32 c = vertices + (uint32)r_u8(face + 6) * 8;
            if (unclipped)
                projected = sub_8005C364(a, b, c, cursor + 8, cursor + 16, cursor + 24, projection_address, projection_address + 4);
            else
                projected = sub_8005C474(a, b, c, cursor + 8, cursor + 16, cursor + 24, projection_address, projection_address + 8, projection_address + 4);
            corners = 3;
            bytes = 28;
        }
        if ((sint32)projected <= 0)
            continue;
        sub_8005B8D4();
        for (uint32 corner = 0; corner < corners; ++corner)
        {
            uint32 vertex = r_u8(face + 4 + corner);
            uint32 color = face + (corner ? (corner + 1) * 4 : 0);
            uint32 color_output = cursor + 4 + corner * 8;
            average[0] = average[1] = average[2] = 0;
            sint32 contributors = 0;
            uint32 other = faces, other_index = 0;
            if (r_u8(group + 1))
            {
                do
                {
                    if ((r_u8(other + 4) == vertex || r_u8(other + 5) == vertex || r_u8(other + 6) == vertex || (r_u8(other + 3) == 56 && r_u8(other + 7) == vertex)) && (sint32)sub_80013E5C(&normals[index], &normals[other_index]) >= 1060)
                    {
                        ++contributors;
                        sint32 x = normals[other_index].vx;
                        sint32 z = normals[other_index].vz;
                        sint32 y = normals[other_index].vy;
                        average[0] += (uint32)x;
                        average[2] += (uint32)z;
                        average[1] += (uint32)y;
                    }
                    ++other_index;
                    other += 20;
                } while (other_index < r_u8(group + 1));
            }
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                sint32 value = (sint32)average[axis];
                average[axis] = contributors ? (uint32)(value / contributors) : (value < 0 ? 1u : 0xFFFFFFFF);
            }
            VectorNormalS((VECTOR *)average, (SVECTOR *)normal);
            sub_8005BF48(normal_address, color, color_output);
        }
        sub_8005B978();
        uint32 head = r_u32(ordering_entry);
        w_u32(cursor, (head & 0xFFFFFF) | ((bytes / 4 - 1) << 24));
        uint32 packet = cursor & 0xFFFFFF;
        cursor += bytes;
        w_u32(ordering_entry, packet);
    }
    *cursor_address = cursor;
    return 0;
}

void sub_80053128(uint32 frame, uint32 angle)
{
    FUNCTION_MARKER(0x80053128, "SCUS_942.49");
    MATRIX color = {0};
    const uint32 color_offsets[9] = {16, 18, 20, 8, 10, 12, 0, 2, 4};
    for (uint32 index = 0; index < 9; ++index)
        color.m[index / 3][index % 3] = r_u16(0x80089E74 + color_offsets[index]);
    uint32 model_matrix[8] = {0};
    uint32 model_address = DRAFT_LOCAL_ADDRESS(model_matrix, sizeof(model_matrix));
    MATRIX light = {0};
    uint32 light_address = DRAFT_LOCAL_ADDRESS(&light, sizeof(light));
    sint32 vector[4] = {0};

    sint16 normal[4] = {0};

    uint32 old_x, old_y;
    uint32 old_x_address = DRAFT_LOCAL_ADDRESS(&old_x, sizeof(old_x));
    uint32 old_y_address = DRAFT_LOCAL_ADDRESS(&old_y, sizeof(old_y));
    sub_8005B8D4();
    sub_8005BDD4(old_x_address, old_y_address);
    SetGeomOffset(160, 120);
    sub_8001434C(angle, (MATRIX *)model_matrix);
    model_matrix[5] = 0;
    model_matrix[6] = 0;
    model_matrix[7] = 3000;
    for (uint32 row = 0; row < 3; ++row)
    {
        vector[0] = r_s16(0x80089E58 + row * 2);
        vector[1] = r_s16(0x80089E60 + row * 2);
        vector[2] = r_s16(0x80089E68 + row * 2);
        VectorNormalS((VECTOR *)vector, (SVECTOR *)normal);
        sub_80013FB4((uint32 *)vector, (uint32)r_s16(0x80089E90 + row * 2), normal);
        light.m[row][0] = (sint16)vector[0];
        light.m[row][1] = (sint16)vector[1];
        light.m[row][2] = (sint16)vector[2];
    }
    sub_8005B504(light_address, model_address, light_address);
    SetLightMatrix(&light);
    SetBackColor(48, 48, 48);
    SetColorMatrix(&color);
    sub_8005BD24(model_address);
    sub_8005BDB4(model_address);
    uint32 cursor = frame + 0x20E78;
    uint32 resource = r_u32(0x80089E8C);
    uint32 groups = r_u32(resource + 24);
    uint32 model = r_u32(resource + 12);
    uint32 level = r_u32(0x800D28CC);
    uint32 vertices = r_u32(resource + 16);
    sub_80052A88(groups + level * 8, model, vertices, frame + 0x20BCC, &cursor, frame + 0x21C88);
    SetGeomOffset((sint32)old_x, (sint32)old_y);
    sub_8005B978();
}

void sub_800533A0(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800533A0, "SCUS_942.49");
    uint32 level = r_u32(0x800D28CC);
    sub_80049284(r_u32(0x8007FE6C + level * 4), 0x8007F004, 300, y, frame, frame + 0x20BC8, 24, 1u, 1u);
    if (r_u32(0x800D2F20) == 2)
    {
        uint32 buttons = r_u16(0x800D1D00 + r_u32(0x80089BEC) * 24);
        if (!(buttons & 0x800) || (buttons & 4))
            w_u32(0x80089C84, r_u32(0x80089C84) + 51);
        else if (buttons & 8)
            w_u32(0x80089C84, r_u32(0x80089C84) - 51);
        else if (buttons & 1)
            w_u32(0x80089C84, r_u32(0x80089C84) + 12);
        else if (buttons & 2)
            w_u32(0x80089C84, r_u32(0x80089C84) - 12);
        uint32 angle = r_u32(0x80089C84) & 0xFFF;
        w_u32(0x80089C84, angle);
        sub_80053128(frame, angle);
    }
}

uint32 sub_800534E0(void)
{
    FUNCTION_MARKER(0x800534E0, "SCUS_942.49");
    uint32 value = sub_8004EB10(r_u32(0x800D2990), 0, 1, 1);
    w_u32(0x800D2990, value);
    return value;
}

void sub_8005351C(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x8005351C, "SCUS_942.49");
    sub_8004E9B8(frame, y, 0x8005351C, 2, 0x80089920, r_u32(0x800D2990), 3, 0);
}

uint32 sub_8005356C(void)
{
    FUNCTION_MARKER(0x8005356C, "SCUS_942.49");
    uint32 mode = r_u32(0x800D2994);
    uint32 value = r_u32(0x800D2998);
    value = sub_8004EB10(value, mode == 1, 99, 1);
    w_u32(0x800D2998, value);
    return value;
}

void sub_800535B0(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800535B0, "SCUS_942.49");
    uint32 current = r_u32(0x800D2998);
    uint32 value = current - 2;
    if ((sint32)value <= 0)
    {
        if (r_u32(0x800D2994) == 1)
            value = current - 3;
        if ((sint32)value < 0)
            value += 100;
    }
    char strings[5][12];
    uint32 strings_address = DRAFT_LOCAL_ADDRESS(strings, sizeof(strings));
    uint32 labels[5];
    uint32 labels_address = DRAFT_LOCAL_ADDRESS(labels, sizeof(labels));
    for (uint32 item = 0; item < 5; ++item)
    {
        if (value)
        {
            uint32 output = strings_address + item * 12;
            sub_800496E0(output, 0x80089C80, value);
            labels[item] = output;
        }
        else
            labels[item] = 0x80088BE8;
        ++value;
        if ((sint32)value >= 100)
            value = 0;
        if (!value && r_u32(0x800D2994) == 1)
            value = 1;
    }
    sub_8004E9B8(frame, y, 0x800535B0, 5, labels_address, 2, 3, 0);
}

uint32 sub_8005370C(void)
{
    FUNCTION_MARKER(0x8005370C, "SCUS_942.49");
    uint32 mode = r_u32(0x800D2994);
    if (mode == 1 && !r_u32(0x800D2998))
        w_u32(0x800D2998, mode);
    mode = sub_8004EB10(r_u32(0x800D2994), 0, 1, 1);
    w_u32(0x800D2994, mode);
    return mode;
}

void sub_80053774(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80053774, "SCUS_942.49");
    sub_8004E9B8(frame, y, 0x80053774, 2, 0x80089930, r_u32(0x800D2994), 3, 0);
}

uint32 sub_800537C4(void)
{
    FUNCTION_MARKER(0x800537C4, "SCUS_942.49");
    uint32 local = r_u32(0x800D28B8);
    uint32 remote = r_u32(0x800D28BC);
    uint32 minimum = 0;
    if (local + remote == 1)
        minimum = sub_80048078(21) == 0;
    local = r_u32(0x800D28B8);
    remote = r_u32(0x800D28BC);
    uint32 value = r_u32(0x800D28C4);
    value = sub_8004EB10(value, minimum, 8 - (local + remote), 1);
    w_u32(0x800D28C4, value);
    return value;
}

void sub_80053844(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80053844, "SCUS_942.49");
    uint32 local = r_u32(0x800D28B8);
    uint32 remote = r_u32(0x800D28BC);
    uint32 minimum = 0;
    if (local + remote == 1 && !sub_80048078(21))
        minimum = 1;
    local = r_u32(0x800D28B8);
    remote = r_u32(0x800D28BC);
    uint32 maximum = 8 - (local + remote);
    uint32 count = maximum - minimum + 1;
    char strings[9][12];
    uint32 strings_address = DRAFT_LOCAL_ADDRESS(strings, sizeof(strings));
    uint32 labels[9];
    uint32 labels_address = DRAFT_LOCAL_ADDRESS(labels, sizeof(labels));
    for (sint32 index = 0; index < (sint32)count; ++index)
    {
        uint32 text = strings_address + (uint32)index * 12;
        sub_800496E0(text, 0x80089C80, minimum + (uint32)index);
        labels[index] = text;
    }
    uint32 selected = r_u32(0x800D28C4) - minimum;
    sub_8004E9B8(frame, y, 0x80053844, count, labels_address, selected, 3, 0);
}

uint32 sub_80053984(void)
{
    FUNCTION_MARKER(0x80053984, "SCUS_942.49");
    return r_s32(0x800D28C4) > 0;
}

uint32 sub_80053994(void)
{
    FUNCTION_MARKER(0x80053994, "SCUS_942.49");
    uint32 value = sub_8004EB10(r_u32(0x800D299C), 0, 2, 1);
    w_u32(0x800D299C, value);
    return value;
}

uint32 sub_800539D0(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800539D0, "SCUS_942.49");
    uint32 disabled = sub_80053984() == 0;
    uint32 selected = r_u32(0x800D299C);
    return sub_8004E9B8(frame, y, 0x800539D0, 3, 0x8007FED8, selected, 0, disabled);
}

uint32 sub_80053B1C(void)
{
    FUNCTION_MARKER(0x80053B1C, "SCUS_942.49");
    uint32 local = r_u32(0x800D28B8);
    uint32 remote = r_u32(0x800D28BC);
    uint32 selected = r_u32(0x80089BF0);
    uint32 field = 0x800D28D0 + (local + remote + selected) * 4;
    uint32 value = sub_8004EB10(r_u32(field), 0, 15, 1);
    uint32 controller = r_u32(0x80089BEC);
    w_u32(field, value);
    uint32 direction = (r_u16(0x800D1D08 + controller * 24) & 0x8000) ? 0xFFFFFFFF : 1;
    if (value - 14 < 2)
    {
        do
        {
            uint32 next = r_u32(field) + direction;
            w_u32(field, next);
            if (next >= 16)
                w_u32(field, 0);
            value = r_u32(field);
        } while (value - 14 < 2);
    }
    return 0;
}

uint32 sub_80053BF8(void)
{
    FUNCTION_MARKER(0x80053BF8, "SCUS_942.49");
    sub_80053B1C();
    uint32 local = r_u32(0x800D28B8);
    uint32 remote = r_u32(0x800D28BC);
    uint32 selected = r_u32(0x80089BF0);
    uint32 controller = r_u32(0x80089BEC);
    return sub_80053A3C(controller, local + remote + selected);
}

uint32 sub_80053DB8(uint32 frame, uint32 context, uint32 y)
{
    FUNCTION_MARKER(0x80053DB8, "SCUS_942.49");
    uint32 local = r_u32(0x800D28B8);
    uint32 remote = r_u32(0x800D28BC);
    uint32 selected = r_u32(0x80089BF0);
    return sub_80053C40(frame, context, y, local + remote + selected);
}

uint32 sub_80053DF4(uint32 frame, uint32 context, uint32 y)
{
    FUNCTION_MARKER(0x80053DF4, "SCUS_942.49");
    return sub_80053DB8(frame, context, y);
}

uint32 sub_80053EB4(void)
{
    FUNCTION_MARKER(0x80053EB4, "SCUS_942.49");
    sint16 rectangle[4] = {0, 240, 320, 240};
    uint32 rectangle_address = DRAFT_LOCAL_ADDRESS(rectangle, sizeof(rectangle));
    return sub_80057ABC(rectangle_address, 320, 0);
}

uint32 sub_80053F68(uint32 settings_page, uint32 local_count)
{
    /* TODO: Route public entry 80053F60 with page 800D0000 and its loaded local count */
    uint32 settings = settings_page + 0x28B8;
    uint32 total = local_count + r_u32(settings + 4);
    uint32 maximum = 8 - total;
    uint32 difference = r_u32(settings + 12) - maximum;
    uint32 count = maximum + ((sint32)difference < 0 ? difference : 0);
    w_u32(settings + 12, count);
    if (total == 1 && !count && !sub_80048078(21))
        w_u32(settings + 12, total);
    const uint32 root = 0x8008017C;
    if (r_u8(root + 20))
    {
        uint32 item = 0, entry = root;
        do
        {
            if (sub_8004C6C0(r_u32(entry + 28)))
            {
                if (r_u32(0x800D299C) == 2 && r_s32(0x800D28C4) > 0)
                {
                    w_u32(entry + 28, r_u32(0x80080270));
                    uint32 index = 0;
                    if ((sint32)(r_u32(0x800D28C4) - 1) > 0)
                    {
                        do
                        {
                            uint32 previous = r_u32(0x80080270 + index * 4);
                            ++index;
                            uint32 next = r_u32(0x80080270 + index * 4);
                            w_u32(previous + 28, next);
                        } while ((sint32)index < (sint32)(r_u32(0x800D28C4) - 1));
                    }
                    uint32 last = r_u32(0x80080270 + index * 4);
                    uint32 target = r_u32(0x800804BC);
                    w_u32(last + 28, target);
                    target = r_u32(0x800804BC);
                    last = r_u32(0x80080270 + index * 4);
                    w_u32(target + 12, last);
                }
                else
                {
                    w_u32(entry + 28, r_u32(0x800804BC));
                    uint32 target = r_u32(0x800804BC);
                    w_u32(target + 12, root);
                }
            }
            ++item;
            entry += 28;
        } while (item < r_u8(root + 20));
    }
    return 0;
}

uint32 sub_80054124(uint32 index)
{
    FUNCTION_MARKER(0x80054124, "SCUS_942.49");
    uint32 menu = r_u32(0x80089BE4);
    w_u32(0x80089BF0, index);
    if (r_u8(menu + 20))
    {
        uint32 selected_entry = 0x80080270 + index * 4;
        uint32 item = 0, offset = 0;
        do
        {
            uint32 child = r_u32(menu + offset + 28);
            if (child && child != 0x800D36E0)
                w_u32(child + 12, r_u32(selected_entry));
            menu = r_u32(0x80089BE4);
            ++item;
            offset += 28;
        } while (item < r_u8(menu + 20));
    }
    return 0;
}

uint32 sub_800541A4(void)
{
    FUNCTION_MARKER(0x800541A4, "SCUS_942.49");
    return sub_80054124(0);
}

uint32 sub_800541C4(void)
{
    FUNCTION_MARKER(0x800541C4, "SCUS_942.49");
    return sub_80054124(1);
}

uint32 sub_800541E4(void)
{
    FUNCTION_MARKER(0x800541E4, "SCUS_942.49");
    return sub_80054124(2);
}

uint32 sub_80054204(void)
{
    FUNCTION_MARKER(0x80054204, "SCUS_942.49");
    return sub_80054124(3);
}

uint32 sub_80054224(void)
{
    FUNCTION_MARKER(0x80054224, "SCUS_942.49");
    return sub_80054124(4);
}

uint32 sub_80054244(void)
{
    FUNCTION_MARKER(0x80054244, "SCUS_942.49");
    return sub_80054124(5);
}

uint32 sub_80054264(void)
{
    FUNCTION_MARKER(0x80054264, "SCUS_942.49");
    return sub_80054124(6);
}

uint32 sub_80054334(void)
{
    FUNCTION_MARKER(0x80054334, "SCUS_942.49");
    return sub_80054284(1);
}

uint32 sub_80054354(void)
{
    FUNCTION_MARKER(0x80054354, "SCUS_942.49");
    return sub_80054284(2);
}

uint32 sub_80054374(void)
{
    FUNCTION_MARKER(0x80054374, "SCUS_942.49");
    return sub_80054284(3);
}

uint32 sub_80054394(uint16 x, uint16 y)
{
    FUNCTION_MARKER(0x80054394, "SCUS_942.49");
    w_u16(0x8008ACD4, x);
    w_u16(0x8008ACD6, y);
    w_u16(0x8008ACD8, 256);
    w_u16(0x8008ACDA, 256);
    w_u16(0x800AE45C, x);
    w_u16(0x800AE45E, y);
    w_u16(0x800AE460, 256);
    w_u16(0x800AE462, 256);
    return 0x800AE45C;
}

void sub_800543CC(uint32 volume)
{
    FUNCTION_MARKER(0x800543CC, "SCUS_942.49");
    sub_80040898(volume);
}

uint32 sub_800543EC(uint32 volume)
{
    FUNCTION_MARKER(0x800543EC, "SCUS_942.49");
    return sub_800408A4(volume);
}

uint32 sub_8005440C(uint32 mode)
{
    FUNCTION_MARKER(0x8005440C, "SCUS_942.49");
    DrawSync(0);
    uint32 previous = r_u32(0x800D2EF0);
    w_u32(0x800D2EF0, mode);
    sub_8003CD8C(0x8008ACC8);
    uint32 x = r_u32(0x800D2910);
    uint32 y = r_u32(0x800D2914);
    uint32 result = sub_80054394((uint16)x, (uint16)y);
    w_u32(0x800D2EF0, previous);
    return result;
}

uint32 sub_8005447C(void)
{
    FUNCTION_MARKER(0x8005447C, "SCUS_942.49");
    uint32 controller = r_u32(0x80089BEC);
    if (r_u16(0x800D1D08 + controller * 24) & 0x10)
    {
        w_u32(0x800D2EF0, r_u32(0x800D2920));
        uint32 x = r_u32(0x800D2EE0);
        uint32 y = r_u32(0x800D2EE4);
        uint32 sound = r_u32(0x800D2EE8);
        uint32 music = r_u32(0x800D2EEC);
        w_u32(0x800D2910, x);
        w_u32(0x800D2914, y);
        w_u32(0x800D2918, sound);
        w_u32(0x800D291C, music);
        uint32 mode = r_u32(0x800D2EF0);
        uint32 repeat = r_u32(0x800D2EF4);
        uint32 extra = r_u32(0x800D2EF8);
        w_u32(0x800D2920, mode);
        w_u32(0x800D2924, repeat);
        w_u32(0x800D2928, extra);
        x = r_u32(0x800D2910);
        y = r_u32(0x800D2914);
        sub_80054394((uint16)x, (uint16)y);
        sub_800543CC(r_u32(0x800D2918));
        sub_800543EC(r_u32(0x800D291C));
        sub_8005440C(r_u32(0x800D2920));
    }
    else
    {
        uint32 menu = r_u32(0x80089BE4);
        sint32 selected = r_s8(menu + 21);
        if (r_u32(menu + (uint32)selected * 28 + 36) == 0x800547A0)
            return 0x800547A0;
    }
    uint32 input = sub_80040DA8(0, 2);
    return input ? sub_8004A570(input) : 0;
}

uint32 sub_8005462C(uint16 initial_buttons)
{
    /* TODO: Route public entry 80054624 with its loaded D1D00 buttons */
    if (initial_buttons & 0x1000)
    {
        uint32 y = r_u32(0x800D2914);
        if ((sint32)y > 0)
            w_u32(0x800D2914, y - 1);
    }
    if (r_u16(0x800D1D00) & 0x4000)
    {
        uint32 y = r_u32(0x800D2914);
        if ((sint32)y < 12)
            w_u32(0x800D2914, y + 1);
    }
    if (r_u16(0x800D1D00) & 0x8000)
    {
        uint32 x = r_u32(0x800D2910);
        if ((sint32)x >= -11)
            w_u32(0x800D2910, x - 1);
    }
    if (r_u16(0x800D1D00) & 0x2000)
    {
        uint32 x = r_u32(0x800D2910);
        if ((sint32)x < 12)
            w_u32(0x800D2910, x + 1);
    }
    uint32 x = r_u32(0x800D2910);
    uint32 y = r_u32(0x800D2914);
    return sub_80054394((uint16)x, (uint16)y);
}

uint32 sub_800547A0(void)
{
    FUNCTION_MARKER(0x800547A0, "SCUS_942.49");
    if (r_u16(0x800D1D00) & 0x2000)
    {
        uint32 volume = r_u32(0x800D2918);
        if ((sint32)volume < 16)
            w_u32(0x800D2918, volume + 1);
    }
    if (r_u16(0x800D1D00) & 0x8000)
    {
        uint32 volume = r_u32(0x800D2918);
        if ((sint32)volume > 0)
            w_u32(0x800D2918, volume - 1);
    }
    sub_800543CC(r_u32(0x800D2918));
    uint32 input = sub_80040DA8(0, 2);
    return input ? input : sub_8004A294(22, 2, 0);
}

uint32 sub_80054848(uint32 frame, uint32 volume, uint32 unused, uint32 y, uint32 bar, uint32 shadow)
{
    FUNCTION_MARKER(0x80054848, "SCUS_942.49");
    uint32 scaled = volume << 7;
    if ((sint32)scaled < 0)
        scaled += 15;
    uint32 right = (uint32)((sint32)scaled >> 4) + 160;
    uint32 top = y - 2;
    w_u16(bar + 10, (uint16)top);
    w_u16(bar + 18, (uint16)top);
    uint32 bottom = top + 12;
    w_u16(bar + 8, 160);
    w_u16(bar + 24, 160);
    w_u16(bar + 16, (uint16)right);
    w_u16(bar + 26, (uint16)bottom);
    w_u16(bar + 32, (uint16)right);
    w_u16(bar + 34, (uint16)bottom);
    sub_8004D260(bar, shadow, 2, 2);
    w_u8(shadow + 7, r_u8(shadow + 7) | 2);
    uint32 entry = frame + 0x20BC8;
    uint32 tag = r_u32(bar);
    uint32 head = r_u32(entry);
    w_u32(bar, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(entry);
    head = (head & 0xFF000000) | (bar & 0xFFFFFF);
    w_u32(entry, head);
    tag = r_u32(shadow);
    w_u32(shadow, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(entry);
    head = (head & 0xFF000000) | (shadow & 0xFFFFFF);
    w_u32(entry, head);
    return head;
}

uint32 sub_80054948(uint32 frame, uint32 context, uint32 y)
{
    FUNCTION_MARKER(0x80054948, "SCUS_942.49");
    uint32 volume = r_u32(0x800D2918);
    return sub_80054848(frame, volume, context, y, frame + 0x20D44, frame + 0x20D8C);
}

uint32 sub_80054994(void)
{
    FUNCTION_MARKER(0x80054994, "SCUS_942.49");
    if (r_u16(0x800D1D00) & 0x2000)
    {
        uint32 volume = r_u32(0x800D291C);
        if ((sint32)volume < 16)
            w_u32(0x800D291C, volume + 1);
    }
    if (r_u16(0x800D1D00) & 0x8000)
    {
        uint32 volume = r_u32(0x800D291C);
        if ((sint32)volume > 0)
            w_u32(0x800D291C, volume - 1);
    }
    return sub_800543EC(r_u32(0x800D291C));
}

uint32 sub_80054A1C(uint32 frame, uint32 context, uint32 y)
{
    FUNCTION_MARKER(0x80054A1C, "SCUS_942.49");
    uint32 volume = r_u32(0x800D291C);
    return sub_80054848(frame, volume, context, y, frame + 0x20D68, frame + 0x20DA4);
}

uint32 sub_80054A68(void)
{
    FUNCTION_MARKER(0x80054A68, "SCUS_942.49");
    uint32 previous = r_u32(0x800D2EF0);
    uint32 mode = sub_8004EB10(previous, 0, 1, 1);
    w_u32(0x800D2EF0, mode);
    return mode != previous ? sub_8005440C(mode) : mode;
}

uint32 sub_80054ABC(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80054ABC, "SCUS_942.49");
    return sub_8004E9B8(frame, y, 0x80054ABC, 2, 0x800898A0, r_u32(0x800D2EF0), 3, 0);
}

uint32 sub_80054B0C(void)
{
    FUNCTION_MARKER(0x80054B0C, "SCUS_942.49");
    uint32 value = sub_8004EB10(r_u32(0x800D2924), 0, 1, 1);
    w_u32(0x800D2924, value);
    return value;
}

uint32 sub_80054B48(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80054B48, "SCUS_942.49");
    return sub_8004E9B8(frame, y, 0x80054B48, 2, 0x800898A0, r_u32(0x800D2924), 3, 0);
}

uint32 sub_80054B98(void)
{
    FUNCTION_MARKER(0x80054B98, "SCUS_942.49");
    uint32 value = sub_8004EB10(r_u32(0x800D2928), 0, 1, 1);
    w_u32(0x800D2928, value);
    return value;
}

uint32 sub_80054BD4(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80054BD4, "SCUS_942.49");
    return sub_8004E9B8(frame, y, 0x80054BD4, 2, 0x800898A0, r_u32(0x800D2928), 3, 0);
}

uint32 sub_80055EEC(uint8 character)
{
    FUNCTION_MARKER(0x80055EEC, "SCUS_942.49");
    uint32 linear = 0, punctuation = 0;
    if ((uint8)(character - 32) < 16)
        punctuation = 1;
    else if ((uint8)(character - 48) < 10)
        linear = 0;
    else if ((uint8)(character - 58) < 7)
        punctuation = 11;
    else if ((uint8)(character - 65) < 26)
        linear = 1;
    else if ((uint8)(character - 91) < 6)
        punctuation = 37;
    else if ((uint8)(character - 97) < 26)
        linear = 2;
    else if ((uint8)(character - 123) < 4)
        punctuation = 63;
    else
        return 0;
    if (punctuation)
        return r_u16(0x80080D44 + ((uint32)character - punctuation - 31) * 2);
    uint32 entry = 0x80080D38 + linear * 4;
    uint32 start = r_u16(entry);
    uint32 ascii_start = r_u16(entry + 2);
    return start + character - ascii_start;
}

uint32 sub_80055FF4(uint32 character)
{
    FUNCTION_MARKER(0x80055FF4, "SCUS_942.49");
    if (((sint32)character >> 8) == 0x81)
    {
        for (uint32 index = 0; index < 32; ++index)
        {
            if (character == r_u16(0x80080D44 + index * 2))
            {
                uint32 ascii;
                if (index < 16)
                    ascii = index + 32;
                else if (index < 23)
                    ascii = index + 42;
                else if (index < 29)
                    ascii = index + 68;
                else
                    ascii = index + 94;
                return ascii & 0xFF;
            }
        }
        return 0;
    }
    return (character + ((character & 0xFF) < 0x81 ? 0xE1 : 0xE0)) & 0xFF;
}

uint32 sub_800560B0(uint32 text)
{
    FUNCTION_MARKER(0x800560B0, "SCUS_942.49");
    sint32 score = 0;
    uint32 length = sub_80056844(text);
    if ((sint32)length >= 65)
        length = 64;
    uint32 end = text + length;
    for (uint32 cursor = text; cursor < end; ++cursor)
    {
        uint32 character = r_u8(cursor);
        if (!(r_u8(0x80080D89 + character) & 0x97))
            return 0;
        if (character - 65 < 26 || character - 97 < 26 || character - 48 < 10)
            ++score;
        character = r_u8(cursor);
        if (character == 0x82 || character == 0x60)
            --score;
    }
    return score >= 4;
}

uint32 sub_80056198(uint32 source, uint32 destination)
{
    FUNCTION_MARKER(0x80056198, "SCUS_942.49");
    if (sub_800560B0(source))
    {
        uint32 length = sub_80056844(source) + 1;
        memcpy(psx_addr(destination, length), psx_addr(source, length), length);
        return destination;
    }
    for (uint32 offset = 0; offset < 64; offset += 2)
    {
        uint32 first = r_u8(source + offset);
        if (first)
        {
            uint32 second = r_u8(source + offset + 1);
            w_u8(destination, (uint8)sub_80055FF4((first << 8) | second));
        }
        else
            w_u8(destination, 0);
        ++destination;
    }
    return 0;
}

uint32 sub_80056234(uint32 source, uint32 destination)
{
    FUNCTION_MARKER(0x80056234, "SCUS_942.49");
    memset(psx_addr(destination, 64), 0, 64);
    uint32 character = r_u8(source);
    uint32 index = 0;
    if (character)
    {
        do
        {
            uint32 encoded = sub_80055EEC(r_u8(source + (index & 0xFFFF)));
            ++index;
            w_u8(destination, (uint8)(encoded >> 8));
            ++destination;
            w_u8(destination, (uint8)encoded);
            character = r_u8(source + (index & 0xFFFF));
            ++destination;
        } while (character);
    }
    return character;
}

/* Native replacement for the payload portion of 800508FC */
sint32 save_settings(void)
{
    uint8 payload[540];
    for (uint32 index = 0; index < 7; ++index)
    {
        uint32 value = r_u32(0x800D2910 + index * 4);
        payload[index * 4] = (uint8)value;
        payload[index * 4 + 1] = (uint8)(value >> 8);
        payload[index * 4 + 2] = (uint8)(value >> 16);
        payload[index * 4 + 3] = (uint8)(value >> 24);
    }
    for (uint32 controller = 0; controller < 4; ++controller)
    {
        uint32 source = 0x800D29BC + controller * 144;
        for (uint32 offset = 0; offset < 128; ++offset)
            payload[28 + controller * 128 + offset] = r_u8(source + offset);
    }
    return xport_save(payload, sizeof(payload));
}

/* Native replacement for the load portion of 80044018 */
sint32 load_settings(void)
{
    uint8 payload[540];
    sint32 loaded = xport_load(payload, sizeof(payload));
    if (loaded == 0)
        return 0;
    if (loaded != 540)
        return -1;
    for (uint32 index = 0; index < 7; ++index)
    {
        uint32 offset = index * 4;
        uint32 value = payload[offset] | ((uint32)payload[offset + 1] << 8) | ((uint32)payload[offset + 2] << 16) | ((uint32)payload[offset + 3] << 24);
        w_u32(0x800D2EE0 + offset, value);
    }
    for (uint32 controller = 0; controller < 4; ++controller)
    {
        uint32 destination = 0x800D2F8C + controller * 144;
        for (uint32 offset = 0; offset < 128; ++offset)
            w_u8(destination + offset, payload[28 + controller * 128 + offset]);
    }
    return 1;
}

void sub_800625F4(void)
{
    FUNCTION_MARKER(0x800625F4, "SCUS_942.49");
    /* The original linked initializer count is zero */
}
