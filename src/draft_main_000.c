#include "game_draft_signatures.h"
#include <string.h>

/* Unverified C draft, no equivalence or build claim */

uint32 sub_8004A66C(void)
{
    FUNCTION_MARKER(0x8004A66C, "SCUS_942.49");
    sub_8004A5A0();
    sub_8004A5D8(0x80089894);
    return sub_8004A5D8(0x80089898);
}

uint32 sub_80049F50(uint32 *cursor)
{
    FUNCTION_MARKER(0x80049F50, "SCUS_942.49");
    uint32 value = *cursor;
    uint32 result = value + 1;
    while ((value & 3) != 0)
    {
        *cursor = result;
        value = result;
        result = value + 1;
    }
    return result;
}

/* sound-object destructor; the factory cleanup consumer discards its result */
void sub_80038A10(uint32 object)
{
    FUNCTION_MARKER(0x80038A10, "SCUS_942.49");
    sint32 voice = r_s32(object + 8);
    if (voice >= 0)
        sub_80040804(voice);
}

uint32 sub_8004A4E4(uint32 header, uint32 node)
{
    FUNCTION_MARKER(0x8004A4E4, "SCUS_942.49");
    while (node != 0)
    {
        if (node == header)
            return 1;
        node = r_u32(node + 8);
    }
    return 0;
}

/* original 0x8002E668, complete MIPS and updater callback ABI reviewed */
void sub_8002E668(uint32 object)
{
    FUNCTION_MARKER(0x8002E668, "SCUS_942.49");
    uint32 descriptor = r_u32(object + 156);
    uint32 callback = r_u32(descriptor + 8);
    draft_indirect(callback, 1, object);
}

/* Original SCUS_942.49 0x80039FD4, complete MIPS and pseudocode reviewed */
uint32 sub_80039FD4(void)
{
    FUNCTION_MARKER(0x80039FD4, "SCUS_942.49");
    uint32 value = r_u32(0x80089DA0) * 1103515245 + 12345;
    w_u32(0x80089DA0, value);
    return (value >> 16) & 0x7FFF;
}

uint32 sub_80052978(void)
{
    FUNCTION_MARKER(0x80052978, "SCUS_942.49");
    uint32 players = r_u32(0x800D28B8);
    uint32 others = r_u32(0x800D28BC);
    uint32 extra = r_u32(0x800D2968);
    uint32 total = players + others + extra;
    return (sint32)total >= 2;
}

uint32 sub_8005ADC4(uint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x8005ADC4u, "SCUS_942.49");
    uint32 value = r_u8(a1 + 7u);
    value = a2 != 0u ? value | 1u : value & 0xfeu;
    w_u8(a1 + 7u, value);
    return value;
}

uint32 sub_8005AD94(uint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x8005AD94u, "SCUS_942.49");
    uint32 value = r_u8(a1 + 7u);
    value = a2 != 0u ? value | 2u : value & 0xfdu;
    w_u8(a1 + 7u, value);
    return value;
}

uint32 sub_80020608(uint32 base, uint32 offset, uint32 addend, sint32 factor)
{
    FUNCTION_MARKER(0x80020608, "SCUS_942.49");
    return sub_800205A4(base + addend, offset, factor);
}

uint32 sub_800607C4(void)
{
    FUNCTION_MARKER(0x800607C4u, "SCUS_942.49");
    return sub_800607E4(0u);
}

uint32 sub_8002C0F8(uint32 vehicle, uint32 pickup)
{
    FUNCTION_MARKER(0x8002C0F8, "SCUS_942.49");
    return sub_8002C050(vehicle, pickup, 0);
}

uint32 sub_80040DA8(uint32 owner, sint32 sample)
{
    FUNCTION_MARKER(0x80040DA8, "SCUS_942.49");
    return sub_80040D40(owner, sample, sample);
}

uint32 sub_8002C138(uint32 vehicle, uint32 pickup)
{
    FUNCTION_MARKER(0x8002C138, "SCUS_942.49");
    return sub_8002C050(vehicle, pickup, 1);
}

uint32 sub_8004A1CC(uint32 node, uint32 list)
{
    FUNCTION_MARKER(0x8004A1CC, "SCUS_942.49");
    uint32 head;
    w_u32(node + 4, 0);
    head = r_u32(list);
    w_u32(node + 8, head);
    if (head != 0)
        w_u32(head + 4, node);
    w_u32(list, node);
    return head;
}

/* Select the base matrix for the matching vehicle attachment */
uint32 sub_800266B4(uint32 vehicle, uint32 selector)
{
    FUNCTION_MARKER(0x800266B4, "SCUS_942.49");
    uint32 attachment = r_u32(vehicle + 4384);
    return selector == attachment + 4 ? 0x1F800080 : 0;
}

void sub_80056444(void)
{
    FUNCTION_MARKER(0x80056444u, "SCUS_942.49");
    xport_bios_exit_critical();
}

uint32 sub_80040388(uint32 sample)
{
    FUNCTION_MARKER(0x80040388, "SCUS_942.49");
    return r_s16(0x800D1FEC + sample * 16);
}

uint32 sub_8005AE74(uint32 a1)
{
    FUNCTION_MARKER(0x8005AE74u, "SCUS_942.49");
    w_u8(a1 + 3u, 12u);
    w_u8(a1 + 7u, 60u);
    return 60u;
}

uint32 sub_80062474(uint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x80062474u, "SCUS_942.49");
    uint32 result = r_u32(0x80087c48u);
    w_u16(result + 432u, a1);
    w_u16(result + 434u, a2);
    return result;
}

uint32 sub_8005AE54(uint32 a1)
{
    FUNCTION_MARKER(0x8005AE54u, "SCUS_942.49");
    w_u8(a1 + 3u, 8u);
    w_u8(a1 + 7u, 56u);
    return 56u;
}

uint32 sub_80040AD8(void)
{
    FUNCTION_MARKER(0x80040AD8, "SCUS_942.49");
    uint32 count = r_u32(0x80089834);
    w_u32(0x80089830, count);
    return count;
}

uint32 sub_800435F0(void)
{
    FUNCTION_MARKER(0x800435F0, "SCUS_942.49");
    return r_u32(0x80089858) - 1;
}

uint32 sub_80039FC8(void)
{
    FUNCTION_MARKER(0x80039FC8, "SCUS_942.49");
    return r_u32(0x80089780);
}

void sub_80040898(uint32 a1)
{
    FUNCTION_MARKER(0x80040898u, "SCUS_942.49");
    w_u32(0x8008982cu, a1);
}

/* Select the vehicle damage appearance */
void sub_80025F0C(uint32 vehicle, uint32 damaged)
{
    FUNCTION_MARKER(0x80025F0C, "SCUS_942.49");
    w_u32(vehicle + 52, damaged);
}

/* Original SCUS_942.49 0x80027A50, reviewed empty return body */
void sub_80027A50(void)
{
    FUNCTION_MARKER(0x80027A50, "SCUS_942.49");
}

/* Original SCUS_942.49 0x80015904, reviewed empty return body */
void sub_80015904(void)
{
    FUNCTION_MARKER(0x80015904, "SCUS_942.49");
}

uint32 sub_8003E0FC(uint32 resource)
{
    FUNCTION_MARKER(0x8003E0FC, "SCUS_942.49");
    uint32 header;
    uint32 cursor;
    uint32 size;
    w_u32(0x80089DE0, resource ? resource : 0x8008980C);
    header = r_u32(0x80089DE0);
    cursor = header + 8;
    w_u32(0x80089DE4, cursor);
    cursor += r_u8(header) * 176;
    w_u32(0x80089DE8, cursor);
    cursor += r_u8(header + 1) * 128;
    w_u32(0x80089DD8, cursor);
    size = r_u8(header + 2) * 196;
    w_u32(0x80089DDC, cursor + size);
    return size;
}

/* Original SCUS_942.49 0x8001A8C4, complete MIPS and pseudocode reviewed */
uint32 sub_8001A8C4(uint32 vehicle, uint32 target, uint32 metadata)
{
    FUNCTION_MARKER(0x8001A8C4, "SCUS_942.49");
    uint32 index = r_u32(0x800D2E98) - 1;
    if ((sint32)index >= 0)
    {
        do
        {
            uint32 offset = index << 2;
            uint32 table = r_u32(vehicle + 3440);
            index -= 1;
            w_u32(table + offset, 0);
        } while ((sint32)index >= 0);
    }
    uint32 old_target = r_u32(vehicle + 3684);
    if (old_target)
    {
        uint32 users = r_u8(old_target + 3700);
        w_u8(old_target + 3700, users - 1);
    }
    w_u32(vehicle + 3684, target);
    w_u32(vehicle + 3688, metadata);
    uint32 result;
    if (target)
    {
        uint32 users = r_u8(target + 3700);
        w_u8(target + 3700, users + 1);
        uint32 current_target = r_u32(vehicle + 3684);
        result = r_u16(current_target + 3386);
    }
    else
        result = 0xFFFFFFFF;
    w_u16(vehicle + 3702, result);
    return result;
}

/* Original SCUS_942.49 0x8001C2E0, complete MIPS and pseudocode reviewed */
void sub_8001C2E0(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001C2E0, "SCUS_942.49");
    sint32 saved_node = r_s16(vehicle + 3702);
    if (saved_node < 0)
        return;
    uint32 target = r_u32(vehicle + 3684);
    sint32 target_node = r_s16(target + 3386);
    if (target_node < 0 || target_node == saved_node)
        return;
    if (sub_8001BD70(vehicle, target_node))
    {
        target = r_u32(vehicle + 3684);
        uint32 current_node = r_u16(target + 3386);
        w_u16(vehicle + 3702, current_node);
    }
}

uint32 sub_80034750(uint32 object)
{
    FUNCTION_MARKER(0x80034750, "SCUS_942.49");
    for (uint32 index = 0; index < 16; ++index)
    {
        uint32 child = r_u32(object + 40 + (index << 2));
        if (child)
            sub_8004A570(child);
    }
    uint32 voice = r_u32(object + 4);
    if (voice)
        sub_8004A570(voice);
    if (!r_u32(object))
    {
        w_u8(0x80089D20, 255);
        w_u8(0x80089D21, 255);
        w_u8(0x80089D22, 255);
        w_u32(0x80089838, 0);
    }
    return 255;
}

uint32 sub_8004A914(uint32 object)
{
    FUNCTION_MARKER(0x8004A914, "SCUS_942.49");
    uint32 result = sub_8004A874(object);
    uint32 cell = result;

    if (cell != 0)
    {
        if (r_u32(cell + 12) == 0 && r_u32(cell + 16) == 0)
        {
            uint32 head = r_u32(0x8008989C);
            w_u32(0x8008989C, cell);
            w_u32(cell + 20, head);
        }
        if (r_u32(object + 44) != 0)
        {
            uint32 head = r_u32(cell + 12);
            w_u32(object + 12, head);
            w_u32(cell + 12, object);
        }
        result = r_u32(object + 36);
        if (result != 0)
        {
            result = r_u32(cell + 16);
            w_u32(object + 16, result);
            w_u32(cell + 16, object);
        }
    }
    return result;
}

uint32 sub_8004AF28(uint32 vehicle, uint32 projectile)
{
    FUNCTION_MARKER(0x8004AF28, "SCUS_942.49");
    if (r_u16(projectile + 106) == 0)
        return sub_8004AAD4(vehicle, projectile);
    if (r_u32(projectile + 160) != vehicle || r_u32(projectile + 148) >= 16)
    {
        w_u32(projectile + 88, vehicle);
        uint32 x = r_u32(vehicle + 1556);
        uint32 y = r_u32(vehicle + 1560);
        uint32 z = r_u32(vehicle + 1564);
        w_u32(projectile + 92, x);
        w_u32(projectile + 96, y);
        w_u32(projectile + 100, z);
    }
    return 1;
}

uint32 sub_800205A4(sint32 left, uint32 offset, sint32 factor)
{
    FUNCTION_MARKER(0x800205A4, "SCUS_942.49");
    sint32 value = sub_80015684(left, factor, 18);
    if (!value)
        return (offset != 0) << 18;
    sint32 negated_offset = 0 - offset;
    sint32 reciprocal = 0x40000000 / value;
    sint32 scaled = sub_80015684(negated_offset, reciprocal, 12);
    return scaled >= 0 ? scaled : 0x40000;
}

/* Original SCUS_942.49 0x80015684, complete MIPS and pseudocode reviewed */
uint32 sub_80015684(sint32 left, sint32 right, uint32 shift)
{
    FUNCTION_MARKER(0x80015684, "SCUS_942.49");
    uint64 product = (sint64)left * right;
    uint32 low = (uint32)product >> ((shift - 1) & 31);
    uint32 high = (uint32)(product >> 32) << ((32 - shift) & 31);
    return ((low >> 1) | high) + (low & 1);
}

uint32 sub_80015764(uint32 a1, uint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x80015764u, "SCUS_942.49");
    sint32 x = (sint32)((sint32)a1 < 0 ? 0u - a1 : a1);
    sint32 y = (sint32)((sint32)a2 < 0 ? 0u - a2 : a2);
    sint32 z = (sint32)((sint32)a3 < 0 ? 0u - a3 : a3);
    if (z < x)
    {
        sint32 t = x;
        x = z;
        z = t;
    }
    if (y < x)
    {
        sint32 t = x;
        x = y;
        y = t;
    }
    if (z < y)
    {
        sint32 t = y;
        y = z;
        z = t;
    }
    /* Keep INT_MIN signed during sorting and wrap the final additions */
    return (uint32)z + (uint32)(y / 2) + (uint32)(x / 4);
}

/* Original SCUS_942.49 0x80013A90, complete MIPS and pseudocode reviewed */
uint32 sub_80013A90(const uint32 *vector, const uint16 *normal)
{
    FUNCTION_MARKER(0x80013A90, "SCUS_942.49");
    sint32 x = (sint32)vector[0];
    sint32 nx = (sint16)normal[0];
    sint32 y = (sint32)vector[1];
    sint32 ny = (sint16)normal[1];
    sint32 z = (sint32)vector[2];
    sint32 nz = (sint16)normal[2];
    sint64 dot = (sint64)x * nx + (sint64)y * ny + (sint64)z * nz;
    uint32 result = dot >> 12;
    uint32 rounding = ((uint32)dot >> 11) & 1;
    if (result == 0x7FFFFFFF && rounding)
        xport_mips_overflow_exception(0x80013B14);
    return result + rounding;
}

uint32 sub_80040028(void)
{
    FUNCTION_MARKER(0x80040028, "SCUS_942.49");
    uint32 frame;
    sub_8005D214();
    for (frame = 0; frame < 4; ++frame)
        VSync(0);
    sub_8005D468(0, 0);
    for (frame = 0; frame < 4; ++frame)
        VSync(0);
    return 0;
}

/* Original SCUS_942.49 0x8003177C, complete MIPS and pseudocode reviewed */
uint32 sub_8003177C(uint32 vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x8003177C, "SCUS_942.49");
    uint32 object = r_u32(vehicle + 4256);
    if (object)
    {
        sub_8002DEA4(object);
        w_u32(vehicle + 4256, 0);
    }
    else
    {
        uint32 weapon = r_u32(vehicle + 3968);
        uint32 created = sub_80033754(vehicle, weapon, mode);
        w_u32(vehicle + 4256, created);
    }
    return r_u32(vehicle + 4256);
}

uint32 sub_8003E7D4(void)
{
    FUNCTION_MARKER(0x8003E7D4, "SCUS_942.49");
    uint32 i;
    for (i = 0; i < 8; ++i)
    {
        uint32 record = 0x800D1C20 + i * 28;
        w_u8(record, 0);
        w_u8(record + 1, 0);
        w_u8(record + 2, 0);
        w_u32(record + 4, 0xFFFFFFFF);
        w_u32(record + 8, 0xFFFFFFFF);
        w_u32(record + 12, 0xFFFFFFFF);
        w_u32(record + 16, 0xFFFFFFFF);
        w_u16(record + 24, 0);
        w_u32(record + 20, 0);
        w_u16(record + 26, 255);
    }
    return 0;
}

uint32 sub_8004A1EC(uint32 node, uint32 list)
{
    FUNCTION_MARKER(0x8004A1EC, "SCUS_942.49");
    uint32 previous = r_u32(node + 4);
    uint32 next, value, head;
    if (previous != 0)
    {
        next = r_u32(node + 8);
        w_u32(previous + 8, next);
    }
    next = r_u32(node + 8);
    if (next != 0)
    {
        value = r_u32(node + 4);
        w_u32(next + 4, value);
    }
    head = r_u32(list);
    if (head == node)
    {
        head = r_u32(node + 8);
        w_u32(list, head);
    }
    return head;
}

/* reviewed SDK boundary: SpuWrite */
uint32 sub_80061764(uint32 source, uint32 bytes)
{
    FUNCTION_MARKER(0x80061764, "SCUS_942.49");
    uint32 count = bytes > 0x7EFF0 ? 0x7EFF0 : bytes;
    return SpuWrite(psx_addr(source, count), count);
}

/* Original SCUS_942.49 0x80028A3C, complete MIPS and pseudocode reviewed */
uint32 sub_80028A3C(uint32 links)
{
    FUNCTION_MARKER(0x80028A3C, "SCUS_942.49");
    sub_80028B0C(links);
    for (uint32 index = 0; index < 4; ++index)
        sub_8004A570(r_u32(links + 4 + (index << 2)));
    return 0;
}

uint32 sub_800452C4(void)
{
    FUNCTION_MARKER(0x800452C4, "SCUS_942.49");
    uint32 selection = r_u32(0x800D2F2C);
    if (!selection)
        return sub_800451B0();
    if (selection == 1)
        return sub_8004524C();
    return 1;
}

uint32 sub_80033CB4(uint32 vehicle)
{
    FUNCTION_MARKER(0x80033CB4, "SCUS_942.49");
    uint32 weapon = r_u32(vehicle + 3968);
    return weapon == 5 || weapon == 8 || weapon == 11 || (weapon == 15 && r_u32(vehicle + 4372) == 0x800321F4);
}

/* reviewed SDK comparison boundary for positive-sized settings blocks */
uint32 sub_800565A4(uint32 first, uint32 second, uint32 bytes)
{
    FUNCTION_MARKER(0x800565A4, "SCUS_942.49");
    return memcmp(psx_addr(first, bytes), psx_addr(second, bytes), bytes);
}

uint32 sub_800347F8(uint32 object)
{
    FUNCTION_MARKER(0x800347F8, "SCUS_942.49");
    uint32 vacant = 0xFFFFFFFF;
    for (uint32 index = 0; index < 16; ++index)
    {
        uint32 child = r_u32(object + 40 + (index << 2));
        if (child)
        {
            if (!r_u32(child + 68))
                return index;
        }
        else
            vacant = index;
    }
    return vacant;
}

uint32 sub_800470DC(uint32 vehicle)
{
    FUNCTION_MARKER(0x800470DC, "SCUS_942.49");
    sint32 count = r_s32(0x800D340C);
    for (uint32 index = 0; (sint32)index < count; ++index)
    {
        if (r_u32(0x800D3418 + index * 4) == vehicle)
            return 1;
    }
    return 0;
}

/* Original SCUS_942.49 0x8002F774, complete MIPS and pseudocode reviewed */
uint32 sub_8002F774(uint32 object)
{
    FUNCTION_MARKER(0x8002F774, "SCUS_942.49");
    uint32 result = sub_800470DC(r_u32(object + 36));
    return result ? result : sub_8004A570(object);
}

/* Original SCUS_942.49 0x8001AE3C, complete MIPS and pseudocode reviewed */
uint32 sub_8001AE3C(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001AE3C, "SCUS_942.49");
    if (r_s16(vehicle + 3386) >= 0)
        return 0;
    if (!r_u32(vehicle + 3324))
    {
        uint32 callback = r_u32(vehicle + 3320);
        w_u32(vehicle + 3324, callback);
    }
    return 0x8001D390;
}

uint32 sub_8004A0BC(uint32 block, uint32 next)
{
    FUNCTION_MARKER(0x8004A0BC, "SCUS_942.49");
    uint32 units = r_u32(block + 4);
    uint32 result = block + (units << 3);
    if (result == next)
    {
        uint32 next_units = r_u32(next + 4);
        w_u32(block + 4, units + next_units);
        result = r_u32(next);
        w_u32(block, result);
    }
    else
        w_u32(block, next);
    return result;
}

uint32 sub_80053E14(void)
{
    FUNCTION_MARKER(0x80053E14, "SCUS_942.49");
    uint32 controller;
    uint32 value;

    if (r_u32(0x800D295C) == 0)
    {
        uint32 linked = r_u32(0x800D296C);
        if (linked)
            return linked;
    }
    controller = r_u32(0x80089BEC);
    value = sub_8004EB10(r_u32(0x800D28D0 + 4 * controller), 0, 15, 1);
    controller = r_u32(0x80089BEC);
    w_u32(0x800D28D0 + 4 * controller, value);
    return sub_80053A3C(controller, controller);
}

uint32 sub_8002647C(uint32 object, uint32 unused, uint32 descriptor)
{
    FUNCTION_MARKER(0x8002647C, "SCUS_942.49");
    sint32 x = r_s16(descriptor + 16);
    sint32 y = r_s16(descriptor + 18);
    sint32 z = r_s16(descriptor + 20);
    w_u32(0x1F8000B4, x);
    w_u32(0x1F8000B8, y);
    w_u32(0x1F8000BC, z);
    sub_800143B0(r_u32(object + 4384), 0x1F8000A0);
    sub_8005B614(0x1F800080, 0x1F8000A0, 0x1F8000A0);
    return 0x1F8000A0;
}

uint32 sub_80026554(uint32 object, uint32 unused, uint32 descriptor)
{
    FUNCTION_MARKER(0x80026554, "SCUS_942.49");
    sint32 x = r_s16(descriptor + 16);
    sint32 y = r_s16(descriptor + 18);
    sint32 z = r_s16(descriptor + 20);
    w_u32(0x1F8000B4, x);
    w_u32(0x1F8000B8, y);
    w_u32(0x1F8000BC, z);
    sub_8001434C(r_u32(object + 4384), (MATRIX *)psx_addr(0x1F8000A0, 32));
    sub_8005B614(0x1F800080, 0x1F8000A0, 0x1F8000A0);
    return 0x1F8000A0;
}

uint32 sub_8002662C(uint32 object, uint32 kind, uint32 position)
{
    FUNCTION_MARKER(0x8002662C, "SCUS_942.49");
    uint32 source = object + (kind == 4 ? 308 : 228);
    uint32 destination = kind == 4 ? 0x1F8000A0 : 0x1F8000C0;
    sint32 x = r_s16(position + 16);
    sint32 y = r_s16(position + 18);
    sint32 offset = r_s8(source + 19);
    sint32 z = r_s16(position + 20);
    w_u32(destination + 20, x);
    w_u32(destination + 24, y + offset);
    w_u32(destination + 28, z);
    sub_800142E4(r_s16(source + 44), destination);
    sub_8005B614(0x1F800080, destination, destination);
    return destination;
}

uint32 sub_80043858(uint32 command)
{
    FUNCTION_MARKER(0x80043858, "SCUS_942.49");
    uint8 code = command;
    for (;;)
    {
        uint32 result = sub_8005D4D0(code, 0, 0);
        if (result)
            return result;
        sub_8005D214();
        sub_8005D468(0, 0);
        sub_8005FA24(30);
    }
}

uint32 sub_8003FEFC(uint32 output, uint32 target)
{
    FUNCTION_MARKER(0x8003FEFC, "SCUS_942.49");
    sint32 closest = 0x7FFFFFFF;
    sint32 initial_x = r_s16(0x8008981C);
    sint32 initial_y = r_s16(0x8008981E);
    sint32 initial_z = r_s16(0x80089820);
    uint32 index;

    w_u32(output, initial_x);
    w_u32(output + 4, initial_y);
    w_u32(output + 8, initial_z);
    for (index = 0; index < 128; ++index)
    {
        uint32 table = r_u32(0x80089C98);
        uint32 point = table + 0x2400 + index * 8;
        if (r_u8(point + 6) == 1)
        {
            uint32 target_x = r_u32(target);
            uint32 target_y = r_u32(target + 4);
            sint32 point_x = r_s16(point);
            uint32 target_z = r_u32(target + 8);
            sint32 point_y = r_s16(point + 2);
            sint32 point_z = r_s16(point + 4);
            sint32 distance = sub_80015764(target_x - point_x, target_y - point_y, target_z - point_z);
            if (distance < closest)
            {
                point = r_u32(0x80089C98) + 0x2400 + index * 8;
                point_x = r_s16(point);
                point_y = r_s16(point + 2);
                point_z = r_s16(point + 4);
                closest = distance;
                w_u32(output, point_x);
                w_u32(output + 4, point_y);
                w_u32(output + 8, point_z);
            }
        }
    }
    return 0;
}
