#include "game.h"
#include "psx_spu.h"

uint32 wreck_radius(const VEHICLE_GROUP *group, const SVECTOR *vertices);

uint32 wreck_radius(const VEHICLE_GROUP *group, const SVECTOR *vertices)
{
    FUNCTION_MARKER(0x8002612C, "SCUS_942.49");
    sint32 center[3] = {0};
    sint32 count = group->ranges[0].vertex_count;
    // original radius uses the prefix of the model vertex list
    for (sint32 i = 0; i < count; ++i)
    {
        center[0] += vertices[i].vx;
        center[1] += vertices[i].vy;
        center[2] += vertices[i].vz;
    }
    center[0] = count ? center[0] / count : -1;
    center[1] = count ? center[1] / count : -1;
    center[2] = count ? center[2] / count : -1;
    sint32 maximum = 0;
    for (sint32 i = 0; i < count; ++i)
    {
        VECTOR difference = {vertices[i].vx - center[0], vertices[i].vy - center[1], vertices[i].vz - center[2], 0};
        Square0(&difference, &difference);
        sint32 sum = (uint32)difference.vx + difference.vy + difference.vz;
        if (maximum < sum)
            maximum = sum;
    }
    return SquareRoot0(maximum);
}

uint32 impact_ignite(const SVECTOR *position, uint32 kind, uint32 scale, uint32 cycles, uint32 count, uint32 size, uint32 material, const SVECTOR *axis, uint32 sound)
{
    FUNCTION_MARKER(0x800274E0, "SCUS_942.49");
    sint32 triple = (scale << 1) + scale;
    FIRE_SPAWN spawn = {*position, (sint16)scale, (sint16)(triple / 2), (uint8)cycles, 1};
    sint32 angle = 0;
    uint32 radius = 0;
    for (sint32 index = 0; index < (sint32)count; ++index)
    {
        object_create(6, &spawn);
        uint32 x_product = rcos(angle) * radius;
        uint32 z_product = -rsin(angle) * radius;
        spawn.position.vx = position->vx + ((sint32)(x_product + 2048) >> 12);
        spawn.position.vz = position->vz + ((sint32)(z_product + 2048) >> 12);
        angle = (uint32)angle + 1024;
        radius += 200;
    }
    return object_create(4, &(const IMPACT_SPAWN){position, axis, kind, size, material, sound, 12}) != NULL;
}

uint32 impact_spawn(const SVECTOR *position, uint32 kind, uint32 size, uint32 material, const SVECTOR *axis, uint32 sound)
{
    FUNCTION_MARKER(0x800276AC, "SCUS_942.49");
    return object_create(4, &(const IMPACT_SPAWN){position, axis, kind, size, material, sound, 12}) != NULL;
}

uint32 impact_burst(sint16 x, sint16 y, sint16 z, uint32 mode, uint32 amount)
{
    FUNCTION_MARKER(0x800276F0, "SCUS_942.49");
    SVECTOR position = {x, y, z, 0};
    uint32 color = 0x202020;
    impact_spawn(&position, mode, amount, 0, NULL, 0xFFFFFFFF);
    object_create(5, &(const SPARK_SPAWN){&position, 64, 36});
    return object_create(9, &(const RING_SPAWN){position, color, 80, 1365, 384, 20, NULL, 5, 2048, 2048}) != NULL;
}

uint32 impact_initialize(GAME_OBJECT *effect, const IMPACT_SPAWN *spawn)
{
    FUNCTION_MARKER(0x800277CC, "SCUS_942.49");

    static const struct
    {
        sint16 sample, pitch;
    } sounds[6][9] = {
        {{0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}},
        {{0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}},
        {{6, 2800}, {-1, 1400}, {24, 1400}, {16, 1400}, {-1, 1400}, {-1, 1400}, {6, 2800}, {6, 2800}, {6, 2800}},
        {{10, 1400}, {10, 1400}, {10, 1400}, {10, 1400}, {10, 1400}, {10, 1400}, {10, 1400}, {10, 1400}, {10, 1400}},
        {{0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}, {0, 1000}},
        {{0}},
    };

    static const uint32 colors[6] = {0xFFFFFF, 0xFFFFFF, 0x404040, 0xFFFFFF, 0xFFFFFF, 0x404040};
    static const SVECTOR upward = {0, -256, 0, 0};
    uint32 kind = spawn->kind;
    uint32 material = spawn->material;
    if (kind >= 6 || spawn->volume != 0xFFFFFFFE && material >= 9)
        game_fail("Invalid impact type or material");
    IMPACT *impact = &effect->impact;
    const SVECTOR *position = spawn->position;
    impact->position = *position;
    if (kind & 1)
        impact->position.vy -= (sint32)spawn->size / 2;
    effect->position[0] = impact->position.vx;
    effect->position[1] = impact->position.vy;
    effect->position[2] = impact->position.vz;
    const SVECTOR *axis = spawn->axis ? spawn->axis : &upward;
    impact->velocity.vx = (136 * axis->vx + 2048) >> 12;
    impact->velocity.vy = (136 * axis->vy + 2048) >> 12;
    impact->velocity.vz = (136 * axis->vz + 2048) >> 12;
    if (spawn->volume != 0xFFFFFFFE && sounds[kind][material].sample != -1)
    {
        SOUND_SPAWN sound = {
            .sample = sounds[kind][material].sample, .flags = 22, .position = {position->vx, position->vy, position->vz},
                    .pitch = sounds[kind][material].pitch
        };
        if (spawn->volume != 0xFFFFFFFF)
        {
            sound.flags = 30;
            sound.volume = spawn->volume;
        }
        object_create(22, &sound);
    }
    uint32 rate = spawn->rate;
    if ((sint32)rate < 1)
        rate = 1;
    if (rate > 30)
        rate = 30;
    impact->interval = 30 / rate;
    impact->timer = 0;
    impact->size = (sint16)spawn->size;
    impact->animation = &terrain.effect_animations[kind];
    impact->color = colors[kind];
    impact->frame = 0;
    return 1;
}

/* Original SCUS_942.49 0x80027A50, reviewed empty return body */
void impact_finish(void)
{
    FUNCTION_MARKER(0x80027A50, "SCUS_942.49");
}

uint32 impact_update(GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x80027A58, "SCUS_942.49");
    IMPACT *impact = &effect->impact;
    if (impact->timer >= impact->interval)
    {
        if (++impact->frame >= impact->animation->count)
            object_request_removal(effect);
        impact->timer = 0;
    }
    ++impact->timer;
    impact->position.vx += impact->velocity.vx;
    impact->position.vy += impact->velocity.vy;
    impact->position.vz += impact->velocity.vz;
    return impact->velocity.vy;
}

uint32 impact_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80027B00, "SCUS_942.49");
    const IMPACT *impact = &object->impact;
    if (impact->frame >= impact->animation->count)
        return 0;
    const WORLD_UV *texture = impact->animation->frames[impact->frame];
    return billboard_draw_sprite(&impact->position, impact->size, impact->size, impact->color | (uint32)impact->frame << 24, texture, ordering_table, cursor, 1, end);
}

uint32 sparks_initialize(GAME_OBJECT *effect, const SPARK_SPAWN *spawn)
{
    FUNCTION_MARKER(0x80027B74, "SCUS_942.49");
    SPARK_BURST *burst = &effect->sparks;
    const SVECTOR *position = spawn->position;
    effect->position[0] = position->vx;
    effect->position[1] = position->vy;
    effect->position[2] = position->vz;
    burst->size = spawn->size;
    for (uint32 index = 0; index < 12; ++index)
    {
        SPARK *particle = &burst->particles[index];
        particle->transform = (MATRIX){
            .m = {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}},
              .t = {position->vx, position->vy, position->vz}
        };
        uint32 random = match_random();
        sint16 folded;
        particle->velocity[0] = 2 * (sint16)(random << 15 | random);
        particle->velocity[1] = -(sint16)match_random();
        random = match_random();
        folded = random << 15 | random;
        particle->velocity[2] = 2 * folded;
        particle->spin = folded % 16;
        particle->angle = 0;
    }
    burst->ground = world_ground_height(position->vx, position->vz) + 32;
    burst->color = spawn->color;
    return 1;
}

uint32 sparks_update(GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x80027CDC, "SCUS_942.49");
    uint32 active = 12;
    SPARK_BURST *burst = &effect->sparks;
    for (uint32 index = 0; index < 12; ++index)
    {
        SPARK *particle = &burst->particles[index];
        if (burst->ground < particle->transform.t[1])
        {
            --active;
            continue;
        }
        particle->angle += particle->spin;
        particle->velocity[1] += vehicle_physics.gravity;
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            sint32 delta = (sint32)(particle->velocity[axis] + 512) >> 10;
            particle->transform.t[axis] = (uint32)particle->transform.t[axis] + delta;
        }
        RotMatrixY((sint16)particle->angle, &particle->transform);
        RotMatrixX((sint16)particle->angle, &particle->transform);
    }
    if (!active)
        return object_request_removal(effect);
    return 0;
}

uint32 sparks_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    SVECTOR vertices[3] = {0};
    uint32 clip, flags;
    MATRIX matrix;
    SPARK_BURST *burst = &object->sparks;
    uint32 index, half_positive;
    sint32 depth, half_negative;
    FUNCTION_MARKER(0x80027E00, "SCUS_942.49");
    if (end - *cursor <= 60)
        return 0;
    PushMatrix();
    for (index = 0; index < 12; ++index)
    {
        half_negative = -burst->size / 2;
        vertices[1].vy = half_negative;
        vertices[0].vy = half_negative;
        vertices[2].vx = half_negative;
        vertices[0].vx = half_negative;
        half_positive = burst->size >> 1;
        vertices[2].vz = 0;
        vertices[1].vz = 0;
        vertices[0].vz = 0;
        vertices[2].vy = half_positive;
        vertices[1].vx = half_positive;
        CompMatrix(view, &burst->particles[index].transform, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        uint32 *packet = *cursor;
        depth = gte_project_three(vertices, vertices + 1, vertices + 2, packet + 2, packet + 3, packet + 4, &clip, &flags);
        if (depth >= 21 && depth < (sint32)frame_render.ordering_count)
        {
            packet[1] = burst->color;
            setlen(packet, 4);
            setcode(packet, 0x20);
            AddPrim(ordering_table + depth, packet);
            *cursor = packet + 5;
        }
    }
    PopMatrix();
    return 0;
}

uint32 impact_detonate(const SVECTOR *position)
{
    FUNCTION_MARKER(0x8002F2A8, "SCUS_942.49");
    SVECTOR axis = {0, -700, 0, 0};
    impact_spawn(position, 0, 1200, 0, &axis, 0xFFFFFFFF);
    axis.vy = 0;
    impact_spawn(position, 1, 1200, 0, &axis, 0xFFFFFFFF);
    return object_create(5, &(const SPARK_SPAWN){position, 32, 36}) != NULL;
}

/* Initialize a detached vehicle fragment */
uint32 wreck_initialize(GAME_OBJECT *object, const WRECK_SPAWN *spawn)
{
    FUNCTION_MARKER(0x80036374, "SCUS_942.49");
    WRECK_PIECE *piece = &object->wreck;
    piece->pose = *spawn->pose;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint16 coordinate = (sint16)spawn->position[axis];
        piece->previous[axis] = coordinate;
        piece->position[axis] = (uint32)coordinate << 12;
        piece->pose.t[axis] = coordinate;
    }
    uint32 gravity = fixed_multiply_rounded(vehicle_physics.gravity << 12, 8738, 18);
    piece->gravity = fixed_multiply_rounded(gravity, 8738, 18);
    vector_scale_wide(piece->velocity, spawn->velocity, 8738, 18);
    sint32 random_x = match_random();
    sint32 random_y = match_random();
    sint32 random_z = match_random();
    SVECTOR axis;
    axis.vx = random_x % 128 - 64;
    axis.vy = random_y % 128 - 64;
    axis.vz = random_z % 128 - 64;
    VectorNormalSS(&axis, &axis);
    sint32 random = match_random();
    matrix_from_axis_angle(&axis.vx, random % 409, &piece->spin);
    piece->trace_delay = (sint32)match_random() % 4 + 1;
    piece->group = spawn->group;
    piece->model = spawn->model;
    return 1;
}

uint32 wreck_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x800365E8, "SCUS_942.49");
    WORLD_HIT collision;
    sint16 point[4];
    SVECTOR effect = {0};
    WRECK_PIECE *piece = &object->wreck;
    piece->velocity[1] += piece->gravity;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        piece->position[axis] += piece->velocity[axis];
        piece->pose.t[axis] = (sint32)(piece->position[axis] + 2048) >> 12;
        point[axis] = (sint16)piece->pose.t[axis];
    }
    MulMatrix(&piece->pose, &piece->spin);
    if (--piece->trace_delay)
        return piece->trace_delay;
    piece->trace_delay = 4;
    if (world_trace_segment(piece->previous, point, 0, &collision) == 1)
    {
        uint32 radius = wreck_radius(piece->group, piece->model->vertices);
        uint32 diameter = radius << 1;
        sint32 y;
        sint32 z;
        y = collision.position[1] + 2048;
        effect.vx = (sint16)((sint32)(collision.position[0] + 2048) >> 12);
        z = collision.position[2] + 2048;
        effect.vy = (sint16)(y >> 12);
        effect.vz = (sint16)(z >> 12);
        impact_spawn(&effect, 0, diameter, terrain.materials[collision.material].kind, 0, 0xFFFFFFFF);
        effect.vy -= radius;
        impact_spawn(&effect, 2, diameter, terrain.materials[collision.material].kind, 0, 0xFFFFFFFE);
        return object_request_removal(object);
    }
    memcpy(piece->previous, point, sizeof(piece->previous));
    matrix_orthonormalize_forward(&piece->pose);
    memcpy(object->position, point, sizeof(object->position));
    return 0;
}

/* Type 13 textured geometry render callback */
void wreck_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view_matrix)
{
    FUNCTION_MARKER(0x8003680C, "SCUS_942.49");
    WRECK_PIECE *piece = &object->wreck;
    const VEHICLE_GROUP *group = piece->group;
    const VEHICLE_MESH_RANGE *range = &group->ranges[1];
    if ((uint32)range->face_count * 10 >= (uint32)(end - *cursor))
        return;
    MATRIX matrix;
    PushMatrix();
    CompMatrix(view_matrix, &piece->pose, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    xport_gte_write_data(0, (uint16)piece->previous[0] | (uint32)piece->previous[1] << 16);
    xport_gte_write_data(1, (uint16)piece->previous[2]);
    xport_gte_execute(0x480012);
    sint32 depth = xport_gte_read_data(16);
    if (depth > 0)
    {
        depth >>= 2;
        if (depth >= (sint32)frame_render.ordering_count)
            depth = frame_render.ordering_count - 1;
        uint32 *bucket = ordering_table + depth;
        if (!group->translated)
        {
            MATRIX pivot = {
                .m = {{4096, 0, 0},      {0, 4096, 0},      {0, 0, 4096}     },
                  .t = {-group->center[0], -group->center[1], -group->center[2]}
            };
            CompMatrix(&matrix, &pivot, &matrix);
        }
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        uint32 screen[63];
        if (range->vertex_count > 63)
            game_fail("Oversized wreck mesh");
        const uint8 *vertices = (const uint8 *)piece->model->vertices;
        for (sint32 i = 0; i < range->vertex_count; i += 3)
        {
            uint32 triple[6];
            memcpy(triple, vertices + (range->first_vertex + i) * sizeof(SVECTOR), sizeof(triple));
            for (uint32 index = 0; index < 6; ++index)
            {
                xport_gte_write_data(index, triple[index]);
            }
            xport_gte_execute(0x280030);
            for (uint32 index = 0; index < 3; ++index)
            {
                screen[i + index] = xport_gte_read_data(12 + index);
            }
        }
        for (sint32 i = 0; i < range->face_count; ++i)
        {
            const VEHICLE_FACE *face = &piece->model->faces[range->first_face + i];
            uint32 command = face->color >> 24 & 0x7f;
            if (command != 0x24 && command != 0x2c)
                continue;
            uint32 vertex_count = command == 0x24 ? 3 : 4;
            uint32 *packet = *cursor;
            for (uint32 index = 0; index < vertex_count; ++index)
            {
                uint32 vertex = face->vertices[index];
                if (vertex >= (uint32)range->vertex_count)
                    game_fail("Invalid wreck face");
                packet[2 + 2 * index] = screen[vertex];
            }
            uint32 uv0 = face->u0 | face->v0 << 8 | (uint32)face->clut << 16;
            uint32 uv1 = face->u1 | face->v1 << 8 | (uint32)face->page << 16;
            uint16 uv2 = face->u2 | face->v2 << 8;
            uint16 uv3 = face->u3 | face->v3 << 8;
            packet[1] = command << 24 | 0x0060707F;
            packet[3] = uv0;
            packet[5] = uv1;
            packet[7] = packet[7] & 0xFFFF0000 | uv2;
            if (command == 0x2c)
                packet[9] = packet[9] & 0xFFFF0000 | uv3;
            setlen(packet, command == 0x24 ? 7 : 9);
            *cursor = packet + (command == 0x24 ? 8 : 10);
            AddPrim(bucket, packet);
        }
    }
    PopMatrix();
}

uint32 debris_initialize(GAME_OBJECT *object, const DEBRIS_SPAWN *spawn)
{
    FUNCTION_MARKER(0x80036BBC, "SCUS_942.49");
    DEBRIS *debris = &object->debris;
    *debris = (DEBRIS){0};
    for (uint32 i = 0; i < 3; ++i)
    {
        debris->previous[i] = (sint16)spawn->center[i];
        debris->position[i] = (uint32)debris->previous[i] << 12;
    }
    uint32 gravity = vehicle_physics.gravity << 12;
    gravity = fixed_multiply_rounded(gravity, 8738, 18);
    debris->gravity = fixed_multiply_rounded(gravity, 8738, 18);
    vector_scale_wide(debris->velocity, spawn->velocity, 8738, 18);
    matrix_identity_rotation(&debris->transform);
    for (uint32 i = 0; i < 3; ++i)
    {
        debris->transform.t[i] = debris->previous[i];
    }
    SVECTOR random_axis = {0};
    random_axis.vx = (sint32)match_random() % 128 - 64;
    random_axis.vy = (sint32)match_random() % 128 - 64;
    random_axis.vz = (sint32)match_random() % 128 - 64;
    VectorNormalSS(&random_axis, &random_axis);
    sint16 direction[3] = {random_axis.vx, random_axis.vy, random_axis.vz};
    matrix_from_axis_angle(direction, (sint32)match_random() % 409, &debris->rotation);
    debris->timer = (sint32)match_random() % 4 + 1;
    const WORLD_FACE *face = spawn->face;
    uint32 indices[4];
    uint32 count = world_face_indices(face, indices);
    for (uint32 i = 0; i < count; ++i)
    {
        const SVECTOR *vertex = &spawn->vertices[indices[i]];
        SVECTOR *relative = &debris->vertices[i];
        relative->vx = (sint16)(vertex->vx - spawn->center[0]);
        relative->vy = (sint16)(vertex->vy - spawn->center[1]);
        relative->vz = (sint16)(vertex->vz - spawn->center[2]);
        sint32 x = relative->vx, y = relative->vy, z = relative->vz;
        sint32 radius = SquareRoot0(x * x + (uint32)(y * y) + z * z);
        if (debris->radius < radius)
            debris->radius = radius;
    }
    uint32 kind = face->colors[0] >> 24;
    uint32 stride = kind >= 52 ? 3 : 2;
    debris->packet[0] = (uint32)(kind == 36 ? 7 : kind == 60 ? 12 : 9) << 24;
    debris->packet[1] = face->colors[0];
    const WORLD_UV *uv = face->uv;
    debris->packet[3] = uv->first | (uint32)uv->clut << 16;
    debris->packet[3 + stride] = uv->second | (uint32)uv->page << 16;
    debris->packet[3 + 2 * stride] = uv->third;
    if (count == 4)
        debris->packet[3 + 3 * stride] = uv->fourth;
    if (kind >= 52)
    {
        for (uint32 i = 1; i < count; ++i)
        {
            debris->packet[1 + stride * i] = face->colors[i] & 0xFFFFFF;
        }
    }
    return 1;
}

void debris_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80037344, "SCUS_942.49");
    DEBRIS *debris = &object->debris;
    debris->velocity[1] += debris->gravity;
    for (uint32 i = 0; i < 3; ++i)
    {
        debris->position[i] += debris->velocity[i];
        debris->transform.t[i] = (sint32)(debris->position[i] + 2048) >> 12;
    }
    MulMatrix(&debris->transform, &debris->rotation);
    if ((sint32)--debris->timer > 0)
        return;
    debris->timer = 4;
    sint16 endpoint[3];
    SVECTOR impact = {0};
    WORLD_HIT collision;
    for (uint32 i = 0; i < 3; ++i)
    {
        endpoint[i] = (sint16)debris->transform.t[i];
    }
    if (world_trace_segment(debris->previous, endpoint, 0, &collision) == 1)
    {
        impact.vx = (sint16)((sint32)(collision.position[0] + 2048) >> 12);
        impact.vz = (sint16)((sint32)(collision.position[2] + 2048) >> 12);
        impact.vy = (sint16)((sint32)(collision.position[1] + 2048) >> 12);
        uint32 diameter = (uint32)debris->radius << 1;
        if (((sint32)match_random()) % 3 == 0)
        {
            uint32 kind = (match_random() & 1) ? 0xFFFFFFFE : 0xFFFFFFFF;
            impact_spawn(&impact, 0, diameter, terrain.materials[collision.material].kind, 0, kind);
            impact.vy = (sint16)(impact.vy - ((sint32)diameter >> 1));
        }
        if (!(match_random() & 3))
        {
            impact_spawn(&impact, 2, diameter, terrain.materials[collision.material].kind, 0, 0xFFFFFFFE);
        }
        object_request_removal(object);
        return;
    }
    memcpy(debris->previous, endpoint, sizeof(endpoint));
    matrix_orthonormalize_forward(&debris->transform);
    memcpy(object->position, endpoint, sizeof(endpoint));
}

void debris_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x800375AC, "SCUS_942.49");
    uint32 *packet = *cursor;
    if (end - packet <= 13)
        return;
    PushMatrix();
    DEBRIS *debris = &object->debris;
    MATRIX matrix = {0};
    CompMatrix(view, &debris->transform, &matrix);
    uint32 controls[8], vertices[8];
    memcpy(controls, &matrix, sizeof(controls));
    memcpy(vertices, debris->vertices, sizeof(vertices));
    for (uint32 index = 0; index < 8; ++index)
    {
        xport_gte_write_control(index, controls[index]);
    }
    for (uint32 index = 0; index < 6; ++index)
    {
        xport_gte_write_data(index, vertices[index]);
    }
    xport_gte_execute(0x4A280030);
    uint32 kind = debris->packet[1] >> 24;
    uint32 packet_words = kind == 36 ? 8 : kind == 60 ? 13 : 10;
    memcpy(packet, debris->packet, packet_words * sizeof(*packet));
    xport_gte_execute(0x4B58002D);
    uint32 stride = kind >= 52 ? 3 : 2;
    packet[2] = xport_gte_read_data(12);
    packet[2 + stride] = xport_gte_read_data(13);
    packet[2 + stride * 2] = xport_gte_read_data(14);
    sint32 depth = xport_gte_read_data(7);
    uint32 quad = kind == 44 || kind == 60;
    if (quad)
    {
        xport_gte_write_data(0, vertices[6]);
        xport_gte_write_data(1, vertices[7]);
        xport_gte_execute(0x4A180001);
    }
    if (depth <= 0)
    {
        PopMatrix();
        return;
    }
    if (depth >= (sint32)frame_render.ordering_count)
        depth = frame_render.ordering_count - 1;
    if (quad)
        packet[2 + stride * 3] = xport_gte_read_data(14);
    setlen(packet, packet_words - 1);
    AddPrim(ordering_table + depth, packet);
    *cursor = packet + packet_words;
    PopMatrix();
}
