#include "game.h"
#include "online.h"

uint32 billboard_advance_angle(GAME_OBJECT *object, const SVECTOR *position);
uint32 prop_random_direction(SVECTOR *output);

void portal_update(GAME_OBJECT *object)
{
    /* Original update immediately returns */
}

/* Original leaf constructor omitted from the IDA function exports */
uint32 portal_initialize(GAME_OBJECT *object, const WORLD_OBJECT *record)
{
    FUNCTION_MARKER(0x8002C2B4, "SCUS_942.49");
    object->portal = &record->portal;
    memcpy(object->position, record->portal.position, sizeof(object->position));
    object->radius = record->portal.radius;
    return 1;
}

GAME_OBJECT *prop_get_aiming(void)
{
    FUNCTION_MARKER(0x800354B0, "SCUS_942.49");
    return terrain.aiming_prop;
}

/* canonical SCUS_942.49 0x800354BC..0x800355EC; full raw MIPS reviewed, no pseudocode export */
uint32 prop_initialize(GAME_OBJECT *object, const WORLD_OBJECT *record)
{
    FUNCTION_MARKER(0x800354BC, "SCUS_942.49");
    const PROP_RECORD *prop = &record->prop;
    object->prop.record = prop;
    MATRIX *matrix = &object->prop.transform;
    *matrix = (MATRIX){0};
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        matrix->m[axis][axis] = 4096;
        matrix->t[axis] = prop->position[axis];
        object->position[axis] = prop->position[axis];
    }
    sint32 minimum = matrix->t[1] - 4096;
    object->prop.minimum_y = (sint16)(minimum < -30720 ? -30720 : minimum);
    object->prop.age = 0;
    object->prop.health = prop->health;
    if (!prop->health || prop->health == 255)
    {
        object->prop.health = 255;
        object->radius = 0;
    }
    else
        object->radius = (prop->size * 3072u + 2048) >> 12;
    if (prop->mode == 1)
        terrain.aiming_prop = object;
    return 1;
}

uint32 prop_random_direction(SVECTOR *output)
{
    FUNCTION_MARKER(0x800355EC, "SCUS_942.49");
    uint32 random;
    output->vx = (sint16)(1023 - (match_random() & 2047));
    output->vy = (sint16)(255 - (match_random() & 511));
    random = match_random() & 2047;
    output->vz = (sint16)(1023 - random);
    return random;
}

uint32 prop_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8003564C, "SCUS_942.49");
    if (!object->prop.health)
        return object_request_removal(object);
    const PROP_RECORD *prop = object->prop.record;
    MATRIX *matrix = &object->prop.transform;
    SVECTOR direction = {0};
    if (prop->mode == 1)
    {
        GAME_OBJECT *owner = NULL;
        for (sint32 i = 0; i < (sint32)match_settings.registry.count; ++i)
        {
            GAME_OBJECT *candidate = match_settings.registry.vehicles[i];
            if (candidate->vehicle.weapons[10].ammo)
            {
                owner = candidate;
                break;
            }
        }
        if (owner)
        {
            sint32 best_distance = 0x7FFFFFFF;
            GAME_OBJECT *target = NULL;
            for (sint32 i = 0; i < (sint32)match_settings.registry.count; ++i)
            {
                GAME_OBJECT *candidate = match_settings.registry.vehicles[i];
                if (candidate == owner)
                    continue;
                sint32 distance = approximate_length_3d(candidate->position[0] - prop->position[0], candidate->position[1] - prop->position[1], candidate->position[2] - prop->position[2]);
                if (distance < best_distance)
                {
                    best_distance = distance;
                    target = candidate;
                }
            }
            if (target)
            {
                direction.vx = (sint16)(target->position[0] - prop->position[0]);
                direction.vy = (sint16)(target->position[1] - prop->position[1]);
                direction.vz = (sint16)(target->position[2] - prop->position[2]);
                VectorNormalSS(&direction, &direction);
                matrix->m[0][2] = direction.vx;
                matrix->m[1][2] = direction.vy;
                matrix->m[2][2] = direction.vz;
                matrix->m[1][0] = 0;
                matrix->m[0][0] = direction.vz;
                matrix->m[2][0] = (sint16)-direction.vx;
                matrix_orthonormalize(matrix, 2, 0);
            }
        }
    }
    else if (prop->mode == 2)
    {
        uint32 delta[3];
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            delta[axis] = object->position[axis] - prop->position[axis];
        }
        sint32 distance = (sint32)gte_vector_length(delta) / 2;
        uint32 refresh = 1;
        if (distance < prop->range && object->prop.minimum_y < matrix->t[1] && prop->position[1] >= matrix->t[1])
        {
            refresh = (sint32)object->prop.age % 120 == 0;
            if (refresh)
                prop_random_direction(&direction);
        }
        else
        {
            direction.vx = (sint16)(0 - delta[0]);
            direction.vy = (sint16)(0 - delta[1]);
            direction.vz = (sint16)(0 - delta[2]);
        }
        if (refresh)
        {
            VectorNormalSS(&direction, &direction);
            if (!direction.vx && !direction.vy && !direction.vz)
            {
                prop_random_direction(&direction);
                VectorNormalSS(&direction, &direction);
            }
            sint32 random = match_random();
            uint32 speed = (uint32)prop->speed + ((uint32)prop->speed >> 1) - ((uint32)prop->speed ? random % prop->speed : random);
            sint16 components[3] = {direction.vx, direction.vy, direction.vz};
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                sint32 product = components[axis] * speed + 2048;
                object->prop.velocity[axis] = (sint16)(product >> 12);
            }
        }
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            matrix->t[axis] = (uint32)matrix->t[axis] + object->prop.velocity[axis];
            object->position[axis] = (sint16)matrix->t[axis];
        }
    }
    if (prop->mode != 1)
    {
        if (prop->rotation[0])
            RotMatrixX(prop->rotation[0], matrix);
        if (prop->rotation[1])
            RotMatrixY(prop->rotation[1], matrix);
        if (prop->rotation[2])
            RotMatrixZ(prop->rotation[2], matrix);
    }
    ++object->prop.age;
    return matrix_orthonormalize_forward(matrix);
}

void prop_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80035B68, "SCUS_942.49");
    MATRIX matrix;
    PushMatrix();
    CompMatrix(view, &object->prop.transform, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    const PROP_RECORD *prop = object->prop.record;
    world_draw_primitives(prop->primitives, prop->count, ordering_table, cursor, end);
    PopMatrix();
}

uint32 prop_release(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80035C00, "SCUS_942.49");
    if (online_applying)
    {
        if (terrain.aiming_prop == object)
            terrain.aiming_prop = NULL;
        return 1;
    }
    sint32 x = object->position[0];
    sint32 y = object->position[1];
    sint32 z = object->position[2];
    uint32 difference = 1 - ((uint32)1 << (object->radius & 31));
    uint32 range = 1 - (difference & (sint32)difference >> 31);
    uint32 midpoint = range + ((sint32)(range + (range >> 31)) >> 1);
    uint32 delay = 0;
    for (uint32 index = 0; index < 8; ++index)
    {
        sint32 random = match_random();
        sint32 offset = 512 - random % 1024;
        random = match_random();
        uint32 power = midpoint - random % (sint32)range;
        object_create(12, (const uint32[]){delay, TIMER_SPAWN_EFFECTS, 5, (uint32)(sint16)(x + offset), (uint32)(sint16)(y + offset), (uint32)(sint16)(z + offset), 0, power});
        delay += 15;
    }
    if (object->prop.record->mode == 1)
        terrain.aiming_prop = NULL;
    return 1;
}

uint32 billboard_initialize(GAME_OBJECT *object, const WORLD_OBJECT *record)
{
    FUNCTION_MARKER(0x80035D74, "SCUS_942.49");
    const BILLBOARD_RECORD *billboard = &record->billboard;
    object->billboard.record = billboard;
    memcpy(object->position, billboard->position, sizeof(object->position));
    const SVECTOR *origin = billboard->vertices;
    for (uint32 axis = 0; axis < 2; ++axis)
    {
        const SVECTOR *corner = &billboard->vertices[axis + 1];
        uint32 delta[3] = {corner->vx - origin->vx, corner->vy - origin->vy, corner->vz - origin->vz};
        sint16 length = (sint16)gte_vector_length(delta);
        if (axis == 0)
            object->billboard.width = length;
        else
            object->billboard.height = length;
    }
    object->billboard.angle = 0;
    return 1;
}

uint32 billboard_advance_angle(GAME_OBJECT *object, const SVECTOR *position)
{
    FUNCTION_MARKER(0x80035E98, "SCUS_942.49");
    uint32 angle_word = (uint16)object->billboard.angle;
    if (object->billboard.angle != 0)
    {
        uint32 sum = angle_word + object->billboard.record->speed;
        sint16 narrowed = (sint16)sum;
        uint32 result = narrowed < 4097;
        object->billboard.angle = narrowed;
        if (narrowed >= 4097)
        {
            result = sum - 4096;
            object->billboard.angle = (sint16)result;
        }
        return result;
    }
    uint32 viewer = frame_render.viewer;
    GAME_CAMERA *camera = &frame_render.cameras[viewer];
    uint32 dx = position->vx - camera->position[0];
    uint32 dz = position->vz - camera->position[2];
    uint32 absolute_x = (sint32)dx < 0 ? 0 - dx : dx;
    uint32 absolute_z = (sint32)dz < 0 ? 0 - dz : dz;
    uint32 difference = absolute_x - absolute_z;
    uint32 selected = difference & (sint32)difference >> 31;
    uint32 half = (sint32)(selected + absolute_z) / 2;
    object->billboard.angle = (sint16)(absolute_x - selected + half);
    return half;
}

uint32 billboard_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80035F60, "SCUS_942.49");
    const BILLBOARD_RECORD *record = object->billboard.record;
    if (record->mode == 2)
        return billboard_draw_quad(record->vertices, record->color, record->uv, ordering_table, cursor, record->blend, end, 0);
    SVECTOR vertices[4] = {
        {0},
    };
    sint32 width = object->billboard.width;
    vertices[0].vx = vertices[2].vx = (sint16)(-width / 2);
    vertices[1].vx = vertices[3].vx = (sint16)(width / 2);
    sint32 height = object->billboard.height;
    vertices[0].vy = vertices[1].vy = (sint16)(-height / 2);
    vertices[2].vy = vertices[3].vy = (sint16)(height / 2);
    PushMatrix();
    SVECTOR position = {0};
    MATRIX matrix = {0};
    VECTOR translated;
    sint32 flags;
    position.vx = object->position[0];
    position.vy = object->position[1];
    position.vz = object->position[2];
    RotTrans(&position, &translated, &flags);
    matrix.t[0] = translated.vx;
    matrix.t[1] = translated.vy;
    matrix.t[2] = translated.vz;
    matrix.m[0][0] = 4096;
    matrix.m[1][1] = 4096;
    matrix.m[2][2] = 4096;
    if (match_settings.pause_player == 0 && record->mode == 1)
    {
        billboard_advance_angle(object, &position);
        RotMatrixZ(object->billboard.angle, &matrix);
    }
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    uint32 result = billboard_draw_quad(vertices, record->color, record->uv, ordering_table, cursor, record->blend, end, 0);
    PopMatrix();
    return result;
}

uint32 portal_teleport(GAME_OBJECT *vehicle, GAME_OBJECT *source)
{
    MATRIX matrix;
    sint32 player;
    FUNCTION_MARKER(0x8004B75C, "SCUS_942.49");
    const PORTAL_RECORD *portal = source->portal;
    matrix.t[0] = portal->destination.vx;
    matrix.t[1] = portal->destination.vy;
    matrix.t[2] = portal->destination.vz;
    matrix.m[0][2] = portal->direction.vx;
    matrix.m[1][2] = portal->direction.vy;
    matrix.m[2][2] = portal->direction.vz;
    matrix.m[1][0] = 0;
    matrix.m[0][0] = portal->direction.vz;
    matrix.m[2][0] = (sint16)-portal->direction.vx;
    matrix_orthonormalize(&matrix, 2, 0);
    /* established consumers discard matrix padding */
    memset((uint8 *)&matrix + 18, 0, 2);
    vehicle_set_pose(vehicle, &matrix);
    player = vehicle->vehicle.player;
    if (player < (sint32)match_settings.local_players)
        frame_render.cameras[player].reset = 1;
    vehicle_refresh_portal_route(vehicle);
    object_create(22, &(const SOUND_SPAWN){.sample = 11, .flags = 5, .owner = vehicle, .pitch = 1600});
    return 1;
}

void prop_on_destroyed(GAME_OBJECT *trigger, GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8004B85C, "SCUS_942.49");
    if ((sint16)trigger->prop.health > 0)
        return;
    if (!vehicle_is_registered(vehicle) || vehicle->vehicle.role != 1)
        return;
    uint32 amount = vehicle->vehicle.max_health;
    vehicle->vehicle.weapons[15].ammo = 8;
    vehicle_apply_damage(vehicle, 0, 0 - amount, 0, 0);
    object_create(22, &(const SOUND_SPAWN){.sample = 32, .flags = 0});
}
