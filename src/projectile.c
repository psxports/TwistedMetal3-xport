#include "game.h"
#include "online.h"
#include "psx_spu.h"

uint32 charge_damage_sectors(GAME_OBJECT *object);
uint32 projectile_advance(GAME_OBJECT *projectile, GAME_OBJECT *shape, uint32 ticks, uint32 damage);
uint32 projectile_draw_trail(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *packet_end);
uint32 projectile_ignite(GAME_OBJECT *object, uint32 mode);
uint32 projectile_launch(GAME_OBJECT *object, GAME_OBJECT *owner, const SVECTOR *position, const sint16 *axis, uint32 length);
uint32 projectile_rotate_heading(sint16 *vector, uint32 angle);
uint32 projectile_steer(GAME_OBJECT *object);

/* Initialize projectile ownership, label, position and velocity */
uint32 bullet_initialize(GAME_OBJECT *object, const BULLET_SPAWN *spawn)
{
    FUNCTION_MARKER(0x80026E28, "SCUS_942.49");
    GAME_OBJECT *owner = spawn->owner;
    const SVECTOR *position;
    sint16 x;
    sint16 y;
    sint16 z;
    const sint16 *axis;
    uint32 velocity[3];
    object->projectile.owner = owner;
    if (owner->kind)
        strcpy(object->projectile.shooter_name, "UNKNOWN");
    else if (owner->vehicle.role == 1)
        game_format(object->projectile.shooter_name, sizeof(object->projectile.shooter_name), "PLAYER %d", owner->vehicle.player + 1);
    else
        strcpy(object->projectile.shooter_name, vehicle_names[owner->vehicle.type]);
    object->projectile.weapon_name = "BULLET";
    object->projectile.previous.pad = 0;
    object->projectile.current.pad = 0;
    object->projectile.velocity.pad = 0;
    position = spawn->position;
    y = position->vy;
    z = position->vz;
    object->projectile.current.vx = position->vx;
    object->projectile.current.vy = y;
    object->projectile.current.vz = z;
    x = object->projectile.current.vx;
    y = object->projectile.current.vy;
    object->projectile.previous.vz = z;
    object->projectile.previous.vx = x;
    object->projectile.previous.vy = y;
    axis = spawn->axis;
    gte_scale_q12(velocity, spawn->speed, axis);
    object->projectile.velocity.vx = (sint16)velocity[0];
    object->projectile.velocity.vy = (sint16)velocity[1];
    object->projectile.velocity.vz = (sint16)velocity[2];
    object->projectile.surface_hit = 0;
    object->projectile.victim = NULL;
    object->projectile.collide_world = 1;
    return 1;
}

/* Adapt fixed projectile arguments to the constructor payload */
uint32 projectile_launch(GAME_OBJECT *object, GAME_OBJECT *owner, const SVECTOR *position, const sint16 *axis, uint32 length)
{
    FUNCTION_MARKER(0x80026F64, "SCUS_942.49");
    return bullet_initialize(object, &(const BULLET_SPAWN){owner, position, axis, length});
}

uint32 projectile_advance(GAME_OBJECT *projectile, GAME_OBJECT *shape, uint32 ticks, uint32 damage)
{
    FUNCTION_MARKER(0x80026F98, "SCUS_942.49");
    if (projectile->projectile.victim && projectile->projectile.surface_hit)
    {
        uint32 target_x = projectile->projectile.impact[0] - projectile->projectile.previous.vx;
        uint32 target_y = projectile->projectile.impact[1];
        uint32 target_z = projectile->projectile.impact[2];
        target_y -= projectile->projectile.previous.vy;
        target_z -= projectile->projectile.previous.vz;
        uint32 surface_x = projectile->projectile.surface.position[0] - projectile->projectile.previous.vx;
        uint32 surface_y = projectile->projectile.surface.position[1] - projectile->projectile.previous.vy;
        uint32 surface_z = projectile->projectile.surface.position[2] - projectile->projectile.previous.vz;
        if ((sint32)(target_x * target_x + target_y * target_y + target_z * target_z) < (sint32)(surface_x * surface_x + surface_y * surface_y + surface_z * surface_z))
            projectile->projectile.surface_hit = 0;
        else
            projectile->projectile.victim = NULL;
    }
    if (projectile->projectile.surface_hit)
    {
        uint32 group = projectile->projectile.surface.sector;
        if (group != 0xFFFFFFFF)
            world_damage_sector(ticks, group, &projectile->projectile.current);
        return 0;
    }
    if (projectile->projectile.victim)
    {
        uint32 y = projectile->projectile.impact[1];
        uint32 z = projectile->projectile.impact[2];
        projectile->projectile.current.vx = (sint16)projectile->projectile.impact[0];
        projectile->projectile.current.vy = (sint16)y;
        projectile->projectile.current.vz = (sint16)z;
        GAME_OBJECT *target = projectile->projectile.victim;
        projectile->projectile.surface.material = 0;
        if (!target->kind)
        {
            const char *weapon_name = projectile->projectile.weapon_name;
            target = projectile->projectile.victim;
            GAME_OBJECT *attacker = projectile->projectile.owner;
            vehicle_apply_damage(target, attacker, damage, projectile->projectile.impact, "KILLED BY %s'S %s", projectile->projectile.shooter_name, weapon_name);
        }
        return 0;
    }
    sint32 previous_y = projectile->projectile.current.vy;
    sint32 previous_z = projectile->projectile.current.vz;
    projectile->projectile.previous.vx = projectile->projectile.current.vx;
    projectile->projectile.previous.vy = (sint16)previous_y;
    projectile->projectile.previous.vz = (sint16)previous_z;
    gte_add_scaled_short(&projectile->projectile.current.vx, 136, &projectile->projectile.velocity.vx, &projectile->projectile.current.vx);
    uint32 collision = world_trace_segment(&projectile->projectile.previous.vx, &projectile->projectile.current.vx, 0, &projectile->projectile.surface);
    if (collision == 1 && projectile->projectile.collide_world)
    {
        uint32 x = projectile->projectile.surface.position[0];
        projectile->projectile.surface_hit = 1;
        sint32 rounded_y = (sint32)(projectile->projectile.surface.position[1] + 2048) >> 12;
        projectile->projectile.current.vx = (sint16)((sint32)(x + 2048) >> 12);
        uint32 z = projectile->projectile.surface.position[2];
        projectile->projectile.current.vy = (sint16)rounded_y;
        sint32 clipped_y = projectile->projectile.current.vy;
        sint32 rounded_z = (sint32)(z + 2048) >> 12;
        projectile->projectile.current.vz = (sint16)rounded_z;
        projectile->projectile.surface.position[0] = projectile->projectile.current.vx;
        projectile->projectile.surface.position[1] = clipped_y;
        projectile->projectile.surface.position[2] = (sint16)rounded_z;
    }
    sint32 current_y = projectile->projectile.current.vy;
    sint32 current_z = projectile->projectile.current.vz;
    previous_z = projectile->projectile.previous.vz;
    previous_y = projectile->projectile.previous.vy;
    sint32 delta[3];
    delta[0] = projectile->projectile.current.vx - projectile->projectile.previous.vx;
    delta[2] = current_z - previous_z;
    delta[1] = current_y - previous_y;
    shape->radius = (sint32)gte_vector_length((const uint32 *)delta) / 2;
    current_y = projectile->projectile.current.vy;
    previous_z = projectile->projectile.previous.vz;
    current_z = projectile->projectile.current.vz;
    previous_y = projectile->projectile.previous.vy;
    shape->position[0] = (projectile->projectile.previous.vx + projectile->projectile.current.vx) / 2;
    shape->position[1] = (previous_y + current_y) / 2;
    shape->position[2] = (previous_z + current_z) / 2;
    return 1;
}

uint32 bullet_update(GAME_OBJECT *projectile)
{
    FUNCTION_MARKER(0x800272E8, "SCUS_942.49");
    uint32 result = projectile_advance(projectile, projectile, 20, 10);
    if (!result)
    {
        uint32 surface = projectile->projectile.surface.material;
        if (surface >= terrain.material_count)
            game_fail("Invalid surface material");
        impact_spawn(&projectile->projectile.current, 2, 60, terrain.materials[surface].kind, 0, 0xFFFFFFFF);
        return object_request_removal(projectile);
    }
    return result;
}

uint32 bullet_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80027358, "SCUS_942.49");
    uint32 *packet = *cursor;
    if (end - packet <= 5)
        return 0;
    sint32 projection_parameter;
    sint32 projection_flags;
    sint32 xy;
    sint32 first_depth = RotTransPers(&object->projectile.current, &xy, &projection_parameter, &projection_flags);
    packet[2] = xy;
    if (first_depth <= 0)
        return first_depth;
    uint32 second_depth = RotTransPers(&object->projectile.previous, &xy, &projection_parameter, &projection_flags);
    packet[4] = xy;
    uint32 result = first_depth + second_depth;
    if ((sint32)second_depth <= 0)
        return result;
    sint32 depth = (sint32)(result + (result >> 31)) >> 1;
    if (depth >= (sint32)frame_render.ordering_count)
        depth = frame_render.ordering_count - 1;
    setlen(packet, 4);
    packet[1] = 0x5000FFFF;
    packet[3] = packet[3] & 0xFF000000 | 255;
    AddPrim(ordering_table + depth, packet);
    *cursor = packet + 5;
    return gpu_packet_link((uintptr)*cursor);
}

uint32 projectile_initialize(GAME_OBJECT *object, const PROJECTILE_SPAWN *spawn)
{
    FUNCTION_MARKER(0x8002D624, "SCUS_942.49");
    uint32 kind = spawn->variant;
    GAME_OBJECT *owner = spawn->owner;
    const SVECTOR *position = spawn->position;
    MATRIX *matrix = spawn->aim;
    uint32 suppress_recoil = spawn->suppress_recoil;
    object->projectile.target = spawn->target;
    object->projectile.weapon = (uint8)spawn->weapon;
    object->projectile.variant = (uint8)kind;
    object->projectile.behavior = &projectile_behaviors[kind];
    SVECTOR direction = {0};
    direction.vx = matrix->m[0][2];
    direction.vy = matrix->m[1][2];
    direction.vz = matrix->m[2][2];
    SVECTOR offset = {0};
    offset.vx = projectile_specs[kind].offset_x;
    offset.vy = projectile_specs[kind].offset_y;
    offset.vz = projectile_specs[kind].offset_z;
    SVECTOR rotated;
    ApplyMatrixSV(matrix, &offset, &rotated);
    sint32 sum[3];
    sum[0] = direction.vx + rotated.vx;
    sum[1] = direction.vy + rotated.vy;
    sum[2] = direction.vz + rotated.vz;
    VectorNormalS((VECTOR *)sum, &direction);
    object->projectile.transform = (MATRIX){0};
    object->projectile.transform.m[0][2] = direction.vx;
    object->projectile.transform.m[1][2] = direction.vy;
    object->projectile.transform.m[2][2] = direction.vz;
    if (direction.vx && direction.vz)
    {
        object->projectile.transform.m[0][0] = direction.vz;
        object->projectile.transform.m[1][0] = (sint16)0;
        object->projectile.transform.m[2][0] = (sint16)-direction.vx;
    }
    else
    {
        /* seed the first frame from the firing pose when the side axis is skipped */
        for (uint32 row = 0; row < 3; ++row)
        {
            object->projectile.transform.m[row][0] = matrix->m[row][0];
        }
    }
    matrix_orthonormalize(&object->projectile.transform, 2, 0);
    object->projectile.age = 0;
    object->projectile.fade_timer = 0;
    object->projectile.hit_damage = projectile_specs[kind].radius;
    object->projectile.homing_strength = projectile_specs[kind].homing_strength;
    uint32 lifetime = projectile_specs[kind].lifetime;
    object->projectile.frame_timer = 0;
    object->projectile.lifetime = (lifetime * 30 + 2048) >> 12;
    uint32 speed;
    if (cheat_enabled(10))
        speed = projectile_specs[kind].speed << 1;
    else
        speed = (uint16)projectile_specs[kind].speed;
    object->projectile.speed = (uint16)speed;
    uint32 force;
    if (cheat_enabled(15))
        force = projectile_specs[kind].impact_force << 1;
    else
        force = (uint16)projectile_specs[kind].impact_force;
    object->projectile.impact_force = (uint16)force;
    object->projectile.full_homing = (uint8)projectile_specs[kind].full_homing;
    object->projectile.spread_period = projectile_specs[kind].spread_period;
    if (!suppress_recoil)
    {
        SVECTOR opposite = {0};
        opposite.vx = -direction.vx;
        opposite.vz = -direction.vz;
        opposite.vy = -direction.vy;
        uint32 recoil[3];
        gte_scale_raw(recoil, projectile_specs[kind].recoil, &opposite.vx);
        vehicle_apply_force_and_feedback(owner, recoil);
    }
    SVECTOR axis = direction;
    sint32 velocity[3];
    for (uint32 i = 0; i < 3; ++i)
    {
        uint32 total = owner->vehicle.particles[7].velocity[i];
        total += owner->vehicle.particles[6].velocity[i];
        velocity[i] = (sint32)(total + (total >> 31)) >> 1;
    }
    uint32 projection = vector_dot_normal((const uint32 *)velocity, (const uint16 *)&axis.vx);
    uint16 launch_speed = object->projectile.speed + ((sint32)(projection + 2048) >> 12);
    object->projectile.speed = launch_speed;
    gte_scale_q12((uint32 *)velocity, launch_speed, &axis.vx);
    object->projectile.velocity.vx = (sint16)velocity[0];
    object->projectile.velocity.vy = (sint16)velocity[1];
    object->projectile.velocity.vz = (sint16)velocity[2];
    projectile_launch(object, owner, position, &direction.vx, object->projectile.speed);
    uint32 damage;
    if (cheat_enabled(14))
        damage = (uint32)(sint16)projectile_specs[kind].damage << 1;
    else
        damage = projectile_specs[kind].damage;
    object->projectile.collision_radius = (uint16)damage;
    sint32 y = object->projectile.current.vy;
    uint32 ordinary_category = object->projectile.weapon < 15;
    sint32 z = object->projectile.current.vz;
    object->radius = object->projectile.collision_radius;
    object->projectile.transform.t[0] = object->projectile.current.vx;
    object->projectile.transform.t[1] = y;
    object->projectile.transform.t[2] = z;
    object->projectile.weapon_name = ordinary_category ? weapon_descriptions[object->projectile.weapon] : "SPECIAL";
    uint32 trail = projectile_specs[kind].trail_type;
    object->projectile.trail_type = trail;
    if (trail == 1)
    {
        if (projectile_specs[kind].trail_count && (projectile_specs[kind].red || projectile_specs[kind].green || projectile_specs[kind].blue))
        {
            object->projectile.trail_count = (uint8)projectile_specs[kind].trail_count;
            object->projectile.trail_interval = (uint8)projectile_specs[kind].trail_interval;
            object->projectile.trail_size = projectile_specs[kind].trail_size;
            uint32 red = projectile_specs[kind].red;
            red = (uint32)object->projectile.trail_count ? red / (uint32)object->projectile.trail_count : 0xFFFFFFFF;
            uint32 green = projectile_specs[kind].green;
            green = (uint32)object->projectile.trail_count ? green / (uint32)object->projectile.trail_count : 0xFFFFFFFF;
            uint32 blue = projectile_specs[kind].blue;
            blue = (uint32)object->projectile.trail_count ? blue / (uint32)object->projectile.trail_count : 0xFFFFFFFF;
            uint32 count = object->projectile.trail_count;
            object->projectile.trail_red = red;
            object->projectile.trail_green = green;
            object->projectile.trail_blue = blue;
            for (uint32 i = 0; i < count; ++i)
            {
                for (uint32 vertex = 0; vertex < 3; ++vertex)
                {
                    object->projectile.trail[vertex][i] = (SVECTOR){position->vx, position->vy, position->vz, 0};
                }
            }
            object->projectile.trail_index = (uint16)(count - 1);
        }
        else
            object->projectile.trail_type = 0;
    }
    else
    {
        object->projectile.trail_count = (uint8)projectile_specs[kind].trail_count;
        object->projectile.trail_interval = (uint8)projectile_specs[kind].trail_interval;
        object->projectile.trail_size = projectile_specs[kind].trail_size;
    }
    y = position->vy;
    z = position->vz;
    object->position[0] = position->vx;
    object->position[1] = (sint16)y;
    object->position[2] = (sint16)z;
    const PROJECTILE_BEHAVIOR *behavior = object->projectile.behavior;
    object->projectile.sample = behavior->sample;
    if (!online_applying && behavior->sample >= 0)
    {
        object->projectile.pitch = behavior->pitch;
        object_create(22, &(const SOUND_SPAWN){.sample = (uint32)behavior->sample, .flags = 13, .owner = object, .pitch = (uint32)behavior->pitch, .volume = (uint32)behavior->volume});
    }
    object->projectile.damage_count = (uint8)projectile_specs[kind].damage;
    object->projectile.initial_damage_count = (uint8)projectile_specs[kind].damage;
    object->projectile.frame = 0;
    object->projectile.shadow = (uint32)(projectile_specs[kind].front_width && projectile_specs[kind].rear_width && projectile_specs[kind].length);
    return 1;
}

uint32 projectile_release(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002DE34, "SCUS_942.49");
    GAME_OBJECT *owner = object->projectile.owner;
    if (vehicle_is_registered(owner))
    {
        uint32 weapon = object->projectile.weapon;
        owner->vehicle.weapons[weapon].active = NULL;
    }
    const PROJECTILE_BEHAVIOR *behavior = object->projectile.behavior;
    return !online_applying && behavior->release ? behavior->release(object) : 0;
}

uint32 projectile_detonate(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002DEA4, "SCUS_942.49");
    const PROJECTILE_BEHAVIOR *behavior = object->projectile.behavior;
    GAME_OBJECT *target = object->projectile.victim;
    if (target)
    {
        if (behavior->hit_vehicle)
            behavior->hit_vehicle(object, target);
    }
    else if (behavior->hit_surface)
    {
        if (object->projectile.surface.material >= 10)
            object->projectile.surface.material = 0;
        uint32 surface_index = object->projectile.surface.material;
        if (surface_index >= terrain.material_count)
            game_fail("Invalid surface material");
        behavior->hit_surface(object, (uint32)terrain.materials[surface_index].kind);
    }
    if (object->projectile.trail_type != 1)
        return object_request_removal(object);
    object->projectile.fade_timer = (uint16)30;
    return 30;
}

void projectile_update_trail(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002DF70, "SCUS_942.49");
    uint32 kind = object->projectile.trail_type;
    if (kind == 2 || kind == 3)
    {
        SVECTOR velocity = {0};
        velocity.vx = object->projectile.velocity.vx / 4;
        velocity.vy = kind == 2 ? -256 : -64;
        velocity.vz = object->projectile.velocity.vz / 4;
        impact_spawn(&object->projectile.current, (kind == 2 ? 2 : 5), object->projectile.trail_size, 0, &velocity, 0xFFFFFFFE);
        return;
    }
    if (!((uint32)object->projectile.trail_interval ? object->projectile.age % (uint32)object->projectile.trail_interval : object->projectile.age))
    {
        sint32 count = object->projectile.trail_count;
        uint16 next = object->projectile.trail_index + 1;
        object->projectile.trail_index = next;
        if ((sint16)next >= count)
            object->projectile.trail_index = 0;
    }
    SVECTOR axis = {0};
    for (uint32 vertex = 0; vertex < 3; ++vertex)
    {
        if (vertex == 0)
        {
            axis.vx = -object->projectile.trail_size;
            axis.vy = 0;
        }
        else if (vertex == 1)
        {
            axis.vx = object->projectile.trail_size;
            axis.vy = 0;
        }
        else
        {
            axis.vx = 0;
            axis.vy = object->projectile.trail_size;
        }
        axis.vz = -object->projectile.trail_size;
        SVECTOR *point = &object->projectile.trail[vertex][object->projectile.trail_index];
        MATRIX *transform = &object->projectile.transform;
        ApplyMatrixSV(transform, &axis, point);
        point->vx = (sint16)(point->vx + (uint16)transform->t[0]);
        point->vy = (sint16)(point->vy + (uint16)transform->t[1]);
        point->vz = (sint16)(point->vz + (uint16)transform->t[2]);
    }
}

uint32 projectile_draw_trail(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *packet_end)
{
    FUNCTION_MARKER(0x8002E2D4, "SCUS_942.49");
    uint32 colors[4] = {0};
    sint32 index = (sint16)object->projectile.trail_index + 1;
    sint32 count = object->projectile.trail_count;
    if (index >= count)
        index = 0;
    uint32 increment = (uint32)object->projectile.trail_blue << 16 | (uint32)object->projectile.trail_green << 8 | object->projectile.trail_red;
    sint32 limit = count - 1;
    if (limit <= 0)
        return limit;
    SVECTOR first_quad[4] = {0};
    SVECTOR second_quad[4] = {0};
    sint32 drawn = 0;
    do
    {
        for (uint32 endpoint = 0; endpoint < 2; ++endpoint)
        {
            if (endpoint)
            {
                ++index;
                if (index >= object->projectile.trail_count)
                    index = 0;
            }
            first_quad[endpoint] = object->projectile.trail[0][index];
            first_quad[endpoint + 2] = object->projectile.trail[2][index];
            second_quad[endpoint] = object->projectile.trail[2][index];
            second_quad[endpoint + 2] = object->projectile.trail[1][index];
        }
        colors[1] += increment;
        colors[3] = colors[1];
        draw_gouraud_quad(second_quad, colors, ordering_table, cursor, 1, packet_end, 64);
        draw_gouraud_quad(first_quad, colors, ordering_table, cursor, 1, packet_end, 64);
        colors[0] += increment;
        colors[2] = colors[0];
        count = object->projectile.trail_count;
        ++drawn;
        limit = count - 1;
    } while (drawn < limit);
    return 0;
}

uint32 projectile_hit_vehicle(GAME_OBJECT *object, GAME_OBJECT *target)
{
    FUNCTION_MARKER(0x8002E560, "SCUS_942.49");
    impact_spawn(&object->projectile.current, 0, projectile_specs[object->projectile.variant].explosion_size, 0, 0, 0xFFFFFFFF);
    sint16 direction[3];
    direction[0] = object->projectile.transform.m[0][2];
    direction[1] = object->projectile.transform.m[1][2];
    direction[2] = object->projectile.transform.m[2][2];
    uint32 impulse[3];

    gte_scale_raw(impulse, object->projectile.impact_force, direction);
    impulse[1] -= projectile_specs[object->projectile.variant].vertical_impulse << 12;
    return vehicle_apply_force_and_feedback(target, impulse);
}

uint32 projectile_hit_surface(GAME_OBJECT *object, uint32 mode)
{
    FUNCTION_MARKER(0x8002E61C, "SCUS_942.49");
    return impact_spawn(&object->projectile.current, 0, projectile_specs[object->projectile.variant].explosion_size, mode, 0, 0xFFFFFFFF);
}

void projectile_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002E668, "SCUS_942.49");
    const PROJECTILE_BEHAVIOR *behavior = object->projectile.behavior;
    if (behavior->update_void)
        behavior->update_void(object);
    else
        behavior->update(object);
}

/* descriptor render callback; the world renderer discards its result */
void projectile_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *matrix)
{
    FUNCTION_MARKER(0x8002E698, "SCUS_942.49");
    object->projectile.behavior->draw(object, ordering_table, cursor, end, matrix);
}

uint32 projectile_draw_shadow(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x8002E6CC, "SCUS_942.49");
    uint32 kind = object->projectile.variant;
    SVECTOR corners[4] = {0};
    corners[0].vx = -projectile_specs[kind].rear_width / 2;
    corners[2].vx = -projectile_specs[kind].front_width / 2;
    corners[1].vx = projectile_specs[kind].rear_width / 2;
    corners[3].vx = projectile_specs[kind].front_width / 2;
    sint32 back = -projectile_specs[kind].length / 2;
    corners[1].vz = back;
    corners[0].vz = back;
    uint32 front = projectile_specs[kind].length / 2;
    corners[3].vz = front;
    corners[2].vz = front;
    SVECTOR transformed[4] = {0};
    PushMatrix();
    for (uint32 vertex = 0; vertex < 4; ++vertex)
    {
        ApplyMatrixSV(&object->projectile.transform, &corners[vertex], &transformed[vertex]);
        sint16 z = transformed[vertex].vz + object->projectile.current.vz;
        sint16 x = transformed[vertex].vx + object->projectile.current.vx;
        sint16 y = transformed[vertex].vy + object->projectile.current.vy;
        transformed[vertex].vx = x;
        transformed[vertex].vz = z;
        transformed[vertex].vy = y;
        transformed[vertex].vy = world_ground_height_from(x, y, z);
    }
    PopMatrix();
    return draw_flat_quad(transformed, 0x101010, ordering_table, cursor, 4, end, 96);
}

uint32 projectile_update_guided(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002EAE0, "SCUS_942.49");
    if (object->projectile.fade_timer)
    {
        if (object->projectile.trail_type == 1)
            projectile_update_trail(object);
        uint32 age = object->projectile.age + 1;
        uint16 countdown = object->projectile.fade_timer - 1;
        object->projectile.fade_timer = countdown;
        object->projectile.age = age;
        return countdown ? age : object_request_removal(object);
    }
    uint32 radius = object->projectile.hit_damage;
    uint32 moving = projectile_advance(object, object, radius, radius);
    sint32 y = object->projectile.current.vy;
    sint32 z = object->projectile.current.vz;
    object->projectile.transform.t[0] = object->projectile.current.vx;
    object->projectile.transform.t[1] = y;
    object->projectile.transform.t[2] = z;
    if (!moving)
        return projectile_detonate(object);
    GAME_OBJECT *target = object->projectile.target;
    uint32 strength = object->projectile.homing_strength;
    if (target && !vehicle_is_registered(target))
        target = 0;
    if (strength && target)
    {
        sint32 target_y = target->position[1];
        sint32 target_z = target->position[2];
        uint32 delta[3];
        delta[0] = target->position[0] - (uint32)object->projectile.transform.t[0];
        delta[1] = target_y - (uint32)object->projectile.transform.t[1];
        delta[2] = target_z - (uint32)object->projectile.transform.t[2];
        sint16 direction[4] = {0};
        sint16 desired[4] = {0};

        VectorNormalSS(&object->projectile.velocity, (SVECTOR *)direction);
        VectorNormalS((VECTOR *)delta, (SVECTOR *)desired);
        if (object->projectile.spread_period)
        {
            uint32 difference = (object->projectile.age << 1) - object->projectile.spread_period;
            uint32 magnitude = 0 - (difference & (sint32)difference >> 31);
            if (magnitude)
            {
                sint32 random = match_random();
                uint32 angle = magnitude + random % (sint32)magnitude;
                if (angle & 1)
                    angle = 0 - angle;
                projectile_rotate_heading(desired, angle);
            }
        }
        uint32 weight;
        if (object->projectile.full_homing)
            weight = 4096;
        else
        {
            uint32 dot = 0;
            for (uint32 i = 0; i < 3; ++i)
            {
                dot += direction[i] * desired[i];
            }
            uint32 negative = -((sint32)(dot + 2048) >> 12);
            weight = 0 - (negative & (sint32)negative >> 31);
        }
        uint32 scaled = (sint32)(weight * strength + 2048) >> 12;
        uint32 adjustment[3];

        gte_scale_q12(adjustment, scaled, desired);
        direction[0] += adjustment[0];
        direction[2] += adjustment[2];
        direction[1] += adjustment[1];
        VectorNormalSS((SVECTOR *)direction, (SVECTOR *)direction);
        uint32 velocity[3];

        gte_scale_q12(velocity, object->projectile.speed, direction);
        object->projectile.velocity.vx = (sint16)velocity[0];
        object->projectile.velocity.vy = (sint16)velocity[1];
        object->projectile.velocity.vz = (sint16)velocity[2];
        uint32 normalized[3];
        VectorNormal((VECTOR *)velocity, (VECTOR *)normalized);
        object->projectile.transform.m[0][2] = (sint16)normalized[0];
        object->projectile.transform.m[1][2] = (sint16)normalized[1];
        object->projectile.transform.m[2][2] = (sint16)normalized[2];
        if (normalized[0] && normalized[2])
        {
            object->projectile.transform.m[1][0] = (sint16)0;
            object->projectile.transform.m[0][0] = (sint16)normalized[2];
            object->projectile.transform.m[2][0] = (sint16)(0 - normalized[0]);
        }
        matrix_orthonormalize(&object->projectile.transform, 2, 0);
    }
    if (object->projectile.trail_type)
        projectile_update_trail(object);
    uint32 age = object->projectile.age + 1;
    uint32 lifetime = object->projectile.lifetime;
    object->projectile.age = age;
    if (lifetime < age)
    {
        object->projectile.surface.material = 0;
        return projectile_detonate(object);
    }
    return age;
}

uint32 projectile_steer(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002EE68, "SCUS_942.49");
    if (object->projectile.fade_timer)
    {
        if (object->projectile.trail_type == 1)
            projectile_update_trail(object);
        uint32 age = object->projectile.age + 1;
        uint16 countdown = object->projectile.fade_timer - 1;
        object->projectile.fade_timer = countdown;
        object->projectile.age = age;
        return countdown ? age : object_request_removal(object);
    }
    uint32 radius = object->projectile.hit_damage;
    uint32 moving = projectile_advance(object, object, radius, radius);
    sint32 y = object->projectile.current.vy;
    sint32 z = object->projectile.current.vz;
    object->projectile.transform.t[0] = object->projectile.current.vx;
    object->projectile.transform.t[1] = y;
    object->projectile.transform.t[2] = z;
    if (!moving)
        return projectile_detonate(object);
    SVECTOR direction = {0};
    direction.vx = object->projectile.transform.m[0][2];
    direction.vy = object->projectile.transform.m[1][2];
    direction.vz = object->projectile.transform.m[2][2];

    uint32 velocity[3];

    gte_scale_q12(velocity, object->projectile.speed, &direction.vx);
    object->projectile.velocity.vx = (sint16)velocity[0];
    object->projectile.velocity.vy = (sint16)velocity[1];
    object->projectile.velocity.vz = (sint16)velocity[2];
    GAME_OBJECT *target = object->projectile.target;
    if (target && !vehicle_is_registered(target))
        target = 0;
    SVECTOR correction = {0};
    if (target)
    {
        sint32 target_y = target->position[1];
        sint32 target_z = target->position[2];
        uint32 delta[3];
        delta[0] = target->position[0] - (uint32)object->projectile.transform.t[0];
        delta[1] = target_y - (uint32)object->projectile.transform.t[1];
        delta[2] = target_z - (uint32)object->projectile.transform.t[2];
        sint32 limit = object->projectile.homing_strength;
        sint32 dot = (sint32)(delta[0] * object->projectile.transform.m[0][0] + delta[2] * object->projectile.transform.m[2][0]) >> 12;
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
        ApplyMatrixSV(&object->projectile.transform, &steering, &correction);
        correction.vy += PROJECTILE_GRAVITY;
    }
    else
        correction.vy = PROJECTILE_GRAVITY;
    velocity[0] = direction.vx + correction.vx;
    velocity[1] = direction.vy + correction.vy;
    velocity[2] = direction.vz + correction.vz;
    uint32 normalized[3];
    VectorNormal((VECTOR *)velocity, (VECTOR *)normalized);
    object->projectile.transform.m[0][2] = (sint16)normalized[0];
    object->projectile.transform.m[1][2] = (sint16)normalized[1];
    object->projectile.transform.m[2][2] = (sint16)normalized[2];
    if (normalized[0] && normalized[2])
    {
        object->projectile.transform.m[1][0] = (sint16)0;
        object->projectile.transform.m[0][0] = (sint16)normalized[2];
        object->projectile.transform.m[2][0] = (sint16)(0 - normalized[0]);
    }
    matrix_orthonormalize(&object->projectile.transform, 2, 0);
    if (object->projectile.trail_type)
        projectile_update_trail(object);
    uint32 age = object->projectile.age + 1;
    uint32 lifetime = object->projectile.lifetime;
    object->projectile.age = age;
    if (lifetime < age)
    {
        object->projectile.surface.material = 0;
        return projectile_detonate(object);
    }
    return age;
}

uint32 projectile_draw_standard(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view_matrix)
{
    FUNCTION_MARKER(0x8002F1C0, "SCUS_942.49");
    if (object->projectile.trail_type == 1)
        projectile_draw_trail(object, ordering_table, cursor, end);
    uint32 result = object->projectile.fade_timer;
    if (result)
        return result;
    PushMatrix();
    MATRIX composed;
    CompMatrix(view_matrix, &object->projectile.transform, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    effect_draw_mesh(&terrain.effect_meshes[0], ordering_table, cursor, end);
    PopMatrix();
    result = object->projectile.shadow;
    if (result)
        return projectile_draw_shadow(object, ordering_table, cursor, end);
    return result;
}

uint32 charge_damage_sectors(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002F36C, "SCUS_942.49");
    const sint32 radius = 2048;
    SVECTOR points[8][5] = {0};
    SVECTOR origin = {0};
    origin.vx = object->position[0];
    origin.vy = object->position[1];
    origin.vz = object->position[2];
    for (uint32 ring = 0; ring < 8; ++ring)
    {
        sint32 horizontal_sine = -rsin(ring * 512);
        sint32 horizontal_cosine = rcos(ring * 512);
        sint32 angle = 1024;
        for (uint32 sample = 0; sample < 5; ++sample)
        {
            angle -= 409;
            sint32 c = rcos(angle);
            sint32 scale = (sint32)((uint32)radius * c + 2048) >> 12;
            SVECTOR *point = &points[ring][sample];
            point->vx = origin.vx + ((sint32)((uint32)scale * horizontal_cosine + 2048) >> 12);
            sint32 vertical_sine = -rsin(angle);
            point->vy = origin.vy - ((sint32)((uint32)scale * vertical_sine + 2048) >> 12);
            point->vz = origin.vz + ((sint32)((uint32)scale * horizontal_sine + 2048) >> 12);
        }
    }
    WORLD_HIT collision;
    for (uint32 ring = 0; ring < 8; ++ring)
    {
        for (uint32 sample = 0; sample < 5; ++sample)
        {
            SVECTOR *point = &points[ring][sample];
            if (world_trace_segment(&origin.vx, &point->vx, 0, &collision) == 1 && collision.sector != 0xFFFFFFFF)
            {
                /* the original uses the sample as a ring index for the blast origin */
                world_damage_sector(500, collision.sector, &points[sample][0]);
            }
        }
    }
    return 0;
}

uint32 charge_initialize(GAME_OBJECT *effect, const CHARGE_SPAWN *spawn)
{
    FUNCTION_MARKER(0x8002F584, "SCUS_942.49");
    const sint16 *position = spawn->position;
    PLACED_CHARGE *charge = &effect->charge;
    charge->mode = spawn->mode;
    charge->owner = spawn->owner;
    charge->transform = (MATRIX){0};
    charge->transform.m[0][0] = 4096;
    charge->transform.m[1][1] = 4096;
    charge->transform.m[2][2] = 4096;
    charge->transform.t[0] = position[0];
    charge->transform.t[1] = world_ground_height_from(position[0], position[1], position[2]);
    charge->transform.t[2] = position[2];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        effect->position[axis] = (sint16)charge->transform.t[axis];
    }
    effect->radius = 28;
    if (!online_applying)
        object_create(22, &(const SOUND_SPAWN){.sample = 20, .flags = 13, .owner = effect, .pitch = 870, .volume = 0x3FFF});
    return 1;
}

uint32 charge_release(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002F650, "SCUS_942.49");
    uint32 color = 0x808080;
    GAME_OBJECT *owner = object->charge.owner;
    if (online_applying)
    {
        if (vehicle_is_registered(owner))
            owner->vehicle.weapons[object->charge.mode ? 11 : 5].active = NULL;
        return 1;
    }
    if (object->charge.mode)
    {
        uint32 result = vehicle_is_registered(owner);
        if (result)
        {
            owner->vehicle.weapons[11].active = NULL;
            return vehicle_consume_ammo(owner, 11);
        }
        return result;
    }
    if (vehicle_is_registered(owner))
    {
        owner->vehicle.weapons[5].active = NULL;
        vehicle_consume_ammo(owner, 5);
    }
    SVECTOR position = {0};
    position.vx = object->position[0];
    position.vy = object->position[1];
    position.vz = object->position[2];
    impact_detonate(&position);
    position.vy -= 32;
    object_create(9, &(const RING_SPAWN){position, color, 80, 1365, 384, 20, owner, 5, 2048, 1940});
    return charge_damage_sectors(object);
}

uint32 charge_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002F774, "SCUS_942.49");
    uint32 result = vehicle_is_registered(object->charge.owner);
    return result ? result : object_request_removal(object);
}

uint32 charge_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x8002F7B0, "SCUS_942.49");
    PushMatrix();
    MATRIX composed;
    CompMatrix(view, &object->charge.transform, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    uint32 variant = object->charge.mode;
    uint32 result = effect_draw_mesh(&terrain.effect_meshes[variant == 1 ? 7 : 5], ordering_table, cursor, end);
    PopMatrix();
    return result;
}

void projectile_update_ricochet(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80030560, "SCUS_942.49");
    if (object->projectile.victim)
    {
        uint32 y = object->projectile.impact[1];
        uint32 z = object->projectile.impact[2];
        object->projectile.current.vx = (sint16)object->projectile.impact[0];
        object->projectile.current.vy = (sint16)y;
        object->projectile.current.vz = (sint16)z;
        GAME_OBJECT *victim = object->projectile.victim;
        object->projectile.surface.material = 0;
        if (!victim->kind)
            vehicle_apply_damage(object->projectile.victim, object->projectile.owner, (uint32)object->projectile.hit_damage, object->projectile.impact, "KILLED BY %s'S %s", object->projectile.shooter_name, object->projectile.weapon_name);
        projectile_detonate(object);
        return;
    }
    WORLD_HIT collision;
    uint32 vector[4];
    sint16 direction[4];

    sint32 y = object->projectile.current.vy;
    sint32 z = object->projectile.current.vz;
    object->projectile.previous.vx = object->projectile.current.vx;
    object->projectile.previous.vy = (sint16)y;
    object->projectile.previous.vz = (sint16)z;
    gte_add_scaled_short(&object->projectile.current.vx, 136, &object->projectile.velocity.vx, &object->projectile.current.vx);
    vector[0] = object->projectile.current.vx - object->projectile.previous.vx;
    vector[2] = object->projectile.current.vz - object->projectile.previous.vz;
    vector[1] = object->projectile.current.vy - object->projectile.previous.vy;
    gte_vector_length(vector);
    vector[0] = object->projectile.velocity.vx;
    vector[1] = object->projectile.velocity.vy;
    vector[2] = object->projectile.velocity.vz;
    uint32 maximum_speed = object->projectile.speed;
    uint32 length = gte_vector_length(vector);
    uint32 difference = 1024 - length;
    uint32 speed = 1024 - (difference & (sint32)difference >> 31);
    difference = maximum_speed - speed;
    speed += difference & (sint32)difference >> 31;
    uint32 collisions = 0;
    for (;;)
    {
        if (world_trace_segment(&object->projectile.previous.vx, &object->projectile.current.vx, 2, &collision) != 1)
            break;
        ++collisions;
        object->projectile.current.vx = (sint16)((sint32)(collision.position[0] + 2048) >> 12);
        object->projectile.current.vy = (sint16)((sint32)(collision.position[1] + 2048) >> 12);
        object->projectile.current.vz = (sint16)((sint32)(collision.position[2] + 2048) >> 12);
        if (collisions >= 4 || collision.material == 7)
        {
            object->projectile.surface.material = 0;
            projectile_detonate(object);
            return;
        }
    }
    if (collisions)
    {
        direction[0] = (sint16)(object->projectile.previous.vx - ((sint32)(collision.position[0] + 2048) >> 12));
        direction[1] = (sint16)(object->projectile.previous.vy - ((sint32)(collision.position[1] + 2048) >> 12));
        direction[2] = (sint16)(object->projectile.previous.vz - ((sint32)(collision.position[2] + 2048) >> 12));
        VectorNormalSS((SVECTOR *)direction, (SVECTOR *)direction);
        sint32 nx = (sint16)collision.normal[0];
        sint32 ny = (sint16)collision.normal[1];
        sint32 nz = (sint16)collision.normal[2];
        uint32 doubled = (uint32)((sint32)(nx * direction[0] + (uint32)(ny * direction[1]) + nz * direction[2] + 2048) >> 12) << 1;
        vector[0] = ((sint32)(nx * doubled + 2048) >> 12) - direction[0];
        vector[1] = ((sint32)(ny * doubled + 2048) >> 12) - direction[1];
        vector[2] = ((sint32)(nz * doubled + 2048) >> 12) - direction[2];
        VectorNormalS((VECTOR *)vector, (SVECTOR *)direction);
        gte_scale_q12(vector, speed, direction);
        object->projectile.velocity.vx = (sint16)vector[0];
        object->projectile.velocity.vy = (sint16)vector[1];
        object->projectile.velocity.vz = (sint16)vector[2];
    }
    object->projectile.velocity.vy = (sint16)(object->projectile.velocity.vy + 512);
    object->projectile.transform.t[0] = (object->projectile.previous.vx + object->projectile.current.vx) / 2;
    object->projectile.transform.t[1] = (object->projectile.previous.vy + object->projectile.current.vy) / 2 - 64;
    sint32 midpoint_z = (object->projectile.previous.vz + object->projectile.current.vz) / 2;
    object->projectile.transform.t[2] = midpoint_z;
    object->position[0] = (sint16)object->projectile.transform.t[0];
    object->position[1] = (sint16)object->projectile.transform.t[1];
    object->position[2] = (sint16)midpoint_z;
    sint32 biased_speed = speed - 1024;
    if (biased_speed < 0)
        biased_speed = speed - 1;
    RotMatrixX((uint32)(biased_speed >> 10) << 6 | 32, &object->projectile.transform);
    matrix_orthonormalize_forward(&object->projectile.transform);
    if (cheat_enabled(14))
    {
        VECTOR scale = {8192, 8192, 8192, 0};
        ScaleMatrix(&object->projectile.transform, &scale);
    }
    object->projectile.age += 1;
    if (object_outside_world(object))
    {
        object->projectile.surface.material = 0;
        projectile_detonate(object);
    }
}

uint32 projectile_draw_ricochet(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x800309D4, "SCUS_942.49");
    MATRIX composed;
    PushMatrix();
    CompMatrix(view, &object->projectile.transform, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    uint32 result = effect_draw_mesh(&terrain.effect_meshes[8], ordering_table, cursor, end);
    PopMatrix();
    return result;
}

uint32 projectile_update_animated(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80030A74, "SCUS_942.49");
    projectile_steer(object);
    smoke_spawn(&object->projectile.current, terrain.effect_sprites[0].width);
    if (object->projectile.frame_timer >= 2)
    {
        uint8 next_frame = object->projectile.frame + 1;
        object->projectile.frame = next_frame;
        if (next_frame >= terrain.effect_animations[3].count)
            object->projectile.frame = 0;
        object->projectile.frame_timer = 0;
    }
    uint32 age = object->projectile.frame_timer + 1;
    object->projectile.frame_timer = age;
    return age;
}

uint32 projectile_draw_napalm(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    MATRIX composed;
    SVECTOR vertices[4] = {
        {-70, 0, -400, 0},
        {70,  0, -400, 0},
        {-70, 0, 0,    0},
        {70,  0, 0,    0},
    };
    uint32 result;
    FUNCTION_MARKER(0x80030AFC, "SCUS_942.49");
    if (object->projectile.trail_type == 1)
        projectile_draw_trail(object, ordering_table, cursor, end);
    result = object->projectile.fade_timer;
    if (result != 0)
        return result;
    const EFFECT_ANIMATION *sprite = &terrain.effect_sprites[0];
    const WORLD_UV *billboard_texture = sprite->frames[0];
    billboard_draw_sprite(&object->projectile.current, sprite->width, sprite->height, 0x80808080, billboard_texture, ordering_table, cursor, 1, end);
    PushMatrix();
    CompMatrix(view, &object->projectile.transform, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    const WORLD_UV *texture = terrain.effect_animations[3].frames[object->projectile.frame];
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
    PopMatrix();
    result = object->projectile.shadow;
    if (result != 0)
        return projectile_draw_shadow(object, ordering_table, cursor, end);
    return result;
}

uint32 projectile_ignite(GAME_OBJECT *object, uint32 mode)
{
    FUNCTION_MARKER(0x80030CD8, "SCUS_942.49");
    SVECTOR axis = {0, -700, 0, 0};
    SVECTOR position = {0};
    position.vx = object->projectile.current.vx;
    position.vy = object->projectile.current.vy;
    position.vz = object->projectile.current.vz;
    uint32 color = 0x202020;
    impact_ignite(&object->projectile.current, 0, 160, 8, 3, 768, mode, &axis, 0xFFFFFFFF);
    axis.vx = 0;
    axis.vy = 0;
    axis.vz = 0;
    impact_spawn(&position, 1, 768, mode, &axis, 0xFFFFFFFF);
    position.vy -= 96;
    GAME_OBJECT *owner = object->projectile.owner;
    return object_create(9, &(const RING_SPAWN){position, color, 32, 1024, 384, 15, owner, RING_UNTEXTURED, 1024, 700}) != NULL;
}

uint32 projectile_ignite_vehicle(GAME_OBJECT *object, GAME_OBJECT *handle)
{
    FUNCTION_MARKER(0x80030E34, "SCUS_942.49");
    impact_spawn(&object->projectile.current, 0, 256, 0, 0, 0xFFFFFFFF);
    return vehicle_ignite(handle, 0);
}

uint32 projectile_ignite_surface(GAME_OBJECT *object, uint32 mode)
{
    FUNCTION_MARKER(0x80030E80, "SCUS_942.49");
    return projectile_ignite(object, mode);
}

uint32 projectile_freeze_vehicle(GAME_OBJECT *object, GAME_OBJECT *state)
{
    FUNCTION_MARKER(0x80030EA0, "SCUS_942.49");
    state->vehicle.freeze_timer = 370688 >> 12;
    return impact_spawn(&object->projectile.current, 0, 256, 0, 0, 0xFFFFFFFF);
}

uint32 projectile_freeze_surface(GAME_OBJECT *object, uint32 mode)
{
    FUNCTION_MARKER(0x80030EF4, "SCUS_942.49");
    return impact_spawn(&object->projectile.current, 0, 256, mode, 0, 0xFFFFFFFF);
}

uint32 projectile_draw_freeze(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80030F2C, "SCUS_942.49");
    if (object->projectile.trail_type == 1)
        projectile_draw_trail(object, ordering_table, cursor, end);
    uint32 result = object->projectile.fade_timer;
    if (result)
        return result;
    const EFFECT_ANIMATION *sprite = &terrain.effect_sprites[0];
    const WORLD_UV *sprite_texture = sprite->frames[0];
    billboard_draw_sprite(&object->projectile.current, sprite->width, sprite->height, 0xA00000, sprite_texture, ordering_table, cursor, 1, end);
    PushMatrix();
    MATRIX composed;
    CompMatrix(view, &object->projectile.transform, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    const WORLD_UV *texture = terrain.effect_animations[3].frames[object->projectile.frame];
    SVECTOR vertices[4] = {
        {-70, 0, -400, 0},
        {70,  0, -400, 0},
        {-70, 0, 0,    0},
        {70,  0, 0,    0},
    };
    billboard_draw_quad(vertices, 0xA00000, texture, ordering_table, cursor, 1, end, 64);
    vertices[3].vx = 0;
    vertices[2].vx = 0;
    vertices[1].vx = 0;
    vertices[0].vx = 0;
    vertices[2].vy = 70;
    vertices[0].vy = 70;
    vertices[3].vy = -70;
    vertices[1].vy = -70;
    billboard_draw_quad(vertices, 0xA00000, texture, ordering_table, cursor, 1, end, 64);
    PopMatrix();
    result = object->projectile.shadow;
    if (result)
        return projectile_draw_shadow(object, ordering_table, cursor, end);
    return result;
}

uint32 projectile_draw_mortar(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80031104, "SCUS_942.49");
    if (object->projectile.trail_type == 1)
        projectile_draw_trail(object, ordering_table, cursor, end);
    uint32 result = object->projectile.fade_timer;
    if (result)
        return result;
    PushMatrix();
    MATRIX composed;
    CompMatrix(view, &object->projectile.transform, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    effect_draw_mesh(&terrain.effect_meshes[4], ordering_table, cursor, end);
    PopMatrix();
    result = object->projectile.shadow;
    if (result)
        return projectile_draw_shadow(object, ordering_table, cursor, end);
    return result;
}

uint32 projectile_mortar_vehicle(GAME_OBJECT *object, GAME_OBJECT *target)
{
    FUNCTION_MARKER(0x800311F0, "SCUS_942.49");
    return projectile_mortar_surface(object, 0);
}

uint32 projectile_mortar_surface(GAME_OBJECT *object, uint32 mode)
{
    FUNCTION_MARKER(0x80031210, "SCUS_942.49");
    SVECTOR position = {0};
    position.vx = object->projectile.current.vx;
    position.vy = object->projectile.current.vy;
    position.vz = object->projectile.current.vz;
    uint32 color = 0x202020;
    GAME_OBJECT *owner = object->projectile.owner;
    object_create(9, &(const RING_SPAWN){position, color, 32, 1024, 128, 30, owner, RING_UNTEXTURED, 764, 640});
    position.vy -= 200;
    return impact_spawn(&position, 0, 800, mode, 0, 0xFFFFFFFF);
}

uint32 projectile_update_rain(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x800317D0, "SCUS_942.49");
    if (object->projectile.fade_timer)
    {
        if (object->projectile.trail_type == 1)
            projectile_update_trail(object);
        uint32 age = object->projectile.age + 1;
        uint16 remaining = object->projectile.fade_timer - 1;
        object->projectile.fade_timer = remaining;
        object->projectile.age = age;
        return remaining ? age : object_request_removal(object);
    }
    uint32 radius = object->projectile.hit_damage;
    uint32 moved = projectile_advance(object, object, radius, radius);
    sint32 y = object->projectile.current.vy;
    sint32 z = object->projectile.current.vz;
    object->projectile.transform.t[0] = object->projectile.current.vx;
    object->projectile.transform.t[1] = y;
    object->projectile.transform.t[2] = z;
    if (!moved)
        return projectile_detonate(object);
    uint32 forward[3];
    forward[0] = object->projectile.transform.m[0][2];
    forward[2] = object->projectile.transform.m[2][2];
    forward[1] = 0;
    SVECTOR steering = {0};
    SVECTOR horizontal = {0};

    VectorNormalSS(&object->projectile.velocity, &steering);
    VectorNormalS((VECTOR *)forward, &horizontal);
    uint32 adjustment[3];

    gte_scale_q12(adjustment, 768, &horizontal.vx);
    steering.vx += adjustment[0];
    steering.vz += adjustment[2];
    steering.vy += adjustment[1];
    VectorNormalSS(&steering, &steering);
    uint32 velocity[3];

    gte_scale_q12(velocity, object->projectile.speed, &steering.vx);
    object->projectile.velocity.vx = (sint16)velocity[0];
    object->projectile.velocity.vy = (sint16)velocity[1];
    object->projectile.velocity.vz = (sint16)velocity[2];
    uint32 normalized[3];
    VectorNormal((VECTOR *)velocity, (VECTOR *)normalized);
    object->projectile.transform.m[0][2] = (sint16)normalized[0];
    object->projectile.transform.m[1][2] = (sint16)normalized[1];
    object->projectile.transform.m[2][2] = (sint16)normalized[2];
    if (normalized[0] && normalized[2])
    {
        object->projectile.transform.m[1][0] = (sint16)0;
        object->projectile.transform.m[0][0] = (sint16)normalized[2];
        object->projectile.transform.m[2][0] = (sint16)(0 - normalized[0]);
    }
    matrix_orthonormalize(&object->projectile.transform, 2, 0);
    if (object->projectile.trail_type)
        projectile_update_trail(object);
    uint32 age = object->projectile.age + 1;
    uint32 lifetime = object->projectile.lifetime;
    object->projectile.age = age;
    if (lifetime < age)
    {
        object->projectile.surface.material = 0;
        return projectile_detonate(object);
    }
    return age;
}

uint32 projectile_release_rain(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80031A10, "SCUS_942.49");
    SVECTOR normal = {0};
    normal.vx = object->projectile.transform.m[0][2];
    normal.vy = object->projectile.transform.m[1][2];
    normal.vz = object->projectile.transform.m[2][2];
    uint32 velocity[3];
    velocity[0] = object->projectile.velocity.vx;
    velocity[1] = object->projectile.velocity.vy;
    velocity[2] = object->projectile.velocity.vz;

    sint32 projection = vector_dot_normal(velocity, (const uint16 *)&normal.vx);
    gte_scale_q12(velocity, projection / 8, &normal.vx);
    SVECTOR emission = {0};
    sint32 angle = 682;
    for (uint32 index = 0; index < 6; ++index)
    {
        sint32 c = rcos(angle);
        uint32 x = (sint32)((uint32)c * 768 + 2048) >> 12;
        sint32 s = rsin(angle);
        angle = (uint32)angle + 682;
        emission.vx = x + velocity[0];
        emission.vz = ((sint32)((uint32)s * 768 + 2048) >> 12) + velocity[2];
        emission.vy = velocity[1] - 1536;
        object_create(17, &(const RAIN_SPAWN){object->projectile.current, emission});
    }
    GAME_OBJECT *owner = object->projectile.owner;
    uint32 result = vehicle_is_registered(owner);
    if (result)
        return vehicle_consume_ammo(owner, object->projectile.weapon);
    return result;
}

uint32 projectile_rotate_heading(sint16 *vector, uint32 angle)
{
    FUNCTION_MARKER(0x80031B90, "SCUS_942.49");
    sint32 c = rcos(angle);
    sint32 s = rsin(angle);
    sint32 x = vector[0];
    sint32 z = vector[2];
    vector[0] = (sint16)((sint32)(x * (uint32)c - z * (uint32)s + 2048) >> 12);
    sint32 result = (sint32)(x * (uint32)s + z * (uint32)c + 2048) >> 12;
    vector[2] = (sint16)result;
    return result;
}

uint32 projectile_draw_flower_power(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80031CDC, "SCUS_942.49");
    PushMatrix();
    MATRIX local = object->projectile.transform;
    MATRIX composed;
    RotMatrixY(object->projectile.age << 7, &local);
    CompMatrix(view, &local, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    effect_draw_mesh(&terrain.effect_meshes[6], ordering_table, cursor, end);
    PopMatrix();
    uint32 result = object->projectile.shadow;
    if (result)
        return projectile_draw_shadow(object, ordering_table, cursor, end);
    return result;
}

uint32 projectile_draw_roadkill_and_primeval(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80031EA8, "SCUS_942.49");
    uint32 result = object->projectile.fade_timer;
    if (result)
        return result;
    PushMatrix();
    MATRIX local = object->projectile.transform;
    MATRIX composed;
    RotMatrixY(object->projectile.age << 7, &local);
    RotMatrixX(0 - (object->projectile.age << 8), &local);
    CompMatrix(view, &local, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    effect_draw_mesh(&terrain.effect_meshes[3], ordering_table, cursor, end);
    PopMatrix();
    result = object->projectile.shadow;
    if (result)
        return projectile_draw_shadow(object, ordering_table, cursor, end);
    return result;
}

uint32 projectile_roadkill_surface(GAME_OBJECT *object, uint32 mode)
{
    FUNCTION_MARKER(0x80031FE8, "SCUS_942.49");
    sint32 y = object->projectile.current.vy;
    sint32 z = object->projectile.current.vz;
    sint32 x = object->projectile.current.vx;
    SVECTOR position = {0};
    position.vx = x;
    position.vy = y;
    position.vz = z;
    uint32 color = 48;
    impact_spawn(&position, 0, 1024, mode, 0, 0xFFFFFFFF);
    impact_spawn(&position, 1, 1024, mode, 0, 0xFFFFFFFF);
    position.vy -= 32;
    GAME_OBJECT *owner = object->projectile.owner;
    return object_create(9, &(const RING_SPAWN){position, color, 80, 1024, 384, 10, owner, 0, 760, 700}) != NULL;
}

uint32 projectile_roadkill_vehicle(GAME_OBJECT *object, GAME_OBJECT *target)
{
    FUNCTION_MARKER(0x800320F8, "SCUS_942.49");
    return projectile_roadkill_surface(object, 0);
}

uint32 projectile_update_spectre(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x800321CC, "SCUS_942.49");
    uint32 result = projectile_update_guided(object);
    object->projectile.surface_hit = 0;
    return result;
}

uint32 projectile_draw_grimm_and_primeval(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80032AA4, "SCUS_942.49");
    uint32 result = object->projectile.fade_timer;
    if (result)
        return result;
    PushMatrix();
    MATRIX composed;
    CompMatrix(view, &object->projectile.transform, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    effect_draw_mesh(&terrain.effect_meshes[1], ordering_table, cursor, end);
    PopMatrix();
    result = object->projectile.shadow;
    if (result)
        return projectile_draw_shadow(object, ordering_table, cursor, end);
    return result;
}

uint32 projectile_update_warthog(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x800336B4, "SCUS_942.49");
    projectile_update_guided(object);
    uint32 increment = ((object->projectile.lifetime ? ((sint16)projectile_specs[object->projectile.variant].radius) * (object->projectile.age << 12) / object->projectile.lifetime : 0xFFFFFFFF) + 2048) >> 12;
    object->projectile.hit_damage = (uint16)(projectile_specs[object->projectile.variant].radius + increment);
    return increment;
}

uint32 projectile_hit_prop(GAME_OBJECT *projectile, GAME_OBJECT *trigger)
{
    FUNCTION_MARKER(0x8004B8D8, "SCUS_942.49");
    if ((sint16)trigger->prop.health == 255)
        return 0;
    sint32 first_y = projectile->position[1];
    sint32 first_z = projectile->position[2];
    sint32 first_x = projectile->position[0];
    sint32 second_x = trigger->position[0];
    sint32 second_y = trigger->position[1];
    sint32 second_z = trigger->position[2];
    sint32 radius = trigger->radius;
    sint32 delta[3] = {first_x - second_x, first_y - second_y, first_z - second_z};
    if ((sint32)gte_vector_length((const uint32 *)delta) >= radius)
        return 0;
    sint32 current = (sint16)trigger->prop.health;
    trigger->prop.health = (uint16)(trigger->prop.health - (current < projectile->projectile.hit_damage ? (uint32)current : (uint32)projectile->projectile.hit_damage));
    object_request_removal(projectile);
    prop_on_destroyed(trigger, projectile->projectile.owner);
    return 1;
}

uint32 bullet_hit_prop(GAME_OBJECT *bullet, GAME_OBJECT *trigger)
{
    FUNCTION_MARKER(0x8004B9CC, "SCUS_942.49");
    if ((sint16)trigger->prop.health == 255)
        return 0;
    sint32 first_y = bullet->position[1];
    sint32 first_z = bullet->position[2];
    sint32 first_x = bullet->position[0];
    sint32 second_x = trigger->position[0];
    sint32 second_y = trigger->position[1];
    sint32 second_z = trigger->position[2];
    sint32 radius = trigger->radius;
    sint32 delta[3] = {first_x - second_x, first_y - second_y, first_z - second_z};
    if ((sint32)gte_vector_length((const uint32 *)delta) >= radius)
        return 0;
    sint32 current = (sint16)trigger->prop.health;
    trigger->prop.health = (uint16)(trigger->prop.health - (current < 10 ? (uint32)current : 10));
    prop_on_destroyed(trigger, bullet->projectile.owner);
    object_request_removal(bullet);
    return 1;
}
