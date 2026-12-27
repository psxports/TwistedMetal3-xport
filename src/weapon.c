#include "game.h"
#include "psx_spu.h"

GAME_OBJECT *vehicle_aim_weapon(uint32 mode, GAME_OBJECT *vehicle, MATRIX *output);
uint32 vehicle_step_weapon(GAME_OBJECT *vehicle, uint32 step);
uint32 vehicle_weapon_is_persistent(GAME_OBJECT *vehicle);
uint32 weapon_compute_impact_thresholds(void);

const SVECTOR special_muzzle_offset = {0, -200, 0, 0};

void weapon_fire_auger_special(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80018AB4, "SCUS_942.49");
    GAME_OBJECT *sound = vehicle->vehicle.special_sound;
    vehicle->vehicle.drill.remaining = 60;
    vehicle->vehicle.drill_target = NULL;
    if (sound)
        return;
    uint32 sound_id = vehicle->vehicle.profile->special_sample;
    sound = object_create(22, &(const SOUND_SPAWN){.sample = sound_id, .flags = 5, .owner = vehicle, .pitch = 1536});
    vehicle->vehicle.special_sound = sound;
}

void weapon_fire_hammerhead_special(GAME_OBJECT *vehicle, uint32 direction_mode)
{
    FUNCTION_MARKER(0x80018B0C, "SCUS_942.49");
    sint32 axis_x = vehicle->vehicle.pose.m[0][2];
    sint32 axis_y = vehicle->vehicle.pose.m[1][2];
    sint32 axis_z = vehicle->vehicle.pose.m[2][2];
    vehicle->vehicle.ram.direction = direction_mode;
    sint16 axis[4] = {0};
    axis[0] = axis_x;
    axis[1] = axis_y;
    axis[2] = axis_z;
    if (vehicle->vehicle.ram.direction == 1)
    {
        axis[0] = -axis_x;
        axis[1] = -axis_y;
        axis[2] = -axis_z;
    }
    uint32 impulse[3];
    gte_scale_raw(impulse, 4096, axis);
    for (uint32 i = 0; i < 8; ++i)
    {
        VEHICLE_PARTICLE *point = &vehicle->vehicle.particles[i];
        point->force[0] += impulse[0];
        point->force[2] += impulse[2];
        point->force[1] += impulse[1];
    }
    vehicle->vehicle.ram.remaining = 60;
    uint32 sound_id = vehicle->vehicle.profile->special_sample;
    object_create(22, &(const SOUND_SPAWN){.sample = sound_id, .flags = 1, .owner = vehicle});
}

uint32 weapon_initialize_tables(void)
{
    FUNCTION_MARKER(0x8002C334, "SCUS_942.49");
    static uint32 initialized;
    if (!initialized)
    {
        initialized = 1;
        for (uint32 type = 0; type < 16; ++type)
        {
            special_recharge_period[type] = special_specs[type].recharge_period;
        }
    }
    return weapon_compute_impact_thresholds();
}

uint32 weapon_compute_impact_thresholds(void)
{
    FUNCTION_MARKER(0x8002D110, "SCUS_942.49");
    uint32 minimum = 0x7FFFFFFF;
    uint32 maximum = 0;
    for (uint32 row = 0; row < 24; ++row)
    {
        uint32 first = projectile_specs[row].impact_force;
        uint32 mask = (sint32)first >> 31;
        uint32 magnitude = (first ^ mask) - mask;
        if (magnitude < minimum)
            minimum = magnitude;
        if (magnitude > maximum)
            maximum = magnitude;
        uint32 second = projectile_specs[row].recoil;
        mask = (sint32)second >> 31;
        magnitude = (second ^ mask) - mask;
        if (magnitude < minimum)
            minimum = magnitude;
        if (magnitude > maximum)
            maximum = magnitude;
    }
    uint32 step = (maximum - minimum) / 6;
    for (uint32 i = 0; i < 6; ++i)
    {
        impact_thresholds[i] = (i + 1) * step;
    }
    uint32 magnitudes[48];
    for (uint32 bucket = 0; bucket < 5; ++bucket)
    {
        for (;;)
        {
            uint32 count = 0;
            uint32 lower = 0;
            for (uint32 row = 0; row < 24; ++row)
            {
                uint32 duplicate = 0;
                for (uint32 column = 0; column < 2; ++column)
                {
                    uint32 value = column ? projectile_specs[row].impact_force : projectile_specs[row].recoil;
                    uint32 mask = (sint32)value >> 31;
                    uint32 magnitude = (value ^ mask) - mask;
                    lower = bucket ? impact_thresholds[bucket - 1] : 0;
                    if (magnitude < impact_thresholds[bucket] && lower < magnitude)
                    {
                        for (uint32 i = 0; i < count; ++i)
                        {
                            if (magnitudes[i] == magnitude)
                            {
                                duplicate = 1;
                                break;
                            }
                        }
                        if (!duplicate)
                        {
                            magnitudes[count] = magnitude;
                            ++count;
                        }
                    }
                }
            }
            if (count < 9)
                break;
            uint32 upper = impact_thresholds[bucket];
            uint32 difference = upper - lower;
            uint32 half = (sint32)(difference + (difference >> 31)) >> 1;
            impact_thresholds[bucket] = upper - half;
        }
    }
    return 0;
}

GAME_OBJECT *vehicle_choose_target(GAME_OBJECT *object, const MATRIX *matrix)
{
    FUNCTION_MARKER(0x8002D3B4, "SCUS_942.49");
    sint16 origin[3];
    origin[0] = object->position[0];
    origin[1] = object->position[1];
    origin[2] = object->position[2];
    GAME_OBJECT *selected = NULL;
    sint32 best = 0x80000000;
    for (sint32 index = 0; index < (sint32)match_settings.registry.count; ++index)
    {
        GAME_OBJECT *candidate = match_settings.registry.vehicles[index];
        if (candidate == object)
            continue;
        if (object->vehicle.role == 1)
        {
            if (candidate->vehicle.role == 0)
                continue;
            if (candidate->vehicle.role == 1 && !match_settings.game_type)
                continue;
        }
        sint16 point[3];
        point[0] = candidate->position[0];
        point[1] = candidate->position[1];
        point[2] = candidate->position[2];
        uint32 distance = approximate_length_3d(point[0] - origin[0], point[1] - origin[1], point[2] - origin[2]);
        sint32 direction[3];
        direction[0] = matrix->m[0][2];
        direction[1] = matrix->m[1][2];
        direction[2] = matrix->m[2][2];
        sint32 displacement[3];
        displacement[0] = point[0] - (uint32)matrix->t[0];
        displacement[1] = point[1] - (uint32)matrix->t[1];
        displacement[2] = point[2] - (uint32)matrix->t[2];
        uint32 difference = 1 - distance;
        uint32 magnitude = 1 - (difference & (sint32)difference >> 31);
        sint16 normalized[4];
        VectorNormalS((VECTOR *)displacement, (SVECTOR *)normalized);
        uint32 dot = (uint32)(direction[0] * normalized[0]) + (uint32)(direction[2] * normalized[2]);
        uint32 scaled = (sint32)((dot << 4) + 2048) >> 12;
        sint32 score;
        if ((sint32)dot < 0)
        {
            uint32 sum = scaled + magnitude;
            sint32 sign = (sint32)sum >> 31;
            score = (sum ^ sign) - sign + 0x80000000;
        }
        else
            score = scaled - magnitude;
        if (score >= best)
        {
            best = score;
            selected = candidate;
        }
    }
    return selected;
}

GAME_OBJECT *vehicle_aim_weapon(uint32 mode, GAME_OBJECT *vehicle, MATRIX *output)
{
    FUNCTION_MARKER(0x8002E964, "SCUS_942.49");
    GAME_OBJECT *target = vehicle->vehicle.target;
    const MATRIX *source = &vehicle->vehicle.pose;
    if (mode == 1)
    {
        for (uint32 row = 0; row < 3; ++row)
        {
            output->m[row][0] = -source->m[row][0];
        }
        for (uint32 row = 0; row < 3; ++row)
        {
            output->m[row][1] = source->m[row][1];
        }
        for (uint32 row = 0; row < 3; ++row)
        {
            output->m[row][2] = -source->m[row][2];
        }
        for (uint32 i = 0; i < 3; ++i)
        {
            output->t[i] = source->t[i];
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
        *output = *source;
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

void weapon_fire_remote(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x8002F880, "SCUS_942.49");
    GAME_OBJECT *effect = vehicle->vehicle.weapons[5].active;
    if (effect)
    {
        object_request_removal(effect);
        vehicle->vehicle.weapons[5].active = NULL;
    }
    else
    {
        sint16 position[4];
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            sint32 first = vehicle->vehicle.particles[5].position[axis];
            sint32 second = vehicle->vehicle.particles[4].position[axis];
            position[axis] = (first + second) / 2;
        }
        WEAPON_SLOT *slot = &vehicle->vehicle.weapons[5];
        slot->active = object_create(slot->object_type, &(const CHARGE_SPAWN){slot->variant, vehicle, position});
    }
}

void weapon_fire_rain(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x8003177C, "SCUS_942.49");
    GAME_OBJECT *object = vehicle->vehicle.weapons[8].active;
    if (object)
    {
        projectile_detonate(object);
        vehicle->vehicle.weapons[8].active = NULL;
    }
    else
    {
        uint32 weapon = vehicle->vehicle.input.weapon;
        GAME_OBJECT *created = weapon_spawn_projectile(vehicle, weapon, mode);
        vehicle->vehicle.weapons[8].active = created;
    }
}

void weapon_fire_flower_power_special(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80031C30, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    vehicle_muzzle_position(vehicle, 2, &position);
    object_create(8, &(const PROJECTILE_SPAWN){15, 21, vehicle, target, &position, &matrix, mode});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
}

void weapon_fire_roadkill_special(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80031DFC, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    vehicle_muzzle_position(vehicle, 2, &position);
    object_create(8, &(const PROJECTILE_SPAWN){15, 17, vehicle, target, &position, &matrix, mode});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1000});
}

void weapon_fire_spectre_special(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80032118, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    vehicle_muzzle_position(vehicle, 2, &position);
    GAME_OBJECT *projectile = object_create(8, &(const PROJECTILE_SPAWN){15, 15, vehicle, target, &position, &matrix, mode});
    if (projectile)
        projectile->projectile.collide_world = 0;
    uint32 sound = vehicle->vehicle.profile->special_sample;
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
}

void weapon_fire_sweet_tooth_special(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x800321F4, "SCUS_942.49");
    GAME_OBJECT *active = vehicle->vehicle.weapons[15].active;
    if (active)
    {
        projectile_detonate(active);
        vehicle->vehicle.weapons[15].active = NULL;
    }
    else
    {
        MATRIX matrix = {0};
        SVECTOR position = {0};
        GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
        vehicle_muzzle_position(vehicle, 2, &position);
        GAME_OBJECT *created = object_create(8, &(const PROJECTILE_SPAWN){15, 16, vehicle, target, &position, &matrix, mode});
        if (created)
        {
            created->projectile.model = vehicle->vehicle.models[0];
            created->projectile.model_group = 0;
            const VEHICLE_MODEL *model = vehicle->vehicle.models[0];
            for (uint32 index = 0; index < model->geometry->group_count; ++index)
            {
                if (model->groups[index].kind == 4)
                {
                    created->projectile.model_group = (sint16)index;
                    break;
                }
            }
            vehicle->vehicle.weapons[15].active = created;
        }
    }
    uint32 sound = vehicle->vehicle.profile->special_sample;
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
}

void weapon_fire_thumper_special(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x800326CC, "SCUS_942.49");
    object_create(30, &vehicle);
    uint32 sound = vehicle->vehicle.profile->special_sample;
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
}

void weapon_fire_minion_special(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80032720, "SCUS_942.49");
    SVECTOR seed = special_muzzle_offset;
    MATRIX matrix = {0};
    SVECTOR position = {0};
    SVECTOR offset = {0};
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    vehicle_muzzle_position(vehicle, 2, &position);
    ApplyMatrixSV(&vehicle->vehicle.pose, &seed, &offset);
    offset.vx += position.vx;
    offset.vy += position.vy;
    offset.vz += position.vz;
    object_create(8, &(const PROJECTILE_SPAWN){3, 3, vehicle, target, &offset, &matrix, mode});
    object_create(8, &(const PROJECTILE_SPAWN){15, 19, vehicle, target, &position, &matrix, mode});
    vehicle_muzzle_position(vehicle, 0, &position);
    object_create(8, &(const PROJECTILE_SPAWN){15, 20, vehicle, target, &position, &matrix, mode});
    vehicle_muzzle_position(vehicle, 1, &position);
    object_create(8, &(const PROJECTILE_SPAWN){15, 20, vehicle, target, &position, &matrix, mode});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
}

void weapon_fire_primeval_special(GAME_OBJECT *object, uint32 mode)
{
    FUNCTION_MARKER(0x800328F4, "SCUS_942.49");
    MATRIX matrix;
    SVECTOR position;
    sint16 transformed[4];
    GAME_OBJECT *target = vehicle_aim_weapon(mode, object, &matrix);
    vehicle_muzzle_position(object, 2, &position);
    SVECTOR local = special_muzzle_offset, rotated;
    ApplyMatrixSV(&object->vehicle.pose, &local, &rotated);
    memcpy(transformed, &rotated, sizeof(transformed));
    transformed[0] = (sint16)(transformed[0] + position.vx);
    transformed[1] = (sint16)(transformed[1] + position.vy);
    transformed[2] = (sint16)(transformed[2] + position.vz);
    object_create(8, &(const PROJECTILE_SPAWN){15, 22, object, target, &position, &matrix, mode});
    vehicle_muzzle_position(object, 0, &position);
    object_create(8, &(const PROJECTILE_SPAWN){15, 22, object, target, &position, &matrix, mode});
    vehicle_muzzle_position(object, 1, &position);
    object_create(8, &(const PROJECTILE_SPAWN){15, 23, object, target, &position, &matrix, mode});
    object_create(22, &(const SOUND_SPAWN){.sample = (uint32)object->vehicle.profile->special_sample, .flags = 5, .owner = object, .pitch = 1200});
}

void weapon_fire_mr_grimm_special(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80032B74, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    vehicle_muzzle_position(vehicle, 2, &position);
    object_create(8, &(const PROJECTILE_SPAWN){15, 18, vehicle, target, &position, &matrix, mode});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
}

void weapon_fire_club_kid_special(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80032C20, "SCUS_942.49");
    uint32 x = vehicle->vehicle.body_center[0];
    uint32 y = vehicle->vehicle.body_center[1];
    uint32 z = vehicle->vehicle.body_center[2];
    SVECTOR position = {0};
    position.vx = x;
    position.vy = y;
    position.vz = z;
    object_create(15, &(const VORTEX_SPAWN){vehicle, position});
}

void weapon_fire_axel_special(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80032D5C, "SCUS_942.49");
    uint32 x = vehicle->vehicle.pose.t[0];
    uint32 y = vehicle->vehicle.pose.t[1];
    uint32 z = vehicle->vehicle.pose.t[2];
    SVECTOR position = {0};
    position.vx = x;
    position.vy = y;
    position.vz = z;
    SVECTOR velocity = {0};
    uint32 color = 0x808080;
    ring_project_velocity(vehicle, &velocity);
    position.vy -= 20;
    object_create(9, &(const RING_SPAWN){position, color, 40, 0, 200, 15, vehicle, 4, 2048, 1940, &velocity, &vehicle->vehicle.pose, 1});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 940});
}

void weapon_fire_firestarter_special(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80032E4C, "SCUS_942.49");
    object_create(19, &vehicle);
    uint32 sound = vehicle->vehicle.profile->special_sample;
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1300});
}

void weapon_fire_darkside_special(GAME_OBJECT *object, uint32 mode)
{
    FUNCTION_MARKER(0x80032EA0, "SCUS_942.49");
    MATRIX matrix;
    SVECTOR position;
    GAME_OBJECT *target = vehicle_aim_weapon(mode, object, &matrix);
    vehicle_muzzle_position(object, 2, &position);
    object_create(8, &(const PROJECTILE_SPAWN){3, 3, object, target, &position, &matrix, mode});
    object_create(19, &object);
    object_create(22, &(const SOUND_SPAWN){.sample = (uint32)object->vehicle.profile->special_sample, .flags = 5, .owner = object, .pitch = 1300});
}

void weapon_fire_lightning(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80032F60, "SCUS_942.49");
    for (uint32 index = 0; index < 128; ++index)
    {
        const WORLD_MARKER *point = &terrain.markers[index];
        if ((uint32)point->kind == 3)
        {
            object_create(25,
                          &(const LIGHTNING_SPAWN){
                              NULL, {point->x, point->y, point->z, 0},
                               8192, -6291456, 10
            });
        }
        else if (!point->kind)
            break;
    }
}

void weapon_fire_spaceship(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x8003302C, "SCUS_942.49");
    for (uint32 index = 0; index < 128; ++index)
    {
        const WORLD_MARKER *point = &terrain.markers[index];
        if ((uint32)point->kind == 5)
        {
            object_create(25,
                          &(const LIGHTNING_SPAWN){
                              NULL, {point->x, point->y, point->z, 0},
                               6144, -2097152, 20
            });
        }
        else if (!point->kind)
            break;
    }
}

void weapon_fire_outlaw_special(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x800330F8, "SCUS_942.49");
    object_create(25, &(const LIGHTNING_SPAWN){.owner = vehicle, .radius = 2048, .force_y = -6291456, .damage = 10});
}

void weapon_fire_eye(GAME_OBJECT *object, uint32 mode)
{
    FUNCTION_MARKER(0x80033150, "SCUS_942.49");
    sint16 position[4], direction[4];
    uint32 vector[4];
    MATRIX matrix = {0};
    if (!object->vehicle.weapons[11].active)
    {
        position[0] = (sint16)((object->vehicle.particles[5].position[0] + object->vehicle.particles[4].position[0]) / 2);
        position[1] = (sint16)((object->vehicle.particles[5].position[1] + object->vehicle.particles[4].position[1]) / 2);
        position[2] = (sint16)((object->vehicle.particles[5].position[2] + object->vehicle.particles[4].position[2]) / 2);
        WEAPON_SLOT *slot = &object->vehicle.weapons[11];
        slot->active = object_create(slot->object_type, &(const CHARGE_SPAWN){slot->variant, object, position});
        return;
    }
    const WORLD_MARKER *markers = terrain.markers;
    uint32 kind = markers[0].kind;
    uint32 index = 0;
    if (kind != 2)
    {
        if (kind)
        {
            while (index + 1 < 128)
            {
                ++index;
                kind = markers[index].kind;
                if (!kind || kind == 2)
                    break;
            }
        }
        kind = terrain.markers[index].kind;
    }
    if (kind == 2 && index < 128)
    {
        GAME_OBJECT *effect = object->vehicle.weapons[11].active;
        sint32 x = effect->position[0];
        sint32 y = effect->position[1];
        sint32 z = effect->position[2];
        const WORLD_MARKER *point = &terrain.markers[index];
        position[0] = point->x;
        position[1] = point->y;
        position[2] = point->z;
        vector[0] = x - position[0];
        vector[1] = y - position[1];
        vector[2] = z - position[2];
        VectorNormalS((VECTOR *)vector, (SVECTOR *)direction);
        matrix.m[1][0] = 0;
        matrix.m[0][2] = direction[0];
        matrix.m[1][2] = direction[1];
        matrix.m[2][2] = direction[2];
        matrix.m[0][0] = direction[2];
        matrix.m[2][0] = -direction[0];
        matrix_orthonormalize(&matrix, 2, 0);
        object_create(20,
                      &(const BEAM_SPAWN){
                          object, &matrix, {position[0], position[1], position[2], 0}
        });
    }
    object_request_removal(object->vehicle.weapons[11].active);
    object->vehicle.weapons[11].active = NULL;
}

void weapon_fire_radar(GAME_OBJECT *object, uint32 mode)
{
    FUNCTION_MARKER(0x800333A4, "SCUS_942.49");
    const WORLD_MARKER *markers = terrain.markers;
    uint32 index = 0;
    uint32 kind = markers[0].kind;
    if (kind != 2)
    {
        if (kind)
        {
            while (index + 1 < 128)
            {
                ++index;
                kind = markers[index].kind;
                if (!kind || kind == 2)
                    break;
            }
        }
        kind = terrain.markers[index].kind;
    }
    if (kind != 2 || index >= 128)
        return;
    GAME_OBJECT *source = prop_get_aiming();
    if (!source)
        return;
    sint16 position[4], direction[4];
    uint32 vector[4];
    MATRIX matrix = {0};
    const WORLD_MARKER *point = &terrain.markers[index];
    position[0] = point->x;
    position[1] = point->y;
    position[2] = point->z;
    vector[0] = source->prop.transform.m[0][2];
    vector[1] = source->prop.transform.m[1][2];
    vector[2] = source->prop.transform.m[2][2];
    VectorNormalS((VECTOR *)vector, (SVECTOR *)direction);
    matrix.m[1][0] = 0;
    matrix.m[0][2] = direction[0];
    matrix.m[1][2] = direction[1];
    matrix.m[2][2] = direction[2];
    matrix.m[0][0] = direction[2];
    matrix.m[2][0] = -direction[0];
    matrix_orthonormalize(&matrix, 2, 0);
    object_create(20,
                  &(const BEAM_SPAWN){
                      object, &matrix, {position[0], position[1], position[2], 0}
    });
}

void weapon_fire_warthog_special(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80033534, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    vehicle_muzzle_position(vehicle, 2, &position);
    projectile_specs[14].red = 180;
    projectile_specs[14].green = 180;
    projectile_specs[14].blue = 180;
    object_create(8, &(const PROJECTILE_SPAWN){15, 14, vehicle, target, &position, &matrix, mode});
    projectile_specs[14].red = 255;
    projectile_specs[14].green = 0;
    projectile_specs[14].blue = 0;
    vehicle_muzzle_position(vehicle, 0, &position);
    object_create(8, &(const PROJECTILE_SPAWN){15, 14, vehicle, target, &position, &matrix, mode});
    projectile_specs[14].red = 0;
    projectile_specs[14].green = 0;
    projectile_specs[14].blue = 255;
    vehicle_muzzle_position(vehicle, 1, &position);
    object_create(8, &(const PROJECTILE_SPAWN){15, 14, vehicle, target, &position, &matrix, mode});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
}

void weapon_fire_selected_projectile(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x8003372C, "SCUS_942.49");
    weapon_spawn_projectile(vehicle, vehicle->vehicle.input.weapon, mode);
}

GAME_OBJECT *weapon_spawn_projectile(GAME_OBJECT *vehicle, uint32 weapon, uint32 mode)
{
    FUNCTION_MARKER(0x80033754, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    vehicle_muzzle_position(vehicle, 2, &position);
    uint32 kind = vehicle->vehicle.weapons[weapon].variant;
    return object_create(8, &(const PROJECTILE_SPAWN){weapon, kind, vehicle, target, &position, &matrix, mode});
}

uint32 vehicle_initialize_weapons(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x800337F4, "SCUS_942.49");
    for (uint32 index = 0; index < 15; ++index)
    {
        const WEAPON_SPEC *spec = &weapon_specs[index];
        WEAPON_SLOT *weapon = &vehicle->vehicle.weapons[index];
        weapon->ammo = -1;
        if (vehicle->vehicle.role == 1)
            weapon->ammo = index != 3 && index < 10 && cheat_enabled(7) ? 99 : spec->initial;
        weapon->object_type = spec->object_type;
        weapon->variant = spec->variant;
        weapon->cooldown = 0;
        weapon->active = NULL;
        weapon->fire = spec->fire;
    }
    uint32 type = vehicle->vehicle.type;
    WEAPON_SLOT *special = &vehicle->vehicle.weapons[15];
    special->ammo = vehicle->vehicle.role == 1 ? (sint16)special_specs[type].initial : -1;
    special->active = NULL;
    special->variant = 0;
    special->cooldown = 0;
    special->fire = special_specs[type].fire;
    vehicle->vehicle.recharge_timer = 0;
    vehicle->vehicle.recharge_interval = (special_recharge_period[type] * 30 + 2048) >> 12;
    if (cheat_enabled(8))
    {
        for (uint32 index = 0; index < 24; ++index)
        {
            projectile_specs[index].full_homing = 1;
        }
    }
    if (cheat_enabled(9))
    {
        for (uint32 index = 0; index < 16; ++index)
        {
            special_recharge_period[index] = 4096;
        }
    }
    if (cheat_enabled(13))
    {
        uint16 strength = projectile_specs[1].homing_strength;
        projectile_behaviors[7].update = projectile_update_guided;
        projectile_specs[7].homing_strength = strength;
    }
    if (cheat_enabled(16))
        vehicle->vehicle.weapons[3].ammo = 99;
    return 99;
}

uint32 vehicle_select_if_empty(GAME_OBJECT *vehicle, uint32 weapon)
{
    FUNCTION_MARKER(0x80033A10, "SCUS_942.49");
    for (uint32 index = 0; index < 16; ++index)
    {
        sint32 ammo = vehicle->vehicle.weapons[index].ammo;
        if (ammo)
            return ammo;
    }
    vehicle->vehicle.input.weapon = weapon;
    vehicle->vehicle.weapons[weapon].cooldown = 0;
    return weapon;
}

uint32 vehicle_step_weapon(GAME_OBJECT *vehicle, uint32 step)
{
    FUNCTION_MARKER(0x80033A4C, "SCUS_942.49");
    uint32 selected = vehicle->vehicle.input.weapon + step;
    vehicle->vehicle.input.weapon = selected;
    if ((sint32)selected >= 16)
    {
        vehicle->vehicle.input.weapon = 0;
        return 0;
    }
    if ((sint32)selected < 0)
        vehicle->vehicle.input.weapon = 15;
    return 15;
}

uint32 vehicle_cycle_weapon(GAME_OBJECT *vehicle, uint32 step)
{
    FUNCTION_MARKER(0x80033A80, "SCUS_942.49");
    uint32 selected;
    sint32 cooldown = vehicle->vehicle.weapons[vehicle->vehicle.input.weapon].cooldown;
    vehicle_step_weapon(vehicle, step);
    sint32 ammo = vehicle->vehicle.weapons[vehicle->vehicle.input.weapon].ammo;
    for (uint32 remaining = 15; !ammo && remaining; --remaining)
    {
        vehicle_step_weapon(vehicle, step);
        ammo = vehicle->vehicle.weapons[vehicle->vehicle.input.weapon].ammo;
    }
    selected = vehicle->vehicle.input.weapon;
    vehicle->vehicle.weapons[selected].cooldown = cooldown;
    return selected;
}

void vehicle_recharge_special(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80033B38, "SCUS_942.49");
    if (vehicle->vehicle.role != 1)
        return;
    if ((uint32)vehicle->vehicle.weapons[15].ammo >= special_specs[vehicle->vehicle.type].maximum)
        return;
    uint32 increment = (uint16)vehicle->vehicle.recharge_timer + 1;
    if (vehicle->vehicle.recharge_timer < vehicle->vehicle.recharge_interval)
    {
        vehicle->vehicle.recharge_timer = (sint16)increment;
        return;
    }
    vehicle_select_if_empty(vehicle, 15);
    uint32 current_ammo = (uint16)vehicle->vehicle.weapons[15].ammo;
    vehicle->vehicle.recharge_timer = (sint16)0;
    increment = current_ammo + 1;
    vehicle->vehicle.weapons[15].ammo = (sint16)increment;
}

uint32 vehicle_fire_weapon(GAME_OBJECT *vehicle, uint32 firing_mode)
{
    FUNCTION_MARKER(0x80033BCC, "SCUS_942.49");
    uint32 weapon = vehicle->vehicle.input.weapon;
    uint32 interval = weapon < 15 ? weapon_specs[weapon].fire_period : special_specs[vehicle->vehicle.type].fire_period;
    vehicle->vehicle.weapons[weapon].cooldown = (interval * 30 + 2048) >> 12;
    vehicle->vehicle.weapons[weapon].fire(vehicle, firing_mode);
    if (vehicle->vehicle.input.weapon == 15 && vehicle->vehicle.role == 1)
    {
        pad_player_feedback(vehicle->vehicle.player, vehicle->vehicle.type + 22);
    }
    uint32 persistent = vehicle_weapon_is_persistent(vehicle);
    if (!persistent)
        return vehicle_consume_ammo(vehicle, vehicle->vehicle.input.weapon);
    return persistent;
}

uint32 vehicle_weapon_is_persistent(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80033CB4, "SCUS_942.49");
    return vehicle->vehicle.input.weapon == 5 || vehicle->vehicle.input.weapon == 8 || vehicle->vehicle.input.weapon == 11 || vehicle->vehicle.input.weapon == 15 && vehicle->vehicle.weapons[15].fire == weapon_fire_sweet_tooth_special;
}

uint32 vehicle_weapon_is_active(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80033CFC, "SCUS_942.49");
    if (!vehicle->vehicle.weapons[vehicle->vehicle.input.weapon].active)
        return 0;
    return vehicle_weapon_is_persistent(vehicle) != 0;
}

uint32 vehicle_consume_ammo(GAME_OBJECT *vehicle, uint32 weapon)
{
    FUNCTION_MARKER(0x80033E94, "SCUS_942.49");
    if (vehicle->vehicle.role != 1)
        return 1;
    uint32 unlimited_ammo = cheat_enabled(7);
    uint32 slot_offset = weapon << 4;
    if (unlimited_ammo)
        return slot_offset;
    WEAPON_SLOT *slot = &vehicle->vehicle.weapons[weapon];
    uint32 remaining = ((uint16)slot->ammo) - 1;
    slot->ammo = (sint16)remaining;
    uint32 result = remaining << 16;
    if (vehicle->vehicle.input.weapon == weapon && !result)
        return vehicle_cycle_weapon(vehicle, 1);
    return result;
}
