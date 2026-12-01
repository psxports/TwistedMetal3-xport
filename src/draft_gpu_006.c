#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Original SCUS_942.49 0x80030EA0, complete MIPS and Ghidra pseudocode reviewed */
uint32 sub_80030EA0(uint32 object, uint32 state)
{
    FUNCTION_MARKER(0x80030EA0, "SCUS_942.49");
    uint32 speed = r_u32(0x80089D18);
    w_u32(state + 4100, (speed * 30 + 2048) >> 12);
    return sub_800276AC(object + 8, 0, 256, 0, 0, 0xFFFFFFFF);
}

uint32 sub_80046ECC(uint32 index, uint32 context)
{
    FUNCTION_MARKER(0x80046ECC, "SCUS_942.49");
    uint32 result = r_u32(0x800D2F30);
    if (result != 0)
    {
        result = (sint32)index < r_s32(0x800D2E90);
        if (result != 0)
            result = sub_8004179C(context, 0x80088418, context);
    }
    return result;
}

/* Original SCUS_942.49 0x8002E61C, complete MIPS and Ghidra pseudocode reviewed */
uint32 sub_8002E61C(uint32 object, uint32 mode)
{
    FUNCTION_MARKER(0x8002E61C, "SCUS_942.49");
    uint32 kind = r_u8(object + 326);
    uint32 size = r_u16(0x8008A7D8 + kind * 2);
    return sub_800276AC(object + 8, 0, size, mode, 0, 0xFFFFFFFF);
}

uint32 sub_800404CC(uint32 sample, uint32 channel, uint32 pitch, uint32 left, uint32 right)
{
    FUNCTION_MARKER(0x800404CC, "SCUS_942.49");
    return sub_800403DC(sample, 0, channel, pitch, left, right);
}

uint32 sub_80038480(uint32 object, uint32 position, uint32 axis, uint32 width)
{
    FUNCTION_MARKER(0x80038480, "SCUS_942.49");
    return sub_80038398(object + 20, object + 28, position, axis, width);
}

uint32 sub_8004EB10(uint32 value, uint32 minimum, uint32 maximum, uint32 wrap)
{
    FUNCTION_MARKER(0x8004EB10, "SCUS_942.49");
    uint32 controller = r_u32(0x80089BEC);
    uint32 input = r_u16(0x800D1D08 + 24 * controller);
    if ((input & 0x2000) && (wrap || (sint32)value < (sint32)maximum))
    {
        ++value;
        sub_8004A294(22, 18, 0);
    }
    if ((sint32)maximum < (sint32)value)
        value = minimum;
    controller = r_u32(0x80089BEC);
    input = r_u16(0x800D1D08 + 24 * controller);
    if ((input & 0x8000) && (wrap || (sint32)minimum < (sint32)value))
    {
        --value;
        sub_8004A294(22, 18, 0);
    }
    if ((sint32)value < (sint32)minimum)
        value = maximum;
    return value;
}

uint32 sub_800523C4(uint32 context, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800523C4, "SCUS_942.49");
    char labels[4][8];
    uint32 addresses[4];
    uint32 count = sub_8005230C();
    /* every positive enumeration result is at most four */
    for (uint32 index = 0; (sint32)index < (sint32)count; ++index)
    {
        uint32 label = draft_local_address(labels[index], sizeof(labels[index]));
        sub_800496E0(label, 0x80089C80, index + 1);
        addresses[index] = label;
    }
    uint32 strings = draft_local_address(addresses, sizeof(addresses));
    uint32 selected = r_u32(0x800D28B8) - 1;
    /* skip an uninitialized label while menu settings are being normalized */
    if ((sint32)selected >= 0 && ((sint32)count <= 0 || selected >= count))
        selected = 0xFFFFFFFF;
    return sub_8004E9B8(context, y, 0x800523C4, count, strings, selected, 3, 0);
}

/* Detect a fatal terrain surface at any vehicle particle */
uint32 sub_80023BFC(uint32 vehicle)
{
    FUNCTION_MARKER(0x80023BFC, "SCUS_942.49");
    uint32 index;
    for (index = 0; index < 8; ++index)
    {
        uint32 particle = vehicle + 1592 + index * 112;
        uint32 surface;
        uint32 table;
        sub_8001F668(particle);
        surface = r_u8(vehicle + 1687 + index * 112);
        table = r_u32(0x80089C94);
        if (r_s8(table + surface * 32) == 7)
        {
            uint32 health = r_u32(vehicle + 4092);
            return sub_800239C0(vehicle, 0, health, 0, 0x8008805C);
        }
    }
    return 0;
}

uint32 sub_80048590(uint32 asset)
{
    FUNCTION_MARKER(0x80048590, "SCUS_942.49");
    uint32 index = r_u32(0x80089E34);
    uint32 positions = 0x8007ECB0 + index * 8;
    uint32 image_offset, image, x, y, old_x, old_y;
    uint32 sound_offset, object_offset, sound;
    w_u32(0x8008A3EC + index * 8, asset);
    image_offset = r_u32(asset + 16);
    x = r_u32(positions);
    y = r_u32(positions + 4);
    image = asset + image_offset;
    old_x = r_u16(image);
    old_y = r_u16(image + 2);
    sub_80026C08(asset, old_x, old_y, x & 0xFFFF, y & 0xFFFF);
    w_u16(image, x);
    w_u16(image + 2, y);
    sub_80048304(image);
    index = r_u32(0x80089E34);
    sound_offset = r_u32(asset + 20);
    w_u32(0x80089E34, index + 1);
    object_offset = r_u32(asset);
    sound = sub_80040AEC(asset + sound_offset);
    w_u8(asset + object_offset + 55, sound);
    return r_u32(asset + 16);
}

void sub_800284C8(uint32 object)
{
    /* Original destructor immediately returns */
}

void sub_8002C32C(uint32 object)
{
    /* Original update immediately returns */
}

/* Type 13 textured geometry render callback */
uint32 sub_8003680C(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view_matrix)
{
    FUNCTION_MARKER(0x8003680C, "SCUS_942.49");
    uint32 descriptor = r_u32(object + 0x68);
    uint32 group = descriptor + 8;
    uint32 required = (uint32)r_s16(group + 2) * 40;
    uint32 matrix[8], matrix_address, vertex, scratch, face, bucket;
    sint32 depth, count;
    uint32 index, result;
    if (*cursor + required >= end)
        return required;
    sub_8005B8D4();
    matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B614(view_matrix, object + 0x44, matrix_address);
    for (index = 0; index < 8; ++index)
        xport_gte_write_control(index, matrix[index]);
    xport_gte_write_data(0, r_u32(object));
    xport_gte_write_data(1, r_u32(object + 4));
    xport_gte_execute(0x480012);
    depth = (sint32)xport_gte_read_data(16);
    result = matrix[4];
    if (depth > 0)
    {
        depth >>= 2;
        sint32 limit = r_s32(0x80089DD0);
        if (depth >= limit)
            depth = (sint32)((uint32)limit - 1);
        bucket = ordering_table + (uint32)depth * 4;
        descriptor = r_u32(object + 0x68);
        if (!r_u8(descriptor + 22))
        {
            w_u32(0x8007E564, -r_s16(descriptor + 16));
            descriptor = r_u32(object + 104);
            w_u32(0x8007E568, -r_s16(descriptor + 18));
            descriptor = r_u32(object + 104);
            w_u32(0x8007E56C, -r_s16(descriptor + 20));
            sub_8005B614(matrix_address, 0x8007e550, matrix_address);
        }
        for (index = 0; index < 8; ++index)
            xport_gte_write_control(index, matrix[index]);
        count = r_s16(group + 6);
        sint32 vertex_offset = r_s16(group + 4);
        vertex = r_u32(object + 112) + (uint32)vertex_offset * 8;
        scratch = 0x1f800000;
        for (; count > 0; count -= 3)
        {
            for (index = 0; index < 6; ++index)
                xport_gte_write_data(index, r_u32(vertex + index * 4));
            xport_gte_execute(0x280030);
            for (index = 0; index < 3; ++index)
                w_u32(scratch + index * 4, xport_gte_read_data(12 + index));
            vertex += 24;
            scratch += 12;
        }
        sint32 face_offset = r_s16(group);
        count = r_s16(group + 2);
        result = r_u32(object + 108);
        face = result + (uint32)face_offset * 20;
        for (; count > 0; --count, face += 20)
        {
            uint32 command = r_u8(face + 3) & 0x7f;
            uint32 packet, size, length;
            result = 0x2c;
            if (command != 0x24 && command != 0x2c)
                continue;
            uint32 vertex_count = command == 0x24 ? 3 : 4;
            uint32 indices[4], projected[4];
            for (index = 0; index < vertex_count; ++index)
                indices[index] = r_u8(face + 16 + index);
            packet = *cursor;
            for (index = 0; index < vertex_count; ++index)
                projected[index] = r_u32(0x1F800000 + 4 * indices[index]);
            for (index = 0; index < vertex_count; ++index)
                w_u32(packet + 8 + index * 8, projected[index]);
            uint32 uv0 = r_u32(face + 4);
            uint32 uv1 = r_u32(face + 8);
            uint16 uv2 = r_u16(face + 12);
            uint16 uv3;
            if (command == 0x2c)
                uv3 = r_u16(face + 14);
            w_u32(packet + 4, (command << 24) | 0x0060707F);
            w_u32(packet + 12, uv0);
            w_u32(packet + 20, uv1);
            w_u16(packet + 28, uv2);
            if (command == 0x2c)
                w_u16(packet + 36, uv3);
            size = command == 0x24 ? 32 : 40;
            length = command == 0x24 ? 0x07000000 : 0x09000000;
            *cursor = *cursor + size;
            result = (r_u32(bucket) & 0x00FFFFFF) | length;
            w_u32(packet, result);
            w_u32(bucket, packet & 0x00FFFFFF);
        }
    }
    sub_8005B978();
    return result;
}

/* Timer callback constructor */
uint32 sub_8003614C(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x8003614C, "SCUS_942.49");
    w_u32(object, payload[0]);
    w_u32(object + 4, payload[1]);
    uint32 count_word = payload[2];
    w_u32(object + 8, count_word);
    if ((sint32)count_word > 0)
    {
        uint32 index = 0;
        do
        {
            uint32 argument = payload[(12 + (index << 2)) / 4];
            ++index;
            w_u32(object + 8 + (index << 2), argument);
            count_word = r_u32(object + 8);
        } while ((sint32)index < (sint32)count_word);
    }
    return 1;
}

/* Invoke the saved arguments before marking the timer object for deletion */
uint32 sub_800361A8(uint32 object)
{
    FUNCTION_MARKER(0x800361A8, "SCUS_942.49");
    uint32 timer = r_u32(object) - 1;
    w_u32(object, timer);
    if ((sint32)timer > 0)
        return timer;
    uint32 count = r_u32(object + 8);
    if (count <= 8)
    {
        uint32 arguments[8];
        for (uint32 index = 4; index < count; ++index)
            arguments[index] = r_u32(object + 12 + index * 4);
        for (uint32 index = 0; index < count && index < 4; ++index)
            arguments[index] = r_u32(object + 12 + index * 4);
        uint32 callback = r_u32(object + 4);
        switch (count)
        {
            case 0:
                /* this branch leaves the timer pointer in the first argument */
                draft_indirect(callback, 1, object);
                break;
            case 1:
                draft_indirect(callback, 1, arguments[0]);
                break;
            case 2:
                draft_indirect(callback, 2, arguments[0], arguments[1]);
                break;
            case 3:
                draft_indirect(callback, 3, arguments[0], arguments[1], arguments[2]);
                break;
            case 4:
                draft_indirect(callback, 4, arguments[0], arguments[1], arguments[2], arguments[3]);
                break;
            case 5:
                draft_indirect(callback, 5, arguments[0], arguments[1], arguments[2], arguments[3], arguments[4]);
                break;
            case 6:
                draft_indirect(callback, 6, arguments[0], arguments[1], arguments[2], arguments[3], arguments[4], arguments[5]);
                break;
            case 7:
                draft_indirect(callback, 7, arguments[0], arguments[1], arguments[2], arguments[3], arguments[4], arguments[5], arguments[6]);
                break;
            case 8:
                draft_indirect(callback, 8, arguments[0], arguments[1], arguments[2], arguments[3], arguments[4], arguments[5], arguments[6], arguments[7]);
                break;
        }
    }
    return sub_8004A570(object);
}

/* Draw a vertically centered list of text entries */
uint32 sub_80045B84(uint32 context, uint32 font, uint32 strings, sint32 count, uint32 center_y)
{
    FUNCTION_MARKER(0x80045B84, "SCUS_942.49");
    uint32 height = r_u8(font + 20);
    uint32 step = height + (height >> 1);
    uint32 half = count / 2;
    uint32 y;
    uint32 result;
    if (count & 1)
    {
        result = half;
        y = center_y - ((height >> 1) + half * step);
    }
    else
    {
        result = step;
        y = center_y - (half * step - (height >> 2));
    }
    if (count <= 0)
        return result;
    uint32 index = 0;
    do
    {
        uint32 line = strings + index * 4;
        if (r_u32(line))
        {
            uint32 colors = r_u32(0x80089CBC);
            uint32 red = r_u8(colors + 3);
            uint32 green = r_u8(colors + 4);
            uint32 blue = r_u8(colors + 5);
            uint32 text = r_u32(line);
            sub_80049284(text, font, 160, y, context, context + 88, 22, red, green, blue, 2, 2);
        }
        height = r_u8(font + 20);
        ++index;
        y += height + (height >> 1);
    } while ((sint32)index < count);
    return 0;
}

/* Generate five button masks while preserving the gameplay RNG state */
void sub_800511CC(uint16 *output, uint32 seed)
{
    FUNCTION_MARKER(0x800511CC, "SCUS_942.49");
    uint32 saved_state = sub_8003A008();
    sub_80039FFC(seed);
    uint32 index = 0;
    while (index < 5)
    {
        uint32 button = 1 << (sub_80039FD4() & 15);
        if (button == 0x200 || button == 0x400)
            continue;
        output[(2 * index) / 2] = button;
        ++index;
    }
    output[5] = 0;
    sub_80039FFC(saved_state);
}

/* Read the current gameplay RNG state */
uint32 sub_8003A008(void)
{
    FUNCTION_MARKER(0x8003A008, "SCUS_942.49");
    return r_u32(0x80089DA0);
}

void sub_80031774(uint32 object)
{
    FUNCTION_MARKER(0x80031774u, "SCUS_942.49");
    /* Original destructor immediately returns */
}

/* Original SCUS_942.49 0x800321F4, complete MIPS and pseudocode reviewed */
uint32 sub_800321F4(uint32 vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x800321F4, "SCUS_942.49");
    uint32 active = r_u32(vehicle + 4368);
    if (active)
    {
        sub_8002DEA4(active);
        w_u32(vehicle + 4368, 0);
    }
    else
    {
        MATRIX matrix = {0};
        SVECTOR position = {0};
        uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
        uint32 position_address = draft_local_address(&position, sizeof(position));
        uint32 target = sub_8002E964(mode, vehicle, &matrix);
        sub_80026B88(vehicle, 2, &position);
        uint32 created = sub_8004A294(8, 15, 16, vehicle, target, position_address, matrix_address, mode);
        if (created)
        {
            w_u16(created + 324, 0);
            uint32 model = r_u32(vehicle);
            sint32 count = r_s32(model);
            for (sint32 index = 0; index < count; ++index)
            {
                if (r_s8(model + 59) == 4)
                {
                    w_u16(created + 324, index);
                    break;
                }
                model += 24;
            }
            w_u32(vehicle + 4368, created);
        }
    }
    uint32 resource = r_u32(vehicle + 4040);
    uint32 sound = r_u8(resource + 55);
    sub_8004A294(22, sound, 5, vehicle, 1200);
    return r_u32(vehicle + 4368);
}
