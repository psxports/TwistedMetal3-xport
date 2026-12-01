#include "game_draft_support.h"
#include "game_draft_signatures.h"
#include "game_movie.h"
#include "psx_spu.h"

/* Original SCUS_942.49 0x8001C23C, complete MIPS and pseudocode reviewed */
uint32 sub_8001C23C(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001C23C, "SCUS_942.49");
    if (r_s8(vehicle + 3328) == 2)
    {
        uint32 target = sub_8001A7EC();
        if (target)
        {
            sint32 target_node = r_s16(target + 3386);
            if (!sub_8001BD70(vehicle, target_node))
                return 0;
            sub_8001A8C4(vehicle, target, 0);
            w_u8(vehicle + 3329, 3);
            return 1;
        }
    }
    if (!sub_8001BF10(vehicle, 15))
        return 0;
    sub_8001A8C4(vehicle, 0, 0);
    w_u8(vehicle + 3329, 4);
    return 1;
}

/* Original SCUS_942.49 0x80014CC4, complete MIPS and pseudocode reviewed */
uint32 sub_80014CC4(const sint16 *axis, uint32 angle, uint32 *quaternion)
{
    FUNCTION_MARKER(0x80014CC4, "SCUS_942.49");
    sint32 half_angle = (sint32)(angle + (angle >> 31)) >> 1;
    sint32 sine = sub_8005AF24(half_angle);
    sint32 axis_x = axis[0];
    uint32 product_x = (sint64)axis_x * sine;
    sint32 axis_y = axis[1];
    uint32 product_y = (sint64)axis_y * sine;
    sint32 axis_z = axis[2];
    uint32 product_z = (sint64)axis_z * sine;
    quaternion[0] = (sint32)(product_x + 2048) >> 12;
    quaternion[1] = (sint32)(product_y + 2048) >> 12;
    quaternion[2] = (sint32)(product_z + 2048) >> 12;
    uint32 cosine = sub_8005AFF4(half_angle);
    quaternion[3] = cosine;
    return cosine;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8003EF08(uint32 basis, const uint32 *position, VECTOR *direction)
{
    FUNCTION_MARKER(0x8003EF08, "SCUS_942.49");
    uint32 x = position[0];
    uint32 y = position[1];
    uint32 z = position[2];
    sint32 forward_z;
    sint32 forward_x;
    SVECTOR *right;
    SVECTOR *up;
    w_u32(basis + 48, x);
    w_u32(basis + 52, y);
    w_u32(basis + 56, z);
    VectorNormalS(direction, (SVECTOR *)psx_addr(basis + 16, sizeof(SVECTOR)));
    forward_z = r_s16(basis + 20);
    forward_x = r_s16(basis + 16);
    w_u16(basis + 2, 0);
    w_u16(basis, forward_z);
    w_u16(basis + 4, -forward_x);
    right = (SVECTOR *)psx_addr(basis, sizeof(SVECTOR));
    VectorNormalSS(right, right);
    sub_80013EC8((const sint16 *)psx_addr(basis + 16, 6), (const sint16 *)psx_addr(basis, 6), (sint16 *)psx_addr(basis + 8, 6));
    up = (SVECTOR *)psx_addr(basis + 8, sizeof(SVECTOR));
    return VectorNormalSS(up, up);
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004B468(uint32 vehicle, uint32 pickup)
{
    FUNCTION_MARKER(0x8004B468, "SCUS_942.49");
    if (r_u8(pickup + 1) != 2)
        return 0;
    uint32 kind = r_u8(pickup);
    uint32 handler = r_u32(0x8007E0A8 + 8 * kind);
    if (draft_indirect(handler, 2, vehicle, pickup))
    {
        sub_8004A294(22, 5, 5, vehicle, 2000);
        w_u8(pickup + 1, 1);
        w_u16(pickup + 4, 0);
    }
    return 1;
}

/* advance the original playlist after a native WAV reaches its end */
static void music_ready(uint8 event, uint8 *report)
{
    if (event == CdlDataEnd)
        sub_80043974(event, 0);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80043B74(uint32 start_sector, uint32 end_sector)
{
    FUNCTION_MARKER(0x80043B74u, "SCUS_942.49");
    /* playback omits seeking and position reports but retains track completion */
    w_u32(0x80089E0Cu, end_sector);
    w_u32(0x80089E08u, start_sector);
    w_u32(0x80089E10u, start_sector);
    CdControl(CdlMute, NULL, NULL);
    VSync(4);
    sub_8005D4BC(0u);
    CdReadyCallback(music_ready);
    return sub_800438F4(r_u32(0x80089E08u));
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004A5D8(uint32 list)
{
    FUNCTION_MARKER(0x8004A5D8, "SCUS_942.49");
    uint32 head = r_u32(list);
    uint32 pass = 0;

    if (head == 0)
        return head;
    while (pass != 4)
    {
        uint32 node = r_u32(list);
        while (node != 0)
        {
            uint32 next = r_u32(node + 8);
            sub_8004A410(node);
            node = next;
        }
        head = r_u32(list);
        ++pass;
        if (head == 0)
            return head;
    }
    w_u32(list, 0);
    return head;
}

/* authorized fullscreen movie replacement through the shared player */
uint32 sub_800562C0(uint32 movie, uint32 skippable)
{
    FUNCTION_MARKER(0x800562C0, "SCUS_942.49");
    return movie_play(movie, skippable);
}

/* Original SCUS_942.49 0x80014A3C, complete MIPS and pseudocode reviewed */
uint32 sub_80014A3C(uint16 *output, const uint16 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x80014A3C, "SCUS_942.49");
    sint32 components[3];
    components[0] = (sint16)input[0];
    components[1] = (sint16)input[1];
    components[2] = (sint16)input[2];
    uint32 high_shift = 32 - shift;
    uint32 low_shift = (shift - 1) & 31;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> low_shift;
        uint32 high = (uint32)(product >> 32) << (high_shift & 31);
        uint32 rounded = ((low >> 1) | high) + (low & 1);
        output[(index * 2) / 2] = rounded;
    }
    return high_shift;
}

/* Original SCUS_942.49 0x80015F2C, complete MIPS and pseudocode reviewed */
uint32 sub_80015F2C(sint32 value)
{
    FUNCTION_MARKER(0x80015F2C, "SCUS_942.49");
    if (r_u16(0x80089EF8) < 2)
        return 0x8008A010;
    sint32 index = r_u16(0x80089EF8) - 1;
    if (index >= 0)
    {
        uint32 model = 0x8008A010 + (uint32)index * 40;
        do
        {
            sint32 upper = r_s16(model + 16);
            if (value < upper)
            {
                sint32 lower = r_s16(model + 18);
                if (value >= lower)
                    return model;
            }
            --index;
            model -= 40;
        } while (index >= 0);
    }
    return 0x8008A010;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800438F4(uint32 sector)
{
    FUNCTION_MARKER(0x800438F4u, "SCUS_942.49");
    /* use the selected playlist identity instead of its CD seek preroll */
    uint32 selected = r_u32(0x800D2724u);
    uint32 count = r_u32(0x800D2720u);
    sint32 track;
    if (!count || selected >= count)
        return 0xFFFFFFFFu;
    track = r_s32(0x800D2708u + selected * 12u);
    if (track < 2 || track > 37)
        return 0xFFFFFFFFu;
    w_u32(0x80089E18u, 0u);
    if (!CdPlay(selected + 1u >= count, &track, 0))
    {
        CdControl(CdlDemute, NULL, NULL);
        return 0xFFFFFFFFu;
    }
    w_u32(0x80089E10u, sector);
    CdControl(CdlDemute, NULL, NULL);
    return 0u;
}

/* Update the damage appearance and intensity from current health */
uint32 sub_80025F14(uint32 vehicle)
{
    FUNCTION_MARKER(0x80025F14, "SCUS_942.49");
    uint32 health = r_u32(vehicle + 4092);
    sint32 maximum = r_s32(vehicle + 4096);
    sint32 numerator = health << 12;
    sint32 quotient;
    uint32 fraction;
    uint32 delta;
    uint32 mask;
    uint32 intensity;
    if (maximum == 0)
        quotient = numerator < 0 ? 1 : -1;
    else if (numerator == (sint32)0x80000000 && maximum == -1)
        quotient = numerator;
    else
        quotient = numerator / maximum;
    sub_80025F0C(vehicle, quotient < 2048);
    fraction = quotient;
    delta = fraction - 1024;
    mask = (sint32)delta >> 31;
    fraction -= delta & mask;
    delta = fraction - 3072;
    mask = (sint32)delta >> 31;
    intensity = ((delta & mask) + 2048) << 1;
    w_u32(vehicle + 60, intensity);
    return intensity;
}

/* Original SCUS_942.49 0x80028A88, complete MIPS and pseudocode reviewed */
uint32 sub_80028A88(uint32 links, uint32 value)
{
    FUNCTION_MARKER(0x80028A88, "SCUS_942.49");
    uint32 node = r_u32(links);
    while (node)
    {
        if (r_u32(node) == value)
            return 0;
        node = r_u32(node + 4);
    }
    node = sub_8004A000(8);
    if (!node)
        return 0;
    uint32 head = r_u32(links);
    w_u32(node, value);
    w_u32(node + 4, head);
    w_u32(links, node);
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800266D8(uint32 object, uint32 variant, uint32 descriptor)
{
    FUNCTION_MARKER(0x800266D8, "SCUS_942.49");
    if (variant != r_u32(object + 4388) + 4u)
        return 0;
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

/* Original SCUS_942.49 0x80026B88, complete MIPS and pseudocode reviewed */
uint32 sub_80026B88(uint32 vehicle, uint32 muzzle_index, SVECTOR *position)
{
    FUNCTION_MARKER(0x80026B88, "SCUS_942.49");
    uint32 model = r_u32(vehicle);
    ApplyMatrixSV((MATRIX *)psx_addr(vehicle + 1536, sizeof(MATRIX)), (SVECTOR *)psx_addr(model + (muzzle_index << 3) + 12, sizeof(SVECTOR)), position);
    uint32 x = (uint16)position->vx;
    uint32 vehicle_x = r_u16(vehicle + 1556);
    position->vx = x + vehicle_x;
    uint32 y = (uint16)position->vy;
    uint32 vehicle_y = r_u16(vehicle + 1560);
    position->vy = y + vehicle_y;
    uint32 z = (uint16)position->vz;
    uint32 vehicle_z = r_u16(vehicle + 1564);
    uint32 result = z + vehicle_z;
    position->vz = result;
    return result;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004A6AC(uint32 first, uint32 second)
{
    FUNCTION_MARKER(0x8004A6AC, "SCUS_942.49");
    uint32 first_kind = r_u32(first);
    uint32 second_kind = r_u32(second);
    if (second_kind < first_kind)
    {
        uint32 swap = first;
        first = second;
        second = swap;
    }
    uint32 high_kind = r_u32(second);
    uint32 product = high_kind * (high_kind + 1);
    uint32 low_kind = r_u32(first);
    uint32 half = (sint32)(product + (product >> 31)) >> 1;
    uint32 index = half + low_kind;
    uint32 handler = r_u32(0x8007F50C + 4 * index);
    if (handler)
        return draft_indirect(handler, 2, first + 48, second + 48);
    return 0;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004524C(void)
{
    FUNCTION_MARKER(0x8004524C, "SCUS_942.49");
    uint32 total = r_u32(0x800D2E98);
    if ((sint32)total <= 0)
        return total;
    uint32 index = 0;
    do
    {
        sub_800443DC(index, 0, 0, 0, 0, 0, 0, 0);
        total = r_u32(0x800D2E98);
        ++index;
    } while ((sint32)index < (sint32)total);
    return 0;
}

/* Original SCUS_942.49 0x80018C38, complete MIPS and pseudocode reviewed */
uint32 sub_80018C38(uint32 vehicle)
{
    FUNCTION_MARKER(0x80018C38, "SCUS_942.49");
    uint32 sound = r_u32(vehicle + 4052);
    if (!sound)
        return 0;
    w_u32(vehicle + 4056, 0);
    sub_8004A570(sound);
    uint32 x = r_u32(vehicle + 1556);
    uint32 y = r_u32(vehicle + 1560);
    uint32 z = r_u32(vehicle + 1564);
    sint16 position[4] = {0};
    position[0] = x;
    position[2] = z;
    position[1] = y;
    return sub_800276AC(DRAFT_LOCAL_ADDRESS(position, sizeof(position)), 2, 200, 0, 0, -2);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80023E54(uint32 vehicle)
{
    FUNCTION_MARKER(0x80023E54, "SCUS_942.49");
    sint16 x = r_s16(vehicle + 1540);
    sint16 y = r_s16(vehicle + 1546);
    sint16 z = r_s16(vehicle + 1552);
    sint16 axis[3] = {x, y, z};
    MATRIX correction = {0};
    uint32 correction_address = DRAFT_LOCAL_ADDRESS(&correction, sizeof(correction));
    sub_80014EDC((const uint32 *)psx_addr(vehicle + 1580, 12), axis, 2048, &correction);
    sub_8005B614(correction_address, vehicle + 1536, vehicle + 1536);
    sub_80023B38(vehicle);
    return sub_80023BFC(vehicle);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80052908(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80052908, "SCUS_942.49");
    uint32 enabled = sub_80052874();
    uint32 selected = r_u32(0x800D2968);
    return sub_8004E9B8(frame, y, 0x80052908, 2, 0x800898A0, selected, 3, enabled == 0);
}

/* Original SCUS_942.49 0x800272E8, complete MIPS and pseudocode reviewed */
uint32 sub_800272E8(uint32 projectile)
{
    FUNCTION_MARKER(0x800272E8, "SCUS_942.49");
    uint32 result = sub_80026F98(projectile, projectile, 20, 10);
    if (!result)
    {
        uint32 surface = r_u32(projectile + 68);
        uint32 surfaces = r_u32(0x80089C94);
        sint32 material = r_s8(surfaces + (surface << 5));
        sub_800276AC(projectile + 8, 2, 60, material, 0, 0xFFFFFFFF);
        return sub_8004A570(projectile);
    }
    return result;
}

/* Original SCUS_942.49 0x800336B4, complete MIPS and pseudocode reviewed */
uint32 sub_800336B4(uint32 object)
{
    FUNCTION_MARKER(0x800336B4, "SCUS_942.49");
    sub_8002EAE0(object);
    uint32 kind = r_u8(object + 326);
    uint32 table = 0x8008A980 + kind * 2;
    uint32 age = r_u32(object + 148);
    sint32 radius = r_s16(table);
    uint32 product = radius * (age << 12);
    uint32 lifetime = r_u32(object + 152);
    uint32 quotient = lifetime ? product / lifetime : 0xFFFFFFFF;
    uint32 base = r_u16(table);
    uint32 increment = (quotient + 2048) >> 12;
    w_u16(object + 104, base + increment);
    return increment;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8003431C(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x8003431C, "SCUS_942.49");
    w_u32(object + 64, payload[0]);
    uint32 target = payload[1];
    uint32 source = r_u32(object + 64);
    w_u32(object + 68, target);
    sint16 x = r_s16(source - 20);
    sint16 y = r_s16(source - 18);
    sint16 z = r_s16(source - 16);
    w_u16(object + 72, x);
    w_u16(object + 74, y);
    w_u16(object + 76, z);
    w_u32(object + 92, 0);
    uint16 mode = (uint16)payload[2];
    w_u32(object - 24, 128);
    w_u16(object + 90, mode);
    sub_80033F18(object);
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800490BC(uint32 sprite, uint32 font, uint32 character)
{
    FUNCTION_MARKER(0x800490BC, "SCUS_942.49");
    uint32 first, divisor, quotient, remainder, step, base;
    sint32 dividend;
    w_u16(sprite + 16, r_u8(font + 13));
    w_u16(sprite + 18, r_u8(font + 12));
    first = r_u8(font + 17);
    divisor = r_u8(font + 16);
    dividend = (sint32)(character - first);
    if (divisor == 0)
    {
        quotient = dividend < 0 ? 1 : 0xFFFFFFFF;
        remainder = dividend;
    }
    else
    {
        quotient = dividend / (sint32)divisor;
        remainder = dividend % (sint32)divisor;
    }
    step = r_u8(font + 14);
    base = r_u8(font);
    w_u8(sprite + 12, base + step * remainder);
    step = r_u8(font + 15);
    base = r_u8(font + 1);
    w_u8(sprite + 13, base + step * quotient);
    return r_u8(font + 13);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80040804(uint32 voice)
{
    FUNCTION_MARKER(0x80040804, "SCUS_942.49");
    uint32 node = r_u32(0x80089898);
    while (node)
    {
        if (r_u32(node + 56) == voice)
            w_u32(node + 56, 0xFFFFFFFF);
        node = r_u32(node + 8);
    }
    return sub_80061574(0, (uint32)1 << (voice & 31));
}

/* Original SCUS_942.49 0x8001A580, complete MIPS and pseudocode reviewed */
uint32 sub_8001A580(uint32 excluded_vehicle)
{
    FUNCTION_MARKER(0x8001A580, "SCUS_942.49");
    uint32 count = r_u32(0x800D340C);
    uint32 index = count - 1;
    if ((sint32)index < 0)
        return count;
    uint32 result = index << 2;
    uint32 entry = 0x800D2E88 + result;
    uint32 phase = 0;
    do
    {
        uint32 vehicle = r_u32(entry + 1424);
        if (vehicle != excluded_vehicle)
        {
            result = (sint32)phase % 4;
            w_u16(vehicle + 3334, result);
            phase += 1;
        }
        index -= 1;
        entry -= 4;
    } while ((sint32)index >= 0);
    return result;
}

/* Original SCUS_942.49 0x8001A390, complete MIPS and pseudocode reviewed */
uint32 sub_8001A390(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001A390, "SCUS_942.49");
    uint32 tick = sub_80039FC8();
    uint32 enabled = r_u32(0x800896A0);
    uint32 phase = tick & 3;
    w_u16(vehicle + 3336, phase);
    if (enabled && phase == r_s16(vehicle + 3334))
        sub_8001A1C8(vehicle);
    uint32 callback = r_u32(vehicle + 3316);
    if (callback)
        return draft_indirect(callback, 1, vehicle);
    return 0;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800265C0(uint32 object, uint32 unused, uint32 descriptor)
{
    FUNCTION_MARKER(0x800265C0, "SCUS_942.49");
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

/* Unverified draft; TODO items require later review */
uint32 sub_80048530(uint32 images)
{
    FUNCTION_MARKER(0x80048530, "SCUS_942.49");
    uint32 offset = r_u32(images);
    uint32 last;
    sub_80048304(images + offset);
    offset = r_u32(images + 4);
    last = r_u32(images + 8);
    if (offset != last)
        sub_80048304(images + offset);
    last = r_u32(images + 8);
    sub_80048304(images + last);
    return 0;
}

/* Unverified draft; TODO items require later review */
void sub_800459B8(void)
{
    FUNCTION_MARKER(0x800459B8, "SCUS_942.49");
    if (!r_u32(0x800D2F30))
        return;
    uint32 selection = r_u32(0x800D2F2C);
    if (!selection)
        sub_8004531C();
    else if (selection == 1)
        sub_80045684();
}

/* Original SCUS_942.49 0x8001434C, complete MIPS and pseudocode reviewed */
MATRIX *sub_8001434C(uint32 angle, MATRIX *matrix)
{
    FUNCTION_MARKER(0x8001434C, "SCUS_942.49");
    sint32 signed_angle = angle;
    sint32 sign = signed_angle >> 31;
    if (signed_angle == (-2147483647 - 1))
        xport_mips_overflow_exception(0x80014358);
    uint32 index = ((signed_angle + sign) ^ sign) & 0xFFF;
    uint32 packed = r_u32(0x80081E38 + index * 4);
    uint32 cosine = packed >> 16;
    sint32 sine = (sint16)packed;
    sine = (sine + sign) ^ sign;
    uint32 word = cosine;
    memcpy(matrix, &word, 4);
    word = (uint16)sine;
    memcpy((uint8 *)matrix + 4, &word, 4);
    word = 4096;
    memcpy((uint8 *)matrix + 8, &word, 4);
    word = (uint16)(-sine);
    memcpy((uint8 *)matrix + 12, &word, 4);
    uint16 halfword = cosine;
    memcpy((uint8 *)matrix + 16, &halfword, 2);
    return matrix;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8003E828(uint32 slot, uint32 duration)
{
    FUNCTION_MARKER(0x8003E828, "SCUS_942.49");
    uint32 record = 0x800D1C20 + slot * 28;
    uint32 enabled = r_u8(record + 2);
    uint32 deadline;
    if (!enabled)
        return 0;
    w_u8(record, 1);
    deadline = sub_80039FC8() + duration;
    w_u32(record + 4, deadline);
    return deadline;
}

/* Original SCUS_942.49 0x800140C8, complete MIPS and pseudocode reviewed */
sint16 *sub_800140C8(sint16 *output, uint32 scale, const sint16 *vector, const sint16 *base)
{
    FUNCTION_MARKER(0x800140C8, "SCUS_942.49");
    xport_gte_write_data(8, scale);
    sint32 vx = vector[0];
    sint32 vy = vector[1];
    sint32 vz = vector[2];
    sint32 bx = base[0];
    sint32 by = base[1];
    sint32 bz = base[2];
    xport_gte_write_data(9, vx);
    xport_gte_write_data(10, vy);
    xport_gte_write_data(11, vz);
    xport_gte_write_data(25, bx);
    xport_gte_write_data(26, by);
    xport_gte_write_data(27, bz);
    xport_gte_execute(0x1A8003E);
    uint32 x = xport_gte_read_data(25);
    uint32 y = xport_gte_read_data(26);
    uint32 z = xport_gte_read_data(27);
    output[0] = x;
    output[1] = y;
    output[2] = z;
    return output;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80048304(uint32 image)
{
    FUNCTION_MARKER(0x80048304, "SCUS_942.49");
    PSX_RECT rectangle;
    uint32 rectangle_address;
    rectangle.x = r_u16(image);
    rectangle.y = r_u16(image + 2);
    rectangle.w = r_u16(image + 4);
    rectangle.h = r_u16(image + 6);
    rectangle_address = draft_local_address(&rectangle, sizeof(rectangle));
    sub_800579FC(rectangle_address, image + 8);
    return sub_80057750(0);
}

/* Original SCUS_942.49 0x800326CC, complete MIPS and pseudocode reviewed */
uint32 sub_800326CC(uint32 vehicle)
{
    FUNCTION_MARKER(0x800326CC, "SCUS_942.49");
    sub_8004A294(30, vehicle, 15, 15);
    uint32 resource = r_u32(vehicle + 4040);
    uint32 sound = r_u8(resource + 55);
    return sub_8004A294(22, sound, 5, vehicle, 1200);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80046840(void)
{
    FUNCTION_MARKER(0x80046840, "SCUS_942.49");
    sint32 total = r_s32(0x800D340C);
    uint32 count = 0;
    if (total > 0)
    {
        uint32 index = 0;
        do
        {
            uint32 vehicle = r_u32(0x800D3418 + index * 4);
            if (r_s8(vehicle + 3328) == 2)
                ++count;
            ++index;
        } while ((sint32)index < total);
    }
    return count;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800524F4(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800524F4, "SCUS_942.49");
    uint32 selected = r_u32(0x800D2940);
    return sub_8004E9B8(frame, y, 0x800524F4, 3, 0x8007FECC, selected, 0, 0);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80040710(uint32 voice, uint32 left, uint32 right)
{
    FUNCTION_MARKER(0x80040710, "SCUS_942.49");
    uint32 volume = r_u32(0x8008982C);
    uint32 product = left * volume;
    sint16 left_volume = (sint32)product / 16;
    sint16 right_volume;
    product = right * volume;
    right_volume = (sint32)product / 16;
    sub_80061A74(voice, left_volume, right_volume);
    /* Original SDK delay loop leaves V0 zero */
    return 0;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8003E6D8(void)
{
    FUNCTION_MARKER(0x8003E6D8, "SCUS_942.49");
    uint32 i;
    for (i = 0; i < 8; ++i)
    {
        uint32 packet = 0x800D1D00 + i * 24;
        w_u16(packet, 0);
        w_u16(packet + 6, 0);
        w_u16(packet + 8, 0);
        w_u32(packet + 16, 0);
        w_u16(packet + 10, 0);
    }
    return sub_8003E778();
}

/* Unverified draft; TODO items require later review */
uint32 sub_800407B0(void)
{
    FUNCTION_MARKER(0x800407B0, "SCUS_942.49");
    uint32 node = r_u32(0x80089898);
    while (node)
    {
        uint32 next = r_u32(node + 8);
        w_u32(node + 56, 0xFFFFFFFF);
        node = next;
    }
    return sub_80061574(0, 0xFFFFFF);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80049238(uint32 *output_x, uint32 font, uint32 text, uint32 target_width)
{
    FUNCTION_MARKER(0x80049238, "SCUS_942.49");
    uint32 width = sub_80049130(font, text);
    uint32 difference = target_width - width;
    sint32 centered = (sint32)difference / 2;
    *output_x = centered;
    return width;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800468F4(uint32 player)
{
    FUNCTION_MARKER(0x800468F4, "SCUS_942.49");
    uint32 selection = r_u32(0x800D2F2C);
    if (!selection)
        return sub_80046840();
    if (selection == 1)
        return sub_8004689C(player);
    return 0xFFFFFFFF;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80039F84(uint32 x, uint32 y, uint32 width, uint32 height, uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x80039F84, "SCUS_942.49");
    PSX_RECT rectangle = {x, y, width, height};
    ClearImage(&rectangle, red, green, blue);
    return DrawSync(0);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80040AEC(uint32 bank)
{
    FUNCTION_MARKER(0x80040AEC, "SCUS_942.49");
    uint32 first_sample = r_u32(0x80089830);
    if (bank)
    {
        sint16 count = sub_800408DC(bank, first_sample);
        uint32 current_count = r_u32(0x80089830);
        w_u32(0x80089830, current_count + count);
    }
    return first_sample;
}

/* Original SCUS_942.49 0x800276AC, complete MIPS and pseudocode reviewed */
uint32 sub_800276AC(uint32 position, uint32 kind, uint32 size, uint32 material, uint32 axis, uint32 sound)
{
    FUNCTION_MARKER(0x800276AC, "SCUS_942.49");
    return sub_8004A294(4, kind, position, axis, size, material, sound, 12);
}

/* Original SCUS_942.49 0x80032C20, complete MIPS and pseudocode reviewed */
uint32 sub_80032C20(uint32 vehicle)
{
    FUNCTION_MARKER(0x80032C20, "SCUS_942.49");
    uint32 x = r_u32(vehicle + 1580);
    uint32 y = r_u32(vehicle + 1584);
    uint32 z = r_u32(vehicle + 1588);
    SVECTOR position = {0};
    position.vx = x;
    position.vy = y;
    position.vz = z;
    uint32 position_address = draft_local_address(&position, sizeof(position));
    return sub_8004A294(15, vehicle, position_address);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80049F80(uint32 address, uint32 size)
{
    FUNCTION_MARKER(0x80049F80, "SCUS_942.49");
    uint32 units = size >> 3;
    if (address == 0)
        return units;
    if (units == 0)
        return address & 7;
    if ((address & 7) != 0)
    {
        do
            ++address;
        while ((address & 7) != 0);
    }
    w_u32(address, 0);
    w_u32(address + 4, units);
    w_u32(0x80089890, address);
    return units;
}

/* Original SCUS_942.49 0x8001A7AC, complete MIPS and pseudocode reviewed */
uint32 sub_8001A7AC(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001A7AC, "SCUS_942.49");
    sint32 random = sub_80039FD4();
    sint32 divisor = r_s16(vehicle + 3416);
    sint32 remainder = divisor ? random % divisor : random;
    w_u16(vehicle + 3418, remainder + 4);
    return random;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004E478(uint32 callback)
{
    FUNCTION_MARKER(0x8004E478, "SCUS_942.49");
    uint32 menu = r_u32(0x80089BE4);
    sint32 selected = r_s8(menu + 21);
    if (selected < 0)
        return 0;
    return r_u32(menu + 28 * selected + 44) == callback;
}

/* Original SCUS_942.49 0x80018BF8, complete MIPS and pseudocode reviewed */
uint32 sub_80018BF8(uint32 vehicle, uint32 item)
{
    FUNCTION_MARKER(0x80018BF8, "SCUS_942.49");
    if (!r_u32(vehicle + 4060))
        w_u32(vehicle + 4060, item);
    else
    {
        uint32 tail = r_u32(vehicle + 4064);
        w_u32(tail, item);
    }
    w_u32(vehicle + 4064, item);
    w_u32(item, 0);
    uint32 count = r_u32(vehicle + 4068) + 1;
    w_u32(vehicle + 4068, count);
    return count;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800434F0(void)
{
    FUNCTION_MARKER(0x800434F0, "SCUS_942.49");
    w_u32(0x8007EA0C, 0);
    w_u32(0x8007EA10, 0);
    w_u32(0x8007EA14, 1);
    return sub_80043554();
}

/* Unverified draft; TODO items require later review */

/* Unverified draft; TODO items require later review */
uint32 sub_80052280(void)
{
    FUNCTION_MARKER(0x80052280, "SCUS_942.49");
    uint32 result = sub_8004EB10(r_u32(0x800D295C), 0, 1, 1);
    w_u32(0x800D295C, result);
    return result;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004840C(uint32 image, uint32 x, uint32 y, uint32 clut_x, uint32 clut_y)
{
    FUNCTION_MARKER(0x8004840C, "SCUS_942.49");
    uint32 block = image + 8;
    if ((r_u8(image + 4) & 8) != 0)
    {
        w_u16(block + 4, clut_x);
        w_u16(block + 6, clut_y);
        block += r_u32(image + 8);
    }
    w_u16(block + 4, x);
    w_u16(block + 6, y);
    return block;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80049FC4(void)
{
    FUNCTION_MARKER(0x80049FC4, "SCUS_942.49");
    uint32 cursor;
    sub_80049F50((uint32 *)psx_addr(0x80089E38, 4));
    cursor = r_u32(0x80089E38);
    return sub_80049F80(cursor, 0x801FF800 - cursor);
}

/* Unverified draft; TODO items require later review */

/* Original SCUS_942.49 0x80013E20, complete MIPS and pseudocode reviewed */
uint32 sub_80013E20(const SVECTOR *vector, const SVECTOR *coefficients)
{
    FUNCTION_MARKER(0x80013E20, "SCUS_942.49");
    uint32 first, second, packed;
    memcpy(&first, coefficients, sizeof(first));
    memcpy(&second, (const uint8 *)coefficients + 4, sizeof(second));
    memcpy(&packed, vector, sizeof(packed));
    xport_gte_write_data(0, packed);
    memcpy(&packed, (const uint8 *)vector + 4, sizeof(packed));
    xport_gte_write_data(1, packed);
    xport_gte_write_control(2, 0);
    xport_gte_write_control(3, 0);
    xport_gte_write_control(4, 0);
    xport_gte_write_control(0, first);
    xport_gte_write_control(1, second);
    xport_gte_execute(0x406012);
    return xport_gte_read_data(25);
}

/* Unverified draft; TODO items require later review */
void sub_8004A5A0(void)
{
    FUNCTION_MARKER(0x8004A5A0, "SCUS_942.49");
    uint32 node = r_u32(0x8008989C);

    while (node != 0)
    {
        uint32 next = r_u32(node + 20);
        w_u32(node + 12, 0);
        w_u32(node + 16, 0);
        w_u32(node + 20, 0);
        node = next;
    }
    w_u32(0x8008989C, 0);
}

/* Unverified draft; TODO items require later review */
uint32 sub_8003A014(uint32 use_setting)
{
    FUNCTION_MARKER(0x8003A014, "SCUS_942.49");
    uint32 volume = use_setting ? r_u32(0x800D2EEC) : 16;
    return sub_800408A4(volume);
}

/* Original SCUS_942.49 0x80033A4C, complete MIPS and pseudocode reviewed */
uint32 sub_80033A4C(uint32 vehicle, uint32 step)
{
    FUNCTION_MARKER(0x80033A4C, "SCUS_942.49");
    uint32 selected = r_u32(vehicle + 3968) + step;
    w_u32(vehicle + 3968, selected);
    if ((sint32)selected >= 16)
    {
        w_u32(vehicle + 3968, 0);
        return 0;
    }
    if ((sint32)selected < 0)
        w_u32(vehicle + 3968, 15);
    return 15;
}

/* descriptor render callback; the world renderer discards its result */
void sub_8002E698(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 matrix)
{
    FUNCTION_MARKER(0x8002E698, "SCUS_942.49");
    uint32 descriptor = r_u32(object + 156);
    uint32 callback = r_u32(descriptor + 12);
    draft_indirect(callback, 5, object, ordering_table, cursor, end, matrix);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80043554(void)
{
    FUNCTION_MARKER(0x80043554, "SCUS_942.49");
    sub_8005FCD4(0x800434AC);
    return sub_80057658(0x800434DC);
}

/* Unverified draft; TODO items require later review */
uint32 sub_800434AC(void)
{
    FUNCTION_MARKER(0x800434AC, "SCUS_942.49");
    uint32 ticks = r_u32(0x8007EA0C) + 1;
    w_u32(0x8007EA0C, ticks);
    ticks = r_u32(0x8007EA10) + 1;
    w_u32(0x8007EA10, ticks);
    return ticks;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004B730(uint32 vehicle, uint32 effect)
{
    FUNCTION_MARKER(0x8004B730, "SCUS_942.49");
    uint32 damage = r_u16(effect + 90);
    uint32 attacker = r_u32(effect + 64);
    sub_800239C0(vehicle, attacker, damage, 0, 0);
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80047480(void)
{
    FUNCTION_MARKER(0x80047480, "SCUS_942.49");
    return (sub_80063304(0, 0, 0) & 0x80) == 0;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80047364(uint32 player, uint32 value)
{
    FUNCTION_MARKER(0x80047364, "SCUS_942.49");
    if ((sint32)player < r_s32(0x800D2E88))
        return sub_8003E964(player, value);
    return 0;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800517D0(void)
{
    FUNCTION_MARKER(0x800517D0, "SCUS_942.49");
    w_u32(0x800D28BC, 0);
    return sub_800474BC(0);
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004352C(void)
{
    FUNCTION_MARKER(0x8004352Cu, "SCUS_942.49");
    sub_8005FCD4(0);
    return sub_80057658(0);
}

/* Original SCUS_942.49 0x8003372C, complete MIPS and pseudocode reviewed */
uint32 sub_8003372C(uint32 vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x8003372C, "SCUS_942.49");
    uint32 weapon = r_u32(vehicle + 3968);
    return sub_80033754(vehicle, weapon, mode);
}

/* Original SCUS_942.49 0x80013DC4, complete MIPS and pseudocode reviewed */
sint32 *sub_80013DC4(const SVECTOR *vector, sint32 *output)
{
    FUNCTION_MARKER(0x80013DC4, "SCUS_942.49");
    uint32 packed;
    memcpy(&packed, vector, sizeof(packed));
    xport_gte_write_data(0, packed);
    memcpy(&packed, (const uint8 *)vector + 4, sizeof(packed));
    xport_gte_write_data(1, packed);
    xport_gte_execute(0x486012);
    output[0] = xport_gte_read_data(25);
    output[1] = xport_gte_read_data(26);
    output[2] = xport_gte_read_data(27);
    return output;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004EE48(void)
{
    FUNCTION_MARKER(0x8004EE48, "SCUS_942.49");
    return sub_800474AC() != 1;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800406F0(uint32 voice, uint32 pitch)
{
    FUNCTION_MARKER(0x800406F0, "SCUS_942.49");
    SpuSetVoicePitch((sint32)voice, pitch);
    /* Original SDK delay loop leaves V0 zero */
    return 0;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80048510(uint32 sound)
{
    FUNCTION_MARKER(0x80048510, "SCUS_942.49");
    sub_80040B30(sound);
    return 0;
}

/* Original SCUS_942.49 0x800320F8, complete MIPS and pseudocode reviewed */
uint32 sub_800320F8(uint32 object)
{
    FUNCTION_MARKER(0x800320F8, "SCUS_942.49");
    return sub_80031FE8(object, 0);
}

/* Unverified draft; TODO items require later review */
uint32 sub_8002C180(uint32 vehicle, uint32 pickup)
{
    FUNCTION_MARKER(0x8002C180, "SCUS_942.49");
    return sub_8002C050(vehicle, pickup, 4);
}

/* Unverified draft; TODO items require later review */
uint32 sub_800438B4(void)
{
    FUNCTION_MARKER(0x800438B4, "SCUS_942.49");
    return sub_80043858(3);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80053E94(uint32 a1, uint32 a2, uint32 a3, uint32 a4)
{
    return sub_80053C40(a1, a2, a3, a4);
}

/* Unverified draft; TODO items require later review */
void sub_80014128(MATRIX *matrix)
{
    FUNCTION_MARKER(0x80014128u, "SCUS_942.49");
    uint32 word = 4096;
    memcpy(matrix, &word, 4);
    word = 0;
    memcpy((uint8 *)matrix + 4, &word, 4);
    word = 4096;
    memcpy((uint8 *)matrix + 8, &word, 4);
    word = 0;
    memcpy((uint8 *)matrix + 12, &word, 4);
    uint16 halfword = 4096;
    memcpy((uint8 *)matrix + 16, &halfword, 2);
}

/* Unverified draft; TODO items require later review */
uint32 sub_800403A4(uint32 sample)
{
    FUNCTION_MARKER(0x800403A4, "SCUS_942.49");
    return r_u32(0x800D1FF0 + sample * 16);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80038AFC(uint32 object, uint32 pitch)
{
    FUNCTION_MARKER(0x80038AFC, "SCUS_942.49");
    uint32 flags = r_u32(object + 12);
    w_u16(object + 40, pitch);
    flags |= 4;
    w_u32(object + 12, flags);
    return flags;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8005AEB4(uint32 a1)
{
    FUNCTION_MARKER(0x8005AEB4u, "SCUS_942.49");
    int result;

    DRAFT_U8(a1 + 3) = 3;
    result = 96;
    DRAFT_U8(a1 + 7) = 96;
    return result;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8005AE34(uint32 a1)
{
    FUNCTION_MARKER(0x8005AE34u, "SCUS_942.49");
    int result;

    DRAFT_U8(a1 + 3) = 9;
    result = 44;
    DRAFT_U8(a1 + 7) = 44;
    return result;
}

/* Unverified draft; TODO items require later review */
void sub_800434DC(void)
{
    FUNCTION_MARKER(0x800434DC, "SCUS_942.49");
    w_u32(0x8007EA14, 1);
}

/* reviewed SDK boundary: ExitCriticalSection */
void sub_80056A24(void)
{
    FUNCTION_MARKER(0x80056A24, "SCUS_942.49");
    ExitCriticalSection();
}

/* reviewed SDK boundary: EnterCriticalSection */
uint32 sub_80056A14(void)
{
    FUNCTION_MARKER(0x80056A14, "SCUS_942.49");
    return EnterCriticalSectionPSX();
}

/* Unverified draft; TODO items require later review */
uint32 sub_80056EB4(uint32 mode)
{
    FUNCTION_MARKER(0x80056EB4u, "SCUS_942.49");
    /* User-authorized unimplemented BIOS boundary */
    abort();
}

/* Unverified draft; TODO items require later review */
void sub_80039FFC(uint32 seed)
{
    FUNCTION_MARKER(0x80039FFC, "SCUS_942.49");
    w_u32(0x80089DA0, seed);
}

/* Unverified draft; TODO items require later review */
uint32 sub_8003DC9C(void)
{
    FUNCTION_MARKER(0x8003DC9C, "SCUS_942.49");
    return r_u32(0x80089DB4);
}

/* Unverified draft; TODO items require later review */
uint32 sub_800474AC(void)
{
    FUNCTION_MARKER(0x800474AC, "SCUS_942.49");
    return r_u32(0x800D3470);
}

/* Original SCUS_942.49 0x80030558, reviewed empty return body */
void sub_80030558(void)
{
    FUNCTION_MARKER(0x80030558, "SCUS_942.49");
}

uint32 sub_80052388(void)
{
    FUNCTION_MARKER(0x80052388, "SCUS_942.49");
    uint32 maximum = sub_8005230C();
    uint32 result = sub_8004EB10(r_u32(0x800D28B8), 1, maximum, 1);
    w_u32(0x800D28B8, result);
    return result;
}

uint32 sub_800524B8(void)
{
    FUNCTION_MARKER(0x800524B8, "SCUS_942.49");
    uint32 result = sub_8004EB10(r_u32(0x800D2940), 0, 2, 1);
    w_u32(0x800D2940, result);
    return result;
}
