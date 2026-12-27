#include "game.h"
#include "psx_spu.h"

GAME_OBJECT *lightning_find_bolt(GAME_OBJECT *object, GAME_OBJECT *target, uint32 *index_output);
uint32 bolt_rebuild(GAME_OBJECT *object);
uint32 lightning_available_slot(GAME_OBJECT *object);
uint32 pulse_emitter_aim(GAME_OBJECT *object);

/* Rounded low-word product used by the original ring vertices */
static sint16 ring_coordinate(sint32 value, sint32 scale)
{
    return (sint32)(value * (uint32)scale + 2048) >> 12;
}

uint32 ring_initialize(GAME_OBJECT *effect, const RING_SPAWN *spawn)
{
    FUNCTION_MARKER(0x80027FE0, "SCUS_942.49");
    SHOCK_RING *ring = &effect->ring;
    *ring = (SHOCK_RING){.owner = spawn->owner, .exclude_owner = spawn->exclude_owner, .height = spawn->height < 8 ? 8 : spawn->height, .inner_scale = spawn->inner_scale < 0 ? 0 : spawn->inner_scale, .expansion = spawn->expansion < 32 ? 32 : spawn->expansion, .lifetime = spawn->lifetime < 1 ? 1 : spawn->lifetime, .push = spawn->push, .lift = spawn->lift, .damage = (sint32)(spawn->push + spawn->lift) / 4};
    ring->slow_expansion = ring->expansion / 4;
    if (ring->slow_expansion < 16)
        ring->slow_expansion = 16;
    if (spawn->velocity)
    {
        ring->velocity = *spawn->velocity;
        ring->moving = 1;
    }
    if (spawn->sprite != RING_UNTEXTURED)
    {
        if (spawn->sprite >= 8)
            game_fail("Invalid ring sprite");
        ring->texture = terrain.effect_sprites[spawn->sprite].frames[0];
    }
    ring->transform = spawn->pose ? *spawn->pose
                                  : (MATRIX){
                                        .m = {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}}
    };
    ring->transform.t[0] = effect->position[0] = spawn->position.vx;
    ring->transform.t[1] = effect->position[1] = spawn->position.vy;
    ring->transform.t[2] = effect->position[2] = spawn->position.vz;
    effect->radius = 1;
    for (uint32 shift = 0; shift < 24; shift += 8)
    {
        ring->fade |= ((spawn->color >> shift & 255) / ring->lifetime) << shift;
    }
    object_create(22,
                  &(const SOUND_SPAWN){
                      .sample = 26, .flags = 22, .position = {spawn->position.vx, spawn->position.vy, spawn->position.vz},
                              .pitch = 1200
    });
    ring->color = spawn->color;
    return effect_create_proxies(effect, effect->position);
}

void ring_update(GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x80028354, "SCUS_942.49");
    SHOCK_RING *ring = &effect->ring;
    ++ring->age;
    ring->color -= ring->fade;
    ring->radius += ring->age < ring->lifetime / 4 ? ring->expansion : ring->slow_expansion;
    effect->radius = ring->radius;
    ring->transform.t[0] = (uint32)ring->transform.t[0] + ring->velocity.vx;
    ring->transform.t[1] = (uint32)ring->transform.t[1] + ring->velocity.vy;
    ring->transform.t[2] = (uint32)ring->transform.t[2] + ring->velocity.vz;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        effect->position[axis] = (sint16)ring->transform.t[axis];
    }
    if (ring->age > ring->lifetime)
    {
        effect_remove_proxies(effect);
        object_request_removal(effect);
    }
    else if (ring->moving)
    {
        effect_remove_proxies(effect);
        if (!effect_create_proxies(effect, effect->position))
            object_request_removal(effect);
    }
    else
        effect_clear_hits(effect);
}

void ring_release(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x800284C8, "SCUS_942.49");
}

uint32 ring_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view_matrix)
{
    SVECTOR vertices[4] = {0};
    MATRIX matrix;
    uint32 result = 0;
    FUNCTION_MARKER(0x800284D0, "SCUS_942.49");
    SHOCK_RING *ring = &object->ring;
    sint32 outer = ring->radius;
    sint32 inner = (sint32)(ring->inner_scale * (uint32)outer + 2048) >> 12;
    uint32 colors[4] = {ring->color, ring->color, ring->color, ring->color};
    PushMatrix();
    CompMatrix(view_matrix, &ring->transform, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    vertices[0].vx = ring_coordinate(4096, outer);
    vertices[2].vx = ring_coordinate(4096, inner);
    vertices[2].vy = -ring->height;
    const WORLD_UV *texture = ring->texture;
    for (uint32 index = 1; index <= 32; ++index)
    {
        sint32 angle = (index & 31) * 128;
        sint32 x = rcos(angle);
        sint32 z = -rsin(angle);
        vertices[1].vx = ring_coordinate(x, outer);
        vertices[1].vz = ring_coordinate(z, outer);
        vertices[3].vx = ring_coordinate(x, inner);
        vertices[3].vy = -ring->height;
        vertices[3].vz = ring_coordinate(z, inner);
        if (texture)
        {
            result = billboard_draw_quad(vertices, colors[0], texture, ordering_table, cursor, 1, end, 200);
        }
        else
            result = draw_gouraud_quad(vertices, colors, ordering_table, cursor, 1, end, 200);
        vertices[0] = vertices[1];
        vertices[2] = vertices[3];
    }
    PopMatrix();
    return result;
}

uint32 vortex_release(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002F938, "SCUS_942.49");
    SVECTOR position = {object->position[0], object->position[1] - 100, object->position[2], 0};
    object_create(9, &(const RING_SPAWN){position, 0x400000, 48, 1024, 384, 15, object->vortex.owner, RING_UNTEXTURED, 2048, 800});
    position.vy -= 100;
    return impact_detonate(&position);
}

uint32 vortex_initialize(GAME_OBJECT *effect, const VORTEX_SPAWN *spawn)
{
    FUNCTION_MARKER(0x8002F9F8, "SCUS_942.49");
    const SVECTOR *position = &spawn->position;
    sint32 height = world_ground_height_from(position->vx, position->vy, position->vz);
    effect->vortex = (VORTEX){
        .owner = spawn->owner, .scale = 512, .angular_speed = 40960, .pitch = 1200, .transform = {.m = {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}}, .t = {position->vx, height, position->vz}}
    };
    effect->position[0] = position->vx;
    effect->position[1] = (sint16)height;
    effect->position[2] = position->vz;
    effect->radius = 2048;
    GAME_OBJECT *sound = object_create(22, &(const SOUND_SPAWN){.sample = 4, .flags = 13, .owner = effect, .pitch = effect->vortex.pitch, .volume = 255});
    if (effect_create_proxies(effect, &position->vx))
        return 1;
    if (sound)
    {
        sound->sound.owner = NULL;
        sound->sound.flags &= ~32;
        object_request_removal(sound);
    }
    return 0;
}

uint32 vortex_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002FAF8, "SCUS_942.49");
    VORTEX *vortex = &object->vortex;
    if (vortex->angular_speed <= 0x1FFFFF)
        vortex->angular_speed += 16384;
    SVECTOR rotation = {0, (sint16)vortex->angle, 0, 0};
    MATRIX *matrix = &vortex->transform;
    RotMatrix(&rotation, matrix);
    vortex->angle += (vortex->angular_speed + 2048) >> 12;
    if (vortex->angle > 4096)
        vortex->angle -= 4096;
    vortex->color = (uint32)(((matrix->m[0][2] < 0 ? -matrix->m[0][2] : (sint32)matrix->m[0][2]) - 1) / 16) << 16 | (uint32)(((matrix->m[2][2] < 0 ? -matrix->m[2][2] : (sint32)matrix->m[2][2]) - 1) / 16) << 8;
    for (uint32 row = 0; row < 3; ++row)
    {
        for (uint32 column = 0; column < 3; ++column)
        {
            uint32 product = matrix->m[row][column] * vortex->scale;
            matrix->m[row][column] = (product + 2048) >> 12;
        }
    }
    if (++vortex->age >= 181)
    {
        effect_remove_proxies(object);
        return object_request_removal(object);
    }
    if (vortex->scale < 0x7F80)
        vortex->scale += 128;
    effect_clear_hits(object);
    uint32 enhanced = cheat_enabled(12);
    sint32 limit = enhanced ? 19998 : 9999;
    uint32 next_volume = (uint16)vortex->pitch + (enhanced ? 80 : 40);
    if (vortex->pitch < limit)
    {
        vortex->pitch = next_volume;
        GAME_OBJECT *handle = sound_find(object, 4);
        if (handle)
            return sound_set_pitch(handle, vortex->pitch);
        return 0;
    }
    return next_volume;
}

void vortex_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x8002FD9C, "SCUS_942.49");
    MATRIX matrix;
    PushMatrix();
    CompMatrix(view, &object->vortex.transform, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    effect_draw_tinted_mesh(&terrain.effect_meshes[2], object->vortex.color, ordering_table, cursor, end);
    PopMatrix();
}

/* canonical SCUS_942.49 0x8002FE44..0x8002FFAC; full raw MIPS reviewed, no pseudocode export */
uint32 pulse_initialize(GAME_OBJECT *object, const PULSE_EMITTER *emitter)
{
    FUNCTION_MARKER(0x8002FE44, "SCUS_942.49");
    if (emitter->frame >= terrain.effect_sprites[2].count)
        game_fail("Invalid Thumper pulse frame");
    object->pulse = (THUMPER_PULSE){.owner = emitter->owner, .transform = emitter->transform, .position = emitter->position, .velocity = emitter->velocity, .texture = terrain.effect_sprites[2].frames[emitter->frame], .width = PULSE_WIDTH, .color = 0x404040};
    object->radius = PULSE_WIDTH;
    return 1;
}

uint32 pulse_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002FFAC, "SCUS_942.49");
    WORLD_HIT collision;
    THUMPER_PULSE *pulse = &object->pulse;
    SVECTOR previous = pulse->position;
    SVECTOR *current = &pulse->position;
    gte_add_scaled_short(&current->vx, 136, &pulse->velocity.vx, &current->vx);
    pulse->transform.t[0] = object->position[0] = (previous.vx + current->vx) / 2;
    pulse->transform.t[1] = object->position[1] = (previous.vy + current->vy) / 2;
    pulse->transform.t[2] = object->position[2] = (previous.vz + current->vz) / 2;
    uint32 delta[3] = {current->vx - previous.vx, current->vy - previous.vy, current->vz - previous.vz};
    sint32 half_length = (sint32)gte_vector_length(delta) / 2;
    object->radius = half_length > PULSE_WIDTH ? half_length : PULSE_WIDTH;
    if (world_trace_segment(&previous.vx, &current->vx, 0, &collision) == 1)
    {
        if (collision.sector != 0xFFFFFFFF)
            world_damage_sector(PULSE_DAMAGE, collision.sector, current);
    }
    else
    {
        const uint32 fade = 64 / PULSE_LIFETIME;
        pulse->width += 32;
        pulse->color -= fade << 16 | fade << 8 | fade;
        if (pulse->age++ <= PULSE_LIFETIME)
            return pulse->color;
    }
    return object_request_removal(object);
}

void pulse_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80030184, "SCUS_942.49");
    THUMPER_PULSE *pulse = &object->pulse;
    MATRIX matrix;
    SVECTOR corners[4] = {0};
    PushMatrix();
    CompMatrix(view, &pulse->transform, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    corners[2].vx = corners[0].vx = -pulse->width / 2;
    corners[3].vx = corners[1].vx = pulse->width / 2;
    corners[1].vy = corners[0].vy = -PULSE_HEIGHT / 2;
    corners[3].vy = corners[2].vy = PULSE_HEIGHT / 2;
    billboard_draw_quad(corners, pulse->color, pulse->texture, ordering_table, cursor, 1, end, 64);
    PopMatrix();
}

/* canonical SCUS_942.49 0x800302C4..0x800302CC; exact empty cleanup family */
void pulse_finish(void)
{
    FUNCTION_MARKER(0x800302C4, "SCUS_942.49");
}

uint32 pulse_emitter_initialize(GAME_OBJECT *object, GAME_OBJECT *const *owner)
{
    FUNCTION_MARKER(0x800302CC, "SCUS_942.49");
    object->pulse_emitter = (PULSE_EMITTER){.owner = *owner};
    return pulse_emitter_aim(object);
}

uint32 pulse_emitter_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80030348, "SCUS_942.49");
    if (!pulse_emitter_aim(object))
        return object_request_removal(object);
    PULSE_EMITTER *emitter = &object->pulse_emitter;
    if (emitter->age >= PULSE_COUNT)
        return object_request_removal(object);
    ++emitter->age;
    if (++emitter->frame >= terrain.effect_sprites[2].count)
        emitter->frame = 0;
    return object_create(29, emitter) != NULL;
}

uint32 pulse_emitter_aim(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80030410, "SCUS_942.49");
    PULSE_EMITTER *emitter = &object->pulse_emitter;
    GAME_OBJECT *vehicle = emitter->owner;
    if (!vehicle || !vehicle_is_registered(vehicle))
        return 0;
    emitter->transform = vehicle->vehicle.pose;
    vehicle_muzzle_position(vehicle, 2, &emitter->position);
    sint16 direction[3] = {emitter->transform.m[0][2], emitter->transform.m[1][2], emitter->transform.m[2][2]};
    uint32 velocity[3];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 a = vehicle->vehicle.particles[7].velocity[axis];
        uint32 b = vehicle->vehicle.particles[6].velocity[axis];
        velocity[axis] = (sint32)(a + b) / 2;
    }

    uint32 projection = vector_dot_normal(velocity, (const uint16 *)direction);
    gte_scale_q12(velocity, ((sint32)(projection + 2048) >> 12) + 4000, direction);
    emitter->velocity = (SVECTOR){velocity[0], velocity[1], velocity[2], 0};
    return 1;
}

/* Original SCUS_942.49 0x80030558, reviewed empty return body */
void pulse_emitter_finish(void)
{
    FUNCTION_MARKER(0x80030558, "SCUS_942.49");
}

uint32 rain_initialize(GAME_OBJECT *object, const RAIN_SPAWN *spawn)
{
    FUNCTION_MARKER(0x800312F0, "SCUS_942.49");
    object->rain = (RAIN_FRAGMENT){.position = spawn->position, .velocity = spawn->velocity};
    object->radius = 100;
    return 1;
}

uint32 rain_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8003138C, "SCUS_942.49");
    RAIN_FRAGMENT *rain = &object->rain;
    SVECTOR previous = rain->position;
    SVECTOR *current = &rain->position;
    gte_add_scaled_short(&current->vx, 136, &rain->velocity.vx, &current->vx);
    object->position[0] = (previous.vx + current->vx) / 2;
    object->position[1] = (previous.vy + current->vy) / 2;
    object->position[2] = (previous.vz + current->vz) / 2;
    uint32 delta[3] = {current->vx - previous.vx, current->vy - previous.vy, current->vz - previous.vz};
    object->radius = (sint32)gte_vector_length(delta) / 2;
    rain->velocity.vy += PROJECTILE_GRAVITY;
    WORLD_HIT collision;
    if (world_trace_segment(&previous.vx, &current->vx, 0, &collision) == 1)
    {
        const SVECTOR axis = {0, -700, 0, 0};
        if (collision.sector != 0xFFFFFFFF)
            world_damage_sector(800, collision.sector, current);
        impact_ignite(current, 0, 128, 8, 1, 800, terrain.materials[collision.material].kind, &axis, 0xFFFFFFFF);
        return object_request_removal(object);
    }
    SVECTOR direction = {0};
    VectorNormalSS(&rain->velocity, &direction);
    MATRIX *matrix = &rain->transform;
    matrix->t[0] = current->vx;
    matrix->t[1] = current->vy;
    matrix->t[2] = current->vz;
    matrix->m[0][2] = direction.vx;
    matrix->m[1][2] = direction.vy;
    matrix->m[2][2] = direction.vz;
    matrix->m[1][0] = 0;
    matrix->m[0][0] = direction.vz;
    matrix->m[2][0] = -direction.vx;
    matrix_orthonormalize(matrix, 2, 0);
    if (rain->timer >= 2)
    {
        if (++rain->frame >= terrain.effect_animations[3].count)
            rain->frame = 0;
        rain->timer = 0;
    }
    return ++rain->timer;
}

uint32 rain_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    MATRIX matrix;
    SVECTOR vertices[4] = {
        {-70, 0, -400, 0},
        {70,  0, -400, 0},
        {-70, 0, 0,    0},
        {70,  0, 0,    0},
    };
    FUNCTION_MARKER(0x8003163C, "SCUS_942.49");
    const EFFECT_ANIMATION *sprite = &terrain.effect_sprites[0];
    RAIN_FRAGMENT *rain = &object->rain;
    billboard_draw_sprite(&rain->position, sprite->width, sprite->height, 0x80808080, sprite->frames[0], ordering_table, cursor, 1, end);
    PushMatrix();
    CompMatrix(view, &rain->transform, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    const WORLD_UV *texture = terrain.effect_animations[3].frames[rain->frame];
    uint32 result = billboard_draw_quad(vertices, 0x808080, texture, ordering_table, cursor, 1, end, 64);
    PopMatrix();
    return result;
}

void rain_release(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80031774, "SCUS_942.49");
    /* Original destructor immediately returns */
}

SVECTOR *ring_project_velocity(GAME_OBJECT *vehicle, SVECTOR *output)
{
    FUNCTION_MARKER(0x80032C64, "SCUS_942.49");
    uint32 velocity[3];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 first = vehicle->vehicle.particles[7].velocity[axis];
        uint32 second = vehicle->vehicle.particles[6].velocity[axis];
        velocity[axis] = (sint32)(first + second) / 2;
    }
    SVECTOR direction = {0};
    direction.vx = vehicle->vehicle.pose.m[0][2];
    direction.vy = vehicle->vehicle.pose.m[1][2];
    direction.vz = vehicle->vehicle.pose.m[2][2];

    uint32 projection = vector_dot_normal(velocity, (const uint16 *)&direction.vx);
    gte_scale_q12(velocity, (sint32)(projection + 2048) >> 12, &direction.vx);
    direction.vx = velocity[0];
    direction.vy = velocity[1];
    direction.vz = velocity[2];
    output->vx = output->vy = output->vz = 0;
    gte_add_scaled_short(&output->vx, 136, &direction.vx, &output->vx);
    return output;
}

uint32 bolt_rebuild(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80033F18, "SCUS_942.49");
    LIGHTNING_BOLT *bolt = &object->bolt;
    GAME_OBJECT *source = bolt->source;
    GAME_OBJECT *target = bolt->target;
    SVECTOR endpoint = {0};
    if (target && vehicle_is_registered(target))
    {
        endpoint.vx = target->position[0];
        endpoint.vy = target->position[1];
        endpoint.vz = target->position[2];
    }
    else
    {
        sint32 angle = bolt->frame << 7;
        sint32 c = rcos(angle);
        sint32 s = rsin(angle);
        SVECTOR offset = {(sint32)(((uint32)c << 10) + 2048) >> 12, 64, (sint32)(((uint32)s << 10) + 2048) >> 12, 0};
        ApplyMatrixSV(&source->lightning.transform, &offset, &endpoint);
        endpoint.vx += source->position[0];
        endpoint.vy += source->position[1];
        endpoint.vz += source->position[2];
    }
    MATRIX *matrix = &bolt->transform;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        matrix->t[axis] = source->position[axis];
    }
    VECTOR direction = {endpoint.vx - matrix->t[0], endpoint.vy - matrix->t[1], endpoint.vz - matrix->t[2], 0};
    sint32 length = gte_vector_length((const uint32 *)&direction.vx);
    sint32 spread = length / 2;
    if (spread < 40)
        spread = 40;
    sint32 minimum_step = length / 16;
    if (minimum_step < 40)
        minimum_step = 40;
    bolt->points[0] = (SVECTOR){0};
    bolt->count = 1;
    uint32 distance = 0;
    while (bolt->count < 15 && (sint32)distance < length)
    {
        sint32 step = (sint32)match_random() % spread;
        if (step < minimum_step)
            step = minimum_step;
        distance += step;
        SVECTOR *point = &bolt->points[bolt->count++];
        if ((sint32)distance >= length)
        {
            point->vx = 0;
            point->vz = 0;
            distance = length;
        }
        else
        {
            point->vx = (sint32)match_random() % (spread / 8);
            point->vz = (sint32)match_random() % (spread / 8);
        }
        point->vy = distance;
    }
    VectorNormal(&direction, &direction);
    matrix->m[0][1] = direction.vx;
    matrix->m[1][1] = direction.vy;
    matrix->m[2][1] = direction.vz;
    matrix->m[1][0] = 0;
    matrix->m[0][0] = direction.vz;
    matrix->m[2][0] = 0u - direction.vx;
    matrix_orthonormalize(matrix, 1, 0);
    object->position[0] = endpoint.vx;
    object->position[1] = endpoint.vy;
    object->position[2] = endpoint.vz;
    return ++bolt->frame;
}

uint32 bolt_initialize(GAME_OBJECT *object, const BOLT_SPAWN *spawn)
{
    FUNCTION_MARKER(0x8003431C, "SCUS_942.49");
    object->bolt = (LIGHTNING_BOLT){.source = spawn->source, .target = spawn->target, .damage = spawn->source->lightning.damage};
    object->radius = 128;
    bolt_rebuild(object);
    return 1;
}

uint32 bolt_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80034388, "SCUS_942.49");
    bolt_rebuild(object);
    return ++object->bolt.frame;
}

void bolt_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x800343BC, "SCUS_942.49");
    MATRIX matrix;
    LIGHTNING_BOLT *bolt = &object->bolt;
    PushMatrix();
    CompMatrix(view, &bolt->transform, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    for (uint32 index = 1; index < bolt->count; ++index)
    {
        SVECTOR corners[4] = {bolt->points[index - 1], bolt->points[index - 1], bolt->points[index], bolt->points[index]};
        if (index != 1)
            corners[1].vx += 32;
        corners[3].vx += 32;
        const WORLD_UV *texture = terrain.effect_sprites[3].frames[0];
        billboard_draw_quad(corners, 0x808080, texture, ordering_table, cursor, 1, end, 200);
    }
    PopMatrix();
}

uint32 lightning_initialize(GAME_OBJECT *object, const LIGHTNING_SPAWN *spawn)
{
    FUNCTION_MARKER(0x80034560, "SCUS_942.49");
    LIGHTNING *lightning = &object->lightning;
    *lightning = (LIGHTNING){.owner = spawn->owner, .mobile = spawn->owner != NULL, .radius = spawn->radius, .force_y = spawn->force_y, .damage = spawn->damage, .phase = 0};
    GAME_OBJECT *owner = spawn->owner;
    if (owner)
    {
        lightning->transform = owner->vehicle.pose;
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            object->position[axis] = (sint16)lightning->transform.t[axis];
        }
        lightning->voice = object_create(22, &(const SOUND_SPAWN){.sample = owner->vehicle.profile->special_sample, .flags = 5, .owner = owner, .pitch = 1558});
    }
    else
    {
        lightning->transform = (MATRIX){
            .m = {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}}
        };
        object->position[0] = spawn->position.vx;
        object->position[1] = spawn->position.vy;
        object->position[2] = spawn->position.vz;
        object_create(22, &(const SOUND_SPAWN){.sample = 26, .flags = 0});
        frame_render.flash_red = 255;
        frame_render.flash_green = 255;
        frame_render.flash_blue = 255;
        frame_render.flash_enabled = 1;
    }
    lightning->bolts[0] = object_create(24, &(const BOLT_SPAWN){object, NULL});
    lightning->attached = 1;
    return 1;
}

uint32 lightning_release(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80034750, "SCUS_942.49");
    for (uint32 index = 0; index < 16; ++index)
    {
        GAME_OBJECT *child = object->lightning.bolts[index];
        if (child)
            object_request_removal(child);
    }
    if (object->lightning.voice)
        object_request_removal(object->lightning.voice);
    if (!object->lightning.mobile)
    {
        frame_render.flash_red = (uint8)255;
        frame_render.flash_green = (uint8)255;
        frame_render.flash_blue = (uint8)255;
        frame_render.flash_enabled = 0;
    }
    return 255;
}

uint32 lightning_available_slot(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x800347F8, "SCUS_942.49");
    uint32 vacant = 0xFFFFFFFF;
    for (uint32 index = 0; index < 16; ++index)
    {
        GAME_OBJECT *child = object->lightning.bolts[index];
        if (child)
        {
            if (!child->bolt.target && !child->bolt.lost_target)
                return index;
        }
        else
            vacant = index;
    }
    return vacant;
}

GAME_OBJECT *lightning_find_bolt(GAME_OBJECT *object, GAME_OBJECT *target, uint32 *index_output)
{
    FUNCTION_MARKER(0x80034844, "SCUS_942.49");
    for (uint32 index = 0; index < 16; ++index)
    {
        GAME_OBJECT *child = object->lightning.bolts[index];
        if (child && child->bolt.target == target)
        {
            *index_output = index;
            return child;
        }
    }
    return 0;
}

uint32 lightning_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80034890, "SCUS_942.49");
    LIGHTNING *lightning = &object->lightning;
    GAME_OBJECT *owner = lightning->owner;
    if (lightning->mobile)
    {
        if (!owner)
            return object_request_removal(object);
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            object->position[axis] = owner->position[axis];
        }
        if (!vehicle_is_registered(owner))
            return object_request_removal(object);
    }
    else
        frame_render.flash_enabled = (match_random() & 3) == 3;
    for (uint32 index = 0; index < match_settings.registry.count; ++index)
    {
        GAME_OBJECT *vehicle = match_settings.registry.vehicles[index];
        if (vehicle == owner)
            continue;
        sint32 distance = approximate_length_3d(vehicle->position[0] - object->position[0], vehicle->position[1] - object->position[1], vehicle->position[2] - object->position[2]);
        uint32 slot;
        GAME_OBJECT *bolt = lightning_find_bolt(object, vehicle, &slot);
        if (distance >= lightning->radius)
        {
            if (!bolt)
                continue;
            if (lightning->attached < 2)
                bolt->bolt.target = NULL;
            else
            {
                object_request_removal(bolt);
                lightning->bolts[slot] = NULL;
                --lightning->attached;
            }
        }
        else if (!bolt && (owner || object->position[1] < vehicle->position[1]))
        {
            slot = lightning_available_slot(object);
            if (slot == 0xFFFFFFFF)
                return object_request_removal(object);
            bolt = lightning->bolts[slot];
            if (bolt)
                bolt->bolt.target = vehicle;
            else
            {
                lightning->bolts[slot] = object_create(24, &(const BOLT_SPAWN){object, vehicle});
                ++lightning->attached;
            }
            uint32 force[3] = {0, (uint32)lightning->force_y, 0};
            vehicle_apply_force_and_feedback(vehicle, force);
        }
    }
    if (++lightning->timer >= 3)
    {
        if (++lightning->frame >= terrain.effect_animations[4].count)
            lightning->frame = 0;
        lightning->timer = 0;
    }
    lightning->phase += 256;
    if (lightning->phase > 4096)
        lightning->phase -= 4096;
    if (++lightning->age > 370688 >> 12)
        return object_request_removal(object);
    return lightning->age;
}

void lightning_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80034BEC, "SCUS_942.49");
    PushMatrix();
    SVECTOR position = {object->position[0], object->position[1], object->position[2], 0};
    MATRIX matrix = {
        .m = {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}}
    };
    VECTOR transformed;
    sint32 flags;
    RotTrans(&position, &transformed, &flags);
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        matrix.t[axis] = xport_gte_read_data(25 + axis);
    }
    LIGHTNING *lightning = &object->lightning;
    const WORLD_UV *texture = terrain.effect_animations[4].frames[lightning->frame];
    RotMatrixZ(lightning->phase, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SVECTOR corners[4] = {
        {-80, -80, 0, 0},
        {80,  -80, 0, 0},
        {-80, 80,  0, 0},
        {80,  80,  0, 0},
    };
    billboard_draw_quad(corners, 0x808080, texture, ordering_table, cursor, 1, end, 200);
    PopMatrix();
}

uint32 beam_initialize(GAME_OBJECT *object, const BEAM_SPAWN *spawn)
{
    FUNCTION_MARKER(0x800379E0, "SCUS_942.49");
    BEAM *beam = &object->beam;
    beam->owner = spawn->owner;
    beam->transform = *spawn->matrix;
    beam->origin = spawn->origin;
    beam->current = spawn->origin;
    beam->age = 0;
    sint16 direction[3] = {beam->transform.m[0][2], beam->transform.m[1][2], beam->transform.m[2][2]};
    uint32 velocity[3];
    gte_scale_q12(velocity, BEAM_SPEED, direction);
    beam->velocity = (SVECTOR){velocity[0], velocity[1], velocity[2], 0};
    object->position[0] = beam->origin.vx;
    object->position[1] = beam->origin.vy;
    object->position[2] = beam->origin.vz;
    object_create(22, &(const SOUND_SPAWN){.sample = 14, .flags = 13, .owner = object, .pitch = 1180, .volume = 160});
    object_create(22, &(const SOUND_SPAWN){.sample = 14, .flags = 0});
    frame_render.flash_red = terrain.environment.flash.red;
    frame_render.flash_green = terrain.environment.flash.green;
    uint32 blue = terrain.environment.flash.blue;
    frame_render.flash_enabled = 1;
    frame_render.flash_blue = (uint8)blue;
    return 1;
}

/* original SCUS_942.49 0x80037BBC, static boundary acceptance pending */
uint32 beam_finish(void)
{
    FUNCTION_MARKER(0x80037BBC, "SCUS_942.49");
    frame_render.flash_red = terrain.environment.flash.red;
    frame_render.flash_green = terrain.environment.flash.green;
    uint32 blue = terrain.environment.flash.blue;
    frame_render.flash_enabled = 0;
    frame_render.flash_blue = (uint8)blue;
    return blue;
}

uint32 beam_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80037BFC, "SCUS_942.49");
    uint32 green = frame_render.flash_green;
    frame_render.flash_red = (uint8)((uint32)frame_render.flash_red > 12 ? (uint32)frame_render.flash_red - 12 : 0);
    uint32 blue = frame_render.flash_blue;
    frame_render.flash_green = (uint8)(green > 12 ? green - 12 : 0);
    frame_render.flash_blue = (uint8)(blue > 12 ? blue - 12 : 0);
    BEAM *beam = &object->beam;
    SVECTOR previous = beam->current;
    gte_add_scaled_short(&beam->current.vx, 136, &beam->velocity.vx, &beam->current.vx);
    SVECTOR current = beam->current;
    object->position[0] = (previous.vx + current.vx) / 2;
    object->position[1] = (previous.vy + current.vy) / 2;
    object->position[2] = (previous.vz + current.vz) / 2;
    WORLD_HIT collision;
    uint32 vector[4], color = 0x808080;
    SVECTOR impact = {0};
    const SVECTOR axis = {0, -700, 0, 0};
    vector[0] = current.vx - previous.vx;
    vector[2] = current.vz - previous.vz;
    vector[1] = current.vy - previous.vy;
    object->radius = (sint32)gte_vector_length(vector) / 2;
    if (world_trace_segment(&previous.vx, &current.vx, 0, &collision) == 1)
    {
        if (collision.sector != 0xFFFFFFFF)
            world_damage_sector(BEAM_DAMAGE, collision.sector, &current);
        else if (terrain.materials[collision.material].kind == 7)
            return object_request_removal(object);
        impact.vx = (sint16)((sint32)(collision.position[0] + 2048) >> 12);
        impact.vy = (sint16)((sint32)(collision.position[1] + 2048) >> 12);
        impact.vz = (sint16)((sint32)(collision.position[2] + 2048) >> 12);
        impact_ignite(&impact, 0, 128, 8, 1, 768, terrain.materials[collision.material].kind, &axis, 0xFFFFFFFF);
        object_create(9, &(const RING_SPAWN){impact, color, 80, 1365, 384, 20, NULL, 5, BEAM_RING_SCALE, BEAM_RING_SCALE});
    }
    uint32 age = beam->age++;
    if (age > BEAM_DURATION)
        return object_request_removal(object);
    return age + 1;
}

uint32 beam_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80037F30, "SCUS_942.49");
    SVECTOR corners[4] = {0};
    BEAM *beam = &object->beam;
    PushMatrix();
    for (uint32 side = 0; side < 2; ++side)
    {
        SVECTOR offset = {side ? 256 : -256, 0, 0, 0};
        SVECTOR transformed;
        ApplyMatrixSV(&beam->transform, &offset, &transformed);
        for (uint32 endpoint = 0; endpoint < 2; ++endpoint)
        {
            const SVECTOR *position = endpoint ? &beam->current : &beam->origin;
            SVECTOR *corner = &corners[side * 2 + endpoint];
            setVector(corner, transformed.vx + position->vx, transformed.vy + position->vy, transformed.vz + position->vz);
        }
    }
    PopMatrix();
    const WORLD_UV *texture = terrain.effect_sprites[7].frames[0];
    return draw_split_strip(corners, ordering_table, cursor, end, texture);
}

/* original SCUS_942.49 0x8004AFA8, normalization boundary remains unresolved */
uint32 ring_hit_vehicle(GAME_OBJECT *vehicle, GAME_OBJECT *effect)
{
    VECTOR delta = {0};
    uint32 force[3];
    SVECTOR direction;
    uint32 distance, value, product, attenuation;
    FUNCTION_MARKER(0x8004AFA8, "SCUS_942.49");
    if (!effect_record_hit(effect, vehicle))
        return 0;
    SHOCK_RING *ring = &effect->ring;
    if (ring->exclude_owner && ring->owner == vehicle)
        return 0;
    uint32 actor = vehicle->vehicle.actor;
    if (actor >= sizeof(ring->hit) / sizeof(ring->hit[0]))
        game_fail("Invalid ring target");
    if (ring->hit[actor])
        return 0;
    ring->hit[actor] = 1;
    delta.vx = vehicle->position[0] - effect->position[0];
    delta.vy = vehicle->position[1] - effect->position[1];
    delta.vz = vehicle->position[2] - effect->position[2];
    distance = gte_vector_length((const uint32 *)&delta.vx);
    value = ring->push;
    product = value * distance;
    if ((sint32)product < 0)
        product += 2047;
    attenuation = value - ((sint32)product >> 11);
    VectorNormalS(&delta, &direction);
    gte_scale_raw(force, attenuation, &direction.vx);
    value = ring->lift;
    product = value * distance;
    if ((sint32)product < 0)
        product += 2047;
    force[1] -= (value - ((sint32)product >> 11)) << 12;
    vehicle_apply_force_and_feedback(vehicle, force);
    value = ring->damage;
    product = value * distance;
    if ((sint32)product < 0)
        product += 2047;
    attenuation = value - ((sint32)product >> 11);
    vehicle_apply_damage(vehicle, ring->owner, attenuation, NULL, NULL);
    return 1;
}

uint32 vortex_pull_vehicle(GAME_OBJECT *vehicle, GAME_OBJECT *source)
{
    FUNCTION_MARKER(0x8004B1AC, "SCUS_942.49");
    GAME_OBJECT *owner = source->vortex.owner;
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
    uint32 distance = gte_vector_length((const uint32 *)&difference.vx);
    uint32 delta = 1 - distance;
    sint32 denominator = 1 - (delta & (sint32)delta >> 31);
    uint32 magnitude;
    if (cheat_enabled(12))
        magnitude = (7936 / denominator + 256) << 2;
    else
        magnitude = 7936 / denominator + 256;
    if (vehicle->vehicle.role != 1 && (owner ? owner->vehicle.role : source->vortex.owner_role) == 2)
        magnitude -= magnitude / 4;

    SVECTOR normal;
    sint16 perpendicular[3];
    uint32 forward_force[3];
    uint32 side_force[3];

    VectorNormalS(&difference, &normal);
    gte_scale_raw(forward_force, magnitude, &normal.vx);
    perpendicular[0] = -normal.vz;
    perpendicular[2] = normal.vx;
    perpendicular[1] = normal.vy;
    gte_scale_raw(side_force, magnitude / 4, perpendicular);
    forward_force[0] += side_force[0];
    forward_force[2] += side_force[2];
    forward_force[1] += side_force[1];
    vehicle_apply_force_and_feedback(vehicle, forward_force);
    return 1;
}

uint32 pulse_hit_vehicle(GAME_OBJECT *vehicle, GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x8004B638, "SCUS_942.49");
    THUMPER_PULSE *pulse = &effect->pulse;
    if (pulse->owner == vehicle)
        return 0;
    vehicle_apply_damage(vehicle, pulse->owner, PULSE_DAMAGE, NULL, NULL);
    sint16 direction[3] = {pulse->transform.m[0][2], pulse->transform.m[1][2], pulse->transform.m[2][2]};
    uint32 force[3];
    gte_scale_raw(force, PULSE_DAMAGE << 3, direction);
    vehicle_apply_force_and_feedback(vehicle, force);
    return 1;
}

uint32 beam_hit_vehicle(GAME_OBJECT *vehicle, GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8004B6E0, "SCUS_942.49");
    vehicle_ignite(vehicle, NULL);
    vehicle_apply_damage(vehicle, object->beam.owner, BEAM_DAMAGE, NULL, NULL);
    return 1;
}

uint32 bolt_hit_vehicle(GAME_OBJECT *vehicle, GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x8004B730, "SCUS_942.49");
    vehicle_apply_damage(vehicle, effect->bolt.source, effect->bolt.damage, NULL, NULL);
    return 1;
}
