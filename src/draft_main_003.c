#include "game_draft_signatures.h"

/* Unverified drafts, pending guest buffers and original ABI integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_80089CFC DRAFT_U32(0x80089CFCu)
#define dword_80087DB8 DRAFT_U32(0x80087DB8u)
#define dword_80087DF8 DRAFT_U32(0x80087DF8u)
#define dword_80087DEC DRAFT_U32(0x80087DECu)
#define dword_80087E24 DRAFT_U32(0x80087E24u)
#define dword_80087E28 DRAFT_U32(0x80087E28u)
#define dword_80087DAC DRAFT_U32(0x80087DACu)
#define dword_80087DB4 DRAFT_U32(0x80087DB4u)
#define dword_80087E04 DRAFT_U32(0x80087E04u)
#define dword_80087DE0 DRAFT_U32(0x80087DE0u)
#define dword_80087DCC DRAFT_U32(0x80087DCCu)
#define dword_80087DD0 DRAFT_U32(0x80087DD0u)

/* Original SCUS_942.49 0x8001A954, complete MIPS and pseudocode reviewed */
void vehicle_rank_targets(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001A954, "SCUS_942.49");
    sint32 forward_x = (sint16)r_u16(vehicle + 1540);
    VEHICLE_STATE *state = &vehicle->vehicle;
    state->nearest = NULL;
    state->selected = NULL;
    uint32 result = match_settings.registry.count;
    sint32 forward_z = (sint16)r_u16(vehicle + 1552);
    for (uint32 index = result - 1; (sint32)index >= 0; --index)
    {
        GAME_OBJECT *other = match_settings.registry.vehicles[index];
        if (other == vehicle)
            continue;
        const NAV_LAYER *model = vehicle->vehicle.layer;
        const NAV_LAYER *other_model = other->vehicle.layer;
        if (model != other_model)
            continue;
        sint32 mode = vehicle->vehicle.role;
        if (mode == 2)
        {
            sint32 other_mode = other->vehicle.role;
            if (other_mode == mode)
            {
                result = other->vehicle.health_ratio < 1229;
                if (result)
                    continue;
            }
        }
        result = r_u32(other + 64);
        if (result)
            continue;
        mode = vehicle->vehicle.role;
        if (mode == 0)
        {
            result = (uint8)other->vehicle.role < 2;
            if (result)
                continue;
        }
        sint32 other_x = other->vehicle.location[0];
        sint32 own_x = vehicle->vehicle.location[0];
        sint32 dx = other_x - own_x;
        sint32 other_z = other->vehicle.location[1];
        sint32 own_z = vehicle->vehicle.location[1];
        sint32 dz = other_z - own_z;
        sint32 metric = sub_80015724(dx, dz);
        sint32 range = vehicle->vehicle.profile->sight_range;
        result = metric < range;
        if (!result)
            continue;
        sint16 direction[2];
        direction[0] = dx;
        direction[1] = dz;
        model = vehicle->vehicle.layer;
        const NAV_REGION *node = vehicle->vehicle.region;
        result = world_trace_barriers(model, node, vehicle->vehicle.location, direction, NULL) != NULL;
        if (result)
            continue;
        uint32 square_x = direction[0] * direction[0];
        uint32 square_z = direction[1] * direction[1];
        sint32 distance = sub_8005B124(square_x + square_z);
        if (distance)
        {
            sint32 normalized_x = direction[0] * 4096 / distance;
            sint32 normalized_z = direction[1] * 4096 / distance;
            direction[0] = normalized_x;
            direction[1] = normalized_z;
        }
        else
        {
            direction[0] = 0;
            direction[1] = 0;
        }
        uint32 dot_word = forward_x * direction[0];
        dot_word += forward_z * direction[1];
        sint32 dot = (sint32)dot_word / 4096;
        dot = dot < -4096 ? -4096 : dot > 4096 ? 4096 : dot;
        uint32 cross_word = forward_x * direction[1];
        cross_word -= forward_z * direction[0];
        if ((sint32)cross_word < 0)
            cross_word += 4095;
        sint32 magnitude = dot < 0 ? -dot : dot;
        sint32 table_angle = navigation_angles[magnitude];
        sint32 angle;
        if ((sint32)cross_word < 0)
            angle = dot < 0 ? table_angle + 2048 : 2048 - table_angle;
        else
            angle = dot < 0 ? -table_angle - 2048 : table_angle - 2048;
        if (index >= state->capacity)
            draft_unimplemented("Vehicle target index outside allocated table");
        TARGET_RECORD *record = &state->records[index];
        GAME_OBJECT *current_target = vehicle->vehicle.target;
        GAME_OBJECT *current_other = match_settings.registry.vehicles[index];
        sint32 target_angle = 0;
        if (current_target == current_other)
        {
            state->selected = record;
            sint32 target_x = (sint16)(0 - r_u16(other + 1540));
            sint32 target_z = (sint16)(0 - r_u16(other + 1552));
            dot_word = direction[0] * target_x;
            dot_word += direction[1] * target_z;
            dot = (sint32)dot_word / 4096;
            dot = dot < -4096 ? -4096 : dot > 4096 ? 4096 : dot;
            cross_word = direction[0] * target_z;
            cross_word -= direction[1] * target_x;
            if ((sint32)cross_word < 0)
                cross_word += 4095;
            magnitude = dot < 0 ? -dot : dot;
            table_angle = navigation_angles[magnitude];
            if ((sint32)cross_word < 0)
                target_angle = dot < 0 ? table_angle + 2048 : 2048 - table_angle;
            else
                target_angle = dot < 0 ? -table_angle - 2048 : table_angle - 2048;
        }
        record->vehicle = match_settings.registry.vehicles[index];
        record->distance = (sint16)distance;
        record->angle = (sint16)angle;
        record->target_angle = (sint16)target_angle;
        TARGET_RECORD **link = &state->nearest;
        while (*link && (*link)->distance < record->distance)
        {
            link = &(*link)->next;
        }
        record->next = *link;
        *link = record;
    }
}

/* Unverified decompiler-derived draft */
uint32 world_trace_segment(const sint16 *start, const sint16 *end, uint32 mode, WORLD_HIT *output)
{
    FUNCTION_MARKER(0x80013484, "SCUS_942.49");
    uint32 segment[6];
    uint32 candidate[3];
    uint32 point[3];
    uint16 normal[3];
    uint32 material;
    uint32 sector;
    const CollisionPolygon *polygon = NULL;
    uint32 found = 0;
    uint32 nearest = 0xFFFFFFFF;
    sint32 x = (sint16)start[0];
    sint32 y = (sint16)start[1];
    sint32 z = (sint16)start[2];
    segment[0] = (uint32)x;
    segment[1] = (uint32)y;
    segment[2] = (uint32)z;
    sint32 end_x = (sint16)end[0];
    sint32 end_y = (sint16)end[1];
    x = (sint16)start[0];
    sint32 end_z = (sint16)end[2];
    z = (sint16)start[2];
    y = (sint16)start[1];
    segment[3] = (uint32)(end_x - x);
    segment[4] = (uint32)(end_y - y);
    segment[5] = (uint32)(end_z - z);
    sint32 end_cell_x = ((sint16)(uint16)end[0] >> 10) + 32;
    sint32 end_cell_z = ((sint16)(uint16)end[2] >> 10) + 32;
    sint32 start_cell_x = ((sint16)(uint16)start[0] >> 10) + 32;
    sint32 start_cell_z = ((sint16)(uint16)start[2] >> 10) + 32;
    sint32 step_x = end_cell_x < start_cell_x ? -1 : 1;
    sint32 step_z = end_cell_z < start_cell_z ? -1 : 1;
    sint32 stop_x = end_cell_x + step_x;
    sint32 stop_z = end_cell_z + step_z;
    sint32 cell_x = start_cell_x;
    if (cell_x != stop_x)
    {
        do
        {
            sint32 cell_z = start_cell_z;
            if (cell_z != stop_z)
            {
                do
                {
                    if ((uint32)cell_x < 64 && cell_z >= 0 && cell_z < 64)
                    {
                        const WORLD_CELL *cell = terrain.grid[cell_z][cell_x];
                        if (!cell)
                            goto empty_cell;
                        for (uint32 index = 0; index < cell->collision_count; ++index)
                        {
                            const CollisionPolygon *face = cell->collisions[index];
                            if (!face->edges[0].pad)
                                continue;
                            uint32 fraction = collision_intersect_segment(face, segment, mode, candidate);
                            if ((sint32)fraction >= 0 && fraction < nearest)
                            {
                                nearest = fraction;
                                point[0] = candidate[0];
                                point[1] = candidate[1];
                                point[2] = candidate[2];
                                polygon = face;
                                sub_800146A4((const uint32 *)face->normal, normal);
                                material = (uint32)face->vertices[1].pad;
                                sector = (uint32)face->vertices[2].pad;
                                found = 1;
                            }
                        }
                        goto advance_cell;
                    }
                empty_cell:
                    if (cell_x == stop_x - step_x && cell_z == stop_z - step_z && !found)
                        goto fallback;
                advance_cell:
                    cell_z += step_z;
                } while (cell_z != stop_z);
            }
            cell_x += step_x;
        } while (cell_x != stop_x);
    }
    if (!found)
    {
        if (segment[1] + segment[4] + 0x4000 > 0x8000)
            goto fallback;
        return 0;
    }
    goto publish;
fallback:
    point[0] = segment[0] << 12;
    point[2] = segment[2] << 12;
    point[1] = segment[1] << 12;
    {
        normal[0] = 0;
        normal[1] = 0;
        normal[2] = 0;
        material = terrain.material_count - 1;
        sector = 0xFFFFFFFF;
    }
    /* no polygon exists for a synthetic boundary hit */
publish:
    memcpy(output->position, point, sizeof(point));
    memcpy(output->normal, normal, sizeof(normal));
    output->material = material;
    output->sector = sector;
    output->face = polygon;
    return 1;
}

#undef v52
#undef v53

/* Unverified decompiler-derived draft */
uint32 hud_draw_radar(GAME_OBJECT *player, GAME_OBJECT *target, PLAYER_HUD *hud, uint32 *ordering_table)
{
    FUNCTION_MARKER(0x80042250, "SCUS_942.49");
    SVECTOR forward;
    SVECTOR side;
    SVECTOR origin;
    sint16 forward_x = r_s16(player + 1540);
    sint16 forward_z = r_s16(player + 1552);
    sint32 count;
    uint32 team;
    uint32 index;
    /* producer bounds keep the horizontal squared norm below signed overflow */
    forward.vx = forward_x;
    forward.vy = 0;
    forward.vz = forward_z;
    forward.pad = 0;
    VectorNormalSS(&forward, &forward);
    side.vx = forward.vz;
    side.vy = 0;
    side.vz = -forward.vx;
    origin.vx = player->position[0];
    origin.vy = player->position[1];
    origin.vz = player->position[2];
    count = (sint32)match_settings.registry.count;
    team = player->vehicle.layer->id;
    if (count <= 0)
        return team;
    index = 0;
    do
    {
        GAME_OBJECT *object = match_settings.registry.vehicles[index];
        TILE *dot;
        const uint8 *palette;
        uint32 forward_sum;
        uint32 side_sum;
        sint32 facing;
        sint32 x, y;
        sint32 squared;
        sint32 radius;
        if (object == player)
            goto next_object;
        if (object->vehicle.layer->id != team)
        {
            uint32 clock = match_get_iteration();
            sint32 current_count = (sint32)match_settings.registry.count;
            uint32 step;
            if (current_count)
                step = 8 / current_count;
            else
                step = 0xFFFFFFFF;
            if (((clock + index * step) >> 3) & 1)
                goto next_object;
        }
        dx = object->position[0];
        dy = object->position[1];
        dz = object->position[2];
        dx -= origin.vx;
        dy -= origin.vy;
        dz -= origin.vz;
        forward_sum = (uint32)forward.vx * dx;
        forward_sum += (uint32)forward.vy * dy;
        forward_sum += (uint32)forward.vz * dz;
        side_sum = (uint32)side.vx * dx;
        side_sum += (uint32)side.vy * dy;
        side_sum += (uint32)side.vz * dz;
        facing = -((sint32)(forward_sum + 2048) >> 12);
        x = sub_80015684((sint32)(side_sum + 2048) >> 12, 8, 12);
        y = sub_80015684(facing, 8, 12);
        squared = x * x + y * y;
        if (squared >= 485)
        {
            radius = SquareRoot0(squared);
            x = 22 * x / radius;
            y = 22 * y / radius;
        }
        dot = &hud->radar[index];
        setSemiTrans(dot, object != target);
        palette = object->vehicle.profile->radar;
        setRGB0(dot, palette[0], palette[1], palette[2]);
        setXY0(dot, x + 33, y + 48);
        AddPrim(ordering_table, dot);
    next_object:
        count = (sint32)match_settings.registry.count;
        ++index;
    } while ((sint32)index < count);
    return 0;
}

/* Unverified decompiler-derived draft */
/* Rounded low-word product used by the original ring vertices */
static sint16 ring_coordinate(sint32 value, sint32 scale)
{
    uint32 product = (uint32)value * (uint32)scale;
    return (sint32)(product + 2048) >> 12;
}

uint32 sub_800284D0(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view_matrix)
{
    SVECTOR vertices[4] = {0};
    uint32 colors[4], matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sint32 outer, inner;
    uint32 index, result = 0;
    FUNCTION_MARKER(0x800284D0, "SCUS_942.49");
    r_s16(object - 20);
    r_s16(object - 18);
    r_s16(object - 16);
    outer = r_s16(object + 130);
    inner = (sint32)((uint32)r_s16(object + 142) * (uint32)outer + 2048) >> 12;
    for (index = 0; index < 4; ++index)
    {
        colors[index] = r_u32(object + 0x10c);
    }
    sub_8005B8D4();
    sub_8005B614(view_matrix, object + 0x114, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    vertices[0].vx = ring_coordinate(r_s16(object), outer);
    vertices[0].vy = 0;
    vertices[0].vz = ring_coordinate(r_s16(object + 2), outer);
    vertices[2].vx = ring_coordinate(r_s16(object), inner);
    vertices[2].vy = -r_u16(object + 0x8c);
    vertices[2].vz = ring_coordinate(r_s16(object + 2), inner);
    for (index = 1; index <= 32; ++index)
    {
        uint32 point = object + (index & 31) * 4;
        const WORLD_UV *texture = object->contacts.ring_texture;
        vertices[1].vx = ring_coordinate(r_s16(point), outer);
        vertices[1].vy = 0;
        vertices[1].vz = ring_coordinate(r_s16(point + 2), outer);
        vertices[3].vx = ring_coordinate(r_s16(point), inner);
        vertices[3].vy = -r_u16(object + 0x8c);
        vertices[3].vz = ring_coordinate(r_s16(point + 2), inner);
        if (texture)
        {
            result = billboard_draw_quad(vertices, colors[0], texture, ordering_table, cursor, 1, end, 200);
        }
        else
            result = sub_8002A940(vertices, colors, ordering_table, cursor, 1, end, 200);
        vertices[0].vx = vertices[1].vx;
        vertices[0].vy = vertices[1].vy;
        vertices[0].vz = vertices[1].vz;
        vertices[2].vx = vertices[3].vx;
        vertices[2].vy = vertices[3].vy;
        vertices[2].vz = vertices[3].vz;
    }
    sub_8005B978();
    return result;
}

/* Original SCUS_942.49 0x8001E8FC, complete MIPS and pseudocode reviewed */
uint32 vehicle_build_box(VEHICLE_BOX *box)
{
    FUNCTION_MARKER(0x8001E8FC, "SCUS_942.49");
    static const uint8 winding[6][4] = {
        {0, 7, 6, 1}, {2, 5, 4, 3}, {3, 4, 7, 0},
        {1, 6, 5, 2}, {5, 6, 7, 4}, {3, 0, 1, 2}
    };
    const sint16 *lo = box->minimum, *hi = box->maximum;
    box->corners[0] = (SVECTOR){lo[0], hi[1], hi[2]};
    box->corners[1] = (SVECTOR){hi[0], hi[1], hi[2]};
    box->corners[2] = (SVECTOR){hi[0], hi[1], lo[2]};
    box->corners[3] = (SVECTOR){lo[0], hi[1], lo[2]};
    box->corners[7] = (SVECTOR){lo[0], lo[1], hi[2]};
    box->corners[6] = (SVECTOR){hi[0], lo[1], hi[2]};
    box->corners[5] = (SVECTOR){hi[0], lo[1], lo[2]};
    box->corners[4] = (SVECTOR){lo[0], lo[1], lo[2]};
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        box->extent[axis] = (sint16)(hi[axis] - lo[axis]);
    }
    for (uint32 i = 0; i < 6; ++i)
    {
        CollisionPolygon *face = &box->faces[i];
        for (uint32 j = 0; j < 4; ++j)
        {
            face->vertices[j] = box->corners[winding[i][j]];
        }
        face->vertices[0].pad = 4;
        face->vertices[1].pad = 0;
        face->vertices[2].pad = -1;
        face->vertices[3].pad = -1;
        face->edges[0].pad = 1;
        for (uint32 j = 0; j < 4; ++j)
        {
            const SVECTOR *current = &face->vertices[j];
            const SVECTOR *next = &face->vertices[(j + 1) % 4];
            sint16 dx = (sint16)(next->vx - current->vx);
            sint16 dy = (sint16)(next->vy - current->vy);
            sint16 dz = (sint16)(next->vz - current->vz);
            face->edges[j].vx = (dx > 0) - (dx < 0);
            face->edges[j].vy = (dy > 0) - (dy < 0);
            face->edges[j].vz = (dz > 0) - (dz < 0);
        }
        VECTOR left = {face->edges[0].vx, face->edges[0].vy, face->edges[0].vz};
        VECTOR right = {face->edges[1].vx, face->edges[1].vy, face->edges[1].vz};
        VECTOR normal = {0};
        OuterProduct0(&left, &right, &normal);
        face->normal[0] = normal.vx;
        face->normal[1] = normal.vy;
        face->normal[2] = normal.vz;
    }
    return 0;
}

#undef v52
#undef v53

/* Original SCUS_942.49 0x8002EE68, complete MIPS and pseudocode reviewed */
uint32 sub_8002EE68(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002EE68, "SCUS_942.49");
    if (r_u16(object + 110))
    {
        if (r_u8(object + 321) == 1)
            sub_8002DF70(object);
        uint32 age = r_u32(object + 148) + 1;
        uint16 countdown = r_u16(object + 110) - 1;
        w_u16(object + 110, countdown);
        w_u32(object + 148, age);
        return countdown ? age : object_request_removal(object);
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
    SVECTOR direction = {0};
    direction.vx = r_s16(object + 120);
    direction.vy = r_s16(object + 126);
    direction.vz = r_s16(object + 132);

    uint32 velocity[3];

    uint32 speed = r_u16(object + 112);
    sub_80013FB4(velocity, speed, &direction.vx);
    w_u16(object + 16, velocity[0]);
    w_u16(object + 18, velocity[1]);
    w_u16(object + 20, velocity[2]);
    uint32 target = r_u32(object + 164);
    if (target && !vehicle_is_registered(target))
        target = 0;
    SVECTOR correction = {0};
    if (target)
    {
        sint32 target_x = r_s16(target - 20);
        sint32 target_y = r_s16(target - 18);
        sint32 target_z = r_s16(target - 16);
        uint32 delta[3];
        delta[0] = target_x - r_u32(object + 136);
        delta[1] = target_y - r_u32(object + 140);
        delta[2] = target_z - r_u32(object + 144);
        /* Retain the original reads of the unused matrix column */
        r_s16(object + 118);
        r_s16(object + 124);
        r_s16(object + 130);
        sint32 basis_x = r_s16(object + 116);
        sint32 basis_y = r_s16(object + 122);
        sint32 basis_z = r_s16(object + 128);
        (void)basis_y;
        sint32 limit = r_u16(object + 108);
        uint32 product_x = delta[0] * basis_x;
        uint32 product_z = delta[2] * basis_z;
        sint32 dot = (sint32)(product_x + product_z) >> 12;
        SVECTOR steering = {0};
        if (dot < 0)
        {
            sint32 magnitude = -dot;
            if (magnitude > limit)
                magnitude = limit;
            steering.vx = -magnitude;
        }
        else
            steering.vx = dot > limit ? limit : dot;
        uint32 steering_address = draft_local_address(&steering, sizeof(steering));
        uint32 correction_address = draft_local_address(&correction, sizeof(correction));
        sub_8005BB84(object + 116, steering_address, correction_address);
        correction.vy += r_u16(0x80089D08);
    }
    else
        correction.vy = r_u16(0x80089D08);
    velocity[0] = direction.vx + correction.vx;
    velocity[1] = direction.vy + correction.vy;
    velocity[2] = direction.vz + correction.vz;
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
uint32 sub_80034890(uint32 object)
{
    FUNCTION_MARKER(0x80034890, "SCUS_942.49");
    uint32 owner = r_u32(object);
    if (owner)
    {
        sint16 x = r_s16(owner - 20);
        sint16 y = r_s16(owner - 18);
        sint16 z = r_s16(owner - 16);
        w_u16(object - 20, x);
        w_u16(object - 18, y);
        w_u16(object - 16, z);
        if (!vehicle_is_registered(r_u32(object)))
            return object_request_removal(object);
    }
    else
        frame_render.flash_enabled = (match_random() & 3) == 3;
    sint16 origin_x = r_s16(object - 20);
    sint16 origin_y = r_s16(object - 18);
    sint16 origin_z = r_s16(object - 16);
    sint32 count = (sint32)match_settings.registry.count;
    for (uint32 index = 0; (sint32)index < count; ++index)
    {
        GAME_OBJECT *vehicle = match_settings.registry.vehicles[index];
        owner = r_u32(object);
        if (vehicle != owner)
        {
            sint16 x = r_s16(vehicle - 20);
            sint16 y = r_s16(vehicle - 18);
            sint16 z = r_s16(vehicle - 16);
            sint32 distance = sub_80015764(x - origin_x, y - origin_y, z - origin_z);
            uint32 slot_index;
            uint32 index_address = draft_local_address(&slot_index, sizeof(slot_index));
            uint32 beam = sub_80034844(object, vehicle, index_address);
            sint32 radius = r_s32(object + 112);
            if (distance >= radius)
            {
                if (beam)
                {
                    if (r_u16(object + 156) < 2)
                    {
                        uint32 child = r_u32(object + 40 + (slot_index << 2));
                        w_u32(child + 68, 0);
                    }
                    else
                    {
                        object_request_removal(beam);
                        w_u32(object + 40 + (slot_index << 2), 0);
                        uint32 remaining = r_u16(object + 156) - 1;
                        w_u16(object + 156, remaining);
                    }
                }
            }
            else if (!beam)
            {
                owner = r_u32(object);
                if (owner || origin_y < y)
                {
                    uint32 available = sub_800347F8(object);
                    if (available == 0xFFFFFFFF)
                        return object_request_removal(object);
                    uint32 slot = object + 40 + (available << 2);
                    uint32 child = r_u32(slot);
                    if (child)
                        w_u32(child + 68, vehicle);
                    else
                    {
                        uint32 mode = r_u32(object + 120);
                        child = object_create(24, (const uint32[]){object, vehicle, mode});
                        w_u32(slot, child);
                        uint32 attached = r_u16(object + 156) + 1;
                        w_u16(object + 156, attached);
                    }
                    uint32 force_y = r_u32(object + 116);
                    uint32 force[3];
                    force[0] = 0;
                    force[2] = 0;
                    force[1] = force_y;

                    sub_80033D4C(vehicle, force);
                }
            }
        }
        count = (sint32)match_settings.registry.count;
    }
    uint16 animation_tick = r_u16(object + 162) + 1;
    w_u16(object + 162, animation_tick);
    if (animation_tick >= 3)
    {
        uint32 frame = r_u16(object + 160);
        uint16 next_frame = frame + 1;
        w_u16(object + 160, next_frame);
        sint32 frame_count = terrain.effect_animations[4].count;
        if (next_frame >= frame_count)
            w_u16(object + 160, 0);
        w_u16(object + 162, 0);
    }
    uint32 phase = r_u16(object + 158);
    uint16 next_phase = phase + 256;
    w_u16(object + 158, next_phase);
    if (next_phase >= 4097)
        w_u16(object + 158, phase - 3840);
    uint32 age = r_u32(object + 108);
    sint32 lifetime = r_s32(object + 104);
    ++age;
    w_u32(object + 108, age);
    if (lifetime < (sint32)age)
        return object_request_removal(object);
    return age;
}

/* Unverified decompiler-derived draft */
uint32 vehicle_bind_models(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x800267F0, "SCUS_942.49");
    uint32 kind = object->vehicle.type;
    uint32 resource_index = 0;
    while (resource_index < 16 && assets.vehicles[resource_index].kind != kind)
    {
        ++resource_index;
    }
    if (resource_index == 16)
        draft_unimplemented("Missing vehicle resource");
    const VEHICLE_RESOURCE *car = &assets.vehicles[resource_index];
    uint32 transform;
    switch (object->vehicle.type)
    {
        case 0:
            transform = 0x8002647C;
            break;
        case 1:
            transform = 0x800264E8;
            break;
        case 3:
            transform = 0x80026554;
            break;
        case 5:
            transform = 0x800265C0;
            break;
        case 7:
            transform = 0x8002662C;
            break;
        case 8:
            transform = 0x800266B4;
            break;
        case 11:
            transform = 0x800266D8;
            break;
        case 14:
            transform = 0x80026760;
            break;
        default:
            transform = 0;
            break;
    }
    w_u32(object + 48, transform);
    w_u32(object + 60, 3072);
    w_u32(object + 52, 0);
    for (uint32 level = 0; level < 3; ++level)
    {
        const VEHICLE_MODEL *model = &car->models[level];
        if (!model->geometry && !level)
            draft_unimplemented("Missing CAR base model");
        if (!model->geometry)
            model = object->vehicle.models[level - 1];
        object->vehicle.models[level] = model;
        for (uint32 i = 0; i < model->geometry->group_count; ++i)
        {
            VEHICLE_GROUP *group = &model->groups[i];
            if (group->translated)
                continue;
            const VEHICLE_MESH_RANGE *range = &group->ranges[0];
            sint32 sum_x = 0, sum_y = 0, sum_z = 0;
            sint32 count = range->vertex_count;
            for (sint32 j = 0; j < count; ++j)
            {
                const SVECTOR *vertex = &model->vertices[range->first_vertex + j];
                sum_x += vertex->vx;
                sum_y += vertex->vy;
                sum_z += vertex->vz;
            }
            group->center[0] = (sint16)(count ? sum_x / count : -1);
            group->center[1] = (sint16)(count ? sum_y / count : -1);
            group->center[2] = (sint16)(count ? sum_z / count : -1);
        }
    }
    return 0;
}

/* Unverified decompiler-derived draft */
