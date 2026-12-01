#include "game_draft_support.h"
#include "game_draft_signatures.h"

/* Unverified draft; TODO items require later review */
uint32 sub_8001F82C(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001F82C, "SCUS_942.49");
    sint32 motion_stage = r_s32(vehicle + 3948);
    if ((uint32)motion_stage - 2 < 4)
    {
        if (r_s32(vehicle + 4044) >= 1228 && motion_stage < 5)
            w_u32(vehicle + 3948, motion_stage + 1);
        if (r_s32(vehicle + 4044) < 717)
        {
            motion_stage = r_s32(vehicle + 3948);
            if (motion_stage >= 3)
                w_u32(vehicle + 3948, motion_stage - 1);
        }
    }

    sint32 recovery_frames = r_s32(vehicle + 4072);
    if (recovery_frames > 0)
    {
        --recovery_frames;
        w_u32(vehicle + 4072, recovery_frames);
        if (recovery_frames == 6)
            sub_80023E54(vehicle);
    }
    else if (r_s16(vehicle + 1544) >= 0)
    {
        w_u32(vehicle + 3304, 0);
    }
    else
    {
        uint32 contact_flags_3 = r_u16(vehicle + 2468);
        uint32 contact_flags_2 = r_u16(vehicle + 2356);
        uint32 contact_flags_1 = r_u16(vehicle + 2244);
        uint32 contact_flags_0 = r_u16(vehicle + 2132);
        uint32 contact_count = ((contact_flags_3 >> 1) & 1) + ((contact_flags_2 >> 1) & 1) + ((contact_flags_1 >> 1) & 1) + ((contact_flags_0 >> 1) & 1);
        if (contact_count >= 3)
        {
            uint32 stationary_frames = r_u32(vehicle + 3304);
            uint32 position_x = r_u32(vehicle + 1556);
            uint32 previous_x = r_u32(vehicle + 1568);
            w_u32(vehicle + 3304, stationary_frames + 1);
            uint32 position_y = r_u32(vehicle + 1560);
            uint32 position_z = r_u32(vehicle + 1564);
            uint32 previous_y = r_u32(vehicle + 1572);
            uint32 previous_z = r_u32(vehicle + 1576);
            VECTOR displacement;
            displacement.vx = position_x - previous_x;
            displacement.vy = position_y - previous_y;
            displacement.vz = position_z - previous_z;
            sint32 movement = sub_80013E98(&displacement);
            if (r_s32(vehicle + 3304) >= 24 || movement <= 0)
                w_u32(vehicle + 4072, 12);
        }
    }

    sub_8001FDCC(vehicle);
    sub_800210B8(vehicle);
    uint32 outside_limits = 0;
    for (uint32 plane = 0; plane < 4; ++plane)
    {
        uint32 limit_row = vehicle + plane * 16;
        uint32 projection_vector = r_u32(limit_row + 3176);
        uint32 projection_coefficients = r_u32(limit_row + 3180);
        sint32 projection = (sint32)sub_80013E20((const SVECTOR *)psx_addr(projection_vector, sizeof(SVECTOR)), (const SVECTOR *)psx_addr(projection_coefficients, sizeof(SVECTOR)));
        if (r_s32(limit_row + 3172) < projection || projection < r_s32(limit_row + 3168))
        {
            outside_limits = 1;
            break;
        }
    }

    sint16 basis_x = r_s16(vehicle + 1538);
    sint16 basis_y = r_s16(vehicle + 1544);
    sint16 basis_z = r_s16(vehicle + 1550);
    SVECTOR coefficients;
    coefficients.vx = basis_x;
    coefficients.vy = basis_y;
    coefficients.vz = basis_z;
    /* secondary GTE state is overwritten before a supported consumer */
    coefficients.pad = 0;
    if ((sint32)sub_80013E20((const SVECTOR *)psx_addr(vehicle + 2508, sizeof(SVECTOR)), &coefficients) < 0)
        outside_limits = 1;
    if (outside_limits)
        return sub_80023CB8(vehicle);

    sint32 cooldown = r_s16(vehicle + 3308);
    uint32 cooldown_word = r_u16(vehicle + 3308);
    uint32 result = cooldown_word - 1;
    if (cooldown > 0)
        w_u16(vehicle + 3308, result);
    return result;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800387BC(uint32 object, uint32 payload, va_list *native_arguments)
{
    FUNCTION_MARKER(0x800387BC, "SCUS_942.49");
    uint32 sound = native_arguments ? va_arg(*native_arguments, uint32) : r_u32(payload);
    uint32 flags = native_arguments ? va_arg(*native_arguments, uint32) : r_u32(payload + 4);
    uint32 cursor = payload + 8;
    w_u16(object + 24, 0);
    w_u32(object + 12, flags);
    w_u16(object + 26, 0);
    w_u16(object + 28, 0);
    if (r_u32(object + 12) & 1)
    {
        uint32 owner = native_arguments ? va_arg(*native_arguments, uint32) : r_u32(cursor);
        cursor += 4;
        w_u32(object + 4, owner);
        if (owner)
        {
            flags = r_u32(object + 12);
            owner = r_u32(object + 4);
            w_u32(object + 12, flags | 32);
            sint16 x = r_s16(owner - 20);
            sint16 y = r_s16(owner - 18);
            sint16 z = r_s16(owner - 16);
            w_u16(object + 24, x);
            w_u16(object + 26, y);
            w_u16(object + 28, z);
        }
    }
    else
        w_u32(object + 4, 0);
    if (r_u32(object + 12) & 2)
    {
        uint32 x = native_arguments ? (uint16)va_arg(*native_arguments, uint32) : r_u16(cursor);
        cursor += 4;
        w_u16(object + 24, x);
        uint32 y = native_arguments ? (uint16)va_arg(*native_arguments, uint32) : r_u16(cursor);
        cursor += 4;
        w_u16(object + 26, y);
        flags = r_u32(object + 12);
        uint32 z = native_arguments ? (uint16)va_arg(*native_arguments, uint32) : r_u16(cursor);
        cursor += 4;
        w_u32(object + 12, flags & ~32);
        w_u16(object + 28, z);
    }
    uint32 pitch;
    if (r_u32(object + 12) & 4)
    {
        pitch = native_arguments ? va_arg(*native_arguments, uint32) : r_u32(cursor);
        cursor += 4;
    }
    else
        pitch = sub_80040388(sound);
    if (r_u32(object + 12) & 16)
    {
        sint32 frame = VSync(-1);
        pitch = pitch - 128 + (uint32)(frame % 256);
    }
    if ((sint32)pitch <= 0)
        pitch = 4096;
    uint32 volume = 256;
    if (r_u32(object + 12) & 8)
        volume = native_arguments ? (uint16)va_arg(*native_arguments, uint32) : r_u16(cursor);
    w_u16(object + 42, volume);
    sint16 x = r_s16(object + 24);
    w_u32(object, sound);
    w_u32(object + 8, 0xFFFFFFFF);
    sint16 y = r_s16(object + 26);
    sint16 z = r_s16(object + 28);
    w_u16(object + 16, x);
    w_u16(object + 18, y);
    w_u16(object + 20, z);
    w_u32(object + 32, 0);
    if (sub_800403A4(sound))
        w_u32(object + 36, 0xFFFFFFFF);
    else
    {
        uint32 scaled_length = sub_800403C0(sound) * 5326;
        uint32 mode = r_u32(0x800D2F20);
        uint32 duration = (sint32)scaled_length / (sint32)pitch;
        duration *= mode == 2 ? 20 : 30;
        w_u32(object + 36, (sint32)(duration + 2048) >> 12);
    }
    w_u16(object + 40, pitch);
    return 1;
}

/* Original SCUS_942.49 0x8002A940, complete MIPS and pseudocode reviewed */
uint32 sub_8002A940(uint32 vertices, const uint32 *colors, uint32 ordering_table, uint32 *cursor, uint32 semitransparent, uint32 packet_end, uint32 depth_bias)
{
    FUNCTION_MARKER(0x8002A940, "SCUS_942.49");
    uint32 initial_packet = *cursor;
    if (initial_packet + 44 >= packet_end)
        return 0;
    uint32 xy0 = initial_packet + 8;
    uint32 xy1 = *cursor + 16;
    uint32 xy2 = *cursor + 24;
    uint32 xy3 = *cursor + 32;
    uint32 projection;
    uint32 flags;
    uint32 projection_address = draft_local_address(&projection, sizeof(projection));
    uint32 flags_address = draft_local_address(&flags, sizeof(flags));
    sint32 depth = sub_8005C3F4(vertices, vertices + 8, vertices + 16, vertices + 24, xy0, xy1, xy2, xy3, projection_address, flags_address);
    if (depth < 9)
        return 1;
    uint32 delta = depth_bias - depth;
    uint32 negative_mask = (sint32)delta >> 31;
    uint32 bucket_word = 0 - (delta & negative_mask);
    sint32 bucket_limit = r_s32(0x80089DD0);
    if ((sint32)bucket_word >= bucket_limit)
        bucket_word = (uint32)bucket_limit - 1;
    for (uint32 i = 0; i < 4; ++i)
    {
        uint32 packet = *cursor;
        uint32 color = colors[i];
        w_u32(packet + 4 + i * 8, color);
    }
    w_u8(*cursor + 3, 8);
    w_u8(*cursor + 7, 0x38);
    uint32 bucket = ordering_table + (bucket_word << 2);
    if (semitransparent)
    {
        uint32 packet = *cursor;
        uint32 code = r_u8(packet + 7);
        w_u8(packet + 7, code | 2);
    }
    uint32 packet = *cursor;
    uint32 old_link = r_u32(bucket);
    uint32 tag = r_u32(packet);
    w_u32(packet, (tag & 0xFF000000) | (old_link & 0xFFFFFF));
    old_link = r_u32(bucket);
    packet = *cursor;
    w_u32(bucket, (old_link & 0xFF000000) | (packet & 0xFFFFFF));
    uint32 result;
    if (semitransparent)
    {
        uint32 draw_mode_packet = *cursor + 36;
        *cursor = draw_mode_packet;
        uint32 dither = r_u32(0x800D2EF0);
        sub_8005AEF4(draw_mode_packet, 0, dither, 32);
        packet = *cursor;
        old_link = r_u32(bucket);
        tag = r_u32(packet);
        w_u32(packet, (tag & 0xFF000000) | (old_link & 0xFFFFFF));
        old_link = r_u32(bucket);
        packet = *cursor;
        w_u32(bucket, (old_link & 0xFF000000) | (packet & 0xFFFFFF));
        result = *cursor + 8;
    }
    else
        result = *cursor + 36;
    *cursor = result;
    return result;
}

/* Original SCUS_942.49 0x800337F4, complete MIPS and pseudocode reviewed */
uint32 sub_800337F4(uint32 vehicle)
{
    FUNCTION_MARKER(0x800337F4, "SCUS_942.49");
    for (uint32 index = 0; index < 15; ++index)
    {
        uint32 descriptor = 0x8007E130 + index * 20;
        uint32 slot = vehicle + index * 16;
        uint32 ammo = 0xFFFFFFFF;
        if (r_s8(vehicle + 3328) == 1)
        {
            if (index == 3 || index >= 10)
                ammo = r_u8(descriptor + 8);
            else if (sub_80048078(7))
                ammo = 99;
            else
                ammo = r_u8(descriptor + 8);
        }
        w_u16(slot + 4120, ammo);
        uint32 capacity = r_u8(descriptor + 10);
        w_u16(slot + 4122, capacity);
        uint32 kind = r_u8(descriptor + 11);
        w_u16(slot + 4126, 0);
        w_u32(slot + 4128, 0);
        w_u16(slot + 4124, kind);
        uint32 callback = r_u32(descriptor + 16);
        w_u32(slot + 4132, callback);
    }
    if (r_s8(vehicle + 3328) == 1)
    {
        uint32 type = r_u32(vehicle + 3928);
        uint32 ammo = r_u16(0x8008A8B0 + (type << 2));
        w_u16(vehicle + 4360, ammo);
    }
    else
        w_u16(vehicle + 4360, 0xFFFF);
    w_u32(vehicle + 4368, 0);
    uint32 type = r_u32(vehicle + 3928);
    uint32 callback = r_u32(0x8007E510 + (type << 2));
    w_u16(vehicle + 4364, 0);
    w_u16(vehicle + 4366, 0);
    w_u32(vehicle + 4372, callback);
    type = r_u32(vehicle + 3928);
    uint32 period = r_u32(0x8008AA98 + (type << 2));
    w_u16(vehicle + 4104, 0);
    w_u16(vehicle + 4106, (period * 30 + 2048) >> 12);
    if (sub_80048078(8))
    {
        for (uint32 index = 0; index < 24; ++index)
            w_u16(0x8008AA96 - index * 2, 1);
    }
    if (sub_80048078(9))
    {
        for (uint32 index = 0; index < 16; ++index)
            w_u32(0x8008AAD4 - index * 4, 4096);
    }
    if (sub_80048078(13))
    {
        uint32 duration = r_u16(0x8008A9B2);
        w_u32(0x8007E33C, 0x8002EAE0);
        w_u16(0x8008A9BE, duration);
    }
    if (sub_80048078(16))
        w_u16(vehicle + 4168, 99);
    return 99;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8002A72C(const SVECTOR *vertices, uint32 color, uint32 texture, uint32 ordering_table, uint32 *cursor, uint32 blend, uint32 end, uint32 depth_bias)
{
    FUNCTION_MARKER(0x8002A72Cu, "SCUS_942.49");
    uint32 packet = *cursor;
    if (packet + 48u >= end)
        return 0u;
    uint32 xy0 = packet + 8u;
    uint32 xy1 = *cursor + 16u;
    uint32 xy2 = *cursor + 24u;
    uint32 xy3 = *cursor + 32u;
    sint32 projection_parameter, projection_flags;
    sint32 depth = RotTransPers4(&vertices[0], &vertices[1], &vertices[2], &vertices[3], (sint32 *)psx_addr(xy0, 4), (sint32 *)psx_addr(xy1, 4), (sint32 *)psx_addr(xy2, 4), (sint32 *)psx_addr(xy3, 4), &projection_parameter, &projection_flags);
    if (depth < 9)
        return 1u;
    uint32 difference = depth_bias - (uint32)depth;
    uint32 selected = difference & (uint32)((sint32)difference >> 31);
    sint32 bucket_index = (sint32)(0u - selected);
    sint32 limit = r_s32(0x80089DD0u);
    if (bucket_index >= limit)
        bucket_index = limit - 1;
    packet = *cursor;
    w_u32(packet + 4u, color);
    packet = *cursor;
    uint32 value = r_u32(texture);
    w_u32(packet + 12u, value);
    packet = *cursor;
    value = r_u32(texture + 4u);
    w_u32(packet + 20u, value);
    packet = *cursor;
    value = r_u16(texture + 8u);
    w_u16(packet + 28u, value);
    packet = *cursor;
    value = r_u16(texture + 10u);
    w_u16(packet + 36u, value);
    w_u8(*cursor + 3u, 9u);
    w_u8(*cursor + 7u, 44u);
    if (blend != 0u)
    {
        packet = *cursor;
        w_u16(packet + 22u, r_u16(packet + 22u) & 0xFF9Fu);
        if (blend != 4u)
        {
            packet = *cursor;
            w_u16(packet + 22u, r_u16(packet + 22u) | (blend << 5));
        }
        packet = *cursor;
        w_u8(packet + 7u, r_u8(packet + 7u) | 2u);
    }
    uint32 bucket = ordering_table + 4u * (uint32)bucket_index;
    packet = *cursor;
    uint32 old_link = r_u32(bucket);
    uint32 packet_tag = r_u32(packet);
    w_u32(packet, (packet_tag & 0xFF000000u) | (old_link & 0xFFFFFFu));
    old_link = r_u32(bucket);
    packet = *cursor;
    w_u32(bucket, (old_link & 0xFF000000u) | (packet & 0xFFFFFFu));
    uint32 result = *cursor + 40u;
    *cursor = result;
    return result;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800408DC(uint32 bank, uint32 first_sample)
{
    FUNCTION_MARKER(0x800408DC, "SCUS_942.49");
    uint32 programs = r_u16(bank + 18);
    uint32 count = r_u16(bank + 22);
    uint32 data = bank + (programs << 9) + 0xA20;
    uint32 sizes = bank + (programs << 9) + 0x822;
    uint32 total = 0;
    uint32 index;
    uint32 start;
    uint32 offset = 0;
    uint32 transfer_bytes;
    for (index = 0; index < count; ++index)
        total += r_u16(sizes + index * 2) << 3;
    if (!first_sample)
        start = 0x1010;
    else
    {
        uint32 previous = 0x800D1FE8 + (first_sample - 1) * 16;
        uint32 previous_size = r_u32(previous + 12);
        uint32 previous_start = r_u32(previous);
        start = previous_start + (previous_size << 3);
    }
    SpuSetTransferStartAddr(start);
    /* Preserve the original SDK family's smaller transfer bound */
    transfer_bytes = total > 0x7EFF0 ? 0x7EFF0 : total;
    SpuWrite(psx_addr(data, transfer_bytes), transfer_bytes);
    index = 0;
    if (r_u16(bank + 22))
    {
        do
        {
            uint32 descriptor = 0x800D1FE8 + first_sample * 16;
            uint32 tail;
            uint32 rate;
            uint16 pitch;
            sint32 comparison;
            w_u32(descriptor, start + offset);
            offset += r_u16(sizes) << 3;
            rate = r_u8(bank + (index << 9) + 0x824);
            if (rate == 0x30)
                pitch = 981;
            else if (rate == 0x3C)
                pitch = 1962;
            else
                pitch = 1308;
            w_u16(descriptor + 4, pitch);
            tail = data + offset - 15;
            comparison = strncmp((const char *)psx_addr(tail, 15), (const char *)psx_addr(0x80088210, 15), 15);
            if (comparison)
                comparison = strncmp((const char *)psx_addr(tail, 15), (const char *)psx_addr(0x80088220, 15), 15);
            w_u32(0x800D1FF0 + first_sample * 16, comparison != 0);
            count = r_u16(sizes);
            sizes += 2;
            w_u32(0x800D1FF4 + first_sample * 16, count);
            count = r_u16(bank + 22);
            ++index;
            ++first_sample;
        } while (index < count);
    }
    do
        VSync(0);
    while (!SpuIsTransferCompleted(0));
    return r_s16(bank + 22);
}

/* Original SCUS_942.49 0x800161A4, complete MIPS and pseudocode reviewed */
uint32 sub_800161A4(uint32 model, uint32 node, uint32 position, uint32 excluded)
{
    FUNCTION_MARKER(0x800161A4, "SCUS_942.49");
    if (r_u8(node + 2))
    {
        uint32 child_number;
        for (child_number = 0; child_number < 4; ++child_number)
        {
            sint32 child_index = r_s16(node + 12 + child_number * 2);
            uint32 children = r_u32(model + 36);
            uint32 child = children + child_index * 28;
            if (child != excluded)
            {
                uint32 result = sub_800161A4(model, child, position, 0);
                if (result)
                    return result;
            }
        }
    }
    else
    {
        uint32 shift = r_u8(node + 3) & 31;
        sint32 x = (sint16)position;
        sint32 left = r_s16(node + 4);
        sint32 side = 65536 >> shift;
        if (x >= left && x < left + side)
        {
            sint32 y = (sint32)position >> 16;
            sint32 top = r_s16(node + 6);
            if (y >= top && y < top + side)
                return node;
        }
    }
    sint32 parent_index = r_s16(node + 10);
    if (parent_index >= 0 && excluded)
    {
        uint32 children = r_u32(model + 36);
        return sub_800161A4(model, children + parent_index * 28, position, node);
    }
    return 0;
}

/* Unverified draft; TODO items require later review */
void sub_80039CCC(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end)
{
    FUNCTION_MARKER(0x80039CCCu, "SCUS_942.49");
    if (*cursor + 40u >= end)
        return;
    sub_8005B8D4();
    SVECTOR vertices[4] = {{0}};
    uint32 matrix_words[8] = {0};
    uint32 flags;
    sint32 width = r_s16(object + 22u);
    vertices[2].vx = vertices[0].vx = (sint16)(-width / 2);
    width = r_s16(object + 22u);
    vertices[3].vx = vertices[1].vx = (sint16)(width / 2);
    sint16 top = (sint16)(0u - r_u16(object + 14u));
    vertices[1].vy = vertices[0].vy = top;
    uint32 matrix = DRAFT_LOCAL_ADDRESS(matrix_words, sizeof(matrix_words));
    uint32 flags_address = DRAFT_LOCAL_ADDRESS(&flags, sizeof(flags));
    sub_80014128((MATRIX *)matrix_words);
    sub_8005C3C4(object, matrix + 20u, flags_address);
    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    uint32 packet = *cursor;
    for (uint32 index = 0; index < 3u; ++index)
    {
        xport_gte_write_data(2u * index, (uint16)vertices[index].vx | ((uint32)(uint16)vertices[index].vy << 16));
        xport_gte_write_data(2u * index + 1u, (uint16)vertices[index].vz);
    }
    xport_gte_execute(0x280030u);
    w_u32(packet + 12u, r_u32(object + 32u));
    w_u32(packet + 20u, r_u32(object + 36u));
    w_u32(packet + 8u, xport_gte_read_data(12u));
    w_u32(packet + 16u, xport_gte_read_data(13u));
    w_u32(packet + 24u, xport_gte_read_data(14u));
    sint32 depth = (sint32)xport_gte_read_data(19u);
    xport_gte_write_data(0u, (uint16)vertices[3].vx | ((uint32)(uint16)vertices[3].vy << 16));
    xport_gte_write_data(1u, (uint16)vertices[3].vz);
    xport_gte_execute(0x180001u);
    w_u16(packet + 28u, r_u16(object + 40u));
    w_u16(packet + 36u, r_u16(object + 42u));
    if (depth > 0)
    {
        w_u32(packet + 32u, xport_gte_read_data(14u));
        depth = (depth >> 2) - 24;
        if (depth < 0)
            depth = 0;
        if (depth < r_s32(0x80089DD0u))
        {
            uint32 bucket = ordering_table + 4u * (uint32)depth;
            w_u32(packet + 4u, r_u32(object + 28u));
            w_u32(packet, (r_u32(bucket) & 0xFFFFFFu) | 0x09000000u);
            uint32 link = packet & 0xFFFFFFu;
            packet += 40u;
            w_u32(bucket, link);
        }
    }
    sub_8005B978();
    *cursor = packet;
}

/* Unverified draft; TODO items require later review */

/* Unverified draft; TODO items require later review */
uint32 sub_80027E00(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    SVECTOR vertices[3] = {0};
    uint32 matrix_words[8], clip, flags;
    uint32 matrix, points, clip_address, flags_address;
    uint32 index, half_positive, packet, last_xy, bucket, color, bucket_tag, packet_tag;
    sint32 depth, half_negative;
    FUNCTION_MARKER(0x80027E00, "SCUS_942.49");
    if (*cursor + 240 >= end)
        return 0;
    sub_8005B8D4();
    matrix = DRAFT_LOCAL_ADDRESS(matrix_words, sizeof(matrix_words));
    points = DRAFT_LOCAL_ADDRESS(vertices, sizeof(vertices));
    clip_address = DRAFT_LOCAL_ADDRESS(&clip, sizeof(clip));
    flags_address = DRAFT_LOCAL_ADDRESS(&flags, sizeof(flags));
    for (index = 0; index < 12; ++index)
    {
        half_negative = -r_u8(object + 1) / 2;
        vertices[1].vy = half_negative;
        vertices[0].vy = half_negative;
        vertices[2].vx = half_negative;
        vertices[0].vx = half_negative;
        half_positive = r_u8(object + 1) >> 1;
        vertices[2].vz = 0;
        vertices[1].vz = 0;
        vertices[0].vz = 0;
        vertices[2].vy = half_positive;
        vertices[1].vx = half_positive;
        sub_8005B614(view, object + 4 + 48 * index, matrix);
        sub_8005BD24(matrix);
        sub_8005BDB4(matrix);
        packet = *cursor;
        last_xy = *cursor + 16;
        depth = (sint32)sub_8005C364(points, points + 8, points + 16, packet + 8, packet + 12, last_xy, clip_address, flags_address);
        if (depth >= 21 && depth < r_s32(0x80089DD0))
        {
            bucket = ordering_table + 4 * (uint32)depth;
            packet = *cursor;
            color = r_u32(object + 580);
            w_u32(packet + 4, color);
            packet = *cursor;
            w_u8(packet + 3, 4);
            packet = *cursor;
            w_u8(packet + 7, 32);
            packet = *cursor;
            bucket_tag = r_u32(bucket);
            packet_tag = r_u32(packet);
            w_u32(packet, (packet_tag & 0xFF000000) | (bucket_tag & 0x00FFFFFF));
            bucket_tag = r_u32(bucket);
            packet = *cursor;
            w_u32(bucket, (bucket_tag & 0xFF000000) | (packet & 0x00FFFFFF));
            packet = *cursor;
            *cursor = packet + 20;
        }
    }
    sub_8005B978();
    return 0;
}

/* Original SCUS_942.49 0x8002FFAC, complete MIPS and pseudocode reviewed */
uint32 sub_8002FFAC(uint32 object)
{
    FUNCTION_MARKER(0x8002FFAC, "SCUS_942.49");
    uint32 collision_words[8];
    sint32 displacement[3];
    sint32 x = r_s16(object + 44);
    sint32 y = r_s16(object + 46);
    sint32 z = r_s16(object + 48);
    w_u16(object + 36, x);
    w_u16(object + 38, y);
    w_u16(object + 40, z);
    sub_800140C8((sint16 *)psx_addr(object + 44, 6), 136, (const sint16 *)psx_addr(object + 52, 6), (const sint16 *)psx_addr(object + 44, 6));
    sint32 old_x = r_s16(object + 36);
    x = r_s16(object + 44);
    sint32 midpoint_x = (old_x + x) / 2;
    sint32 old_y = r_s16(object + 38);
    y = r_s16(object + 46);
    sint32 midpoint_y = (old_y + y) / 2;
    sint32 old_z = r_s16(object + 40);
    z = r_s16(object + 48);
    sint32 midpoint_z = (old_z + z) / 2;
    w_u16(object - 20, midpoint_x);
    w_u16(object - 18, midpoint_y);
    w_u16(object - 16, midpoint_z);
    x = r_s16(object + 44);
    old_x = r_s16(object + 36);
    w_u32(object + 24, midpoint_x);
    w_u32(object + 28, midpoint_y);
    w_u32(object + 32, midpoint_z);
    y = r_s16(object + 46);
    z = r_s16(object + 48);
    old_y = r_s16(object + 38);
    old_z = r_s16(object + 40);
    displacement[0] = x - old_x;
    displacement[1] = y - old_y;
    displacement[2] = z - old_z;
    sint32 length = sub_80013D64((const uint32 *)displacement);
    sint32 radius = r_u16(object + 72);
    sint32 half_length = length / 2;
    w_u32(object - 24, half_length > radius ? half_length : radius);
    if (sub_80013484((const sint16 *)psx_addr(object + 36, 6), (const sint16 *)psx_addr(object + 44, 6), 0, collision_words) == 1)
    {
        uint32 sector = collision_words[6];
        if (sector != 0xFFFFFFFF)
        {
            uint32 damage = r_u32(object + 60) + 2048;
            sub_80012C20((sint32)damage >> 12, sector, object + 44);
        }
    }
    else
    {
        uint32 age = r_u32(object + 68);
        uint32 angle = r_u16(object + 50);
        uint32 decay = r_u32(object + 76);
        uint32 lifetime = r_u16(object + 42);
        w_u16(object + 50, angle + 32);
        uint32 result = r_u32(object + 80) - decay;
        w_u32(object + 68, age + 1);
        w_u32(object + 80, result);
        if (age <= lifetime)
            return result;
    }
    return sub_8004A570(object);
}

/* Original SCUS_942.49 0x8001F668, complete MIPS and pseudocode reviewed */
uint32 sub_8001F668(uint32 object)
{
    FUNCTION_MARKER(0x8001F668, "SCUS_942.49");
    uint32 collision_words[8];
    uint16 normal[3];
    uint32 attempts = 0;
    uint32 touched = 0;
    for (;;)
    {
        uint32 hit = sub_80013484((const sint16 *)psx_addr(object + 4, 6), (const sint16 *)psx_addr(object + 12, 6), 1, collision_words);
        ++attempts;
        if (hit != 1)
            break;
        touched = 1;
        if (attempts >= 4)
        {
            uint32 x = r_s16(object + 4);
            uint32 z = r_s16(object + 8);
            w_u32(object + 20, x << 12);
            uint32 y = r_s16(object + 6);
            w_u32(object + 28, z << 12);
            w_u32(object + 24, y << 12);
        }
        else
        {
            uint32 x = collision_words[0];
            uint32 y = collision_words[1];
            uint32 z = collision_words[2];
            w_u32(object + 20, x);
            w_u32(object + 28, z);
            w_u32(object + 24, y);
        }
        uint32 x = r_u32(object + 20) + 2048;
        uint32 y = r_u32(object + 24) + 2048;
        w_u16(object + 12, (sint32)x >> 12);
        uint32 z = r_u32(object + 28) + 2048;
        w_u16(object + 14, (sint32)y >> 12);
        w_u16(object + 16, (sint32)z >> 12);
        if (attempts >= 4)
        {
            w_u32(object + 32, 0);
            w_u32(object + 36, 0);
            w_u32(object + 40, 0);
            return object + 32;
        }
        memcpy(normal, collision_words + 3, sizeof(normal));
        uint32 projection = sub_80013A90((const uint32 *)psx_addr(object + 32, 12), normal);
        sub_800148DC((uint32 *)psx_addr(object + 32, 12), normal, 0 - projection, 12);
    }
    if (touched)
    {
        w_u16(object + 92, 1);
        sint32 nx = (sint16)normal[0];
        uint32 ny = normal[1];
        sint32 nz = (sint16)normal[2];
        w_u16(object + 84, nx);
        w_u16(object + 86, ny);
        w_u16(object + 88, nz);
        uint32 material = (uint8)collision_words[5];
        w_u8(object + 95, material);
        return material;
    }
    w_u16(object + 92, 0);
    w_u16(object + 84, 0);
    w_u16(object + 86, 0);
    w_u16(object + 88, 0);
    return object + 84;
}

/* Original SCUS_942.49 0x800138A0, complete MIPS and pseudocode reviewed */
uint32 sub_800138A0(const CollisionPolygon *polygon, const uint32 *segment)
{
    FUNCTION_MARKER(0x800138A0, "SCUS_942.49");
    uint32 edge_index = 0;
    sint32 dx = (sint32)segment[3];
    sint32 dy = (sint32)segment[4];
    sint32 dz = (sint32)segment[5];
    sint32 nx = polygon->normal[0];
    sint32 ny = polygon->normal[1];
    sint32 nz = polygon->normal[2];
    uint64 denominator = (sint64)dx * nx;
    denominator += (sint64)dy * ny;
    denominator += (sint64)dz * nz;
    sint32 plane_x = polygon->vertices[edge_index].vx;
    if ((sint64)denominator >= 0)
        return 0xFFFFFFFF;
    sint32 plane_y = polygon->vertices[edge_index].vy;
    sint32 plane_z = polygon->vertices[edge_index].vz;
    sint32 origin_x = (sint32)segment[0];
    sint32 origin_y = (sint32)segment[1];
    sint32 origin_z = (sint32)segment[2];
    sint64 wide = (sint64)plane_x - origin_x;
    if (wide < (-2147483647 - 1) || wide > 2147483647)
        xport_mips_overflow_exception(0x80013920);
    sint32 distance_x = wide;
    wide = (sint64)plane_y - origin_y;
    if (wide < (-2147483647 - 1) || wide > 2147483647)
        xport_mips_overflow_exception(0x80013924);
    sint32 distance_y = wide;
    wide = (sint64)plane_z - origin_z;
    if (wide < (-2147483647 - 1) || wide > 2147483647)
        xport_mips_overflow_exception(0x80013928);
    sint32 distance_z = wide;
    uint64 numerator = (sint64)distance_x * nx;
    numerator += (sint64)distance_y * ny;
    numerator += (sint64)distance_z * nz;
    if ((sint64)numerator > 0)
        return 0xFFFFFFFF;
    /* This ADD executes in the rejection branch delay slot */
    wide = (sint64)origin_x + dx;
    if (wide < (-2147483647 - 1) || wide > 2147483647)
        xport_mips_overflow_exception(0x80013994);
    sint32 end_x = wide;
    if ((sint64)numerator < (sint64)denominator)
        return 0xFFFFFFFF;
    wide = (sint64)origin_y + dy;
    if (wide < (-2147483647 - 1) || wide > 2147483647)
        xport_mips_overflow_exception(0x800139A8);
    sint32 end_y = wide;
    wide = (sint64)origin_z + dz;
    if (wide < (-2147483647 - 1) || wide > 2147483647)
        xport_mips_overflow_exception(0x800139AC);
    sint32 end_z = wide;
    sint32 edges = polygon->vertices[0].pad;
    for (;;)
    {
        sint32 vertex_x = polygon->vertices[edge_index].vx;
        sint32 vertex_y = polygon->vertices[edge_index].vy;
        sint32 vertex_z = polygon->vertices[edge_index].vz;
        wide = (sint64)end_x - vertex_x;
        if (wide < (-2147483647 - 1) || wide > 2147483647)
            xport_mips_overflow_exception(0x800139C0);
        sint32 projected_x = wide;
        wide = (sint64)end_y - vertex_y;
        if (wide < (-2147483647 - 1) || wide > 2147483647)
            xport_mips_overflow_exception(0x800139C4);
        sint32 projected_y = wide;
        xport_gte_write_control(0, projected_x);
        xport_gte_write_control(2, projected_y);
        wide = (sint64)end_z - vertex_z;
        if (wide < (-2147483647 - 1) || wide > 2147483647)
            xport_mips_overflow_exception(0x800139D0);
        sint32 projected_z = wide;
        xport_gte_write_control(4, projected_z);
        wide = (sint64)origin_x - vertex_x;
        if (wide < (-2147483647 - 1) || wide > 2147483647)
            xport_mips_overflow_exception(0x800139D8);
        sint32 relative_x = wide;
        wide = (sint64)origin_y - vertex_y;
        if (wide < (-2147483647 - 1) || wide > 2147483647)
            xport_mips_overflow_exception(0x800139DC);
        sint32 relative_y = wide;
        wide = (sint64)origin_z - vertex_z;
        if (wide < (-2147483647 - 1) || wide > 2147483647)
            xport_mips_overflow_exception(0x800139E0);
        sint32 relative_z = wide;
        xport_gte_write_data(9, relative_x);
        xport_gte_write_data(10, relative_y);
        xport_gte_write_data(11, relative_z);
        xport_gte_execute(0x170000C);
        sint32 edge_nx = polygon->edges[edge_index].vx;
        sint32 edge_ny = polygon->edges[edge_index].vy;
        sint32 edge_nz = polygon->edges[edge_index].vz;
        sint32 mac_x = xport_gte_read_data(25);
        sint32 mac_y = xport_gte_read_data(26);
        sint64 edge_dot = (sint64)mac_x * edge_nx + (sint64)mac_y * edge_ny;
        sint32 mac_z = xport_gte_read_data(27);
        edge_dot += (sint64)mac_z * edge_nz;
        --edges;
        if (edge_dot < 0)
            return 0xFFFFFFFF;
        ++edge_index;
        if (edges <= 0)
        {
            uint64 scaled = numerator << 12;
            uint32 numerator_low = scaled;
            uint32 numerator_high = scaled >> 32;
            uint32 denominator_low = denominator;
            uint32 denominator_high = denominator >> 32;
            return sub_80062664(numerator_low, numerator_high, denominator_low, denominator_high);
        }
    }
}

/* Original SCUS_942.49 0x8001A1C8, complete MIPS and pseudocode reviewed */
uint32 sub_8001A1C8(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001A1C8, "SCUS_942.49");
    uint32 resource = r_u32(vehicle + 4040);
    uint32 old_x = r_s16(vehicle + 3348);
    uint32 world_x = r_u32(vehicle + 1556);
    sint32 coefficient = r_s16(resource + 88);
    uint32 x_motion = (world_x - old_x) * coefficient;
    uint32 old_z = r_s16(vehicle + 3350);
    uint32 position_x = r_u16(vehicle + 1556);
    resource = r_u32(vehicle + 4040);
    w_u16(vehicle + 3352, position_x + x_motion);
    uint32 world_z = r_u32(vehicle + 1564);
    coefficient = r_s16(resource + 88);
    uint32 z_motion = (world_z - old_z) * coefficient;
    position_x = r_u16(vehicle + 1556);
    w_u16(vehicle + 3348, position_x);
    uint32 predicted_x = r_u16(vehicle + 3352);
    uint32 saved_x = r_u16(vehicle + 3348);
    w_u16(vehicle + 3368, predicted_x - saved_x);
    sint32 dx = r_s16(vehicle + 3368);
    uint32 square_x = dx * dx;
    uint32 position_z = r_u16(vehicle + 1564);
    w_u16(vehicle + 3350, position_z);
    uint32 predicted_z = position_z + z_motion;
    w_u16(vehicle + 3354, predicted_z);
    uint32 saved_z = r_u16(vehicle + 3350);
    uint32 z_difference = predicted_z - saved_z;
    sint32 dz = (sint16)z_difference;
    uint32 square_z = dz * dz;
    w_u16(vehicle + 3370, z_difference);
    sint32 distance = sub_8005B124(square_x + square_z);
    if (distance)
    {
        dx = r_s16(vehicle + 3368);
        sint32 normalized_x = dx * 4096 / distance;
        dz = r_s16(vehicle + 3370);
        sint32 normalized_z = dz * 4096 / distance;
        w_u16(vehicle + 3368, normalized_x);
        w_u16(vehicle + 3370, normalized_z);
    }
    else
    {
        w_u16(vehicle + 3368, 0);
        w_u16(vehicle + 3370, 0);
    }
    uint32 height = r_u32(vehicle + 1560);
    uint32 target = r_u16(vehicle + 3386);
    w_u16(vehicle + 3392, distance);
    w_u16(vehicle + 3376, 0);
    w_u16(vehicle + 3378, 0);
    w_u16(vehicle + 3388, target);
    uint32 model = sub_80015F2C(height);
    uint32 old_model = r_u32(vehicle + 3396);
    uint32 node;
    uint32 fallback;
    if (model == old_model)
    {
        uint32 old_node = r_u32(vehicle + 3400);
        position_z = r_u16(vehicle + 3350);
        position_x = r_u16(vehicle + 3348);
        w_u32(vehicle + 3396, model);
        node = sub_800161A4(model, old_node, position_x | (position_z << 16), 999);
        fallback = r_s16(vehicle + 3388);
    }
    else
    {
        w_u32(vehicle + 3396, model);
        uint32 tree = r_u32(model + 36);
        position_z = r_u16(vehicle + 3350);
        position_x = r_u16(vehicle + 3348);
        node = sub_800161A4(model, tree, position_x | (position_z << 16), 999);
        fallback = 0xFFFFFFFF;
    }
    w_u32(vehicle + 3400, node);
    target = sub_80019E68(vehicle, fallback);
    w_u16(vehicle + 3386, target);
    uint32 health = r_u32(vehicle + 4092);
    sint32 maximum_health = r_s32(vehicle + 4096);
    sint32 numerator = health << 12;
    uint32 result;
    if (!maximum_health)
        result = numerator < 0 ? 1 : 0xFFFFFFFF;
    else if (numerator == (-2147483647 - 1) && maximum_health == -1)
        result = 0x80000000;
    else
        result = numerator / maximum_health;
    w_u16(vehicle + 3344, result);
    return result;
}

/* Original SCUS_942.49 0x800294B8, complete MIPS and pseudocode reviewed */
uint32 sub_800294B8(uint32 effect)
{
    FUNCTION_MARKER(0x800294B8, "SCUS_942.49");
    uint32 owner = r_u32(effect + 24);
    if (!sub_800470DC(owner))
        return 0;
    sint32 x = r_s16(owner + 1540);
    sint32 y = r_s16(owner + 1546);
    sint32 z = r_s16(owner + 1552);
    w_u16(effect, x);
    w_u16(effect + 2, y);
    w_u16(effect + 4, z);
    uint32 model = r_u32(owner);
    x = r_s16(model + 28);
    y = r_s16(model + 30);
    z = r_s16(model + 32);
    SVECTOR axis = {0};
    axis.vx = x;
    axis.vy = y;
    axis.vz = z;
    uint32 random = sub_80039FD4();
    uint16 local_z = axis.vz;
    axis.vz = local_z - 8 + (random & 15);
    uint32 axis_address = draft_local_address(&axis, sizeof(axis));
    sub_8005BB84(owner + 1536, axis_address, effect + 8);
    uint32 point = r_u16(effect + 8);
    uint32 translation = r_u16(owner + 1556);
    w_u16(effect + 8, point + translation);
    point = r_u16(effect + 10);
    translation = r_u16(owner + 1560);
    w_u16(effect + 10, point + translation);
    point = r_u16(effect + 12);
    translation = r_u16(owner + 1564);
    w_u16(effect + 12, point + translation);
    x = r_s16(owner + 1540);
    y = r_s16(owner + 1546);
    z = r_s16(owner + 1552);
    axis.vx = x;
    axis.vy = y;
    axis.vz = z;
    uint32 first = r_u32(owner + 2408);
    uint32 second = r_u32(owner + 2296);
    uint32 sum = first + second;
    uint32 velocity[3];
    velocity[0] = (sint32)(sum + (sum >> 31)) >> 1;
    first = r_u32(owner + 2412);
    second = r_u32(owner + 2300);
    sum = first + second;
    velocity[1] = (sint32)(sum + (sum >> 31)) >> 1;
    first = r_u32(owner + 2416);
    second = r_u32(owner + 2304);
    sum = first + second;
    velocity[2] = (sint32)(sum + (sum >> 31)) >> 1;

    uint32 projection = sub_80013A90(velocity, (const uint16 *)&axis.vx);
    sint32 scale = ((sint32)(projection + 2048) >> 12) + 2400;
    sub_80013FB4(velocity, scale, &axis.vx);
    uint32 velocity_x = velocity[0];
    uint32 velocity_y = velocity[1];
    uint32 velocity_z = velocity[2];
    w_u16(effect + 16, velocity_x);
    w_u16(effect + 18, velocity_y);
    w_u16(effect + 20, velocity_z);
    return 1;
}

/* Accumulate the model bounds with optional mesh translations */
uint32 sub_800262D0(uint32 model, uint32 minimum, uint32 maximum)
{
    FUNCTION_MARKER(0x800262D0, "SCUS_942.49");
    uint32 axis;
    uint32 data;
    sint32 count;
    uint32 mesh_index = 0;
    uint32 mesh_offset = 36;
    for (axis = 0; axis < 3; ++axis)
        w_u16(minimum + axis * 2, 9999);
    for (axis = 0; axis < 3; ++axis)
        w_u16(maximum + axis * 2, -9999);
    data = r_u32(model);
    count = r_s32(data);
    if (count <= 0)
        return count;
    do
    {
        uint32 mesh = data + mesh_offset;
        sint32 first_vertex = r_s16(mesh + 4);
        uint32 vertices = r_u32(model + 24);
        sint32 vertex_count = r_s16(mesh + 6);
        uint32 vertex = vertices + ((uint32)first_vertex << 3);
        uint32 vertex_index = 0;
        if (vertex_count > 0)
        {
            do
            {
                sint16 point[3];
                point[0] = r_s16(vertex);
                point[1] = r_s16(vertex + 2);
                point[2] = r_s16(vertex + 4);
                if (r_u8(mesh + 22))
                {
                    sint16 x = r_s16(mesh + 16);
                    sint16 y = r_s16(mesh + 18);
                    sint16 z = r_s16(mesh + 20);
                    point[0] += x;
                    point[1] += y;
                    point[2] += z;
                }
                for (axis = 0; axis < 3; ++axis)
                {
                    uint32 address = minimum + axis * 2;
                    if (point[axis] < r_s16(address))
                        w_u16(address, point[axis]);
                }
                for (axis = 0; axis < 3; ++axis)
                {
                    uint32 address = maximum + axis * 2;
                    if (r_s16(address) < point[axis])
                        w_u16(address, point[axis]);
                }
                vertex_count = r_s16(mesh + 6);
                ++vertex_index;
                vertex += 8;
            } while ((sint32)vertex_index < vertex_count);
        }
        data = r_u32(model);
        count = r_s32(data);
        ++mesh_index;
        mesh_offset += 24;
    } while ((sint32)mesh_index < count);
    return 0;
}

/* Original SCUS_942.49 0x8001BF10, complete MIPS and pseudocode reviewed */
uint32 sub_8001BF10(uint32 object, uint32 max_length)
{
    FUNCTION_MARKER(0x8001BF10, "SCUS_942.49");
    sint32 start = r_s16(object + 3386);
    if (start < 0)
        return 0;
    uint32 count = sub_80016EA8(object + 3716, start, (sint16)max_length);
    w_u8(object + 3394, count);
    count &= 0xFF;
    if (!count)
        return 0;
    uint32 blocked = 1;
    if (count >= 2)
    {
        uint32 next_id = r_u16(object + 3718);
        uint32 points = r_u32(0x80089F00);
        uint32 point_x = r_u16(points + next_id * 28);
        uint32 origin_x = r_u16(object + 3348);
        sint32 delta_x = (sint16)(point_x - origin_x);
        next_id = r_u16(object + 3718);
        uint32 point_y = r_u16(points + next_id * 28 + 2);
        uint32 origin_y = r_u16(object + 3350);
        sint32 delta_y = (sint16)(point_y - origin_y);
        uint32 square_x = delta_x * delta_x;
        uint32 square_y = delta_y * delta_y;
        sint32 distance = sub_8005B124(square_x + square_y);
        sint16 normalized_x;
        sint16 normalized_y;
        if (distance)
        {
            normalized_x = (delta_x * 4096) / distance;
            normalized_y = (delta_y * 4096) / distance;
        }
        else
        {
            normalized_x = 0;
            normalized_y = 0;
        }
        sint16 direction[2];
        direction[0] = delta_x;
        direction[1] = delta_y;
        if (distance >= 8193)
        {
            direction[0] = normalized_x * 2;
            direction[1] = normalized_y * 2;
        }
        uint32 model = r_u32(object + 3396);
        uint32 node = r_u32(object + 3400);
        blocked = sub_800163A0(model, node, object + 3348, direction, 0);
    }
    w_u8(object + 3395, blocked ? 0 : 1);
    uint32 selected = r_u8(object + 3395);
    uint32 next_id = r_u16(object + 3716 + selected * 2);
    w_u16(object + 3390, next_id);
    sub_8001C354(object);
    return 1;
}

/* Original SCUS_942.49 0x80014510, complete MIPS and pseudocode reviewed */
uint32 sub_80014510(const CollisionPolygon *polygon, const uint32 *segment, uint32 mode, uint32 *output)
{
    FUNCTION_MARKER(0x80014510, "SCUS_942.49");
    uint32 fraction = sub_800138A0(polygon, segment);
    if ((sint32)fraction < 0)
        return 0xFFFFFFFF;

    uint32 dx = segment[3];
    uint32 dy = segment[4];
    uint32 dz = segment[5];
    uint32 y = segment[1];
    uint32 z = segment[2];
    uint32 x = segment[0];
    output[1] = (y << 12) + dy * fraction;
    output[0] = (x << 12) + dx * fraction;
    output[2] = (z << 12) + dz * fraction;
    if (mode != 0 && mode < 3)
    {
        uint32 endpoint[3];
        uint32 difference[3];
        uint16 normal[3];
        x = segment[0];
        dx = segment[3];
        y = segment[1];
        z = segment[2];
        dz = segment[5];
        dy = segment[4];
        endpoint[0] = (x + dx) << 12;
        endpoint[2] = (z + dz) << 12;
        endpoint[1] = (y + dy) << 12;
        uint32 hit_x = output[0];
        uint32 hit_y = output[1];
        uint32 hit_z = output[2];
        difference[0] = hit_x - endpoint[0];
        difference[1] = hit_y - endpoint[1];
        difference[2] = hit_z - endpoint[2];
        sub_800146A4((const uint32 *)polygon->normal, normal);
        uint32 correction = sub_80013A90(difference, normal);
        if (mode == 2)
            correction <<= 1;
        sub_800148DC(endpoint, normal, correction + 6144, 12);
        output[0] = endpoint[0];
        output[1] = endpoint[1];
        output[2] = endpoint[2];
    }
    return fraction;
}

/* Apply vehicle damage and trigger destruction */
uint32 sub_800239C0(uint32 vehicle, uint32 attacker, uint32 damage, uint32 impact, uint32 format, ...)
{
    FUNCTION_MARKER(0x800239C0, "SCUS_942.49");
    sint32 health;
    uint32 mode;
    uint32 remaining;
    sint32 maximum;
    if (r_s8(vehicle + 3328) == 1 && sub_80048078(24))
    {
        health = r_s32(vehicle + 4092);
        if ((sint32)damage < health)
            return 1;
    }
    health = r_s32(vehicle + 4092);
    if (health <= 0)
        return 0;
    mode = r_u32(0x800D2F20);
    remaining = (uint32)health - damage;
    if (mode != 2)
    {
        w_u32(vehicle + 4092, remaining);
        if ((sint32)remaining > 0)
        {
            health = r_s32(vehicle + 4092);
            goto surviving;
        }
        if (r_u32(0x800D2F18) == 1)
        {
            uint32 rescue_mode = r_u32(0x800D2F20);
            if (rescue_mode == 1 && r_u32(vehicle + 3920) < 2)
                w_u32(vehicle + 4092, rescue_mode);
        }
    }
    health = r_s32(vehicle + 4092);
    if (health <= 0)
    {
        if (format)
        {
            va_list arguments;
            uint32 player = r_u32(vehicle + 3924);
            va_start(arguments, format);
            player_message_native(player, format, &arguments);
            va_end(arguments);
        }
        sub_80023628(vehicle, impact ? impact : vehicle + 1556);
        return 0;
    }
surviving:
    maximum = r_s32(vehicle + 4096);
    if (maximum < health)
        w_u32(vehicle + 4092, maximum);
    sub_80025F14(vehicle);
    if (attacker)
        sub_8001A5E8(vehicle, attacker, damage);
    return 1;
}

/* Original SCUS_942.49 0x8002E964, complete MIPS and pseudocode reviewed */
uint32 sub_8002E964(uint32 mode, uint32 vehicle, MATRIX *output)
{
    FUNCTION_MARKER(0x8002E964, "SCUS_942.49");
    uint32 target = r_u32(vehicle + 3684);
    uint32 source = vehicle + 1536;
    if (mode == 1)
    {
        for (uint32 row = 0; row < 3; ++row)
            output->m[row][0] = -r_u16(source + row * 6);
        for (uint32 row = 0; row < 3; ++row)
            output->m[row][1] = r_u16(source + row * 6 + 2);
        for (uint32 row = 0; row < 3; ++row)
            output->m[row][2] = -r_u16(source + row * 6 + 4);
        for (uint32 i = 0; i < 3; ++i)
            output->t[i] = r_u32(source + 20 + i * 4);
        if (r_s8(vehicle + 3328) == 1)
        {
            target = sub_8002D3B4(vehicle, output);
            if (r_s8(vehicle + 3328) == 1)
                return target;
        }
    }
    else
    {
        for (uint32 block = 0; block < 2; ++block)
        {
            uint32 words[4];
            for (uint32 i = 0; i < 4; ++i)
                words[i] = r_u32(source + block * 16 + i * 4);
            memcpy((uint8 *)output + block * 16, words, sizeof(words));
        }
        if (r_s8(vehicle + 3328) == 1)
            return target;
    }
    if (!target)
    {
        target = sub_8002D3B4(vehicle, output);
        if (r_s8(target + 3328) == 2)
            return 0;
    }
    return target;
}

uint32 sub_8003DA08(uint32 base)
{
    FUNCTION_MARKER(0x8003DA08, "SCUS_942.49");
    sint32 players = r_s32(0x800D2E88);
    if (players > 0)
    {
        uint32 divisor = players < 2 ? players : 2;
        w_u32(0x80089DD0, 2048 / divisor);
        w_u32(0x80089DBC, 2200 / divisor);
        uint32 configuration = r_u32(0x80089CBC);
        uint32 offset = players == 1 ? 300 : 304;
        sint32 lower = r_s16(configuration + offset);
        sint32 upper = r_s16(configuration + offset + 2);
        w_u32(0x80089DC4, lower);
        w_u32(0x80089DC8, upper);
    }
    else
    {
        uint32 configuration = r_u32(0x80089CBC);
        w_u32(0x80089DD0, 2048);
        sint32 lower = r_s16(configuration + 300);
        sint32 upper = r_s16(configuration + 302);
        w_u32(0x80089DBC, 2200);
        w_u32(0x80089DC4, lower);
        w_u32(0x80089DC8, upper);
    }
    w_u32(0x80089DC0, r_u32(0x80089DC8));
    sub_8003CD8C(base);
    uint32 frame = base;
    for (uint32 index = 0; index < 2; ++index)
    {
        sub_8003D0A8(frame);
        w_u32(frame + 132920, frame + 122680);
        w_u32(frame + 133692, frame + 132924);
        sub_80057C3C(frame + 88, 2048);
        frame += 145288;
    }
    w_u32(0x80089DB0, base);
    w_u32(0x80089DB4, base);
    w_u32(0x80089DB8, 0);
    w_u32(0x80089DCC, 0);
    return 0;
}
