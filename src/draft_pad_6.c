#include "game_draft_support.h"
#include "game_draft_signatures.h"

/* Unverified draft; TODO items require later review */
uint32 vehicle_update_motion(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001F82C, "SCUS_942.49");
    sint32 motion_stage = (sint32)vehicle->vehicle.input.gear;
    if ((uint32)motion_stage - 2 < 4)
    {
        if ((sint32)vehicle->vehicle.travel >= 1228 && motion_stage < 5)
            vehicle->vehicle.input.gear = motion_stage + 1;
        if ((sint32)vehicle->vehicle.travel < 717)
        {
            motion_stage = (sint32)vehicle->vehicle.input.gear;
            if (motion_stage >= 3)
                vehicle->vehicle.input.gear = motion_stage - 1;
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

    vehicle_apply_drive_forces(vehicle);
    vehicle_update_suspension(vehicle);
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

/* Original SCUS_942.49 0x8002A940, complete MIPS and pseudocode reviewed */
uint32 sub_8002A940(const SVECTOR *vertices, const uint32 *colors, uint32 *ordering_table, uint32 **cursor, uint32 semitransparent, uint32 *packet_end, uint32 depth_bias)
{
    FUNCTION_MARKER(0x8002A940, "SCUS_942.49");
    if (packet_end - *cursor <= 11)
        return 0;
    sint32 projection, flags;
    uint32 *packet = *cursor;
    sint32 xy[4];
    sint32 depth = RotTransPers4(vertices, vertices + 1, vertices + 2, vertices + 3, &xy[0], &xy[1], &xy[2], &xy[3], &projection, &flags);
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[2 + 2 * i] = (uint32)xy[i];
    }
    if (depth < 9)
        return 1;
    uint32 delta = depth_bias - depth;
    uint32 negative_mask = (sint32)delta >> 31;
    uint32 bucket_word = 0 - (delta & negative_mask);
    sint32 bucket_limit = (sint32)frame_render.ordering_count;
    if ((sint32)bucket_word >= bucket_limit)
        bucket_word = (uint32)bucket_limit - 1;
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[1 + 2 * i] = colors[i];
    }
    setlen(packet, 8);
    setcode(packet, 0x38);
    uint32 *bucket = ordering_table + bucket_word;
    setSemiTrans(packet, semitransparent);
    AddPrim(bucket, packet);
    packet += 9;
    if (semitransparent)
    {
        SetDrawMode1(packet, 0, match_settings.options.dither, 32);
        AddPrim(bucket, packet);
        packet += 2;
    }
    *cursor = packet;
    return gpu_packet_link((uintptr)packet);
}

/* Original SCUS_942.49 0x800337F4, complete MIPS and pseudocode reviewed */
uint32 vehicle_initialize_weapons(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x800337F4, "SCUS_942.49");
    for (uint32 index = 0; index < 15; ++index)
    {
        uint32 descriptor = 0x8007E130 + index * 20;
        uint32 slot = vehicle + index * 16;
        uint32 ammo = 0xFFFFFFFF;
        if (vehicle->vehicle.role == 1)
        {
            if (index == 3 || index >= 10)
                ammo = r_u8(descriptor + 8);
            else if (cheat_enabled(7))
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
    if (vehicle->vehicle.role == 1)
    {
        uint32 type = vehicle->vehicle.type;
        uint32 ammo = r_u16(0x8008A8B0 + (type << 2));
        w_u16(vehicle + 4360, ammo);
    }
    else
        w_u16(vehicle + 4360, 0xFFFF);
    w_u32(vehicle + 4368, 0);
    uint32 type = vehicle->vehicle.type;
    uint32 callback = r_u32(0x8007E510 + (type << 2));
    w_u16(vehicle + 4364, 0);
    w_u16(vehicle + 4366, 0);
    w_u32(vehicle + 4372, callback);
    type = vehicle->vehicle.type;
    uint32 period = r_u32(0x8008AA98 + (type << 2));
    w_u16(vehicle + 4104, 0);
    w_u16(vehicle + 4106, (period * 30 + 2048) >> 12);
    if (cheat_enabled(8))
    {
        for (uint32 index = 0; index < 24; ++index)
            w_u16(0x8008AA96 - index * 2, 1);
    }
    if (cheat_enabled(9))
    {
        for (uint32 index = 0; index < 16; ++index)
            w_u32(0x8008AAD4 - index * 4, 4096);
    }
    if (cheat_enabled(13))
    {
        uint32 duration = r_u16(0x8008A9B2);
        w_u32(0x8007E33C, 0x8002EAE0);
        w_u16(0x8008A9BE, duration);
    }
    if (cheat_enabled(16))
        w_u16(vehicle + 4168, 99);
    return 99;
}

/* Unverified draft; TODO items require later review */
uint32 billboard_draw_quad(const SVECTOR *vertices, uint32 color, const WORLD_UV *texture, uint32 *ordering_table, uint32 **cursor, uint32 blend, uint32 *end, uint32 depth_bias)
{
    FUNCTION_MARKER(0x8002A72Cu, "SCUS_942.49");
    if (end - *cursor <= 12)
        return 0;
    sint32 projection, flags;
    uint32 *packet = *cursor;
    sint32 xy[4];
    sint32 depth = RotTransPers4(vertices, vertices + 1, vertices + 2, vertices + 3, &xy[0], &xy[1], &xy[2], &xy[3], &projection, &flags);
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[2 + 2 * i] = (uint32)xy[i];
    }
    if (depth < 9)
        return 1u;
    uint32 difference = depth_bias - (uint32)depth;
    uint32 selected = difference & (uint32)((sint32)difference >> 31);
    sint32 bucket_index = (sint32)(0u - selected);
    sint32 limit = (sint32)frame_render.ordering_count;
    if (bucket_index >= limit)
        bucket_index = limit - 1;
    packet[1] = color;
    packet[3] = texture->first | ((uint32)texture->clut << 16);
    packet[5] = texture->second | ((uint32)texture->page << 16);
    packet[7] = (packet[7] & 0xFFFF0000u) | texture->third;
    packet[9] = (packet[9] & 0xFFFF0000u) | texture->fourth;
    setlen(packet, 9);
    setcode(packet, 0x2C);
    if (blend)
    {
        packet[5] &= 0xFF9FFFFFu;
        if (blend != 4)
            packet[5] |= blend << 21;
        setSemiTrans(packet, 1);
    }
    AddPrim(ordering_table + bucket_index, packet);
    *cursor = packet + 10;
    return gpu_packet_link((uintptr)*cursor);
}

/* Unverified draft; TODO items require later review */
void sub_80039CCC(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80039CCCu, "SCUS_942.49");
    if (end - *cursor <= 10)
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
    uint32 *packet = *cursor;
    for (uint32 index = 0; index < 3u; ++index)
    {
        xport_gte_write_data(2u * index, (uint16)vertices[index].vx | ((uint32)(uint16)vertices[index].vy << 16));
        xport_gte_write_data(2u * index + 1u, (uint16)vertices[index].vz);
    }
    xport_gte_execute(0x280030u);
    packet[3] = r_u32(object + 32u);
    packet[5] = r_u32(object + 36u);
    packet[2] = xport_gte_read_data(12u);
    packet[4] = xport_gte_read_data(13u);
    packet[6] = xport_gte_read_data(14u);
    sint32 depth = (sint32)xport_gte_read_data(19u);
    xport_gte_write_data(0u, (uint16)vertices[3].vx | ((uint32)(uint16)vertices[3].vy << 16));
    xport_gte_write_data(1u, (uint16)vertices[3].vz);
    xport_gte_execute(0x180001u);
    packet[7] = (packet[7] & 0xFFFF0000u) | (uint16)r_u16(object + 40u);
    packet[9] = (packet[9] & 0xFFFF0000u) | (uint16)r_u16(object + 42u);
    if (depth > 0)
    {
        packet[8] = xport_gte_read_data(14u);
        depth = (depth >> 2) - 24;
        if (depth < 0)
            depth = 0;
        if (depth < (sint32)frame_render.ordering_count)
        {
            uint32 *bucket = ordering_table + depth;
            packet[1] = r_u32(object + 28u);
            setlen(packet, 9);
            AddPrim(bucket, packet);
            packet += 10;
        }
    }
    sub_8005B978();
    *cursor = packet;
}

/* Unverified draft; TODO items require later review */

/* Unverified draft; TODO items require later review */
uint32 sub_80027E00(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    SVECTOR vertices[3] = {0};
    uint32 matrix_words[8], clip, flags;
    uint32 matrix;
    uint32 index, half_positive;
    sint32 depth, half_negative;
    FUNCTION_MARKER(0x80027E00, "SCUS_942.49");
    if (end - *cursor <= 60)
        return 0;
    sub_8005B8D4();
    matrix = DRAFT_LOCAL_ADDRESS(matrix_words, sizeof(matrix_words));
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
        uint32 *packet = *cursor;
        depth = (sint32)sub_8005C364(vertices, vertices + 1, vertices + 2, packet + 2, packet + 3, packet + 4, &clip, &flags);
        if (depth >= 21 && depth < (sint32)frame_render.ordering_count)
        {
            packet[1] = r_u32(object + 580);
            setlen(packet, 4);
            setcode(packet, 0x20);
            AddPrim(ordering_table + depth, packet);
            *cursor = packet + 5;
        }
    }
    sub_8005B978();
    return 0;
}

/* Original SCUS_942.49 0x8002FFAC, complete MIPS and pseudocode reviewed */
uint32 sub_8002FFAC(uint32 object)
{
    FUNCTION_MARKER(0x8002FFAC, "SCUS_942.49");
    WORLD_HIT collision;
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
    if (world_trace_segment((const sint16 *)psx_addr(object + 36, 6), (const sint16 *)psx_addr(object + 44, 6), 0, &collision) == 1)
    {
        uint32 sector = collision.sector;
        if (sector != 0xFFFFFFFF)
        {
            uint32 damage = r_u32(object + 60) + 2048;
            world_damage_sector((sint32)damage >> 12, sector, object + 44);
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
    return object_request_removal(object);
}

/* Original SCUS_942.49 0x8001F668, complete MIPS and pseudocode reviewed */
uint32 sub_8001F668(uint32 object)
{
    FUNCTION_MARKER(0x8001F668, "SCUS_942.49");
    WORLD_HIT collision;
    uint16 normal[3];
    uint32 attempts = 0;
    uint32 touched = 0;
    for (;;)
    {
        uint32 hit = world_trace_segment((const sint16 *)psx_addr(object + 4, 6), (const sint16 *)psx_addr(object + 12, 6), 1, &collision);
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
            uint32 x = collision.position[0];
            uint32 y = collision.position[1];
            uint32 z = collision.position[2];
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
        memcpy(normal, collision.normal, sizeof(normal));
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
        uint32 material = (uint8)collision.material;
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
uint32 collision_intersection_fraction(const CollisionPolygon *polygon, const uint32 *segment)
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
uint32 vehicle_update_navigation(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001A1C8, "SCUS_942.49");
    uint32 old_x = vehicle->vehicle.location[0];
    uint32 world_x = r_u32(vehicle + 1556);
    sint32 coefficient = vehicle->vehicle.profile->prediction;
    uint32 x_motion = (world_x - old_x) * coefficient;
    uint32 old_z = vehicle->vehicle.location[1];
    uint32 position_x = r_u16(vehicle + 1556);
    vehicle->vehicle.predicted_location[0] = (sint16)(position_x + x_motion);
    uint32 world_z = r_u32(vehicle + 1564);
    coefficient = vehicle->vehicle.profile->prediction;
    uint32 z_motion = (world_z - old_z) * coefficient;
    position_x = r_u16(vehicle + 1556);
    vehicle->vehicle.location[0] = (sint16)(position_x);
    uint32 predicted_x = (uint16)vehicle->vehicle.predicted_location[0];
    uint32 saved_x = (uint16)vehicle->vehicle.location[0];
    vehicle->vehicle.predicted_direction[0] = (sint16)(predicted_x - saved_x);
    sint32 dx = vehicle->vehicle.predicted_direction[0];
    uint32 square_x = dx * dx;
    uint32 position_z = r_u16(vehicle + 1564);
    vehicle->vehicle.location[1] = (sint16)(position_z);
    uint32 predicted_z = position_z + z_motion;
    vehicle->vehicle.predicted_location[1] = (sint16)(predicted_z);
    uint32 saved_z = (uint16)vehicle->vehicle.location[1];
    uint32 z_difference = predicted_z - saved_z;
    sint32 dz = (sint16)z_difference;
    uint32 square_z = dz * dz;
    vehicle->vehicle.predicted_direction[1] = (sint16)(z_difference);
    sint32 distance = sub_8005B124(square_x + square_z);
    if (distance)
    {
        dx = vehicle->vehicle.predicted_direction[0];
        sint32 normalized_x = dx * 4096 / distance;
        dz = vehicle->vehicle.predicted_direction[1];
        sint32 normalized_z = dz * 4096 / distance;
        vehicle->vehicle.predicted_direction[0] = (sint16)(normalized_x);
        vehicle->vehicle.predicted_direction[1] = (sint16)(normalized_z);
    }
    else
    {
        vehicle->vehicle.predicted_direction[0] = (sint16)(0);
        vehicle->vehicle.predicted_direction[1] = (sint16)(0);
    }
    uint32 height = r_u32(vehicle + 1560);
    uint32 target = (uint16)vehicle->vehicle.nearest_point;
    vehicle->vehicle.predicted_speed = (sint16)(distance);
    vehicle->vehicle.route_probe[0] = (sint16)(0);
    vehicle->vehicle.route_probe[1] = (sint16)(0);
    vehicle->vehicle.previous_point = (sint16)(target);
    VEHICLE_STATE *state = &vehicle->vehicle;
    const NAV_LAYER *layer = world_navigation_layer((sint32)height);
    uint32 same_layer = state->layer == layer;
    const NAV_REGION *start = same_layer ? state->region : layer->regions;
    state->layer = layer;
    state->region = world_find_region(layer, start, state->location, NULL, 1);
    uint32 fallback = same_layer ? (uint32)vehicle->vehicle.previous_point : 0xFFFFFFFFu;
    target = vehicle_find_route_point(vehicle, fallback);
    vehicle->vehicle.nearest_point = (sint16)(target);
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
    vehicle->vehicle.health_ratio = (sint16)result;
    return result;
}

/* Original SCUS_942.49 0x800294B8, complete MIPS and pseudocode reviewed */
uint32 sub_800294B8(uint32 effect)
{
    FUNCTION_MARKER(0x800294B8, "SCUS_942.49");
    uint32 owner = r_u32(effect + 24);
    if (!vehicle_is_registered(owner))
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
    uint32 random = match_random();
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
uint32 vehicle_measure_bounds(const VEHICLE_MODEL *model, VEHICLE_BOX *box)
{
    FUNCTION_MARKER(0x800262D0, "SCUS_942.49");
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        box->minimum[axis] = 9999;
        box->maximum[axis] = -9999;
    }
    for (uint32 i = 0; i < model->geometry->group_count; ++i)
    {
        const VEHICLE_GROUP *group = &model->groups[i];
        const VEHICLE_MESH_RANGE *range = &group->ranges[0];
        for (sint32 j = 0; j < range->vertex_count; ++j)
        {
            const SVECTOR *vertex = &model->vertices[range->first_vertex + j];
            sint16 point[3] = {vertex->vx, vertex->vy, vertex->vz};
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                if (group->translated)
                    point[axis] = (sint16)(point[axis] + group->center[axis]);
                if (point[axis] < box->minimum[axis])
                    box->minimum[axis] = point[axis];
                if (box->maximum[axis] < point[axis])
                    box->maximum[axis] = point[axis];
            }
        }
    }
    return 0;
}

/* Original SCUS_942.49 0x8001BF10, complete MIPS and pseudocode reviewed */
uint32 vehicle_route_randomly(GAME_OBJECT *object, uint32 max_length)
{
    FUNCTION_MARKER(0x8001BF10, "SCUS_942.49");
    sint32 start = object->vehicle.nearest_point;
    if (start < 0)
        return 0;
    uint32 count = world_find_random_path(object->vehicle.route, (sint16)start, (sint16)max_length);
    object->vehicle.route_count = (uint8)(count);
    count &= 0xFF;
    if (!count)
        return 0;
    uint32 blocked = 1;
    if (count >= 2)
    {
        uint32 next_id = object->vehicle.route[1];
        const NAV_POINT *points = terrain.navigation.points;
        uint32 point_x = (uint16)points[next_id].x;
        uint32 origin_x = (uint16)object->vehicle.location[0];
        sint32 delta_x = (sint16)(point_x - origin_x);
        next_id = object->vehicle.route[1];
        uint32 point_y = (uint16)points[next_id].z;
        uint32 origin_y = (uint16)object->vehicle.location[1];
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
        const NAV_LAYER *model = object->vehicle.layer;
        const NAV_REGION *node = object->vehicle.region;
        blocked = world_trace_barriers(model, node, object->vehicle.location, direction, NULL) != NULL;
    }
    object->vehicle.route_index = (uint8)(blocked ? 0 : 1);
    uint32 selected = object->vehicle.route_index;
    uint32 next_id = object->vehicle.route[selected];
    object->vehicle.next_point = (sint16)(next_id);
    vehicle_plan_route_speed(object);
    return 1;
}

/* Original SCUS_942.49 0x80014510, complete MIPS and pseudocode reviewed */
uint32 collision_intersect_segment(const CollisionPolygon *polygon, const uint32 *segment, uint32 mode, uint32 *output)
{
    FUNCTION_MARKER(0x80014510, "SCUS_942.49");
    uint32 fraction = collision_intersection_fraction(polygon, segment);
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
uint32 vehicle_apply_damage(GAME_OBJECT *vehicle, uint32 attacker, uint32 damage, uint32 impact, const char *format, ...)
{
    FUNCTION_MARKER(0x800239C0, "SCUS_942.49");
    sint32 health;
    uint32 mode;
    uint32 remaining;
    sint32 maximum;
    if (vehicle->vehicle.role == 1 && cheat_enabled(24))
    {
        health = r_s32(vehicle + 4092);
        if ((sint32)damage < health)
            return 1;
    }
    health = r_s32(vehicle + 4092);
    if (health <= 0)
        return 0;
    mode = match_settings.flow.display_mode;
    remaining = (uint32)health - damage;
    if (mode != 2)
    {
        w_u32(vehicle + 4092, remaining);
        if ((sint32)remaining > 0)
        {
            health = r_s32(vehicle + 4092);
            goto surviving;
        }
        if (match_settings.flow.current_mode == 1)
        {
            uint32 rescue_mode = match_settings.flow.display_mode;
            if (rescue_mode == 1 && vehicle->vehicle.actor < 2)
                w_u32(vehicle + 4092, rescue_mode);
        }
    }
    health = r_s32(vehicle + 4092);
    if (health <= 0)
    {
        if (format)
        {
            va_list arguments;
            uint32 player = vehicle->vehicle.player;
            va_start(arguments, format);
            hud_message_args(player, format, &arguments);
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
        vehicle_record_damage(vehicle, attacker, damage);
    return 1;
}

/* Original SCUS_942.49 0x8002E964, complete MIPS and pseudocode reviewed */
GAME_OBJECT *vehicle_aim_weapon(uint32 mode, GAME_OBJECT *vehicle, MATRIX *output)
{
    FUNCTION_MARKER(0x8002E964, "SCUS_942.49");
    GAME_OBJECT *target = vehicle->vehicle.target;
    uint32 source = vehicle + 1536;
    if (mode == 1)
    {
        for (uint32 row = 0; row < 3; ++row)
        {
            output->m[row][0] = -r_u16(source + row * 6);
        }
        for (uint32 row = 0; row < 3; ++row)
        {
            output->m[row][1] = r_u16(source + row * 6 + 2);
        }
        for (uint32 row = 0; row < 3; ++row)
        {
            output->m[row][2] = -r_u16(source + row * 6 + 4);
        }
        for (uint32 i = 0; i < 3; ++i)
        {
            output->t[i] = r_u32(source + 20 + i * 4);
        }
        if (vehicle->vehicle.role == 1)
        {
            target = vehicle_choose_target(vehicle, output);
            if (vehicle->vehicle.role == 1)
                return target;
        }
    }
    else
    {
        for (uint32 block = 0; block < 2; ++block)
        {
            uint32 words[4];
            for (uint32 i = 0; i < 4; ++i)
            {
                words[i] = r_u32(source + block * 16 + i * 4);
            }
            memcpy((uint8 *)output + block * 16, words, sizeof(words));
        }
        if (vehicle->vehicle.role == 1)
            return target;
    }
    if (!target)
    {
        target = vehicle_choose_target(vehicle, output);
        if (target && target->vehicle.role == 2)
            return NULL;
    }
    return target;
}
