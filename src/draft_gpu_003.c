#include "game_draft_signatures.h"
#include "psx_spu.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_80089CFC DRAFT_U32(0x80089CFCu)
#define dword_80089760 DRAFT_U32(0x80089760u)
#define dword_80089764 DRAFT_U32(0x80089764u)
#define dword_80081E38 DRAFT_U32(0x80081E38u)
#define word_80089D1C DRAFT_U16(0x80089D1Cu)
#define dword_80080E38 DRAFT_U32(0x80080E38u)
#define dword_8008263C DRAFT_U32(0x8008263Cu)
#define dword_80089D24 DRAFT_U32(0x80089D24u)
#define dword_80089E04 DRAFT_U32(0x80089E04u)
#define off_800883B0 DRAFT_U32(0x800883B0u)
#define off_800883B4 DRAFT_U32(0x800883B4u)
#define off_800883B8 DRAFT_U32(0x800883B8u)
#define off_800883CC DRAFT_U32(0x800883CCu)
#define off_800883D0 DRAFT_U32(0x800883D0u)
#define off_800883D4 DRAFT_U32(0x800883D4u)

/* Unverified decompiler-derived draft */
uint32 billboard_draw_sprite(uint32 position, uint32 width, uint32 height, uint32 color, const WORLD_UV *texture, uint32 *ordering_table, uint32 **cursor, uint32 blend, uint32 *end)
{
    FUNCTION_MARKER(0x8002A190u, "SCUS_942.49");
    if (end - *cursor <= 12)
        return 0u;
    sub_8005B8D4();
    MATRIX matrix = {0};
    SVECTOR vertices[4] = {{0}};
    uint32 projection_flags;
    sint32 projection_parameter, projection_status;
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
    uint32 flags_address = DRAFT_LOCAL_ADDRESS(&projection_flags, sizeof(projection_flags));
    sub_8005C3C4(position, matrix_address + 20u, flags_address);
    uint32 negative_width = 0u - width;
    uint32 negative_height = 0u - height;
    sint16 left = (sint16)((sint32)(negative_width + (negative_width >> 31)) >> 1);
    sint16 right = (sint16)((sint32)(width + (width >> 31)) >> 1);
    sint16 top = (sint16)((sint32)(negative_height + (negative_height >> 31)) >> 1);
    sint16 bottom = (sint16)((sint32)(height + (height >> 31)) >> 1);
    vertices[0].vx = left;
    vertices[0].vy = top;
    vertices[1].vx = right;
    vertices[1].vy = top;
    vertices[2].vx = left;
    vertices[2].vy = bottom;
    vertices[3].vx = right;
    vertices[3].vy = bottom;
    matrix.m[0][0] = 4096;
    matrix.m[1][1] = 4096;
    matrix.m[2][2] = 4096;
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 *packet = *cursor;
    sint32 xy[4];
    sint32 depth = RotTransPers4(vertices, vertices + 1, vertices + 2, vertices + 3, &xy[0], &xy[1], &xy[2], &xy[3], &projection_parameter, &projection_status);
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[2 + 2 * i] = (uint32)xy[i];
    }
    uint32 result = 96u;
    if (depth >= 9)
    {
        sint32 bucket_index = depth > 96 ? depth - 96 : 0;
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
        result = gpu_packet_link((uintptr)*cursor);
    }
    sub_8005B978();
    return result;
}

/* Unverified decompiler-derived draft */
uint32 pause_init_packets(FRAME_PACKETS *packets)
{
    FUNCTION_MARKER(0x8003AFA8, "SCUS_942.49");
    PAUSE_PACKETS *pause = &packets->pause;
    pause->environment = packets->overlay;
    const WORLD_TEXTURE *texture = &terrain.textures[0];
    SPRT *sprite = &pause->title;
    setSprt(sprite);
    setShadeTex(sprite, 1);
    setSemiTrans(sprite, 0);
    setWH(sprite, texture->right - texture->left + 1, texture->bottom - texture->top + 1);
    setUV0(sprite, texture->left, texture->top);
    sprite->p[0].attr = texture->clut;
    SetDrawMode1(&pause->mode, 0, match_settings.options.dither, texture->page);
    for (uint32 index = 0; index < 2; ++index)
    {
        POLY_G4 *quad = &pause->gradient[index];
        setPolyG4(quad);
        setSemiTrans(quad, 0);
        setRGB0(quad, 8, 8, index ? 255 : 8);
        setRGB1(quad, 8, 8, index ? 255 : 8);
        setRGB2(quad, 8, 8, index ? 8 : 255);
        setRGB3(quad, 8, 8, index ? 8 : 255);
    }
    for (uint32 index = 0; index < 3; ++index)
    {
        TILE *tile = &pause->borders[index];
        setTile(tile);
        setSemiTrans(tile, 0);
        setRGB0(tile, 128, 128, 128);
        if (index < 2)
            tile->w = 1;
        else
            setWH(tile, sprite->w - 2, 1);
    }
    for (uint32 index = 0; index < 2; ++index)
    {
        POLY_G4 *quad = &pause->volume[index];
        setPolyG4(quad);
        setSemiTrans(quad, 0);
        setRGB0(quad, 0, 128, 255);
        setRGB1(quad, 0, 255, 0);
        setRGB2(quad, 0, 64, 127);
        setRGB3(quad, 0, 127, 0);
    }
    return 0;
}

/* Original SCUS_942.49 0x8001B9A4, complete MIPS and pseudocode reviewed */
uint32 vehicle_trigger_route_action(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001B9A4, "SCUS_942.49");
    VEHICLE_STATE *state = &vehicle->vehicle;
    if (state->nearest_point != state->previous_point)
    {
        state->jump_triggered = 0;
        state->turbo_triggered = 0;
    }
    if (state->nearest_point < 0)
        return 0x80090000;
    const NAV_POINT *node = &terrain.navigation.points[state->nearest_point];
    if (node->kind != 3 || state->turbo_triggered)
    {
        if (node->kind != 5)
            return 5;
        if (state->jump_triggered)
            return state->jump_triggered;
        if (node->threshold >= state->point_distance)
        {
            state->input.command = COMMAND_JUMP;
            state->jump_triggered = 1;
        }
        return 1;
    }
    if (node->threshold < state->point_distance)
        return 1;
    if (!node->link_count)
        return 0;
    for (sint32 edge = node->link_count - 1; edge >= 0; --edge)
    {
        const NAV_POINT *neighbor = &terrain.navigation.points[node->links[edge].target];
        if (neighbor->kind != 4)
            continue;
        sint32 dx = (sint16)(neighbor->x - node->x);
        uint32 squared_x = dx * dx;
        sint32 dz = (sint16)(neighbor->z - node->z);
        uint32 squared_z = dz * dz;
        sint32 length = sub_8005B124(squared_x + squared_z);
        sint16 direction_x;
        sint16 direction_z;
        if (length)
        {
            sint32 normalized_x = dx * 4096 / length;
            sint32 normalized_z = dz * 4096 / length;
            direction_x = normalized_x;
            direction_z = normalized_z;
        }
        else
        {
            direction_x = 0;
            direction_z = 0;
        }
        sint32 forward_x = (sint16)r_u16(vehicle + 1540);
        uint32 dot_x = forward_x * direction_x;
        sint32 forward_z = (sint16)r_u16(vehicle + 1552);
        uint32 dot_z = forward_z * direction_z;
        sint32 dot = (sint32)(dot_x + dot_z) / 4096;
        if (dot < -4096)
            dot = -4096;
        else if (dot > 4096)
            dot = 4096;
        sint32 angle;
        if (dot < 0)
            angle = navigation_angles[-dot] + 2048;
        else
            angle = 2048 - navigation_angles[dot];
        if (angle >= 684)
            return 30;
        vehicle->vehicle.turbo_time = 30;
        vehicle->vehicle.turbo_triggered = 1;
        return 1;
    }
    return 4;
}

/* Original SCUS_942.49 0x8003138C, complete MIPS and pseudocode reviewed */
uint32 sub_8003138C(uint32 object)
{
    FUNCTION_MARKER(0x8003138C, "SCUS_942.49");
    uint32 previous = object + 32;
    uint32 current = object + 40;
    sint32 x = r_s16(current);
    sint32 y = r_s16(current + 2);
    sint32 z = r_s16(current + 4);
    w_u16(previous, x);
    w_u16(previous + 2, y);
    w_u16(previous + 4, z);
    sub_800140C8((sint16 *)psx_addr(current, 6), 136, (const sint16 *)psx_addr(object + 48, 6), (const sint16 *)psx_addr(current, 6));
    sint32 old_x = r_s16(previous);
    x = r_s16(current);
    sint32 midpoint_x = (old_x + x) / 2;
    sint32 old_y = r_s16(previous + 2);
    y = r_s16(current + 2);
    sint32 midpoint_y = (old_y + y) / 2;
    sint32 old_z = r_s16(previous + 4);
    z = r_s16(current + 4);
    sint32 midpoint_z = (old_z + z) / 2;
    w_u16(object - 20, midpoint_x);
    w_u16(object - 18, midpoint_y);
    w_u16(object - 16, midpoint_z);
    x = r_s16(current);
    y = r_s16(current + 2);
    old_x = r_s16(previous);
    z = r_s16(current + 4);
    old_z = r_s16(previous + 4);
    old_y = r_s16(previous + 2);
    uint32 delta[3];
    delta[0] = x - old_x;
    delta[2] = z - old_z;
    delta[1] = y - old_y;
    sint32 distance = sub_80013D64(delta);
    uint32 velocity_y = r_u16(object + 50);
    uint32 gravity = r_u16(0x80089D08);
    w_u32(object - 24, distance / 2);
    w_u16(object + 50, velocity_y + gravity);
    WORLD_HIT collision;
    uint32 hit = world_trace_segment((const sint16 *)psx_addr(previous, 6), (const sint16 *)psx_addr(current, 6), 0, &collision);
    if (hit == 1)
    {
        /* Retain both reads in each aligned LWL/LWR pair */
        r_u32(0x80089760);
        uint32 xy = r_u32(0x80089760);
        r_u32(0x80089764);
        uint32 zp = r_u32(0x80089764);
        SVECTOR axis;
        axis.vx = xy;
        axis.vy = xy >> 16;
        axis.vz = zp;
        axis.pad = zp >> 16;
        uint32 axis_address = draft_local_address(&axis, sizeof(axis));
        if (collision.sector != 0xFFFFFFFF)
        {
            uint32 material = r_u16(object + 46);
            world_damage_sector(material, collision.sector, current);
        }
        sint32 kind = terrain.materials[collision.material].kind;
        sub_800274E0(current, 0, 128, 8, 1, 800, kind, axis_address, 0xFFFFFFFF);
        return object_request_removal(object);
    }
    SVECTOR direction = {0};
    VectorNormalSS((SVECTOR *)psx_addr(object + 48, sizeof(SVECTOR)), &direction);
    x = r_s16(current);
    y = r_s16(current + 2);
    z = r_s16(current + 4);
    w_u32(object + 20, x);
    w_u32(object + 24, y);
    w_u32(object + 28, z);
    w_u16(object + 4, direction.vx);
    w_u16(object + 10, direction.vy);
    w_u16(object + 16, direction.vz);
    w_u16(object + 6, 0);
    w_u16(object, direction.vz);
    w_u16(object + 12, -direction.vx);
    sub_800150FC((MATRIX *)psx_addr(object, 18), 2, 0);
    if (r_u16(object + 62) >= 2)
    {
        uint32 frame = r_u16(object + 60);
        uint16 next_frame = frame + 1;
        w_u16(object + 60, next_frame);
        sint32 frame_count = terrain.effect_animations[3].count;
        if (next_frame >= frame_count)
            w_u16(object + 60, 0);
        w_u16(object + 62, 0);
    }
    uint32 age = r_u16(object + 62) + 1;
    w_u16(object + 62, age);
    return age;
}

/* Original SCUS_942.49 0x80029ED8, complete MIPS and pseudocode reviewed */
uint32 pickup_draw_mesh(const PICKUP_MESH *mesh, uint32 *ordering, uint32 **cursor, uint32 *limit)
{
    FUNCTION_MARKER(0x80029ED8, "SCUS_942.49");
    uint32 face_count = mesh->face_count;
    uint32 *packet = *cursor;
    if (limit - packet <= (sint32)(face_count * 13))
        return 0;
    sint32 remaining = mesh->vertex_count;
    const PICKUP_FACE *primitive = mesh->faces;
    const SVECTOR *vertex = mesh->vertices;
    uint32 projected[36];
    uint32 output = 0;
    while (remaining > 0)
    {
        uint32 words[6];
        memcpy(words, vertex, sizeof(words));
        for (uint32 reg = 0; reg < 6; ++reg)
        {
            xport_gte_write_data(reg, words[reg]);
        }
        xport_gte_execute(0x4A280030);
        for (uint32 index = 0; index < 3; ++index)
        {
            projected[output++] = xport_gte_read_data(12 + index);
        }
        remaining -= 3;
        vertex += 3;
    }
    if (!mesh->face_count)
        return 1;
    uint32 face = 0;
    do
    {
        uint32 index0 = primitive->indices[0];
        uint32 index1 = primitive->indices[1];
        uint32 index2 = primitive->indices[2];
        uint32 opcode = primitive->color >> 24;
        uint32 two_sided = primitive->other_colors[1] >> 24;
        uint32 first = projected[index0];
        uint32 second = projected[index1];
        uint32 third = projected[index2];
        xport_gte_write_data(12, first);
        xport_gte_write_data(13, second);
        xport_gte_write_data(14, third);
        if (opcode != 0x30 && opcode != 0x38)
            return 0;
        packet[2] = first;
        xport_gte_execute(0x4B400006);
        sint32 area = xport_gte_read_data(24);
        if (!two_sided && area <= 0)
        {
            ++primitive;
            ++face;
            continue;
        }
        uint32 words = opcode == 0x38 ? 8 : 6;
        if (opcode == 0x38)
        {
            uint32 fourth = projected[primitive->indices[3]];
            xport_gte_write_data(12, fourth);
            packet[8] = fourth;
        }
        packet[4] = second;
        packet[6] = third;
        for (uint32 index = 0; index < words / 2; ++index)
        {
            packet[1 + index * 2] = index ? primitive->other_colors[index - 1] : primitive->color;
        }
        setlen(packet, words);
        AddPrim(ordering, packet);
        packet += words + 1;
        *cursor = packet;
        ++primitive;
        ++face;
    } while (face < mesh->face_count);
    return 1;
}

/* Unverified decompiler-derived draft */
uint32 menu_configure_tournament(void)
{
    FUNCTION_MARKER(0x800525E4, "SCUS_942.49");
    MENU_PAGE *player = &menu_pages[PAGE_PLAYER_1];
    MENU_PAGE *tournament = &menu_pages[PAGE_TOURNAMENT];
    MENU_PAGE *ally = &menu_pages[PAGE_ALLY];
    MENU_PAGE *start = &menu_pages[PAGE_START];
    menu_controller = 0;
    if (!sub_80052874())
        menu_settings.tournament.allies = 0;
    if (!sub_80052978())
        menu_settings.tournament.shared_lives = 0;

    uint32 selected = 0;
    for (uint32 index = 0; index < player->count; ++index)
    {
        MENU_PAGE *target = player->items[index].target;
        if (menu_vehicle_category(target) || target == start)
        {
            selected = index;
            break;
        }
    }
    for (uint32 index = 0; index < tournament->count; ++index)
    {
        MENU_ITEM *row = &tournament->items[index];
        if (menu_vehicle_category(row->target) || row->target == start)
        {
            if ((sint32)menu_settings.tournament.allies > 0)
                row->target = ally;
            else
            {
                row->target = menu_settings.tournament.password_entered ? player->items[selected].target : player;
                row->target->parent = tournament;
            }
        }
    }
    for (uint32 index = 0; index < ally->count; ++index)
    {
        MENU_ITEM *row = &ally->items[index];
        if ((menu_vehicle_category(row->target) || row->target == start) && (sint32)menu_settings.tournament.allies > 0)
        {
            row->target = menu_settings.tournament.password_entered ? player->items[selected].target : player;
            row->target->parent = ally;
        }
    }
    return 0;
}

/* Unverified decompiler-derived draft */
/* Original SCUS_942.49 0x8002D3B4, complete MIPS and pseudocode reviewed */
GAME_OBJECT *vehicle_choose_target(GAME_OBJECT *object, const MATRIX *matrix)
{
    FUNCTION_MARKER(0x8002D3B4, "SCUS_942.49");
    sint16 origin[3];
    origin[0] = object->position[0];
    origin[1] = object->position[1];
    origin[2] = object->position[2];
    GAME_OBJECT *selected = NULL;
    uint32 best = 0x80000000;
    for (sint32 index = 0; index < (sint32)match_settings.registry.count; ++index)
    {
        GAME_OBJECT *candidate = match_settings.registry.vehicles[index];
        if (candidate == object)
            continue;
        if (object->vehicle.role == 1)
        {
            sint32 status = candidate->vehicle.role;
            if (status == 0)
                continue;
            if (status == 1 && !match_settings.game_type)
                continue;
        }
        sint16 point[3];
        point[0] = candidate->position[0];
        point[1] = candidate->position[1];
        point[2] = candidate->position[2];
        uint32 distance = sub_80015764(point[0] - origin[0], point[1] - origin[1], point[2] - origin[2]);
        sint32 direction[3];
        direction[0] = matrix->m[0][2];
        direction[1] = matrix->m[1][2];
        direction[2] = matrix->m[2][2];
        sint32 displacement[3];
        displacement[0] = point[0] - (uint32)matrix->t[0];
        displacement[1] = point[1] - (uint32)matrix->t[1];
        displacement[2] = point[2] - (uint32)matrix->t[2];
        uint32 difference = 1 - distance;
        uint32 mask = (sint32)difference >> 31;
        uint32 magnitude = 1 - (difference & mask);
        sint16 normalized[4];
        VectorNormalS((VECTOR *)displacement, (SVECTOR *)normalized);
        uint32 product_x = direction[0] * normalized[0];
        uint32 product_z = direction[2] * normalized[2];
        uint32 dot = product_x + product_z;
        uint32 scaled = (sint32)((dot << 4) + 2048) >> 12;
        uint32 score;
        if ((sint32)dot < 0)
        {
            uint32 sum = scaled + magnitude;
            uint32 sign = (sint32)sum >> 31;
            score = ((sum ^ sign) - sign) + 0x80000000;
        }
        else
            score = scaled - magnitude;
        if ((sint32)score >= (sint32)best)
        {
            best = score;
            selected = candidate;
        }
    }
    return selected;
}

/* Original SCUS_942.49 0x8002ADAC, complete MIPS and pseudocode reviewed */
uint32 sub_8002ADAC(const SVECTOR *vertices, uint32 color, uint32 *ordering_table, uint32 **cursor, uint32 blend, uint32 *packet_end, uint32 depth_bias)
{
    FUNCTION_MARKER(0x8002ADAC, "SCUS_942.49");
    if (packet_end - *cursor <= 8)
        return 0;
    sint32 projection, flags;
    uint32 *packet = *cursor;
    sint32 xy[4];
    sint32 depth = RotTransPers4(vertices, vertices + 1, vertices + 2, vertices + 3, &xy[0], &xy[1], &xy[2], &xy[3], &projection, &flags);
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[2 + i] = (uint32)xy[i];
    }
    if (depth < 9)
        return 1;
    uint32 delta = depth_bias - depth;
    uint32 negative_mask = (sint32)delta >> 31;
    uint32 bucket_word = 0 - (delta & negative_mask);
    sint32 bucket_limit = (sint32)frame_render.ordering_count;
    if ((sint32)bucket_word >= bucket_limit)
        bucket_word = (uint32)bucket_limit - 1;
    packet[1] = color;
    setlen(packet, 5);
    setcode(packet, 0x28);
    uint32 *bucket = ordering_table + bucket_word;
    setSemiTrans(packet, blend);
    AddPrim(bucket, packet);
    packet += 6;
    if (blend)
    {
        SetDrawMode1(packet, 0, match_settings.options.dither, blend == 4 ? 0 : (blend & 3) << 5);
        AddPrim(bucket, packet);
        packet += 2;
    }
    *cursor = packet;
    return gpu_packet_link((uintptr)packet);
}

/* Original SCUS_942.49 0x80029088, complete MIPS and pseudocode reviewed */
uint32 sub_80029088(uint32 object)
{
    FUNCTION_MARKER(0x80029088, "SCUS_942.49");
    WORLD_HIT collision;
    sint32 displacement[3];
    sint32 x = r_s16(object + 12);
    sint32 y = r_s16(object + 14);
    sint32 z = r_s16(object + 16);
    w_u16(object + 4, x);
    w_u16(object + 6, y);
    w_u16(object + 8, z);
    sub_800140C8((sint16 *)psx_addr(object + 12, 6), 136, (const sint16 *)psx_addr(object + 20, 6), (const sint16 *)psx_addr(object + 12, 6));
    sint32 old_x = r_s16(object + 4);
    x = r_s16(object + 12);
    sint32 midpoint_x = (old_x + x) / 2;
    sint32 old_y = r_s16(object + 6);
    y = r_s16(object + 14);
    sint32 midpoint_y = (old_y + y) / 2;
    sint32 old_z = r_s16(object + 8);
    z = r_s16(object + 16);
    sint32 midpoint_z = (old_z + z) / 2;
    w_u16(object - 20, midpoint_x);
    w_u16(object - 18, midpoint_y);
    w_u16(object - 16, midpoint_z);
    x = r_s16(object + 12);
    y = r_s16(object + 14);
    old_x = r_s16(object + 4);
    z = r_s16(object + 16);
    old_z = r_s16(object + 8);
    old_y = r_s16(object + 6);
    displacement[0] = x - old_x;
    displacement[2] = z - old_z;
    displacement[1] = y - old_y;
    sint32 length = sub_80013D64((const uint32 *)displacement);
    sint32 radius = r_u16(object + 46);
    sint32 half_length = length / 2;
    w_u32(object - 24, half_length > radius ? half_length : radius);
    if (world_trace_segment((const sint16 *)psx_addr(object + 4, 6), (const sint16 *)psx_addr(object + 12, 6), 0, &collision) == 1)
    {
        uint32 sector = collision.sector;
        if (sector != 0xFFFFFFFF)
        {
            uint32 damage = r_u16(object + 18);
            world_damage_sector(damage, sector, object + 12);
        }
        return object_request_removal(object);
    }
    uint32 lifetime = r_u16(object + 10);
    uint32 age = r_u32(object + 28);
    if ((lifetime >> 1) < age && (match_random() & 63) == 1)
    {
        sint16 smoke[4];
        uint32 smoke_address = DRAFT_LOCAL_ADDRESS(smoke, sizeof(smoke));
        x = r_s16(object + 12);
        y = r_s16(object + 14);
        z = r_s16(object + 16);
        smoke[0] = (sint16)x;
        smoke[1] = (sint16)(y - 80);
        smoke[2] = (sint16)z;
        sub_800276AC(smoke_address, 2, 128, 0, 0, 0xFFFFFFFE);
    }
    uint32 phase_time = r_u16(object + 34);
    uint32 phase_duration = r_u16(object + 36);
    if (phase_time >= phase_duration)
    {
        uint32 phase = r_u16(object + 32);
        if (phase != 2)
            w_u16(object + 32, phase - 1);
        w_u16(object + 34, 0);
    }
    age = r_u32(object + 28);
    phase_time = r_u16(object + 34);
    uint32 angle = r_u16(object + 40);
    w_u16(object + 34, phase_time + 1);
    uint32 second_angle = r_u16(object + 42);
    w_u16(object + 40, angle + 8);
    lifetime = r_u16(object + 10);
    w_u32(object + 28, age + 1);
    uint32 result = second_angle + 8;
    w_u16(object + 42, result);
    if (lifetime < age)
        return object_request_removal(object);
    return result;
}

/* Original SCUS_942.49 0x800317D0, complete MIPS and pseudocode reviewed */
uint32 sub_800317D0(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x800317D0, "SCUS_942.49");
    if (r_u16(object + 110))
    {
        if (r_u8(object + 321) == 1)
            sub_8002DF70(object);
        uint32 age = r_u32(object + 148) + 1;
        uint16 remaining = r_u16(object + 110) - 1;
        w_u16(object + 110, remaining);
        w_u32(object + 148, age);
        return remaining ? age : object_request_removal(object);
    }
    uint32 radius = r_u16(object + 104);
    uint32 moved = sub_80026F98(object, object, radius, radius);
    sint32 x = r_s16(object + 8);
    sint32 y = r_s16(object + 10);
    sint32 z = r_s16(object + 12);
    w_u32(object + 136, x);
    w_u32(object + 140, y);
    w_u32(object + 144, z);
    if (!moved)
        return sub_8002DEA4(object);
    uint32 forward[3];
    forward[0] = r_s16(object + 120);
    forward[2] = r_s16(object + 132);
    forward[1] = 0;
    SVECTOR steering = {0};
    SVECTOR horizontal = {0};

    VectorNormalSS((SVECTOR *)psx_addr(object + 16, sizeof(SVECTOR)), &steering);
    VectorNormalS((VECTOR *)forward, &horizontal);
    uint32 adjustment[3];

    sub_80013FB4(adjustment, 768, &horizontal.vx);
    steering.vx += adjustment[0];
    steering.vz += adjustment[2];
    steering.vy += adjustment[1];
    VectorNormalSS(&steering, &steering);
    uint32 velocity[3];

    uint32 speed = r_u16(object + 112);
    sub_80013FB4(velocity, speed, &steering.vx);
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
    if (r_u8(object + 321))
        sub_8002DF70(object);
    uint32 age = r_u32(object + 148) + 1;
    uint32 lifetime = r_u32(object + 152);
    w_u32(object + 148, age);
    if (lifetime < age)
    {
        object->projectile_hit.material = 0;
        return sub_8002DEA4(object);
    }
    return age;
}

/* Unverified decompiler-derived draft */
uint32 sub_80038F24(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80038F24u, "SCUS_942.49");
    if (end - *cursor <= 10)
        return 0u;
    SVECTOR direction = {0};
    SVECTOR vertices[4] = {{0}};
    direction.vx = view->m[0][0];
    direction.vz = view->m[0][2];
    VectorNormalSS(&direction, &direction);
    sint32 width = r_s16(object + 8u) / 32;
    sint32 offset_x = (direction.vx * width) >> 12;
    sint32 offset_z = (direction.vz * width) >> 12;
    vertices[0].vx = vertices[2].vx = (sint16)(r_u16(object) - offset_x);
    vertices[1].vx = vertices[3].vx = (sint16)(r_u16(object) + offset_x);
    sint32 height = r_s16(object + 10u) / 16;
    vertices[0].vy = vertices[1].vy = (sint16)(r_u16(object + 2u) - height);
    vertices[2].vy = vertices[3].vy = (sint16)r_u16(object + 2u);
    vertices[0].vz = vertices[2].vz = (sint16)(r_u16(object + 4u) - offset_z);
    vertices[1].vz = vertices[3].vz = (sint16)(r_u16(object + 4u) + offset_z);
    uint32 *packet = *cursor;
    for (uint32 index = 0; index < 3u; ++index)
    {
        draft_gte_write_data(2u * index, (uint16)vertices[index].vx | ((uint32)(uint16)vertices[index].vy << 16));
        draft_gte_write_data(2u * index + 1u, (uint16)vertices[index].vz);
    }
    draft_gte_command(0x280030u);
    packet[3] = r_u32(object + 20u);
    packet[5] = r_u32(object + 24u);
    packet[2] = draft_gte_read_data(12u);
    packet[4] = draft_gte_read_data(13u);
    packet[6] = draft_gte_read_data(14u);
    sint32 depth = (sint32)draft_gte_read_data(19u);
    draft_gte_write_data(0u, (uint16)vertices[3].vx | ((uint32)(uint16)vertices[3].vy << 16));
    draft_gte_write_data(1u, (uint16)vertices[3].vz);
    draft_gte_command(0x180001u);
    packet[7] = (packet[7] & 0xFFFF0000u) | (uint16)r_u16(object + 28u);
    uint32 result = r_u16(object + 30u);
    packet[9] = (packet[9] & 0xFFFF0000u) | (uint16)result;
    if (depth > 0)
    {
        packet[8] = draft_gte_read_data(14u);
        sint32 bucket_index = (depth >> 2) - 24;
        if (bucket_index < 0)
            bucket_index = 0;
        result = bucket_index < (sint32)frame_render.ordering_count;
        if (result != 0u)
        {
            uint32 color = r_u32(object + 16u);
            setlen(packet, 9u);
            uint32 *bucket = ordering_table + bucket_index;
            packet[1] = color;
            setcode(packet, 44u);
            AddPrim(bucket, packet);
            result = packet[0];
            packet += 10;
        }
    }
    *cursor = packet;
    return result;
}

/* Original SCUS_942.49 0x8002F36C, complete MIPS and pseudocode reviewed */
uint32 sub_8002F36C(uint32 object)
{
    FUNCTION_MARKER(0x8002F36C, "SCUS_942.49");
    uint32 radius = r_u16(0x80089D1C);
    SVECTOR origin = {0};
    origin.vx = r_s16(object - 20);
    origin.vy = r_s16(object - 18);
    origin.vz = r_s16(object - 16);
    for (uint32 ring = 0; ring < 8; ++ring)
    {
        uint32 table = 0x80081E38 + ring * 2048;
        sint32 horizontal_sine = -r_s16(table);
        sint32 horizontal_cosine = r_s32(table) >> 16;
        sint32 angle = 1024;
        for (uint32 sample = 0; sample < 5; ++sample)
        {
            angle -= 409;
            uint32 absolute_angle = angle < 0 ? -angle : angle;
            sint32 cosine = r_s16(0x80081E3A + absolute_angle * 4);
            uint32 product = radius * cosine;
            sint32 scale = (sint32)(product + 2048) >> 12;
            uint32 point = 0x8008A550 + ring * 40 + sample * 8;
            product = (uint32)scale * horizontal_cosine;
            sint32 offset = (sint32)(product + 2048) >> 12;
            w_u16(point, (uint16)origin.vx + offset);
            sint32 vertical_sine = r_s16(0x80081E38 + absolute_angle * 4);
            if (angle >= 0)
                vertical_sine = -vertical_sine;
            product = (uint32)scale * vertical_sine;
            offset = (sint32)(product + 2048) >> 12;
            w_u16(point + 2, origin.vy - offset);
            product = (uint32)scale * horizontal_sine;
            offset = (sint32)(product + 2048) >> 12;
            w_u16(point + 4, (uint16)origin.vz + offset);
        }
    }
    WORLD_HIT collision;
    for (uint32 ring = 0; ring < 8; ++ring)
    {
        for (uint32 sample = 0; sample < 5; ++sample)
        {
            uint32 point = 0x8008A550 + ring * 40 + sample * 8;
            if (world_trace_segment((const sint16 *)&origin.vx, (const sint16 *)psx_addr(point, 6), 0, &collision) == 1 && collision.sector != 0xFFFFFFFF)
            {
                uint32 material = r_u16(0x80089D74);
                world_damage_sector(material, collision.sector, 0x8008A550 + sample * 40);
            }
        }
    }
    return 0;
}

/* Unverified decompiler-derived draft */
void skid_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x8003858Cu, "SCUS_942.49");
    uint32 *packet = *cursor;
    if (end - packet <= 13)
        return;
    const SKID_MARK *mark = &object->skid;
    uint32 words[8];
    _Static_assert(sizeof(mark->vertices) == sizeof(words), "skid GTE input");
    memcpy(words, mark->vertices, sizeof(words));
    for (uint32 index = 0; index < 6u; ++index)
    {
        xport_gte_write_data(index, words[index]);
    }
    setlen(packet, 12u);
    setcode(packet, 60u);
    xport_gte_execute(0x280030u);
    uint32 resource_index = mark->surface;
    if ((uint32)resource_index >= terrain.material_count)
        draft_unimplemented("Invalid surface material");
    sint32 texture_index = terrain.materials[resource_index].trail_texture;
    sint32 slot = terrain.first_effect + texture_index;
    if ((uint32)slot >= terrain.texture_count)
        draft_unimplemented("Invalid terrain effect texture");
    const WORLD_TEXTURE *texture = &terrain.textures[slot];
    packet[3] = texture->left | ((uint32)texture->top << 8) | ((uint32)texture->clut << 16);
    packet[6] = texture->right | ((uint32)texture->top << 8) | ((uint32)texture->page << 16);
    packet[9] = (packet[9] & 0xFFFF0000u) | texture->left | ((uint32)texture->bottom << 8);
    packet[12] = (packet[12] & 0xFFFF0000u) | texture->right | ((uint32)texture->bottom << 8);
    for (uint32 vertex = 0; vertex < 4; ++vertex)
    {
        uint32 shade = mark->shade[vertex / 2];
        uint32 *color = &packet[1 + 3 * vertex];
        *color = (*color & 0xFF000000u) | (shade * 0x010101u);
    }
    packet[2] = xport_gte_read_data(12u);
    packet[5] = xport_gte_read_data(13u);
    packet[8] = xport_gte_read_data(14u);
    uint32 near_depth = xport_gte_read_data(17u);
    uint32 far_depth = xport_gte_read_data(19u);
    xport_gte_write_data(0u, words[6]);
    xport_gte_write_data(1u, words[7]);
    xport_gte_execute(0x180001u);
    sint32 nearest = near_depth < far_depth ? near_depth : far_depth;
    sint32 depth = (nearest - 64) >> 2;
    if (depth <= 0)
        return;
    sint32 limit = (sint32)frame_render.ordering_count;
    if (depth >= limit)
        depth = limit - 1;
    packet[11] = xport_gte_read_data(14u);
    AddPrim(ordering_table + depth, packet);
    *cursor = packet + 13;
}

/* Unverified decompiler-derived draft */
uint32 sub_80030AFC(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    uint32 matrix_words[8];
    SVECTOR vertices[4] = {{-70, 0, -400, 0}, {70, 0, -400, 0}, {-70, 0, 0, 0}, {70, 0, 0, 0}};
    uint32 result, matrix;
    sint16 width, height;
    uint8 frame;
    FUNCTION_MARKER(0x80030AFC, "SCUS_942.49");
    if (r_u8(object + 321) == 1)
        sub_8002E2D4(object, ordering_table, cursor, end);
    result = r_u16(object + 110);
    if (result != 0)
        return result;
    const EFFECT_ANIMATION *sprite = &terrain.effect_sprites[0];
    width = sprite->width;
    height = sprite->height;
    const WORLD_UV *billboard_texture = sprite->frames[0];
    billboard_draw_sprite(object + 8, width, height, 0x80808080, billboard_texture, ordering_table, cursor, 1, end);
    sub_8005B8D4();
    matrix = DRAFT_LOCAL_ADDRESS(matrix_words, sizeof(matrix_words));
    sub_8005B614(view, object + 116, matrix);
    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    frame = r_u8(object + 329);
    const WORLD_UV *texture = terrain.effect_animations[3].frames[frame];
    billboard_draw_quad(vertices, 0x808080, texture, ordering_table, cursor, 1, end, 64);
    vertices[3].vx = 0;
    vertices[2].vx = 0;
    vertices[1].vx = 0;
    vertices[0].vx = 0;
    vertices[2].vy = 70;
    vertices[0].vy = 70;
    vertices[3].vy = -70;
    vertices[1].vy = -70;
    billboard_draw_quad(vertices, 0x808080, texture, ordering_table, cursor, 1, end, 0);
    sub_8005B978();
    result = r_u8(object + 335);
    if (result != 0)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

/* Unverified decompiler-derived draft */
/* Original SCUS_942.49 0x8002E6CC, complete MIPS and pseudocode reviewed */
uint32 sub_8002E6CC(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x8002E6CC, "SCUS_942.49");
    uint32 kind = r_u8(object + 326);
    SVECTOR corners[4] = {0};
    corners[0].vx = -r_u8(0x8008A9E0 + kind) / 2;
    corners[2].vx = -r_u8(0x8008A808 + kind) / 2;
    corners[1].vx = r_u8(0x8008A9E0 + kind) / 2;
    corners[3].vx = r_u8(0x8008A808 + kind) / 2;
    sint32 back = -r_u16(0x8008A9F8 + kind * 2) / 2;
    corners[1].vz = back;
    corners[0].vz = back;
    uint32 front = r_u16(0x8008A9F8 + kind * 2) / 2;
    corners[3].vz = front;
    corners[2].vz = front;
    SVECTOR transformed[4] = {0};
    uint32 corners_address = draft_local_address(corners, sizeof(corners));
    uint32 transformed_address = draft_local_address(transformed, sizeof(transformed));
    sub_8005B8D4();
    for (uint32 vertex = 0; vertex < 4; ++vertex)
    {
        sub_8005BB84(object + 116, corners_address + vertex * 8, transformed_address + vertex * 8);
        sint32 rotated_y = transformed[vertex].vy;
        sint32 rotated_x = transformed[vertex].vx;
        sint32 rotated_z = transformed[vertex].vz;
        sint32 position_x = r_s16(object + 8);
        sint32 position_z = r_s16(object + 12);
        sint16 z = rotated_z + position_z;
        sint32 position_y = r_s16(object + 10);
        sint16 x = rotated_x + position_x;
        sint16 y = rotated_y + position_y;
        transformed[vertex].vx = x;
        transformed[vertex].vz = z;
        transformed[vertex].vy = y;
        transformed[vertex].vy = sub_80013420(x, y, z);
    }
    sub_8005B978();
    return sub_8002ADAC(transformed, 0x101010, ordering_table, cursor, 4, end, 96);
}

/* Unverified decompiler-derived draft */
uint32 sub_8004B1AC(GAME_OBJECT *vehicle, GAME_OBJECT *source)
{
    FUNCTION_MARKER(0x8004B1AC, "SCUS_942.49");
    GAME_OBJECT *owner = r_u32(source + 48);
    if (owner == vehicle || !effect_record_hit(source, vehicle))
        return 0;

    sint32 vehicle_y = vehicle->position[1];
    sint32 vehicle_z = vehicle->position[2];
    sint32 vehicle_x = vehicle->position[0];
    sint32 source_x = source->position[0];
    sint32 source_y = source->position[1];
    sint32 source_z = source->position[2];
    VECTOR difference = {0};
    difference.vx = source_x - vehicle_x;
    difference.vy = source_y - vehicle_y;
    difference.vz = source_z - vehicle_z;
    uint32 distance = sub_80013D64((const uint32 *)&difference.vx);
    uint32 delta = 1 - distance;
    uint32 negative = (sint32)delta >> 31;
    uint32 denominator = 1 - (delta & negative);
    uint32 magnitude;
    if (cheat_enabled(12))
        magnitude = (7936 / (sint32)denominator + 256) << 2;
    else
        magnitude = 7936 / (sint32)denominator + 256;
    if (vehicle->vehicle.role != 1 && owner->vehicle.role == 2)
        magnitude -= magnitude / 4;

    SVECTOR normal;
    sint16 perpendicular[3];
    uint32 forward_force[3];
    uint32 side_force[3];

    VectorNormalS(&difference, &normal);
    sub_80013F78(forward_force, magnitude, &normal.vx);
    perpendicular[0] = -normal.vz;
    perpendicular[2] = normal.vx;
    perpendicular[1] = normal.vy;
    sub_80013F78(side_force, magnitude / 4, perpendicular);
    forward_force[0] += side_force[0];
    forward_force[2] += side_force[2];
    forward_force[1] += side_force[1];
    sub_80033D4C(vehicle, forward_force);
    return 1;
}

/* Original SCUS_942.49 0x800274E0, complete MIPS and pseudocode reviewed */
uint32 sub_800274E0(uint32 position, uint32 kind, uint32 scale, uint32 color, uint32 count, uint32 size, uint32 material, uint32 axis, uint32 sound)
{
    FUNCTION_MARKER(0x800274E0, "SCUS_942.49");
    const uint16 *point = (const uint16 *)psx_addr(position, 6);
    EFFECT_DESCRIPTOR descriptor = {0};
    uint32 descriptor_address = draft_local_address(&descriptor, sizeof(descriptor));
    descriptor.kind = 6;
    descriptor.flags = 0;
    descriptor.scale = scale;
    descriptor.x = point[0];
    descriptor.y = point[1];
    uint32 initial_z = point[2];
    descriptor.lifetime = 20;
    descriptor.material = 3;
    uint32 triple = (scale << 1) + scale;
    sint32 height = (sint32)(triple + (triple >> 31)) >> 1;
    descriptor.height = height;
    descriptor.sound = color;
    descriptor.radius = scale;
    descriptor.appearance = 1;
    descriptor.z = initial_z;
    uint32 angle = 0;
    uint32 radius = 0;
    uint32 negative_table = 0x80081E38;
    uint32 positive_table = negative_table;
    for (sint32 index = 0; index < (sint32)count; ++index)
    {
        object_create(6, (const uint32[]){descriptor_address});
        uint32 sign = (sint32)angle >> 31;
        uint32 magnitude = (angle ^ sign) - sign;
        sint32 x_basis = r_s16(0x80081E3A + (magnitude << 2));
        uint32 x_product = x_basis * radius;
        uint32 base_x = point[0];
        sint32 offset_x = (sint32)(x_product + 2048) >> 12;
        descriptor.x = base_x + offset_x;
        sint32 base_z = (sint16)point[2];
        sint32 z_basis;
        if ((sint32)angle < 0)
            z_basis = r_s16(negative_table);
        else
            z_basis = -r_s16(positive_table);
        uint32 z_product = z_basis * radius;
        sint32 offset_z = (sint32)(z_product + 2048) >> 12;
        uint32 relocated_z = base_z;
        relocated_z += offset_z;
        descriptor.z = relocated_z;
        negative_table -= 4096;
        positive_table += 4096;
        angle += 1024;
        radius += 200;
    }
    sint16 final_position[3];
    sint32 x = (sint16)point[0];
    sint32 y = (sint16)point[1];
    sint32 z = (sint16)point[2];
    final_position[0] = x;
    final_position[1] = y;
    final_position[2] = z;
    uint32 final_address = draft_local_address(final_position, sizeof(final_position));
    return object_create(4, (const uint32[]){kind, final_address, axis, size, material, sound, 12});
}

/* Apply static or sliding friction along the contact plane */
uint32 sub_800203D8(uint32 particle, uint32 normal, uint32 impulse, uint32 static_friction, uint32 sliding_friction)
{
    FUNCTION_MARKER(0x800203D8, "SCUS_942.49");
    VECTOR velocity = {0};
    VECTOR force = {0};
    SVECTOR tangent = {0};
    sub_800155A4((const uint32 *)psx_addr(particle + 32, 12), (const uint16 *)psx_addr(normal, 6), (uint32 *)&velocity.vx);
    sub_800155A4((const uint32 *)psx_addr(particle + 44, 12), (const uint16 *)psx_addr(normal, 6), (uint32 *)&force.vx);
    uint32 speed = sub_80013D08((const uint32 *)&velocity.vx);
    w_u32(particle + 96, speed);
    if (velocity.vx || velocity.vy || velocity.vz)
    {
        sint32 inverse_mass = r_s32(particle + 104);
        sub_8001498C((uint32 *)&velocity.vx, (const uint32 *)&force.vx, inverse_mass, 18);
        sint32 next_speed = sub_80013D08((const uint32 *)&velocity.vx);
        uint32 friction_impulse = sliding_friction * impulse;
        sint32 mass_scale = r_s32(particle + 104);
        sint32 signed_impulse = friction_impulse;
        sint32 threshold = sub_80015684(signed_impulse, mass_scale, 18);
        if (threshold >= next_speed)
        {
            uint32 mass = r_u32(particle + 108);
            sint32 scale = 0 - mass;
            return sub_8001498C((uint32 *)psx_addr(particle + 44, 12), (const uint32 *)&velocity.vx, scale, 12);
        }
        sub_800146A4((const uint32 *)&velocity.vx, (uint16 *)&tangent.vx);
        sint32 scale = 0 - friction_impulse;
        return sub_800148DC((uint32 *)psx_addr(particle + 44, 12), (const uint16 *)&tangent.vx, scale, 12);
    }
    sint32 force_length = sub_80013D08((const uint32 *)&force.vx);
    sint32 static_limit = static_friction * impulse;
    if (static_limit >= force_length)
    {
        uint32 x = r_u32(particle + 44);
        uint32 y = r_u32(particle + 48);
        uint32 z = r_u32(particle + 52);
        uint32 result = force.vz;
        w_u32(particle + 44, x - force.vx);
        w_u32(particle + 48, y - force.vy);
        w_u32(particle + 52, z - result);
        return result;
    }
    uint32 friction_impulse = (0 - sliding_friction) * impulse;
    sub_800146A4((const uint32 *)&force.vx, (uint16 *)&tangent.vx);
    sint32 scale = friction_impulse;
    return sub_800148DC((uint32 *)psx_addr(particle + 44, 12), (const uint16 *)&tangent.vx, scale, 12);
}

/* Unverified decompiler-derived draft */
uint32 match_draw_status(void)
{
    FUNCTION_MARKER(0x80046694, "SCUS_942.49");
    if (serial_get_role() && match_settings.remote_players && match_settings.link_error)
    {
        static const char *const time_error[] = {"GAME OUT OF", "TIME SYNC -", "INVALIDATING"};
        static const char *const random_error[] = {"GAME OUT OF", "RANDOM SYNC -", "INVALIDATING"};
        const char *const *lines = match_settings.link_error == 1 ? time_error : random_error;
        hud_draw_status_lines(&title_font, lines, 3);
        FRAME_PACKETS *draw = frame_render.draw;
        AddPrim(draw->ordering, &draw->menu.overlay[0]);
        AddPrim(draw->ordering, &draw->menu.overlay[1]);
        AddPrim(draw->ordering, &draw->menu.overlay_mode);
        return draw->ordering[0];
    }
    uint32 selection = match_settings.game_type;
    if (!selection)
        return match_draw_tournament_status();
    if (selection == 1)
        return match_draw_battle_results();
    return 1;
}
