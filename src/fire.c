#include "game.h"
#include "psx_spu.h"

uint32 emitter_aim(GAME_OBJECT *effect);

uint32 smoke_spawn(const SVECTOR *position, uint32 size)
{
    FUNCTION_MARKER(0x80028B60, "SCUS_942.49");
    uint32 vertical_range = size << 2;
    uint32 delta = vertical_range - 128;
    vertical_range -= delta & (sint32)delta >> 31;
    sint32 horizontal_range = (sint32)size / 2;
    if (horizontal_range < 32)
        horizontal_range = 32;
    sint32 random = match_random();
    sint32 remainder;
    uint32 vertical = random % ((sint32)vertical_range >> 1) - vertical_range;
    remainder = (sint32)match_random() % horizontal_range;
    sint32 offset = remainder - horizontal_range / 2;
    SVECTOR point = {position->vx + offset, position->vy + offset / 4, position->vz + offset, 0};
    SVECTOR axis = {0, (sint16)vertical, 0, 0};
    return object_create(4, &(const IMPACT_SPAWN){&point, &axis, 5, size, 0, 0xFFFFFFFE, 30}) != NULL;
}

uint32 fire_initialize(GAME_OBJECT *effect, const FIRE_SPAWN *spawn)
{
    FUNCTION_MARKER(0x80028C74, "SCUS_942.49");
    effect->position[0] = spawn->position.vx;
    effect->position[1] = spawn->position.vy;
    effect->position[2] = spawn->position.vz;
    effect->fire = (FIRE_EFFECT){.animation = &terrain.effect_animations[3], .width = spawn->width, .height = spawn->height, .cycle_limit = spawn->cycle_limit, .smoke_mask = spawn->smoke_mask};
    effect->radius = spawn->width / 2;
    object_create(22, &(const SOUND_SPAWN){.sample = 10, .flags = 5, .owner = effect, .pitch = 1400});
    return 1;
}

uint32 fire_update(GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x80028D80, "SCUS_942.49");
    SVECTOR position = {effect->position[0], effect->position[1], effect->position[2], 0};
    FIRE_EFFECT *fire = &effect->fire;
    if (!(fire->tick & fire->smoke_mask))
        smoke_spawn(&position, fire->width);
    if (fire->frame_timer >= 2)
    {
        if (++fire->frame >= fire->animation->count)
            fire->frame = 0;
        fire->frame_timer = 0;
    }
    ++fire->frame_timer;
    if (fire->tick >= 30 && fire->cycle_limit != 255)
    {
        fire->tick = 0;
        if (++fire->cycles >= fire->cycle_limit)
            object_request_removal(effect);
    }
    uint32 result = fire->tick + 1;
    fire->tick = result;
    return result;
}

uint32 fire_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80028E84, "SCUS_942.49");
    const FIRE_EFFECT *fire = &object->fire;
    if (fire->frame >= fire->animation->count)
        return 0;
    SVECTOR position = {object->position[0], object->position[1] - fire->height / 2, object->position[2], 0};
    const WORLD_UV *texture = fire->animation->frames[fire->frame];
    return billboard_draw_sprite(&position, fire->width, fire->height, 0x303030, texture, ordering_table, cursor, 1, end);
}

/* canonical SCUS_942.49 0x80028F40..0x80029088; full raw MIPS reviewed, no pseudocode export */
uint32 flame_initialize(GAME_OBJECT *object, const FLAME_EMITTER *emitter)
{
    FUNCTION_MARKER(0x80028F40, "SCUS_942.49");
    uint32 frames = terrain.effect_animations[0].count;
    object->flame = (FLAME){.owner = emitter->owner, .position = emitter->position, .velocity = emitter->velocity, .frame = frames - 1, .interval = 15 / frames, .size = 80};
    object->radius = 80;
    return 1;
}

uint32 flame_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80029088, "SCUS_942.49");
    WORLD_HIT collision;
    FLAME *flame = &object->flame;
    SVECTOR previous = flame->position;
    SVECTOR *point = &flame->position;
    gte_add_scaled_short(&point->vx, 136, &flame->velocity.vx, &point->vx);
    object->position[0] = (previous.vx + point->vx) / 2;
    object->position[1] = (previous.vy + point->vy) / 2;
    object->position[2] = (previous.vz + point->vz) / 2;
    uint32 displacement[3] = {point->vx - previous.vx, point->vy - previous.vy, point->vz - previous.vz};
    sint32 half_length = (sint32)gte_vector_length(displacement) / 2;
    object->radius = half_length > 80 ? half_length : 80;
    if (world_trace_segment(&previous.vx, &point->vx, 0, &collision) == 1)
    {
        if (collision.sector != 0xFFFFFFFF)
            world_damage_sector(4, collision.sector, point);
        return object_request_removal(object);
    }
    if (flame->age > 7 && (match_random() & 63) == 1)
    {
        SVECTOR smoke = {point->vx, point->vy - 80, point->vz, 0};
        impact_spawn(&smoke, 2, 128, 0, NULL, 0xFFFFFFFE);
    }
    if (flame->timer >= flame->interval)
    {
        if (flame->frame != 2)
            --flame->frame;
        flame->timer = 0;
    }
    ++flame->timer;
    uint32 result = flame->size + 8;
    flame->size = result;
    if (flame->age++ > 15)
        return object_request_removal(object);
    return result;
}

uint32 flame_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x800292D4, "SCUS_942.49");
    const FLAME *flame = &object->flame;
    const WORLD_UV *texture = terrain.effect_animations[0].frames[flame->frame];
    SVECTOR position = {object->position[0], object->position[1], object->position[2], 0};
    billboard_draw_sprite(&position, flame->size, flame->size, 0x404040, texture, ordering_table, cursor, 1, end);
    return billboard_draw_sprite(&flame->position, flame->size, flame->size, 0x404040, texture, ordering_table, cursor, 1, end);
}

/* canonical SCUS_942.49 0x800293B4..0x800293BC; exact empty cleanup family */
void flame_finish(void)
{
    FUNCTION_MARKER(0x800293B4, "SCUS_942.49");
}

uint32 emitter_initialize(GAME_OBJECT *effect, GAME_OBJECT *const *owner)
{
    FUNCTION_MARKER(0x800293BC, "SCUS_942.49");
    effect->emitter = (FLAME_EMITTER){.owner = *owner};
    return emitter_aim(effect);
}

uint32 emitter_update(GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x80029428, "SCUS_942.49");
    if (!emitter_aim(effect))
        object_request_removal(effect);
    object_create(18, &effect->emitter);
    uint32 age = effect->emitter.age++;
    uint32 result = age + 1;
    if (age > 30)
        return object_request_removal(effect);
    return result;
}

/* Original SCUS_942.49 0x800294B0, reviewed empty return body */
void emitter_finish(void)
{
    FUNCTION_MARKER(0x800294B0, "SCUS_942.49");
}

uint32 emitter_aim(GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x800294B8, "SCUS_942.49");
    FLAME_EMITTER *emitter = &effect->emitter;
    GAME_OBJECT *owner = emitter->owner;
    if (!owner || !vehicle_is_registered(owner))
        return 0;
    SVECTOR axis = owner->vehicle.models[0]->geometry->points[2];
    uint32 random = match_random();
    axis.vz = axis.vz - 8 + (random & 15);
    SVECTOR muzzle;
    ApplyMatrixSV(&owner->vehicle.pose, &axis, &muzzle);
    emitter->position.vx = muzzle.vx + (uint16)owner->vehicle.pose.t[0];
    emitter->position.vy = muzzle.vy + (uint16)owner->vehicle.pose.t[1];
    emitter->position.vz = muzzle.vz + (uint16)owner->vehicle.pose.t[2];
    axis.vx = owner->vehicle.pose.m[0][2];
    axis.vy = owner->vehicle.pose.m[1][2];
    axis.vz = owner->vehicle.pose.m[2][2];
    uint32 velocity[3];
    for (uint32 i = 0; i < 3; ++i)
    {
        sint32 sum = owner->vehicle.particles[7].velocity[i] + owner->vehicle.particles[6].velocity[i];
        velocity[i] = sum / 2;
    }
    uint32 projection = vector_dot_normal(velocity, (const uint16 *)&axis.vx);
    gte_scale_q12(velocity, ((sint32)(projection + 2048) >> 12) + 2400, &axis.vx);
    emitter->velocity = (SVECTOR){velocity[0], velocity[1], velocity[2], 0};
    return 1;
}

uint32 flame_hit_vehicle(GAME_OBJECT *vehicle, GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x8004B5DC, "SCUS_942.49");
    if (effect->flame.owner == vehicle)
        return 0;
    vehicle_ignite(vehicle, NULL);
    vehicle_apply_damage(vehicle, NULL, 4, 0, 0);
    return 1;
}
