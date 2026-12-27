#include "game.h"
#include "psx_spu.h"

const SVECTOR *world_cell_face_vertices(const WORLD_FACE *face, const WORLD_CELL *cell, uint32 side);
const SVECTOR *world_find_face_vertices(const WORLD_FACE *face, sint32 x, sint32 z);
uint32 world_face_center(const WORLD_FACE *face, const SVECTOR *vertices, uint32 output[3]);
uint32 world_reset_sectors(void);
uint32 world_scatter_sector(const WORLD_SECTOR *sector, const SVECTOR *position);
uint32 world_set_sector_collision(const WORLD_SECTOR *sector, uint16 value);

uint32 world_face_indices(const WORLD_FACE *face, uint32 indices[4])
{
    FUNCTION_MARKER(0x80012418, "SCUS_942.49");
    uint32 count = (face->colors[0] & 0x08000000) ? 4 : 3;
    for (uint32 i = 0; i < count; ++i)
    {
        indices[i] = face->vertex[i];
    }
    return count;
}

uint32 world_face_center(const WORLD_FACE *face, const SVECTOR *vertices, uint32 output[3])
{
    FUNCTION_MARKER(0x800124BC, "SCUS_942.49");
    uint32 indices[4];
    uint32 count = world_face_indices(face, indices);
    sint32 x = 0, y = 0, z = 0;
    for (uint32 i = 0; i < count; ++i)
    {
        const SVECTOR *vertex = &vertices[indices[i]];
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
    }
    output[0] = x / (sint32)count;
    output[1] = y / (sint32)count;
    output[2] = z / (sint32)count;
    return output[2];
}

const SVECTOR *world_cell_face_vertices(const WORLD_FACE *face, const WORLD_CELL *cell, uint32 side)
{
    FUNCTION_MARKER(0x800125A4, "SCUS_942.49");
    const CELL_MESH *mesh = &cell->meshes[side];
    if (!mesh->face_count || face < mesh->faces || face >= mesh->faces + mesh->face_count)
        return NULL;
    return mesh->vertices;
}

const SVECTOR *world_find_face_vertices(const WORLD_FACE *face, sint32 x, sint32 z)
{
    FUNCTION_MARKER(0x80012674, "SCUS_942.49");
    uint32 px = x, pz = z;
    sint32 x_span = 1, z_span = 0, x_step = 0, z_step = 0;
    sint32 x_direction = 1, z_direction = -1;
    uint32 moving_x = 1;
    for (;;)
    {
        const WORLD_CELL *cell = world_find_cell(px, pz);
        if (cell)
        {
            const SVECTOR *vertices = world_cell_face_vertices(face, cell, 0);
            if (vertices)
                return vertices;
            /* The original second-match branch clears its return in the delay slot */
            if (world_cell_face_vertices(face, cell, 1))
                return 0;
        }
        if (moving_x)
        {
            if (x_step == x_span)
            {
                moving_x = 0;
                z_direction = -z_direction;
                z_step = 1;
                ++z_span;
            }
            else
                ++x_step;
        }
        else if (z_step == z_span)
        {
            moving_x = 1;
            x_step = 1;
            ++x_span;
            x_direction = -x_direction;
        }
        else
            ++z_step;
        if (moving_x)
            px += (uint32)x_direction * 1024;
        else
            pz += (uint32)z_direction * 1024;
        if (x_span >= 129 || z_span >= 129)
            return 0;
    }
}

uint32 world_scatter_sector(const WORLD_SECTOR *sector, const SVECTOR *position)
{
    FUNCTION_MARKER(0x800127C4, "SCUS_942.49");
    const SECTOR_STAGE *stage = &sector->stages[sector->current];
    if (!stage->face_count)
        return 0;
    for (uint32 index = 0; index < stage->face_count; ++index)
    {
        const WORLD_FACE *face = terrain.sector_faces[stage->first_face + index];
        sint32 x = position->vx;
        sint32 z = position->vz;
        const SVECTOR *vertices = world_find_face_vertices(face, x, z);
        if (!vertices)
            continue;
        DEBRIS_SPAWN spawn = {.face = face, .vertices = vertices};
        world_face_center(face, vertices, spawn.center);
        uint32 y = spawn.center[1] - position->vy;
        if ((sint32)y > 0)
            y = 0 - y;
        VECTOR velocity = {(sint32)(spawn.center[0] - x), (sint32)(y << 3), (sint32)(spawn.center[2] - z), 0};
        VectorNormal(&velocity, &velocity);
        spawn.velocity[0] = velocity.vx * (uint32)((sint32)match_random() % 1536 + 768);
        spawn.velocity[1] = velocity.vy * (uint32)((sint32)match_random() % 1536 + 768);
        spawn.velocity[2] = velocity.vz * (uint32)((sint32)match_random() % 1536 + 768);
        object_create(14, &spawn);
    }
    return sector->current * 8;
}

uint32 world_set_stage_visibility(const WORLD_SECTOR *sector, uint32 group, uint8 visible)
{
    FUNCTION_MARKER(0x80012A20, "SCUS_942.49");
    if (group >= sector->stage_count)
        game_fail("Invalid sector visibility stage");
    const SECTOR_STAGE *stage = &sector->stages[group];
    if (!stage->face_count)
        return 0;
    for (uint32 i = 0; i < stage->face_count; ++i)
    {
        WORLD_FACE *face = terrain.sector_faces[stage->first_face + i];
        face->visible = visible;
    }
    return group * 9;
}

uint32 world_set_sector_collision(const WORLD_SECTOR *sector, uint16 value)
{
    FUNCTION_MARKER(0x80012AC8, "SCUS_942.49");
    const SECTOR_STAGE *stage = &sector->stages[sector->current];
    if (!stage->collision_count)
        return 0;
    for (uint32 i = 0; i < stage->collision_count; ++i)
    {
        terrain.polygons[stage->first_collision + i].edges[0].pad = value;
    }
    return sector->current * 8;
}

uint32 world_reset_sectors(void)
{
    FUNCTION_MARKER(0x80012B64, "SCUS_942.49");
    for (uint32 index = 0; index < terrain.sector_count; ++index)
    {
        WORLD_SECTOR *sector = &terrain.sectors[index];
        sector->damage = 0;
        sector->moving = 0;
        sector->pickups = NULL;
        if (sector->current)
        {
            world_set_stage_visibility(sector, sector->current, 0);
            world_set_sector_collision(sector, 0);
            sector->current = 0;
            world_set_stage_visibility(sector, 0, 1);
            world_set_sector_collision(sector, 1);
        }
    }
    return 0;
}

uint32 world_damage_sector(sint16 ticks, uint32 group, const SVECTOR *position)
{
    FUNCTION_MARKER(0x80012C20, "SCUS_942.49");
    if (group >= terrain.sector_count)
        game_fail("Invalid world sector");
    WORLD_SECTOR *sector = &terrain.sectors[group];
    uint32 selected = sector->current;
    uint32 last = sector->stage_count - 1;
    if (selected == last)
        return last;
    if (sector->moving)
        return sector->moving;
    const SECTOR_STAGE *stage = &sector->stages[selected];
    sector->damage = (uint16)(sector->damage + ticks);
    if ((sint16)sector->damage < stage->threshold)
        return stage->threshold;
    sector->damage = 0;
    if (stage->scatter)
    {
        world_scatter_sector(sector, position);
        object_create(12, (const uint32[]){1, TIMER_GROUP_VISIBILITY, 3, group, selected, 0});
    }
    else
        world_set_stage_visibility(sector, selected, 0);
    world_set_sector_collision(sector, 0);
    if (stage->motion)
    {
        object_create(3, (const uint32[]){group});
        sector->moving = 1;
    }
    ++sector->current;
    if (!stage->motion)
        world_set_stage_visibility(sector, sector->current, 1);
    world_set_sector_collision(sector, 1);
    world_set_navigation_frame(sector->resource, sector->current);
    GAME_OBJECT **items = sector->pickups;
    if (items && sector->current >= last)
    {
        for (uint32 i = 0; items[i]; ++i)
        {
            items[i]->pickup.state = PICKUP_ACTIVE;
        }
        heap_release(items);
        sector->pickups = NULL;
    }
    return impact_spawn(position, 0, 500, 0, 0, 0xFFFFFFFF);
}

uint32 world_spawn_objects(void)
{
    FUNCTION_MARKER(0x80012E48, "SCUS_942.49");
    world_reset_sectors();
    for (uint32 index = 0; index < terrain.object_count; ++index)
    {
        const WORLD_OBJECT *record = &terrain.objects[index];
        if (record->kind == 2)
            object_create(record->kind, &record->pickup);
        else
            object_create(record->kind, record);
    }
    return 0;
}

uint32 world_health_available(void)
{
    FUNCTION_MARKER(0x8001746C, "SCUS_942.49");
    for (uint32 index = terrain.health_count; index > 0; --index)
    {
        if (terrain.health[index - 1].object->pickup.state == PICKUP_ACTIVE)
            return 1;
    }
    return 0;
}

void world_draw_primitives(const WORLD_PRIMITIVE *records, sint32 count, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x8002B374, "SCUS_942.49");
    for (sint32 index = 0; index < count; ++index, ++records)
    {
        uint32 *packet = *cursor;
        if (end - packet <= 13)
            return;
        uint32 kind = records->colors[0] >> 24;
        const WORLD_UV *texture = records->uv;
        if (kind != 52 && kind != 60)
            continue;
        uint32 words[8];
        memcpy(words, records->vertices, sizeof(words));
        for (uint32 word = 0; word < 6; ++word)
        {
            xport_gte_write_data(word, words[word]);
        }
        packet[3] = texture->first | (uint32)texture->clut << 16;
        xport_gte_execute(0x4A280030);
        packet[6] = texture->second | (uint32)texture->page << 16;
        sint32 depth = xport_gte_read_data(17);
        if (kind == 60)
        {
            packet[2] = xport_gte_read_data(12);
            packet[5] = xport_gte_read_data(13);
            packet[8] = xport_gte_read_data(14);
        }
        xport_gte_execute(0x4B400006);
        packet[9] = packet[9] & 0xFFFF0000 | texture->third;
        if (kind == 60)
            packet[12] = packet[12] & 0xFFFF0000 | texture->fourth;
        sint32 area = xport_gte_read_data(24);
        if (!(uint8)records->vertices[0].pad && area <= 0 || depth <= 0)
            continue;
        uint32 packet_words;
        if (kind == 52)
        {
            packet[1] = records->colors[0];
            packet[4] = records->colors[1];
            packet[7] = records->colors[2];
            packet[2] = xport_gte_read_data(12);
            packet[5] = xport_gte_read_data(13);
            packet[8] = xport_gte_read_data(14);
            depth >>= 2;
            if (depth >= (sint32)frame_render.ordering_count)
                depth = frame_render.ordering_count - 1;
            packet_words = 10;
        }
        else
        {
            xport_gte_write_data(0, words[6]);
            xport_gte_write_data(1, words[7]);
            packet[1] = records->colors[0];
            packet[4] = records->colors[1];
            xport_gte_execute(0x4A280030);
            sint32 limit = frame_render.ordering_count;
            depth >>= 2;
            if (depth >= limit)
                depth = (uint32)limit - 1;
            packet[11] = xport_gte_read_data(12);
            packet[7] = records->colors[2];
            packet[10] = records->colors[3];
            packet_words = 13;
        }
        setlen(packet, packet_words - 1);
        AddPrim(ordering_table + depth, packet);
        *cursor = packet + packet_words;
    }
}

/* canonical SCUS_942.49 0x80034CF4..0x80034EC0; full raw MIPS reviewed, no pseudocode export */
uint32 sector_motion_initialize(GAME_OBJECT *object, const uint32 *payload)
{
    FUNCTION_MARKER(0x80034CF4, "SCUS_942.49");
    if (payload[0] >= terrain.sector_count)
        game_fail("Invalid sector motion");
    WORLD_SECTOR *sector = &terrain.sectors[payload[0]];
    const SECTOR_STAGE *stage = &sector->stages[sector->current];
    SECTOR_MOTION *motion = &object->motion;
    *motion = (SECTOR_MOTION){.sector = sector, .stage = stage, .transform = psx_identity_matrix, .period = stage->frequency < 29 ? 30 - stage->frequency : 2, .rotating = stage->motion & 1, .translating = stage->motion & 2};
    object->position[0] = stage->origin.vx;
    object->position[1] = stage->origin.vy;
    object->position[2] = stage->origin.vz;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        motion->transform.t[axis] = object->position[axis];
    }
    return 1;
}

uint32 sector_motion_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80034EC0, "SCUS_942.49");
    SECTOR_MOTION *motion = &object->motion;
    const SECTOR_STAGE *stage = motion->stage;
    MATRIX *transform = &motion->transform;
    sint16 position[3];
    memcpy(position, object->position, sizeof(position));
    ++motion->age;
    if (motion->age > stage->delay)
    {
        if (motion->rotating)
        {
            VECTOR first = {transform->m[0][2], transform->m[1][2], transform->m[2][2], 0};
            VECTOR second = {stage->target.m[0][2], stage->target.m[1][2], stage->target.m[2][2], 0};
            VECTOR cross;
            OuterProduct0(&first, &second, &cross);
            cross.vx = (sint32)((uint32)cross.vx + 2048) >> 12;
            cross.vy = (sint32)((uint32)cross.vy + 2048) >> 12;
            cross.vz = (sint32)((uint32)cross.vz + 2048) >> 12;
            Square0(&cross, &first);
            if ((sint32)SquareRoot0((uint32)first.vx + first.vy + first.vz) < 513)
                motion->rotating = 0;
            else
            {
                SVECTOR normal;
                VectorNormalS(&cross, &normal);
                sint16 direction[3] = {normal.vx, normal.vy, normal.vz};
                for (uint32 axis = 0; axis < 3; ++axis)
                {
                    position[axis] = (sint16)transform->t[axis];
                }
                matrix_from_axis_angle(direction, motion->angle, transform);
                for (uint32 axis = 0; axis < 3; ++axis)
                {
                    transform->t[axis] = position[axis];
                }
                motion->angle += (motion->angular_speed + 2048) >> 12;
                motion->angular_speed += 1024;
                if (motion->angular_speed > 0x80000)
                    motion->angular_speed = 0x80000;
            }
        }
        if (motion->translating)
        {
            sint16 delta[3];
            uint32 step = (motion->speed + 2048) >> 12;
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                delta[axis] = (sint16)((uint32)stage->target.t[axis] - position[axis]);
                sint32 distance = delta[axis];
                sint32 sign = (distance > 0) - (distance < 0);
                uint32 magnitude = distance < 0 ? -distance : distance;
                if (magnitude > step)
                    magnitude = step;
                position[axis] = (sint16)(position[axis] + sign * (sint32)magnitude);
                transform->t[axis] = position[axis];
                object->position[axis] = position[axis];
            }
            motion->speed += 2048;
            if (motion->speed > 0x44444)
                motion->speed = 0x44444;
            VECTOR difference = {delta[0], delta[1], delta[2], 0}, squared;
            Square0(&difference, &squared);
            uint32 sum = xport_gte_read_data(9);
            sum += xport_gte_read_data(10);
            sum += xport_gte_read_data(11);
            if ((sint32)SquareRoot0(sum) < 32)
                motion->translating = 0;
        }
        if (!motion->rotating && !motion->translating)
        {
            motion->sector->moving = 0;
            world_set_stage_visibility(motion->sector, motion->sector->current, 1);
            object_request_removal(object);
        }
    }
    if (motion->age % motion->period)
        return motion->age;
    uint32 index = motion->particle_index;
    motion->particle_index = index < stage->primitive_count ? index + 1 : 0;
    /* the particle cycle samples the position just beyond the final primitive */
    SVECTOR pivot, delta;
    uint32 sample = stage->first_primitive + index;
    pivot = sample == terrain.motion_count ? terrain.motion_tail : terrain.motion_records[sample].vertices[0];
    ApplyMatrixSV(transform, &pivot, &delta);
    delta.vx = (sint16)(delta.vx + position[0]);
    delta.vy = (sint16)(delta.vy + position[1]);
    delta.vz = (sint16)(delta.vz + position[2]);
    return impact_spawn(&delta, 0, 800, 0, 0, 0xFFFFFFFF);
}

void sector_motion_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x800353D0, "SCUS_942.49");
    const SECTOR_STAGE *stage = object->motion.stage;
    const WORLD_PRIMITIVE *primitives = terrain.motion_records + stage->first_primitive;
    MATRIX matrix;
    PushMatrix();
    CompMatrix(view, &object->motion.transform, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    world_draw_primitives(primitives, stage->primitive_count, ordering_table, cursor, end);
    PopMatrix();
}
