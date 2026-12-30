#include "game.h"
#include "online.h"
#include "hd.h"
#include "psx_spu.h"

uint32 friction_axis_fraction(uint32 position, uint32 offset, uint32 drift, uint32 base, sint32 factor, sint32 duration);
uint32 friction_side_fraction(uint32 base, uint32 offset, uint32 addend, sint32 factor);
uint32 friction_stop_fraction(sint32 left, uint32 offset, sint32 factor);
uint32 particle_apply_friction(VEHICLE_PARTICLE *particle, const sint16 *normal, uint32 impulse, uint32 static_friction, uint32 sliding_friction);
uint32 vehicle_apply_drive_forces(GAME_OBJECT *vehicle);
uint32 vehicle_apply_springs(GAME_OBJECT *vehicle);
uint32 vehicle_apply_wheel_friction(GAME_OBJECT *vehicle, VEHICLE_WHEEL *component, VEHICLE_PARTICLE *particle, uint32 normal_impulse, const sint16 *normal, sint32 surface);
uint32 vehicle_build_box(VEHICLE_BOX *box);
uint32 vehicle_explode(GAME_OBJECT *object, const uint32 *origin);
uint32 vehicle_intersect_box(const sint16 *origin, const uint32 *vector, const sint16 *minimum, const sint16 *maximum, uint32 *output);
uint32 vehicle_reset_suspension(GAME_OBJECT *vehicle);
uint32 vehicle_right_chassis(GAME_OBJECT *vehicle);
uint32 vehicle_try_drill_contact(GAME_OBJECT *vehicle, GAME_OBJECT *target);
uint32 vehicle_try_ram_contact(GAME_OBJECT *vehicle, GAME_OBJECT *target);
uint32 vehicle_update_suspension(GAME_OBJECT *vehicle);
void particle_integrate(VEHICLE_PARTICLE *particle);
void particle_trace_terrain(VEHICLE_PARTICLE *object);

const uint8 vehicle_face_corners[6][4] = {
    {6, 5, 2, 1},
    {0, 1, 2, 3},
    {7, 6, 1, 0},
    {7, 4, 3, 0},
    {7, 6, 5, 4},
    {4, 5, 2, 3},
};

uint32 vehicle_init_physics(GAME_OBJECT *vehicle, const sint16 *position, const sint16 *heading)
{
    FUNCTION_MARKER(0x8001E430, "SCUS_942.49");
    if (!vehicle_physics.initialized)
    {
        vehicle_physics = (VEHICLE_PHYSICS){
            .gravity = 1888, .stiffness = 65536, .damping = 256, .friction = 1638, .surfaces = {{31744, 8192, 30720, 8192, 3072, 1536, 0}, {31744, 8192, 30720, 8192, 3072, 1536, 0}, {12288, 6144, 12288, 6144, 3072, 1536, 0}, {12288, 6144, 12288, 6144, 3072, 1536, 48}, {12288, 6144, 12288, 6144, 3072, 1536, 48}, {12288, 6144, 12288, 6144, 3072, 1536, 0}, {6144, 2048, 6144, 2048, 3072, 1536, 0}, {0, 0, 0, 0, 0, 0, 0}, {12288, 6144, 12288, 6144, 3072, 1536, 0}},
                          .initialized = 1
        };
    }
    if (cheat_enabled(22))
    {
        for (uint32 index = 0; index < 9; ++index)
        {
            vehicle_physics.surfaces[index] = vehicle_physics.surfaces[6];
        }
    }
    for (uint32 index = 0; index < 8; ++index)
    {
        vehicle->vehicle.particles[index].mass = index < 4 ? vehicle->vehicle.profile->wheel_size : vehicle->vehicle.profile->particle_size;
    }
    if (position)
    {
        vehicle->vehicle.pose.t[0] = position[0];
        vehicle->vehicle.pose.t[1] = position[1];
        vehicle->vehicle.pose.t[2] = position[2];
        uint32 x = vehicle->vehicle.pose.t[0];
        uint32 z = vehicle->vehicle.pose.t[2];
        vehicle->vehicle.previous_origin[1] = vehicle->vehicle.pose.t[1];
        vehicle->vehicle.previous_origin[0] = x;
        vehicle->vehicle.previous_origin[2] = z;
    }
    if (heading)
    {
        uint32 axis = (uint16)heading[2];
        vehicle->vehicle.pose.m[1][0] = (sint16)0;
        vehicle->vehicle.pose.m[0][0] = (sint16)axis;
        axis = (uint16)heading[0];
        vehicle->vehicle.pose.m[0][1] = (sint16)0;
        vehicle->vehicle.pose.m[1][1] = (sint16)4096;
        vehicle->vehicle.pose.m[2][1] = (sint16)0;
        vehicle->vehicle.pose.m[2][0] = (sint16)(0 - axis);
        axis = (uint16)heading[0];
        vehicle->vehicle.pose.m[1][2] = (sint16)0;
        vehicle->vehicle.pose.m[0][2] = (sint16)axis;
        vehicle->vehicle.pose.m[2][2] = heading[2];
    }
    for (uint32 index = 0; index < 2; ++index)
    {
        vehicle->vehicle.wheels[index].steered = 1;
    }
    sint32 coefficient = vehicle->vehicle.profile->drive_force;
    vehicle->vehicle.rotation_scale = 4;
    sint32 divisor;
    sint32 ratio = vehicle->vehicle.profile->mass ? 0x40000000 / vehicle->vehicle.profile->mass : -1;
    vehicle->vehicle.travel_scale = ratio;
    divisor = fixed_multiply_rounded(coefficient, ratio, 18);
    vehicle->vehicle.travel_scale = (divisor ? 0x40000000 / divisor : -1) / 2;
    sint32 mode = vehicle->vehicle.profile->drive_mode;
    if (!mode)
    {
        sint32 count = vehicle->vehicle.rotation_scale;
        vehicle->vehicle.wheels[0].driven = 1;
        vehicle->vehicle.wheels[1].driven = 1;
        vehicle->vehicle.wheels[2].driven = 1;
        vehicle->vehicle.wheels[3].driven = 1;
        sint32 scale = vehicle->vehicle.travel_scale;
        vehicle->vehicle.rotation_scale = count / 4;
        sint32 result = scale / 4;
        vehicle->vehicle.travel_scale = result;
        return result;
    }
    if (mode == 1 || mode == -1)
    {
        sint32 count = vehicle->vehicle.rotation_scale;
        vehicle->vehicle.wheels[0].driven = mode == 1;
        vehicle->vehicle.wheels[1].driven = mode == 1;
        vehicle->vehicle.wheels[2].driven = mode == -1;
        vehicle->vehicle.wheels[3].driven = mode == -1;
        sint32 scale = vehicle->vehicle.travel_scale;
        vehicle->vehicle.rotation_scale = count / 2;
        sint32 result = scale / 2;
        vehicle->vehicle.travel_scale = result;
        return result;
    }
    return 1;
}

uint32 vehicle_build_box(VEHICLE_BOX *box)
{
    FUNCTION_MARKER(0x8001E8FC, "SCUS_942.49");
    static const uint8 winding[6][4] = {
        {0, 7, 6, 1},
        {2, 5, 4, 3},
        {3, 4, 7, 0},
        {1, 6, 5, 2},
        {5, 6, 7, 4},
        {3, 0, 1, 2},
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

/* Vehicle masses, bounding shapes and physical constraints */
void vehicle_init_chassis(GAME_OBJECT *vehicle, uint32 preserve)
{
    FUNCTION_MARKER(0x8001EC44, "SCUS_942.49");
    VEHICLE_WHEEL *wheels = vehicle->vehicle.wheels;
    const VEHICLE_MODEL *model = vehicle->vehicle.models[0];
    vehicle_measure_wheel(model, 0, &wheels[0]);
    vehicle_measure_wheel(model, 3, &wheels[2]);
    vehicle_measure_wheel(model, 1, &wheels[1]);
    vehicle_measure_wheel(model, 2, &wheels[3]);
    if (!wheels[0].radius)
        wheels[0].radius = wheels[1].radius;
    if (!wheels[1].radius)
        wheels[1].radius = wheels[0].radius;
    if (!wheels[3].radius)
        wheels[3].radius = wheels[2].radius;
    if (!wheels[2].radius)
        wheels[2].radius = wheels[3].radius;
    if (!wheels[0].radius)
    {
        uint16 first = wheels[3].radius;
        uint16 second;
        if (wheels[3].radius)
            second = wheels[3].radius;
        else
            first = second = wheels[2].radius;
        wheels[0].radius = first;
        wheels[1].radius = second;
    }
    if (!wheels[3].radius)
    {
        uint16 first = wheels[0].radius;
        uint16 second;
        if (wheels[0].radius)
            second = wheels[0].radius;
        else
            first = second = wheels[1].radius;
        wheels[3].radius = first;
        wheels[2].radius = second;
    }
    if (!wheels[0].radius)
    {
        wheels[0].radius = 22;
        wheels[2].radius = 22;
        wheels[1].radius = 22;
        wheels[3].radius = 22;
    }
    for (uint32 component = 0; component < 4; ++component)
    {
        static const uint8 wheel_tags[4] = {0, 1, 3, 2};
        wheels[component].group = vehicle_find_group(model, wheel_tags[component]);
        if (!preserve)
        {
            for (uint32 effect = 0; effect < 3; ++effect)
            {
                wheels[component].effect_timer[effect] = (uint8)(component + 5);
            }
        }
    }
    for (uint32 axis = 0; axis < 6; ++axis)
    {
        sint32 extent = vehicle->vehicle.profile->extent[axis];
        sint32 square = fixed_multiply_rounded(extent, extent, 12);
        uint32 inertia = fixed_multiply_rounded(vehicle->vehicle.profile->mass, square, 12);
        vehicle->vehicle.gear_damping[axis] = inertia;
        for (uint32 component = 0; component < 4; ++component)
        {
            sint32 span = extent;
            uint32 span_square = fixed_multiply_rounded(span, span, 12);
            sint32 radius = wheels[component].radius;
            uint32 product = vehicle->vehicle.particles[component].mass * radius;
            product *= radius;
            sint32 denominator = span_square + (sint32)product / 2;
            uint32 scaled = fixed_multiply_rounded((denominator ? 0x40000000 / denominator : -1), 8738, 18);
            wheels[component].gear_inertia[axis] = scaled;
        }
    }
    VEHICLE_BOX *bounds = &vehicle->vehicle.bounds;
    VEHICLE_BOX *suspension = &vehicle->vehicle.suspension;
    const VEHICLE_PROFILE *profile = vehicle->vehicle.profile;
    vehicle_measure_bounds(vehicle->vehicle.models[0], bounds);
    vehicle_build_box(bounds);
    suspension->minimum[1] = (sint16)((bounds->minimum[1] * profile->scale_y + 2048) >> 12);
    suspension->maximum[1] = bounds->maximum[1];
    suspension->minimum[0] = (sint16)((bounds->minimum[0] * (profile->scale_x + 4096) / 2 + 2048) >> 12);
    suspension->maximum[0] = (sint16)((bounds->maximum[0] * (profile->scale_x + 4096) / 2 + 2048) >> 12);
    suspension->minimum[2] = (sint16)((bounds->minimum[2] * (profile->scale_z + 4096) / 2 + 2048) >> 12);
    suspension->maximum[2] = (sint16)((bounds->maximum[2] * (profile->scale_z + 4096) / 2 + 2048) >> 12);
    vehicle_build_box(suspension);

    VECTOR squared_extent = {0};
    sint32 y = bounds->extent[1];
    sint32 z = bounds->extent[2];
    squared_extent.vx = bounds->extent[0];
    squared_extent.vy = y;
    squared_extent.vz = z;
    Square0(&squared_extent, &squared_extent);
    vehicle->radius = SquareRoot0((sint32)((uint32)squared_extent.vx + squared_extent.vy + squared_extent.vz) / 4);
    sint32 total_mass = 0;
    uint32 weighted[3] = {0};
    for (uint32 point = 0; point < 8; ++point)
    {
        uint32 mass = vehicle->vehicle.particles[point].mass;
        y = bounds->corners[point].vy;
        z = bounds->corners[point].vz;
        total_mass += mass;
        weighted[0] += mass * bounds->corners[point].vx;
        weighted[1] += mass * y;
        weighted[2] += mass * z;
    }
    sint32 center[3];
    sint32 divisor = total_mass;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint32 numerator = weighted[axis];
        if (!divisor)
            center[axis] = numerator < 0 ? 1 : -1;
        else if (numerator == -2147483647 - 1 && divisor == -1)
            center[axis] = numerator;
        else
            center[axis] = numerator / divisor;
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        vehicle->vehicle.center[axis] = (sint16)center[axis];
    }
    for (uint32 face = 0; face < 6; ++face)
    {
        total_mass = 0;
        weighted[0] = weighted[1] = weighted[2] = 0;
        const uint8 *table = vehicle_face_corners[face];
        for (uint32 corner = 0; corner < 4; ++corner)
        {
            uint32 point = table[corner];
            uint32 mass = vehicle->vehicle.particles[point].mass;
            y = bounds->corners[point].vy;
            z = bounds->corners[point].vz;
            total_mass += mass;
            weighted[0] += mass * bounds->corners[point].vx;
            weighted[1] += mass * y;
            weighted[2] += mass * z;
        }
        divisor = total_mass;
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            sint32 numerator = weighted[axis];
            if (!divisor)
                center[axis] = numerator < 0 ? 1 : -1;
            else if (numerator == -2147483647 - 1 && divisor == -1)
                center[axis] = numerator;
            else
                center[axis] = numerator / divisor;
        }
        sint16 *destination = vehicle->vehicle.face_center[face];
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            destination[axis] = (sint16)center[axis];
        }
        uint32 axis = face % 3;
        const SVECTOR *corner = &bounds->corners[table[0]];
        destination[axis] = axis == 0 ? corner->vx : axis == 1 ? corner->vy : corner->vz;
    }
    SVECTOR direction = {0};
    direction.vx = vehicle->vehicle.pose.m[0][1];
    direction.vy = vehicle->vehicle.pose.m[1][1];
    direction.vz = vehicle->vehicle.pose.m[2][1];
    gte_add_scaled_vector(vehicle->vehicle.body_center, -vehicle->vehicle.bounds.extent[1] / 2, &direction.vx, (const uint32 *)vehicle->vehicle.pose.t);
    if (!preserve)
        vehicle_transform_particles(vehicle);
    for (uint32 point = 0; point < 8; ++point)
    {
        VEHICLE_PARTICLE *particle = &vehicle->vehicle.particles[point];
        if (!preserve)
            memcpy(particle->previous, particle->position, sizeof(particle->previous));
        sint32 mass = particle->mass;
        particle->gravity = particle->mass * vehicle_physics.gravity;
        sint32 scaled_mass = fixed_multiply_rounded((mass ? 0x40000000 / mass : -1), 8738, 18);
        particle->inverse_mass = scaled_mass;
        particle->mass_scale = (scaled_mass ? 0x40000000 / scaled_mass : -1);
    }
    VECTOR delta = {0};
    for (uint32 edge = 0; edge < 28; ++edge)
    {
        static const uint8 links[28][2] = {
            {7, 0},
            {6, 1},
            {5, 2},
            {4, 3},
            {1, 0},
            {2, 1},
            {2, 3},
            {3, 0},
            {6, 7},
            {5, 6},
            {5, 4},
            {4, 7},
            {5, 0},
            {4, 1},
            {2, 7},
            {3, 6},
            {5, 7},
            {4, 6},
            {2, 0},
            {3, 1},
            {6, 0},
            {1, 7},
            {5, 3},
            {2, 4},
            {4, 0},
            {3, 7},
            {5, 1},
            {2, 6},
        };
        VEHICLE_SPRING *spring = &vehicle->vehicle.springs[edge];
        uint32 first = links[edge][0], second = links[edge][1];
        spring->first = &vehicle->vehicle.particles[first];
        spring->second = &vehicle->vehicle.particles[second];
        const SVECTOR *begin = &suspension->corners[first];
        const SVECTOR *end = &suspension->corners[second];
        delta.vx = (end->vx - begin->vx) * 4096;
        delta.vy = (end->vy - begin->vy) * 4096;
        delta.vz = (end->vz - begin->vz) * 4096;
        spring->rest_length = vector_normalize_wide((const uint32 *)&delta.vx, (uint16 *)&spring->direction.vx);
        spring->suspension = edge < 4;
    }
    for (uint32 joint = 0; joint < 4; ++joint)
    {
        static const uint8 joint_edges[4][2] = {
            {24, 25},
            {26, 27},
            {20, 21},
            {22, 23},
        };
        VEHICLE_JOINT *limit = &vehicle->vehicle.joints[joint];
        limit->first = &vehicle->vehicle.springs[joint_edges[joint][0]].direction;
        limit->second = &vehicle->vehicle.springs[joint_edges[joint][1]].direction;
        uint32 dot_sum = (uint32)(limit->first->vx * limit->second->vx) + limit->first->vy * limit->second->vy;
        dot_sum += limit->first->vz * limit->second->vz;
        sint32 dot = (sint32)(dot_sum + 2048) >> 12;
        limit->minimum = (0 - fixed_sqrt_q12((sint32)(((4096 - (uint32)dot) << 11) + 2048) >> 12)) << 12;
        uint32 second_root = fixed_sqrt_q12((sint32)((((uint32)dot + 4096) << 11) + 2048) >> 12);
        sint32 half;
        half = ((fixed_sqrt_q12((sint32)(((second_root + 4096) << 11) + 2048) >> 12) + 4096) << 11) + 2048;
        limit->maximum = fixed_sqrt_q12(half >> 12) << 12;
    }
}

void particle_trace_terrain(VEHICLE_PARTICLE *object)
{
    FUNCTION_MARKER(0x8001F668, "SCUS_942.49");
    WORLD_HIT collision;
    uint16 normal[3];
    uint32 attempts = 0;
    uint32 touched = 0;
    for (;;)
    {
        uint32 hit = world_trace_segment(object->previous, object->position, 1, &collision);
        ++attempts;
        if (hit != 1)
            break;
        touched = 1;
        if (attempts >= 4)
        {
            uint32 z = object->previous[2];
            object->fixed_position[0] = (uint32)object->previous[0] << 12;
            uint32 y = object->previous[1];
            object->fixed_position[2] = z << 12;
            object->fixed_position[1] = y << 12;
        }
        else
        {
            object->fixed_position[0] = collision.position[0];
            object->fixed_position[2] = collision.position[2];
            object->fixed_position[1] = collision.position[1];
        }
        sint32 y = object->fixed_position[1] + 2048;
        object->position[0] = (sint16)((sint32)(object->fixed_position[0] + 2048) >> 12);
        sint32 z = object->fixed_position[2] + 2048;
        object->position[1] = (sint16)(y >> 12);
        object->position[2] = (sint16)(z >> 12);
        if (attempts >= 4)
        {
            object->velocity[0] = 0;
            object->velocity[1] = 0;
            object->velocity[2] = 0;
            return;
        }
        memcpy(normal, collision.normal, sizeof(normal));
        uint32 projection = vector_dot_normal(object->velocity, normal);
        vector_add_scaled_short(object->velocity, normal, 0 - projection, 12);
    }
    if (touched)
    {
        object->contact = 1;
        object->normal[0] = normal[0];
        object->normal[1] = normal[1];
        object->normal[2] = normal[2];
        object->surface = (uint8)collision.material;
        return;
    }
    object->contact = 0;
    object->normal[0] = (sint16)0;
    object->normal[1] = (sint16)0;
    object->normal[2] = (sint16)0;
}

uint32 vehicle_update_motion(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001F82C, "SCUS_942.49");
    sint32 motion_stage = vehicle->vehicle.input.gear;
    if ((uint32)motion_stage - 2 < 4)
    {
        if ((sint32)vehicle->vehicle.travel >= 1228 && motion_stage < 5)
            vehicle->vehicle.input.gear = motion_stage + 1;
        if ((sint32)vehicle->vehicle.travel < 717)
        {
            motion_stage = vehicle->vehicle.input.gear;
            if (motion_stage >= 3)
                vehicle->vehicle.input.gear = motion_stage - 1;
        }
    }

    sint32 recovery_frames = vehicle->vehicle.flip_timer;
    if (recovery_frames > 0)
    {
        --recovery_frames;
        vehicle->vehicle.flip_timer = recovery_frames;
        if (recovery_frames == 6)
            vehicle_right_chassis(vehicle);
    }
    else if (vehicle->vehicle.pose.m[1][1] >= 0)
    {
        vehicle->vehicle.stationary_frames = 0;
    }
    else
    {
        if (((uint32)vehicle->vehicle.particles[7].contact >> 1 & 1) + ((uint32)vehicle->vehicle.particles[6].contact >> 1 & 1) + ((uint32)vehicle->vehicle.particles[5].contact >> 1 & 1) + ((uint32)vehicle->vehicle.particles[4].contact >> 1 & 1) >= 3)
        {
            sint32 position_x = vehicle->vehicle.pose.t[0];
            uint32 previous_x = vehicle->vehicle.previous_origin[0];
            vehicle->vehicle.stationary_frames += 1;
            VECTOR displacement;
            displacement.vx = position_x - previous_x;
            displacement.vy = vehicle->vehicle.pose.t[1] - vehicle->vehicle.previous_origin[1];
            displacement.vz = vehicle->vehicle.pose.t[2] - vehicle->vehicle.previous_origin[2];
            sint32 movement = gte_length_squared(&displacement);
            if ((sint32)vehicle->vehicle.stationary_frames >= 24 || movement <= 0)
                vehicle->vehicle.flip_timer = 12;
        }
    }

    vehicle_apply_drive_forces(vehicle);
    vehicle_update_suspension(vehicle);
    uint32 outside_limits = 0;
    for (uint32 plane = 0; plane < 4; ++plane)
    {
        const VEHICLE_JOINT *limit = &vehicle->vehicle.joints[plane];
        sint32 projection = gte_dot_raw(limit->first, limit->second);
        if (limit->maximum < projection || projection < limit->minimum)
        {
            outside_limits = 1;
            break;
        }
    }

    SVECTOR coefficients;
    coefficients.vx = vehicle->vehicle.pose.m[0][1];
    coefficients.vy = vehicle->vehicle.pose.m[1][1];
    coefficients.vz = vehicle->vehicle.pose.m[2][1];
    /* secondary GTE state is overwritten before a supported consumer */
    coefficients.pad = 0;
    if ((sint32)gte_dot_raw(&vehicle->vehicle.springs[0].direction, &coefficients) < 0)
        outside_limits = 1;
    if (outside_limits)
        return vehicle_reset_suspension(vehicle);

    uint32 result = vehicle->vehicle.reset_cooldown - 1;
    if (((sint16)vehicle->vehicle.reset_cooldown) > 0)
        vehicle->vehicle.reset_cooldown = result;
    return result;
}

/* Apply spring and damping forces to connected particles */
uint32 vehicle_apply_springs(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001FA88, "SCUS_942.49");
    VECTOR separation = {0};
    VECTOR velocity = {0};
    VECTOR impulse = {0};
    VECTOR lateral = {0};
    SVECTOR normal = {0};
    for (uint32 i = 0; i < 28; ++i)
    {
        VEHICLE_SPRING *edge = &vehicle->vehicle.springs[i];
        VEHICLE_PARTICLE *second = edge->second;
        VEHICLE_PARTICLE *first = edge->first;
        uint32 second_y = second->fixed_position[1];
        uint32 second_z = second->fixed_position[2];
        uint32 first_y = first->fixed_position[1];
        uint32 first_z = first->fixed_position[2];
        separation.vx = second->fixed_position[0] - first->fixed_position[0];
        separation.vy = second_y - first_y;
        separation.vz = second_z - first_z;
        second_y = second->velocity[1];
        second_z = second->velocity[2];
        first_y = first->velocity[1];
        first_z = first->velocity[2];
        velocity.vx = second->velocity[0] - first->velocity[0];
        velocity.vy = second_y - first_y;
        velocity.vz = second_z - first_z;
        uint32 special = edge->suspension;
        uint16 *edge_normal = (uint16 *)&edge->direction.vx;
        if (!special)
        {
            uint32 length = vector_normalize_wide((const uint32 *)&separation.vx, edge_normal);
            uint32 stretch = length - edge->rest_length;
            sint32 relative_speed = vector_dot_normal((const uint32 *)&velocity.vx, edge_normal);
            uint32 damping = fixed_multiply_rounded(512, relative_speed, 12);
            sint32 force = 0 - ((stretch << 3) + damping);
            vector_scale_to_wide((uint32 *)&impulse.vx, edge_normal, force, 12);
        }
        else
        {
            vector_normalize_wide((const uint32 *)&separation.vx, edge_normal);
            normal.vx = vehicle->vehicle.pose.m[0][1];
            normal.vy = vehicle->vehicle.pose.m[1][1];
            normal.vz = vehicle->vehicle.pose.m[2][1];
            uint32 projection = vector_dot_normal((const uint32 *)&separation.vx, (const uint16 *)&normal.vx);
            uint32 stretch = projection - edge->rest_length;
            sint32 relative_speed = vector_dot_normal((const uint32 *)&velocity.vx, (const uint16 *)&normal.vx);
            uint32 damping = fixed_multiply_rounded(1024, relative_speed, 12);
            sint32 force = 0 - ((stretch << 3) + damping);
            vector_scale_to_wide((uint32 *)&impulse.vx, (const uint16 *)&normal.vx, force, 12);
            vector_remove_normal((const uint32 *)&separation.vx, (const uint16 *)&normal.vx, (uint32 *)&lateral.vx);
            vector_remove_normal((const uint32 *)&velocity.vx, (const uint16 *)&normal.vx, (uint32 *)&velocity.vx);
            uint32 lateral_length = vector_normalize_wide((const uint32 *)&lateral.vx, (uint16 *)&normal.vx);
            vector_add_scaled_short((uint32 *)&impulse.vx, (const uint16 *)&normal.vx, 0 - (lateral_length << 3), 12);
            sint32 lateral_speed = vector_normalize_wide((const uint32 *)&velocity.vx, (uint16 *)&normal.vx);
            uint32 lateral_damping = fixed_multiply_rounded(512, lateral_speed, 12);
            vector_add_scaled_short((uint32 *)&impulse.vx, (const uint16 *)&normal.vx, 0 - lateral_damping, 12);
        }
        first->force[0] -= impulse.vx;
        first->force[2] -= impulse.vz;
        first->force[1] -= impulse.vy;
        first->spring_force[0] -= impulse.vx;
        first->spring_force[2] -= impulse.vz;
        first->spring_force[1] -= impulse.vy;
        second->force[0] += impulse.vx;
        second->force[2] += impulse.vz;
        second->force[1] += impulse.vy;
        second->spring_force[0] += impulse.vx;
        second->spring_force[2] += impulse.vz;
        second->spring_force[1] += impulse.vy;
    }
    return 0;
}

/* Update steering, drive forces and particle contacts */
uint32 vehicle_apply_drive_forces(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001FDCC, "SCUS_942.49");
    if (!vehicle->vehicle.input.handbrake)
    {
        uint32 force = vehicle->vehicle.profile->brake_base + ((sint32)(((vehicle->vehicle.profile->brake_gain * vehicle->vehicle.input.brake) << 2) + 32) >> 6);
        vehicle->vehicle.brake_force = force;
        vehicle->vehicle.wheels[3].brake = force;
        vehicle->vehicle.wheels[2].brake = force;
        vehicle->vehicle.wheels[1].brake = force;
        vehicle->vehicle.wheels[0].brake = force;
    }
    else
    {
        vehicle->vehicle.wheels[3].rotation = 0;
        vehicle->vehicle.wheels[2].rotation = 0;
        uint32 force = vehicle->vehicle.profile->brake_base + vehicle->vehicle.profile->brake_gain;
        vehicle->vehicle.wheels[3].brake = force;
        vehicle->vehicle.wheels[2].brake = force;
    }
    uint32 throttle = vehicle->vehicle.input.throttle;
    sint32 steering = (sint32)(vehicle->vehicle.input.steering * 10059776 + 131072) >> 18;
    if (vehicle->vehicle.input.steering && !throttle && vehicle->vehicle.particles[0].contact & 1 && vehicle->vehicle.particles[1].contact & 1 && vehicle->vehicle.particles[2].contact & 1 && vehicle->vehicle.particles[3].contact & 1)
    {
        VECTOR delta = {0};
        delta.vx = vehicle->vehicle.pose.t[0] - vehicle->vehicle.previous_origin[0];
        delta.vy = vehicle->vehicle.pose.t[1] - vehicle->vehicle.previous_origin[1];
        delta.vz = vehicle->vehicle.pose.t[2] - vehicle->vehicle.previous_origin[2];
        if ((sint32)gte_length_squared(&delta) < 65)
            throttle = 5;
    }
    vehicle->vehicle.wheels[1].steering = steering;
    vehicle->vehicle.wheels[0].steering = steering;
    SVECTOR wheel_direction = {0};
    VECTOR rotated = {0};
    wheel_direction.vx = rsin(steering);
    wheel_direction.vz = rcos(steering);
    ApplyMatrix(&vehicle->vehicle.pose, &wheel_direction, &rotated);
    uint32 rotated_x = rotated.vx;
    uint32 rotated_y = rotated.vy;
    uint32 rotated_z = rotated.vz;
    vehicle->vehicle.wheels[0].direction[0] = rotated_x;
    vehicle->vehicle.wheels[0].direction[1] = rotated_y;
    vehicle->vehicle.wheels[0].direction[2] = rotated_z;
    sint32 wheel_x = vehicle->vehicle.wheels[0].direction[0];
    sint32 wheel_y = vehicle->vehicle.wheels[0].direction[1];
    vehicle->vehicle.wheels[1].direction[0] = wheel_x;
    vehicle->vehicle.wheels[1].direction[1] = wheel_y;
    vehicle->vehicle.wheels[1].direction[2] = rotated_z;
    uint32 drive_mode = vehicle->vehicle.input.command;
    vehicle->vehicle.traction = vehicle->vehicle.profile->base_force + ((sint32)((((vehicle->vehicle.profile->drive_force - vehicle->vehicle.profile->base_force) * throttle) << 2) + 32) >> 6);
    if (drive_mode == COMMAND_JUMP)
    {
        uint32 contacts = (vehicle->vehicle.particles[0].contact & 1) + (vehicle->vehicle.particles[1].contact & 1) + (vehicle->vehicle.particles[2].contact & 1) + (vehicle->vehicle.particles[3].contact & 1);
        if (contacts < 3)
        {
            if (!contacts)
            {
                uint32 player = vehicle->vehicle.player;
                hud_message(player, "NO WHEELS ON THE GROUND");
            }
            else
            {
                uint32 wheels = 0;
                for (uint32 component = 0; component < 4; ++component)
                {
                    if (vehicle->vehicle.wheels[component].group)
                        ++wheels;
                }
                sint32 grounded = wheels / 2;
                uint32 player = vehicle->vehicle.player;
                if (grounded == 1)
                    hud_message(player, "ONLY 1 WHEEL ON THE GROUND");
                else
                    hud_message(player, "ONLY %d WHEELS ON THE GROUND", grounded);
            }
        }
        else
        {
            SVECTOR down = {0};
            down.vx = -vehicle->vehicle.pose.m[0][1];
            down.vy = -vehicle->vehicle.pose.m[1][1];
            down.vz = -vehicle->vehicle.pose.m[2][1];
            for (uint32 point = 0; point < 8; ++point)
            {
                VEHICLE_PARTICLE *particle = &vehicle->vehicle.particles[point];
                sint32 force = particle->mass * 36800;
                vector_add_scaled_short(particle->force, (const uint16 *)&down.vx, force, 12);
            }
            if (vehicle->vehicle.role == 1)
            {
                pad_player_feedback(vehicle->vehicle.player, 19);
            }
        }
    }
    if (vehicle->vehicle.input.turbo)
    {
        if ((sint32)vehicle->vehicle.turbo_energy > 0)
        {
            if (vehicle->vehicle.role == 1)
                vehicle->vehicle.turbo_energy = (sint32)vehicle->vehicle.turbo_energy - 20;
            if ((sint32)vehicle->vehicle.turbo_energy < 0)
            {
                uint32 player = vehicle->vehicle.player;
                vehicle->vehicle.turbo_energy = 0;
                hud_message(player, "RAN OUT OF TURBO ENERGY");
            }
            else
            {
                vehicle_extinguish(vehicle);
                uint32 turbo_force = fixed_multiply_rounded(vehicle->vehicle.profile->drive_force, vehicle->vehicle.profile->turbo_gain, 12);
                sint32 player_kind = vehicle->vehicle.role;
                vehicle->vehicle.traction = turbo_force;
                if (player_kind == 1)
                {
                    pad_player_feedback(vehicle->vehicle.player, 20);
                }
            }
        }
    }
    vehicle_apply_springs(vehicle);
    for (uint32 i = 0; i < 8; ++i)
    {
        VEHICLE_PARTICLE *particle = &vehicle->vehicle.particles[i];
        uint32 extra_z = particle->external_force[2];
        uint32 gravity = particle->gravity;
        uint32 y = particle->force[1];
        uint32 extra_y = particle->external_force[1];
        sint32 contact = (sint16)particle->contact;
        particle->force[0] += particle->external_force[0];
        particle->force[2] += extra_z;
        y += gravity;
        particle->force[1] = y;
        particle->force[1] = y + extra_y;
        if (contact)
        {
            uint32 surface_index = particle->surface;
            if (surface_index >= terrain.material_count)
                game_fail("Invalid surface material");
            uint32 friction = vehicle_physics.surfaces[terrain.materials[surface_index].kind].drag;
            if (friction)
            {
                vector_add_scaled_wide(particle->force, particle->velocity, 0 - friction, 12);
            }
        }
        sint32 projection = vector_dot_normal(particle->force, (const uint16 *)particle->normal);
        sint32 reflection = projection <= 0 ? -((projection + 2048) >> 12) : 0;
        if (particle->contact & 2)
        {
            uint32 surface_index = particle->surface;
            if (surface_index >= terrain.material_count)
                game_fail("Invalid surface material");
            sint32 surface = terrain.materials[surface_index].kind;
            particle_apply_friction(particle, particle->normal, reflection, vehicle_physics.surfaces[surface].body_static, vehicle_physics.surfaces[surface].body_sliding);
            reflection = 0;
            particle->normal[0] = (sint16)0;
            particle->normal[1] = (sint16)0;
            particle->normal[2] = (sint16)0;
        }
        if (i < 4)
        {
            uint32 surface_index = particle->surface;
            if (surface_index >= terrain.material_count)
                game_fail("Invalid surface material");
            sint32 surface = terrain.materials[surface_index].kind;
            vehicle_apply_wheel_friction(vehicle, &vehicle->vehicle.wheels[i], particle, reflection, particle->normal, surface);
        }
    }
    return 0;
}

/* Apply static or sliding friction along the contact plane */
uint32 particle_apply_friction(VEHICLE_PARTICLE *particle, const sint16 *normal, uint32 impulse, uint32 static_friction, uint32 sliding_friction)
{
    FUNCTION_MARKER(0x800203D8, "SCUS_942.49");
    VECTOR velocity = {0};
    VECTOR force = {0};
    SVECTOR tangent = {0};
    vector_remove_normal(particle->velocity, (const uint16 *)normal, (uint32 *)&velocity.vx);
    vector_remove_normal(particle->force, (const uint16 *)normal, (uint32 *)&force.vx);
    particle->slip_speed = vector_length_wide((const uint32 *)&velocity.vx);
    if (velocity.vx || velocity.vy || velocity.vz)
    {
        sint32 inverse_mass = particle->inverse_mass;
        vector_add_scaled_wide((uint32 *)&velocity.vx, (const uint32 *)&force.vx, inverse_mass, 18);
        sint32 next_speed = vector_length_wide((const uint32 *)&velocity.vx);
        uint32 friction_impulse = sliding_friction * impulse;
        if ((sint32)fixed_multiply_rounded(friction_impulse, particle->inverse_mass, 18) >= next_speed)
        {
            sint32 scale = 0 - particle->mass_scale;
            return vector_add_scaled_wide(particle->force, (const uint32 *)&velocity.vx, scale, 12);
        }
        vector_normalize_wide((const uint32 *)&velocity.vx, (uint16 *)&tangent.vx);
        sint32 scale = 0 - friction_impulse;
        return vector_add_scaled_short(particle->force, (const uint16 *)&tangent.vx, scale, 12);
    }
    if ((sint32)(static_friction * impulse) >= (sint32)vector_length_wide((const uint32 *)&force.vx))
    {
        uint32 result = force.vz;
        particle->force[0] -= force.vx;
        particle->force[1] -= force.vy;
        particle->force[2] -= result;
        return result;
    }
    uint32 friction_impulse = (0 - sliding_friction) * impulse;
    vector_normalize_wide((const uint32 *)&force.vx, (uint16 *)&tangent.vx);
    sint32 scale = friction_impulse;
    return vector_add_scaled_short(particle->force, (const uint16 *)&tangent.vx, scale, 12);
}

uint32 friction_stop_fraction(sint32 left, uint32 offset, sint32 factor)
{
    FUNCTION_MARKER(0x800205A4, "SCUS_942.49");
    sint32 value = fixed_multiply_rounded(left, factor, 18);
    if (!value)
        return (offset != 0) << 18;
    sint32 scaled = fixed_multiply_rounded(0 - offset, 0x40000000 / value, 12);
    return scaled >= 0 ? scaled : 0x40000;
}

uint32 friction_side_fraction(uint32 base, uint32 offset, uint32 addend, sint32 factor)
{
    FUNCTION_MARKER(0x80020608, "SCUS_942.49");
    return friction_stop_fraction(base + addend, offset, factor);
}

uint32 friction_axis_fraction(uint32 position, uint32 offset, uint32 drift, uint32 base, sint32 factor, sint32 duration)
{
    FUNCTION_MARKER(0x8002062C, "SCUS_942.49");
    uint32 adjustment = fixed_multiply_rounded(drift << 1, (duration ? 0x40000 / duration : -1), 18);
    return friction_stop_fraction(base + 3 * position + adjustment, offset, factor);
}

/* Resolve the driven component's two contact-plane friction axes */
uint32 vehicle_apply_wheel_friction(GAME_OBJECT *vehicle, VEHICLE_WHEEL *component, VEHICLE_PARTICLE *particle, uint32 normal_impulse, const sint16 *normal, sint32 surface)
{
    FUNCTION_MARKER(0x800206A8, "SCUS_942.49");
    uint32 mode = vehicle->vehicle.input.gear;
    uint32 drive_impulse = 0;
    if (component->driven)
    {
        if (mode != 1)
        {
            component->inertia = component->gear_inertia[mode];
            uint32 driving = fixed_multiply_rounded(vehicle->vehicle.traction, vehicle->vehicle.profile->extent[mode], 12);
            drive_impulse = driving - fixed_multiply_rounded(vehicle->vehicle.gear_damping[mode], component->rotation, 12);
            uint32 expected = fixed_multiply_rounded(component->rotation, vehicle->vehicle.profile->extent[mode], 12);
            component->force = 12 * (expected - component->travel);
        }
        else
        {
            component->inertia = component->gear_inertia[1];
            uint32 loss = fixed_multiply_rounded(vehicle->vehicle.profile->mass, component->travel, 12);
            component->force = vehicle->vehicle.traction - loss;
        }
    }
    else
        component->inertia = component->gear_inertia[1];

    SVECTOR axis = {0};
    SVECTOR side = {0};
    SVECTOR direction = {0};
    SVECTOR velocity_direction = {0};
    VECTOR velocity = {0};
    VECTOR trial = {0};
    VECTOR force = {0};
    const SURFACE_FRICTION *friction = &vehicle_physics.surfaces[surface];
    uint32 static_coefficient;
    uint32 sliding_coefficient;
    sint32 x, y, z;
    if (component->steered)
    {
        static_coefficient = friction->steering_static;
        sliding_coefficient = friction->steering_sliding;
        x = component->direction[0];
        y = component->direction[1];
        z = component->direction[2];
    }
    else
    {
        static_coefficient = friction->wheel_static;
        sliding_coefficient = friction->wheel_sliding;
        x = vehicle->vehicle.pose.m[0][2];
        y = vehicle->vehicle.pose.m[1][2];
        z = vehicle->vehicle.pose.m[2][2];
    }
    axis.vx = x;
    axis.vy = y;
    axis.vz = z;
    sliding_coefficient += vehicle->vehicle.profile->material;
    static_coefficient += vehicle->vehicle.profile->material;
    uint32 sliding_limit = sliding_coefficient * normal_impulse;
    uint32 static_limit = static_coefficient * normal_impulse;
    vector_remove_normal_short((const uint16 *)&axis.vx, (const uint16 *)normal, (uint16 *)&axis.vx);
    VectorNormalSS(&axis, &axis);
    gte_cross_q12(&axis.vx, normal, &side.vx);
    sint32 wheel_speed = component->rotation * component->radius;
    vector_remove_normal(particle->velocity, (const uint16 *)normal, (uint32 *)&velocity.vx);
    vector_add_scaled_short((uint32 *)&velocity.vx, (const uint16 *)&axis.vx, wheel_speed, 12);
    particle->slip_speed = vector_normalize_wide((const uint32 *)&velocity.vx, (uint16 *)&velocity_direction.vx);
    vector_remove_normal(particle->force, (const uint16 *)normal, (uint32 *)&force.vx);
    uint32 resistance;
    if (component->rotation)
    {
        resistance = ((sint32)component->rotation > 0 ? 1 : -1) * component->brake;
    }
    else
    {
        sint32 friction_scale;
        if ((sint32)particle->slip_speed > 0)
        {
            vector_normalize_wide((const uint32 *)&velocity.vx, (uint16 *)&direction.vx);
            friction_scale = 0 - sliding_limit;
        }
        else
        {
            uint32 magnitude = vector_normalize_wide((const uint32 *)&force.vx, (uint16 *)&direction.vx);
            if ((sint32)static_limit < (sint32)magnitude)
                friction_scale = 0 - sliding_limit;
            else
                friction_scale = 0 - magnitude;
        }
        vector_scale_to_wide((uint32 *)&trial.vx, (const uint16 *)&direction.vx, friction_scale, 12);
        uint32 projection = vector_dot_normal((const uint32 *)&trial.vx, (const uint16 *)&axis.vx);
        uint32 demand = drive_impulse + projection;
        if ((sint32)component->brake >= (sint32)((sint32)demand < 0 ? 0 - demand : demand))
        {
            component->torque = 0;
            return particle_apply_friction(particle, normal, normal_impulse, static_coefficient, sliding_coefficient);
        }
        resistance = (((sint32)demand > 0) - (demand >> 31)) * component->brake;
    }
    drive_impulse -= resistance;
    if ((sint32)particle->slip_speed <= 0)
        sliding_limit = static_limit;
    sint32 initial_scale = 0 - sliding_limit;
    vector_scale_to_wide((uint32 *)&trial.vx, (const uint16 *)&velocity_direction.vx, initial_scale, 12);
    uint32 trial_axis = vector_dot_normal((const uint32 *)&trial.vx, (const uint16 *)&axis.vx);
    uint32 force_axis = vector_dot_normal((const uint32 *)&force.vx, (const uint16 *)&axis.vx);
    uint32 velocity_axis = vector_dot_normal((const uint32 *)&velocity.vx, (const uint16 *)&axis.vx);
    uint32 axis_fraction = friction_axis_fraction(trial_axis, velocity_axis, drive_impulse, force_axis, particle->inverse_mass, component->radius);
    uint32 trial_side = vector_dot_normal((const uint32 *)&trial.vx, (const uint16 *)&side.vx);
    uint32 force_side = vector_dot_normal((const uint32 *)&force.vx, (const uint16 *)&side.vx);
    uint32 velocity_side = vector_dot_normal((const uint32 *)&velocity.vx, (const uint16 *)&side.vx);
    uint32 side_fraction = friction_side_fraction(trial_side, velocity_side, force_side, particle->inverse_mass);
    uint32 extra_axis = 0;
    uint32 extra_side = 0;
    uint32 reversed_axis = 0;
    uint32 reversed_side = 0;
    if ((sint32)side_fraction < (sint32)axis_fraction)
    {
        sint32 coupling = fixed_multiply_rounded(particle->inverse_mass, side_fraction, 18);
        uint32 adjustment = fixed_multiply_rounded(drive_impulse << 1, ((sint32)component->radius ? 0x40000 / component->radius : -1), 18);
        uint32 predicted = fixed_multiply_rounded(force_axis + 3 * trial_axis + adjustment, coupling, 18);
        uint32 after = velocity_axis + predicted;
        reversed_axis = ((after >> 31) - ((sint32)after > 0)) * sliding_limit;
        axis_fraction = side_fraction;
        extra_axis = friction_axis_fraction(reversed_axis, after, drive_impulse, force_axis, particle->inverse_mass, component->radius);
        if ((sint32)(side_fraction + extra_axis) > 0x3FFFF)
            axis_fraction = 0x40000;
    }
    else
    {
        sint32 coupling = fixed_multiply_rounded(particle->inverse_mass, axis_fraction, 18);
        uint32 predicted = fixed_multiply_rounded(trial_side + force_side, coupling, 18);
        uint32 after = velocity_side + predicted;
        reversed_side = ((after >> 31) - ((sint32)after > 0)) * sliding_limit;
        side_fraction = axis_fraction;
        extra_side = friction_side_fraction(reversed_side, after, force_side, particle->inverse_mass);
        if ((sint32)(axis_fraction + extra_side) > 0x3FFFF)
            side_fraction = 0x40000;
    }
    if ((sint32)axis_fraction > 0x3FFFF || (sint32)side_fraction > 0x3FFFF)
    {
        component->torque = drive_impulse + trial_axis * component->radius;
        uint32 result = trial.vz;
        particle->force[0] += trial.vx;
        particle->force[1] += trial.vy;
        particle->force[2] += result;
        return result;
    }
    uint32 axis_force = fixed_multiply_rounded(trial_axis, axis_fraction, 18);
    if (extra_axis)
    {
        axis_force += fixed_multiply_rounded(reversed_axis, extra_axis, 18);
        axis_fraction += extra_axis;
    }
    vector_add_scaled_short(particle->force, (const uint16 *)&axis.vx, axis_force, 12);
    component->torque = axis_force * component->radius;
    uint32 side_force = fixed_multiply_rounded(trial_side, side_fraction, 18);
    if (extra_side)
    {
        side_force += fixed_multiply_rounded(reversed_side, extra_side, 18);
        side_fraction += extra_side;
    }
    vector_add_scaled_short(particle->force, (const uint16 *)&side.vx, side_force, 12);
    uint32 drive_correction = fixed_multiply_rounded(drive_impulse, ((sint32)component->radius ? 0x40000 / component->radius : -1), 18);
    sint32 correction_scale = 0 - drive_correction;
    uint32 previous_axis_force = vector_dot_normal((const uint32 *)&force.vx, (const uint16 *)&axis.vx);
    vector_add_scaled_short((uint32 *)&force.vx, (const uint16 *)&axis.vx, correction_scale, 12);
    vector_normalize_wide((const uint32 *)&force.vx, (uint16 *)&direction.vx);
    sint32 static_scale = 0 - static_limit;
    vector_scale_to_wide((uint32 *)&trial.vx, (const uint16 *)&direction.vx, static_scale, 12);
    uint32 adjusted_axis = vector_dot_normal((const uint32 *)&force.vx, (const uint16 *)&axis.vx);
    uint32 limit_axis = vector_dot_normal((const uint32 *)&trial.vx, (const uint16 *)&axis.vx);
    uint32 adjusted_side = vector_dot_normal((const uint32 *)&force.vx, (const uint16 *)&side.vx);
    uint32 limit_side = vector_dot_normal((const uint32 *)&trial.vx, (const uint16 *)&side.vx);
    if ((sint32)((sint32)limit_axis < 0 ? 0 - limit_axis : limit_axis) >= (sint32)((sint32)adjusted_axis < 0 ? 0 - adjusted_axis : adjusted_axis) / 3 && (sint32)((sint32)limit_side < 0 ? 0 - limit_side : limit_side) >= (sint32)((sint32)adjusted_side < 0 ? 0 - adjusted_side : adjusted_side))
    {
        sint32 third = (sint32)(0 - adjusted_axis) / 3;
        uint32 remaining_axis = 0x40000 - axis_fraction;
        uint32 correction = fixed_multiply_rounded(adjusted_axis + third - previous_axis_force, remaining_axis, 18);
        vector_add_scaled_short(particle->force, (const uint16 *)&axis.vx, correction, 12);
        uint32 spin_correction = fixed_multiply_rounded((uint32)third * component->radius, remaining_axis, 18);
        component->torque += spin_correction;
        uint32 side_correction = fixed_multiply_rounded(adjusted_side, 0x40000 - side_fraction, 18);
        sint32 scale = 0 - side_correction;
        return vector_add_scaled_short(particle->force, (const uint16 *)&side.vx, scale, 12);
    }
    vector_normalize_wide((const uint32 *)&force.vx, (uint16 *)&direction.vx);
    sint32 sliding_scale = 0 - sliding_limit;
    vector_scale_to_wide((uint32 *)&trial.vx, (const uint16 *)&direction.vx, sliding_scale, 12);
    uint32 projection = vector_dot_normal((const uint32 *)&trial.vx, (const uint16 *)&axis.vx);
    sint32 spin = projection * component->radius;
    uint32 difference = axis_fraction - side_fraction;
    uint32 remaining = 0x40000 - (axis_fraction - ((sint32)difference < 0 ? difference : 0));
    uint32 spin_correction = fixed_multiply_rounded(spin, remaining, 18);
    component->torque = component->torque + drive_impulse + spin_correction;
    return vector_add_scaled_wide(particle->force, (const uint32 *)&trial.vx, remaining, 18);
}

/* Integrate one particle and clear its accumulated forces */
void particle_integrate(VEHICLE_PARTICLE *particle)
{
    FUNCTION_MARKER(0x80020FDC, "SCUS_942.49");
    vector_add_scaled_wide(particle->velocity, particle->force, particle->inverse_mass, 18);
    sint32 y = particle->position[1];
    sint32 z = particle->position[2];
    particle->previous[0] = particle->position[0];
    particle->previous[1] = (sint16)y;
    particle->previous[2] = (sint16)z;
    vector_add_scaled_wide(particle->fixed_position, particle->velocity, 8738, 18);
    sint32 rounded_y = (sint32)(particle->fixed_position[1] + 2048) >> 12;
    particle->position[0] = (sint16)((sint32)(particle->fixed_position[0] + 2048) >> 12);
    uint32 position_z = particle->fixed_position[2];
    particle->position[1] = (sint16)rounded_y;
    particle->position[2] = (sint16)((sint32)(position_z + 2048) >> 12);
    particle->force[0] = 0;
    particle->force[1] = 0;
    particle->force[2] = 0;
    particle->external_force[0] = 0;
    particle->external_force[1] = 0;
    particle->external_force[2] = 0;
    particle->spring_force[0] = 0;
    particle->spring_force[1] = 0;
    particle->spring_force[2] = 0;
}

/* Update vehicle pose, suspension contacts, trails and surface effects */
uint32 vehicle_update_suspension(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x800210B8, "SCUS_942.49");
    vehicle->vehicle.wheel_speed = 0;
    vehicle->vehicle.travel = 0;
    for (uint32 i = 0; i < 4; ++i)
    {
        VEHICLE_WHEEL *component = &vehicle->vehicle.wheels[i];
        sint32 old_rotation = component->rotation;
        uint32 change = fixed_multiply_rounded(component->torque, component->inertia, 18);
        uint32 rotation = component->rotation + change;
        component->rotation = rotation;
        if ((old_rotation > 0) - (old_rotation < 0) == ((sint32)rotation < 0) - ((sint32)rotation > 0))
            component->rotation = 0;
        uint32 phase_change = fixed_multiply_rounded(component->rotation, 1391, 18);
        uint32 enabled = component->driven;
        component->phase = component->phase + phase_change & 0xFFF;
        if (enabled)
        {
            uint32 increment = fixed_multiply_rounded(component->force, 8738, 18);
            uint32 travel = component->travel + increment;
            component->travel = travel;
            vehicle->vehicle.travel += travel;
            vehicle->vehicle.wheel_speed += component->rotation * component->radius;
        }
    }
    uint32 contacts = 0;
    for (uint32 i = 0; i < 8; ++i)
    {
        VEHICLE_PARTICLE *particle = &vehicle->vehicle.particles[i];
        particle_integrate(particle);
        particle_trace_terrain(particle);
        if (particle->contact)
        {
            uint32 kind = i < 4 ? 1 : 2;
            particle->contact = kind;
            if (kind & 2)
                ++contacts;
        }
    }
    uint32 cooldown = vehicle->vehicle.impact_cooldown;
    if (cooldown)
        vehicle->vehicle.impact_cooldown = cooldown - 1;
    sint32 old_contacts = vehicle->vehicle.body_contacts;
    VECTOR motion = {0};
    if ((sint32)contacts < old_contacts)
        vehicle->vehicle.body_contacts = contacts;
    else if (old_contacts < (sint32)contacts)
    {
        cooldown = vehicle->vehicle.impact_cooldown;
        vehicle->vehicle.body_contacts = contacts;
        if (!cooldown)
        {
            vehicle->vehicle.impact_cooldown = 30;
            motion.vx = vehicle->vehicle.pose.t[0] - vehicle->vehicle.previous_origin[0];
            motion.vy = vehicle->vehicle.pose.t[1] - vehicle->vehicle.previous_origin[1];
            motion.vz = vehicle->vehicle.pose.t[2] - vehicle->vehicle.previous_origin[2];
            uint32 squared = gte_length_squared(&motion);
            sint32 landing_speed = SquareRoot0(squared);
            match_random();
            uint32 volume = (uint32)landing_speed << 3;
            object_create(22, &(const SOUND_SPAWN){.sample = 23, .flags = 25, .owner = vehicle, .volume = volume});
            if (vehicle->vehicle.role == 1)
            {
                pad_player_feedback(vehicle->vehicle.player, (landing_speed < 43 ? 11 : landing_speed < 85 ? 12 : landing_speed < 128 ? 13 : 14));
            }
        }
    }
    sint32 x1 = vehicle->vehicle.particles[7].position[0];
    sint32 x2 = vehicle->vehicle.particles[6].position[0];
    sint32 x3 = vehicle->vehicle.particles[5].position[0];
    uint32 previous_y = vehicle->vehicle.pose.t[1];
    sint32 x4 = vehicle->vehicle.particles[4].position[0];
    uint32 previous_z = vehicle->vehicle.pose.t[2];
    vehicle->vehicle.previous_origin[0] = vehicle->vehicle.pose.t[0];
    vehicle->vehicle.previous_origin[1] = previous_y;
    vehicle->vehicle.previous_origin[2] = previous_z;
    sint32 y1 = vehicle->vehicle.particles[7].position[1];
    sint32 y2 = vehicle->vehicle.particles[6].position[1];
    sint32 y3 = vehicle->vehicle.particles[5].position[1];
    sint32 y4 = vehicle->vehicle.particles[4].position[1];
    sint32 z1 = vehicle->vehicle.particles[7].position[2];
    sint32 z2 = vehicle->vehicle.particles[6].position[2];
    sint32 z3 = vehicle->vehicle.particles[5].position[2];
    sint32 z4 = vehicle->vehicle.particles[4].position[2];
    vehicle->vehicle.pose.t[0] = (x1 + x2 + x3 + x4) / 4;
    vehicle->vehicle.pose.t[1] = (y1 + y2 + y3 + y4) / 4;
    vehicle->vehicle.pose.t[2] = (z1 + z2 + z3 + z4) / 4;

    SVECTOR forward = {0}, right = {0}, up = {0}, offset = {0};
    uint32 center_x;
    uint32 center_y;
    uint32 center_z;
    forward.vx = vehicle->vehicle.particles[7].position[0] + vehicle->vehicle.particles[6].position[0] - 2 * ((uint32)vehicle->vehicle.pose.t[0]);
    forward.vz = vehicle->vehicle.particles[7].position[2] + vehicle->vehicle.particles[6].position[2] - 2 * ((uint32)vehicle->vehicle.pose.t[2]);
    forward.vy = vehicle->vehicle.particles[7].position[1] + vehicle->vehicle.particles[6].position[1] - 2 * ((uint32)vehicle->vehicle.pose.t[1]);
    VectorNormalSS(&forward, &forward);
    x1 = vehicle->vehicle.particles[6].position[0];
    center_x = vehicle->vehicle.pose.t[0];
    y2 = vehicle->vehicle.particles[5].position[1];
    center_y = vehicle->vehicle.pose.t[1];
    z1 = vehicle->vehicle.particles[6].position[2];
    z2 = vehicle->vehicle.particles[5].position[2];
    center_z = vehicle->vehicle.pose.t[2];
    vehicle->vehicle.pose.m[0][2] = forward.vx;
    vehicle->vehicle.pose.m[1][2] = forward.vy;
    vehicle->vehicle.pose.m[2][2] = forward.vz;
    right.vx = x1 + vehicle->vehicle.particles[5].position[0] - 2 * center_x;
    right.vz = z1 + z2 - 2 * center_z;
    right.vy = vehicle->vehicle.particles[6].position[1] + y2 - 2 * center_y;
    VectorNormalSS(&right, &right);
    gte_cross_q12(&forward.vx, &right.vx, &up.vx);
    VectorNormalSS(&up, &up);
    vehicle->vehicle.pose.m[0][1] = up.vx;
    vehicle->vehicle.pose.m[1][1] = up.vy;
    vehicle->vehicle.pose.m[2][1] = up.vz;
    gte_cross_q12(&up.vx, &forward.vx, &right.vx);
    sint32 ride_height = vehicle->vehicle.suspension.extent[1];
    vehicle->vehicle.pose.m[0][0] = right.vx;
    vehicle->vehicle.pose.m[1][0] = right.vy;
    vehicle->vehicle.pose.m[2][0] = right.vz;
    gte_add_scaled_vector((uint32 *)vehicle->vehicle.pose.t, ride_height, &up.vx, (const uint32 *)vehicle->vehicle.pose.t);
    offset.vy = ((vehicle->vehicle.pose.m[1][1] - 4096) * ((vehicle->vehicle.bounds.extent[1] - vehicle->vehicle.suspension.extent[1]) / 2) + 2048) >> 12;
    VECTOR transformed = {0};
    ApplyMatrix(&vehicle->vehicle.pose, &offset, &transformed);
    vehicle->vehicle.pose.t[0] = ((uint32)vehicle->vehicle.pose.t[0]) - transformed.vx;
    vehicle->vehicle.pose.t[2] = ((uint32)vehicle->vehicle.pose.t[2]) - transformed.vz;
    vehicle->vehicle.pose.t[1] = ((uint32)vehicle->vehicle.pose.t[1]) - transformed.vy;
    gte_add_scaled_vector(vehicle->vehicle.body_center, -vehicle->vehicle.bounds.extent[1] / 2, &up.vx, (const uint32 *)vehicle->vehicle.pose.t);

    SVECTOR point = {0}, displacement = {0}, tangent = {0};
    VECTOR world_point = {0};
    sint32 transform_flags;
    const VEHICLE_PARTICLE *best_contact_particle = NULL;
    uint32 sharp_compressions = 0;
    for (uint32 wheel = 0; wheel < 4; ++wheel)
    {
        VEHICLE_WHEEL *component = &vehicle->vehicle.wheels[wheel];
        const VEHICLE_SPRING *edge = &vehicle->vehicle.springs[wheel];
        const VEHICLE_PARTICLE *first = edge->first;
        const VEHICLE_PARTICLE *second = edge->second;
        uint32 second_y = second->fixed_position[1];
        uint32 second_z = second->fixed_position[2];
        uint32 first_y = first->fixed_position[1];
        uint32 first_z = first->fixed_position[2];
        transformed.vx = second->fixed_position[0] - first->fixed_position[0];
        transformed.vy = second_y - first_y;
        transformed.vz = second_z - first_z;
        uint32 projection = vector_dot_normal((const uint32 *)&transformed.vx, (const uint16 *)&up.vx);
        sint32 compression = (sint32)(projection - edge->rest_length + 2048) >> 12;
        if (component->compression - compression >= 24)
            ++sharp_compressions;
        const VEHICLE_GROUP *model = component->group;
        component->compression = (compression < -12 ? -12 : compression > 12 ? 12 : compression);
        if (!model)
            continue;
        const VEHICLE_PARTICLE *contact = &vehicle->vehicle.particles[wheel];
        uint32 skidding = 0;
        if ((sint32)contact->slip_speed > 0x400000 && contact->contact & 1)
        {
            uint32 surface_index = contact->surface;
            if (surface_index >= terrain.material_count)
                game_fail("Invalid surface material");
            skidding = terrain.materials[surface_index].leaves_trail;
        }
        if (skidding)
        {
            SetRotMatrix(&vehicle->vehicle.pose);
            SetTransMatrix(&vehicle->vehicle.pose);
            y1 = model->center[1];
            sint32 suspension = component->radius;
            sint32 travel = component->compression;
            z1 = model->center[2];
            point.vx = model->center[0];
            point.vy = y1 + suspension + travel;
            point.vz = z1;
            RotTrans(&point, &world_point, &transform_flags);
            world_point.vx = xport_gte_read_data(25);
            world_point.vy = xport_gte_read_data(26);
            world_point.vz = xport_gte_read_data(27);
            contact = &vehicle->vehicle.particles[wheel];
            y1 = contact->position[1];
            z1 = contact->position[2];
            y2 = contact->previous[1];
            z2 = contact->previous[2];
            displacement.vx = contact->position[0] - contact->previous[0];
            displacement.vy = y1 - y2;
            displacement.vz = z1 - z2;
            contact = &vehicle->vehicle.particles[wheel];
            gte_cross_q12(&displacement.vx, contact->normal, &tangent.vx);
            VectorNormalSS(&tangent, &tangent);
            GAME_OBJECT *trail = component->trail;
            uint32 create_trail = !trail;
            if (trail)
            {
                create_trail = (sint32)approximate_length_2d((uint32)world_point.vx - trail->skid.vertices[0].vx, (uint32)world_point.vz - trail->skid.vertices[0].vz) >= 257;
            }
            if (create_trail)
            {
                GAME_OBJECT *old_trail = trail;
                contact = &vehicle->vehicle.particles[wheel];
                uint32 width = component->width;
                uint32 surface_index = contact->surface;
                GAME_OBJECT *next = object_create(21, &(const SKID_SPAWN){&world_point, &tangent, width, surface_index});
                component->trail = next;
                if (trail)
                {
                    if (next)
                    {
                        old_trail->skid.vertices[2] = next->skid.vertices[0];
                        old_trail->skid.vertices[3] = next->skid.vertices[1];
                        old_trail->skid.shade[1] = next->skid.shade[0];
                    }
                    vehicle_queue_skid(vehicle, old_trail);
                }
            }
            trail = component->trail;
            uint32 width = component->width;
            if (trail)
                skid_set_end(trail, &world_point, &tangent, width);
            if (!best_contact_particle)
                best_contact_particle = contact;
            else
            {
                contact = &vehicle->vehicle.particles[wheel];
                const VEHICLE_PARTICLE *best_contact = best_contact_particle;
                if (((sint32)best_contact->slip_speed) < ((sint32)contact->slip_speed))
                    best_contact_particle = contact;
            }
        }
        else
        {
            GAME_OBJECT *trail = component->trail;
            if (trail)
            {
                vehicle_queue_skid(vehicle, trail);
                component->trail = NULL;
            }
        }
        contact = &vehicle->vehicle.particles[wheel];
        vector_scale_wide((uint32 *)&motion.vx, contact->velocity, 1, 12);
        sint32 speed = gte_vector_length((const uint32 *)&motion.vx);
        for (uint32 effect = 0; effect < 3; ++effect)
        {
            if (speed < (effect == 1 ? 626 : 1537))
                continue;
            contact = &vehicle->vehicle.particles[wheel];
            if (!(contact->contact & 1))
                continue;
            uint32 surface_index = contact->surface;
            if (surface_index >= terrain.material_count)
                game_fail("Invalid surface material");
            const WORLD_MATERIAL *surface = &terrain.materials[surface_index];
            if (!(effect == 0 ? surface->expanding.enabled : effect == 1 ? surface->spray.enabled : surface->falling.enabled))
                continue;
            uint32 timer = component->effect_timer[effect];
            component->effect_timer[effect] = timer + 255;
            if (timer)
                continue;
            if (!effect)
            {
                contact = &vehicle->vehicle.particles[wheel];
                surface_index = contact->surface;
                if (terrain.materials[surface_index].kind == 3)
                    vehicle_extinguish(vehicle);
            }
            SetRotMatrix(&vehicle->vehicle.pose);
            SetTransMatrix(&vehicle->vehicle.pose);
            y1 = model->center[1];
            sint32 suspension = component->radius;
            sint32 travel = component->compression;
            z1 = model->center[2];
            point.vx = model->center[0];
            point.vy = y1 + suspension + travel;
            point.vz = z1;
            RotTrans(&point, &world_point, &transform_flags);
            world_point.vx = xport_gte_read_data(25);
            world_point.vy = xport_gte_read_data(26);
            world_point.vz = xport_gte_read_data(27);
            object_create(26 + effect, &(const SURFACE_SPAWN){&world_point, &motion, speed, contact->surface});
            component->effect_timer[effect] = 5;
        }
    }
    if (sharp_compressions >= 2 && vehicle->vehicle.pose.m[1][1] > 0 && !sound_find(vehicle, 24))
    {
        object_create(22, &(const SOUND_SPAWN){.sample = 24, .flags = 17, .owner = vehicle});
        if (vehicle->vehicle.role == 1)
        {
            pad_player_feedback(vehicle->vehicle.player, 21);
        }
    }
    if (best_contact_particle)
    {
        const VEHICLE_PARTICLE *contact = best_contact_particle;
        uint32 surface_index = contact->surface;
        if (surface_index >= terrain.material_count)
            game_fail("Invalid surface material");
        sint32 variants = terrain.materials[surface_index].travel_sound_count;
        if (variants > 0)
        {
            uint32 frequency = fixed_multiply_rounded(contact->slip_speed - 0x400000, 34, 18) + 1962;
            contact = best_contact_particle;
            GAME_OBJECT *sound = vehicle->vehicle.travel_sound;
            surface_index = contact->surface;
            if (surface_index >= terrain.material_count)
                game_fail("Invalid surface material");
            sint32 first_sound = terrain.materials[surface_index].first_travel_sound;
            if (sound)
            {
                if ((sint32)sound->sound.sample < first_sound || first_sound + variants - 1 < (sint32)sound->sound.sample)
                {
                    object_request_removal(sound);
                    vehicle->vehicle.travel_sound = NULL;
                }
                else
                    sound_set_pitch(sound, frequency);
                sound = vehicle->vehicle.travel_sound;
            }
            if (!sound)
            {
                sint32 random = match_random();
                uint32 sound_id = first_sound + random % variants;
                GAME_OBJECT *created = object_create(22, &(const SOUND_SPAWN){.sample = sound_id, .flags = 5, .owner = vehicle, .pitch = frequency});
                sint32 player_kind = vehicle->vehicle.role;
                vehicle->vehicle.travel_sound = created;
                if (player_kind == 1)
                {
                    pad_player_feedback(vehicle->vehicle.player, 18);
                }
            }
        }
        else
        {
            GAME_OBJECT *sound = vehicle->vehicle.travel_sound;
            if (sound)
            {
                object_request_removal(sound);
                vehicle->vehicle.travel_sound = NULL;
            }
        }
    }
    else
    {
        GAME_OBJECT *sound = vehicle->vehicle.travel_sound;
        if (sound)
        {
            sint32 volume = (sint16)sound->sound.volume;
            if (volume >= 33)
                sound_set_volume(sound, volume - 32);
            else
            {
                object_request_removal(sound);
                vehicle->vehicle.travel_sound = NULL;
            }
        }
    }
    sint32 travel_scale = vehicle->vehicle.travel_scale;
    uint32 scaled_travel = fixed_multiply_rounded(((sint32)vehicle->vehicle.travel < 0 ? 0 - vehicle->vehicle.travel : vehicle->vehicle.travel), travel_scale, 18);
    uint32 rotation_scale = vehicle->vehicle.rotation_scale;
    uint32 absolute_rotation = (sint32)vehicle->vehicle.wheel_speed < 0 ? 0 - vehicle->vehicle.wheel_speed : vehicle->vehicle.wheel_speed;
    vehicle->vehicle.travel = scaled_travel;
    sint32 result = (sint32)(absolute_rotation * rotation_scale) >> 19;
    vehicle->vehicle.wheel_speed = result;
    return result;
}

/* Select a box face and project the other two coordinates */
uint32 vehicle_intersect_box(const sint16 *origin, const uint32 *vector, const sint16 *minimum, const sint16 *maximum, uint32 *output)
{
    FUNCTION_MARKER(0x80021E44, "SCUS_942.49");
    uint32 point[3];
    point[0] = vector[0];
    point[1] = vector[1];
    point[2] = vector[2];
    sint16 plane[3] = {0};
    sint32 fraction[3] = {-1, -1, -1};
    if (origin)
    {
        point[0] += origin[0];
        point[1] += origin[1];
        point[2] += origin[2];
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        if (!vector[axis])
            continue;
        const sint16 *boundary_address = minimum + axis;
        sint32 boundary = *boundary_address;
        sint32 coordinate = point[axis];
        if (coordinate < boundary)
        {
            output[axis] = boundary;
            plane[axis] = axis + 3;
        }
        else
        {
            boundary_address = maximum + axis;
            boundary = *boundary_address;
            if (boundary >= coordinate)
                continue;
            output[axis] = boundary;
            plane[axis] = axis;
        }
        boundary = *boundary_address;
        sint32 numerator = (point[axis] - boundary) << 18;
        sint32 denominator = vector[axis];
        if (!denominator)
            fraction[axis] = numerator < 0 ? 1 : -1;
        else if (numerator == -2147483647 - 1 && denominator == -1)
            fraction[axis] = numerator;
        else
            fraction[axis] = numerator / denominator;
    }
    uint32 selected = fraction[1] >= fraction[0] ? 1 : 0;
    if (fraction[2] >= fraction[selected])
        selected = 2;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        if (axis != selected)
        {
            uint32 product = fraction[selected] * vector[axis];
            output[axis] = point[axis] - ((sint32)(product + 0x20000) >> 18);
        }
    }
    return plane[selected];
}

/* Claim a trigger when the vehicle intersects its selected box face */
uint32 vehicle_try_drill_contact(GAME_OBJECT *vehicle, GAME_OBJECT *target)
{
    FUNCTION_MARKER(0x800220D4, "SCUS_942.49");
    if ((sint32)target->vehicle.drill.remaining <= 0)
        return 0;
    GAME_OBJECT *owner = target->vehicle.drill_target;
    if (owner)
        return owner == vehicle ? 3 : 0;
    sint16 sum_x = target->vehicle.bounds.maximum[0] + target->vehicle.bounds.minimum[0];
    sint16 sum_y = target->vehicle.bounds.maximum[1] + target->vehicle.bounds.minimum[1];
    sint16 sum_z = target->vehicle.bounds.maximum[2] + target->vehicle.bounds.minimum[2];
    SVECTOR midpoint = {0};
    midpoint.vx = sum_x / 2;
    midpoint.vy = sum_y / 2;
    midpoint.vz = sum_z / 2;
    MATRIX inverse = {0};
    TransposeMatrix(&target->vehicle.pose, &inverse);
    uint32 vehicle_x = vehicle->vehicle.body_center[0];
    uint32 vehicle_y = vehicle->vehicle.body_center[1];
    uint32 target_x = target->vehicle.pose.t[0];
    uint32 vehicle_z = vehicle->vehicle.body_center[2];
    uint32 target_y = target->vehicle.pose.t[1];
    uint32 target_z = target->vehicle.pose.t[2];
    SVECTOR relative = {0};
    relative.vx = vehicle_x - target_x;
    relative.vy = vehicle_y - target_y;
    relative.vz = vehicle_z - target_z;
    VECTOR rotated = {0};
    ApplyMatrix(&inverse, &relative, &rotated);
    VECTOR direction = {0};
    direction.vx = (uint32)rotated.vx - midpoint.vx;
    direction.vy = (uint32)rotated.vy - midpoint.vy;
    direction.vz = (uint32)rotated.vz - midpoint.vz;
    VectorNormal(&direction, &direction);
    VECTOR intersection = {0};
    if ((sint16)vehicle_intersect_box(&midpoint.vx, (const uint32 *)&direction.vx, target->vehicle.bounds.minimum, target->vehicle.bounds.maximum, (uint32 *)&intersection.vx) != 2)
        return 0;
    target->vehicle.drill_target = vehicle;
    return 3;
}

/* Record a vehicle hit by the target's forward lunge */
uint32 vehicle_try_ram_contact(GAME_OBJECT *vehicle, GAME_OBJECT *target)
{
    FUNCTION_MARKER(0x800222C4, "SCUS_942.49");
    if ((sint32)target->vehicle.ram.remaining <= 0)
        return 0;
    sint16 direction_x = target->vehicle.pose.m[0][2];
    sint16 direction_y = target->vehicle.pose.m[1][2];
    sint16 direction_z = target->vehicle.pose.m[2][2];
    if (target->vehicle.ram.direction == 1)
    {
        direction_x = -direction_x;
        direction_y = -direction_y;
        direction_z = -direction_z;
    }
    sint16 motion_x = target->vehicle.pose.t[0] - target->vehicle.previous_origin[0];
    sint16 motion_y = target->vehicle.pose.t[1] - target->vehicle.previous_origin[1];
    sint16 motion_z = target->vehicle.pose.t[2] - target->vehicle.previous_origin[2];
    uint32 forward = (uint32)(direction_x * motion_x) + direction_y * motion_y;
    forward += direction_z * motion_z;
    if ((sint32)forward <= 0)
        return 0;
    uint32 closing = (uint32)(direction_x * (sint16)(motion_x - (sint16)(vehicle->vehicle.pose.t[0] - vehicle->vehicle.previous_origin[0]))) + direction_y * (sint16)(motion_y - (sint16)(vehicle->vehicle.pose.t[1] - vehicle->vehicle.previous_origin[1]));
    closing += direction_z * (sint16)(motion_z - (sint16)(vehicle->vehicle.pose.t[2] - vehicle->vehicle.previous_origin[2]));
    if ((sint32)closing <= 0)
        return 0;
    for (HIT_TARGET *node = target->vehicle.hits; node; node = node->next)
    {
        if (node->vehicle == vehicle)
            return 0;
    }
    HIT_TARGET *created = heap_allocate(8, sizeof(*created));
    if (created)
    {
        created->vehicle = vehicle;
        created->next = target->vehicle.hits;
        target->vehicle.hits = created;
        const char *name = vehicle_names[target->vehicle.type];
        vehicle_apply_damage(vehicle, target, 600, 0, "KILLED BY %s'S LUNGE", name);
    }
    return 0;
}

/* Vehicle collision forces and first-contact damage */
uint32 vehicles_collide(GAME_OBJECT *first_vehicle, GAME_OBJECT *second_vehicle)
{
    FUNCTION_MARKER(0x80022510, "SCUS_942.49");
    GAME_OBJECT *vehicles[2] = {first_vehicle, second_vehicle};
    MATRIX inverse[2] = {0};
    uint32 centers[2][3];
    uint32 forces[2][8][3], relative_speed[3], reaction[3];
    sint32 edge_delta[3];
    SVECTOR normals[2] = {0};
    sint16 velocities[2][3];
    uint32 separation[4];
    uint32 direction[4];

    union
    {
        VECTOR vector;
        uint32 components[4];
    } point;

    uint32 intersections[2][4];
    SVECTOR relative = {0};
    sint16 weights[4];
    uint8 faces[2];
    uint32 overlap;
    uint32 index;

    for (index = 0; index < 2; ++index)
    {
        SetRotMatrix(&vehicles[index]->vehicle.pose);
        SetTransMatrix(&vehicles[index]->vehicle.pose);
        const sint16 *center = vehicles[index]->vehicle.center;
        SVECTOR local = {center[0], center[1], center[2]};
        VECTOR output;
        sint32 flags;
        RotTrans(&local, &output, &flags);
        centers[index][0] = xport_gte_read_data(25);
        centers[index][1] = xport_gte_read_data(26);
        centers[index][2] = xport_gte_read_data(27);
    }
    separation[0] = centers[1][0] - centers[0][0];
    separation[1] = centers[1][1] - centers[0][1];
    separation[2] = centers[1][2] - centers[0][2];
    overlap = gte_vector_length(separation);
    for (index = 0; index < 2; ++index)
    {
        uint32 translation_y;
        uint32 translation_z;
        sint16 center_y;
        sint16 center_z;
        TransposeMatrix(&vehicles[index]->vehicle.pose, &inverse[index]);
        translation_y = vehicles[index]->vehicle.pose.t[1];
        translation_z = vehicles[index]->vehicle.pose.t[2];
        relative.vx = centers[1 - index][0] - vehicles[index]->vehicle.pose.t[0];
        relative.vy = centers[1 - index][1] - translation_y;
        relative.vz = centers[1 - index][2] - translation_z;
        ApplyMatrix(&inverse[index], &relative, &point.vector);
        center_z = vehicles[index]->vehicle.center[2];
        center_y = vehicles[index]->vehicle.center[1];
        direction[0] = point.components[0] - vehicles[index]->vehicle.center[0];
        direction[2] = point.components[2] - center_z;
        direction[1] = point.components[1] - center_y;
        VectorNormal((VECTOR *)direction, (VECTOR *)direction);
        faces[index] = vehicle_intersect_box(vehicles[index]->vehicle.center, direction, vehicles[index]->vehicle.bounds.minimum, vehicles[index]->vehicle.bounds.maximum, intersections[index]);
        overlap -= gte_vector_length(intersections[index]);
    }
    if ((sint32)overlap < 0)
    {
        VectorNormalS((VECTOR *)separation, &normals[1]);
        normals[0].vx = (sint16)-normals[1].vx;
        normals[0].vy = (sint16)-normals[1].vy;
        normals[0].vz = (sint16)-normals[1].vz;
        for (index = 0; index < 2; ++index)
        {
            uint32 corner;
            uint32 face = faces[index];
            const uint8 *face_corners = vehicle_face_corners[face];
            const sint16 *face_center = vehicles[index]->vehicle.face_center[face];
            const uint16 *normal = (const uint16 *)&normals[index].vx;
            uint32 damping;
            sint16 x;
            sint16 y;
            sint16 z;
            for (corner = 0; corner < 8; ++corner)
            {
                uint32 *force = forces[index][corner];
                force[0] = 0;
                force[1] = 0;
                force[2] = 0;
            }
            x = face_center[0];
            y = face_center[1];
            z = face_center[2];
            intersections[index][0] -= x;
            intersections[index][1] -= y;
            intersections[index][2] -= z;
            for (corner = 0; corner < 4; ++corner)
            {
                const SVECTOR *vertex = &vehicles[index]->vehicle.bounds.corners[face_corners[corner]];
                const sint16 *center = vehicles[index]->vehicle.face_center[faces[index]];
                sint16 vertex_x = vertex->vx;
                sint16 vertex_y = vertex->vy;
                sint16 center_x = center[0];
                sint16 vertex_z = vertex->vz;
                sint16 center_z = center[2];
                sint16 center_y = center[1];
                uint32 axis;
                weights[corner] = 4096;
                edge_delta[0] = vertex_x - center_x;
                edge_delta[2] = vertex_z - center_z;
                edge_delta[1] = vertex_y - center_y;
                for (axis = 0; axis < 3; ++axis)
                {
                    uint32 displacement = intersections[index][axis];
                    sint32 edge = edge_delta[axis];
                    if ((sint32)(displacement ^ edge) < 0 && displacement && edge)
                    {
                        sint32 numerator = (edge + displacement) << 12;
                        sint32 fraction = numerator == -2147483647 - 1 && edge == -1 ? numerator : numerator / edge;
                        sint32 product;
                        if (fraction < 0)
                            fraction = 0;
                        product = (uint32)weights[corner] * fraction + 2048;
                        weights[corner] = product >> 12;
                    }
                }
            }
            relative_speed[0] = 0;
            relative_speed[1] = 0;
            relative_speed[2] = 0;
            for (corner = 0; corner < 4; ++corner)
            {
                uint32 sum_x = relative_speed[0];
                uint32 sum_y = relative_speed[1];
                uint32 sum_z = relative_speed[2];
                const VEHICLE_PARTICLE *particle = &vehicles[index]->vehicle.particles[face_corners[corner]];
                uint32 velocity_y;
                uint32 other_corner;
                sum_x += particle->velocity[0];
                sum_y += particle->velocity[1];
                sum_z += particle->velocity[2];
                relative_speed[0] = sum_x;
                relative_speed[1] = sum_y;
                relative_speed[2] = sum_z;
                other_corner = vehicle_face_corners[faces[1 - index]][corner];
                particle = &vehicles[1 - index]->vehicle.particles[other_corner];
                velocity_y = particle->velocity[1];
                relative_speed[2] = sum_z - particle->velocity[2];
                relative_speed[0] = sum_x - particle->velocity[0];
                relative_speed[1] = sum_y - velocity_y;
            }
            {
                relative_speed[0] = ((sint32)relative_speed[0]) / 4;
                {
                    relative_speed[1] = (sint32)relative_speed[1] / 4;
                    relative_speed[2] = ((sint32)relative_speed[2]) / 4;
                }
            }
            damping = vector_dot_normal(relative_speed, normal);
            damping = fixed_multiply_rounded(vehicle_physics.damping, damping, 12);
            vector_scale_to_wide(reaction, normal, 0 - (vehicle_physics.stiffness * overlap + damping), 12);
            vector_remove_normal(relative_speed, normal, relative_speed);
            vector_scale_wide(relative_speed, relative_speed, 0 - vehicle_physics.friction, 12);
            for (corner = 0; corner < 4; ++corner)
            {
                uint32 *force = forces[index][face_corners[corner]];
                uint32 friction_z;
                uint32 force_y;
                uint32 force_z;
                uint32 friction_y;
                vector_add_scaled_wide(force, reaction, weights[corner], 12);
                friction_z = relative_speed[2];
                force_y = force[1];
                force_z = force[2];
                friction_y = relative_speed[1];
                force[0] += relative_speed[0];
                force[2] = force_z + friction_z;
                force[1] = force_y + friction_y;
            }
        }
    }
    else
    {
        overlap = 0;
        for (index = 0; index < 2; ++index)
        {
            uint32 other = 1 - index;
            uint32 corner;
            SetRotMatrix(&inverse[other]);
            for (corner = 0; corner < 8; ++corner)
            {
                uint32 *force = forces[index][corner];
                const VEHICLE_PARTICLE *particle = &vehicles[index]->vehicle.particles[corner];
                uint32 translation_y;
                uint32 translation_z;
                sint16 particle_y;
                sint16 particle_z;
                sint32 extent;
                sint16 face;
                uint16 *normal;
                uint32 column;
                sint16 normal_x;
                sint16 normal_y;
                sint16 normal_z;
                uint32 side;
                uint32 damping;
                uint32 impulse;
                force[0] = 0;
                force[1] = 0;
                force[2] = 0;
                particle_y = particle->position[1];
                particle_z = particle->position[2];
                translation_y = vehicles[other]->vehicle.pose.t[1];
                translation_z = vehicles[other]->vehicle.pose.t[2];
                relative.vx = particle->position[0] - ((uint32)vehicles[other]->vehicle.pose.t[0]);
                relative.vy = particle_y - translation_y;
                relative.vz = particle_z - translation_z;
                gte_rotate_vector(&relative, &point.vector.vx);
                extent = vehicles[other]->vehicle.bounds.extent[0];
                if ((sint32)point.components[0] <= -extent / 2 || (sint32)point.components[0] >= extent / 2)
                    continue;
                extent = vehicles[other]->vehicle.bounds.extent[2];
                if ((sint32)point.components[2] <= -extent / 2 || (sint32)point.components[2] >= extent / 2)
                    continue;
                extent = vehicles[other]->vehicle.bounds.extent[1];
                if ((sint32)point.components[1] <= -extent / 2 || (sint32)point.components[1] >= extent / 2)
                    continue;
                overlap = gte_vector_length(point.components);
                {
                    sint16 center_y = vehicles[other]->vehicle.center[1];
                    sint16 center_z = vehicles[other]->vehicle.center[2];
                    direction[0] = point.components[0] - vehicles[other]->vehicle.center[0];
                    direction[1] = point.components[1] - center_y;
                    direction[2] = point.components[2] - center_z;
                }
                VectorNormal((VECTOR *)direction, (VECTOR *)direction);
                face = vehicle_intersect_box(vehicles[other]->vehicle.center, direction, vehicles[other]->vehicle.bounds.minimum, vehicles[other]->vehicle.bounds.maximum, intersections[other]);
                overlap -= gte_vector_length(intersections[other]);
                normal = (uint16 *)&normals[other].vx;
                column = face < 3 ? face : face - 3;
                normal_x = vehicles[other]->vehicle.pose.m[0][column];
                normal_y = vehicles[other]->vehicle.pose.m[1][column];
                normal_z = vehicles[other]->vehicle.pose.m[2][column];
                normal[0] = face < 3 ? normal_x : -normal_x;
                normal[1] = face < 3 ? normal_y : -normal_y;
                normal[2] = face < 3 ? normal_z : -normal_z;
                relative_speed[0] = 0;
                relative_speed[1] = 0;
                relative_speed[2] = 0;
                for (side = 0; side < 4; ++side)
                {
                    uint32 sum_x = relative_speed[0];
                    uint32 sum_y = relative_speed[1];
                    uint32 sum_z = relative_speed[2];
                    const VEHICLE_PARTICLE *other_particle = &vehicles[other]->vehicle.particles[vehicle_face_corners[face][side]];
                    uint32 velocity_y = other_particle->velocity[1];
                    uint32 velocity_z = other_particle->velocity[2];
                    relative_speed[0] = sum_x - other_particle->velocity[0];
                    relative_speed[1] = sum_y - velocity_y;
                    relative_speed[2] = sum_z - velocity_z;
                }
                {
                    sint32 average_x = (sint32)relative_speed[0] / 4;
                    sint32 average_y = (sint32)relative_speed[1] / 4;
                    sint32 average_z = (sint32)relative_speed[2] / 4;
                    uint32 velocity_y;
                    relative_speed[0] = average_x;
                    relative_speed[1] = average_y;
                    relative_speed[2] = average_z;
                    velocity_y = particle->velocity[1];
                    relative_speed[2] = average_z + particle->velocity[2];
                    relative_speed[0] = average_x + particle->velocity[0];
                    relative_speed[1] = average_y + velocity_y;
                }
                damping = vector_dot_normal(relative_speed, normal);
                damping = fixed_multiply_rounded(vehicle_physics.damping, damping, 12);
                impulse = 0 - (vehicle_physics.stiffness * overlap + damping);
                vector_remove_normal(relative_speed, normal, relative_speed);
                vector_scale_to_wide(reaction, normal, impulse, 12);
                vector_scale_wide(relative_speed, relative_speed, 0 - vehicle_physics.friction, 12);
                {
                    uint32 force_x = force[0];
                    uint32 force_y = force[1];
                    uint32 force_z = force[2];
                    uint32 impulse_y = reaction[1];
                    uint32 friction_z;
                    uint32 friction_y;
                    force_x += reaction[0];
                    force_z += reaction[2];
                    force[0] = force_x;
                    force[2] = force_z;
                    force_y += impulse_y;
                    force[1] = force_y;
                    friction_z = relative_speed[2];
                    friction_y = relative_speed[1];
                    force[0] = force_x + relative_speed[0];
                    force[2] = force_z + friction_z;
                    force[1] = force_y + friction_y;
                }
            }
        }
    }
    if ((sint32)overlap >= 0)
        return 0;
    {
        uint32 apply_forces[2] = {1, 1};
        uint32 new_contact = 0;
        uint32 speed;
        for (index = 0; index < 2; ++index)
        {
            uint32 kind = vehicles[index]->vehicle.type;
            uint32 response = 0;
            if (kind == 0)
                response = vehicle_try_drill_contact(vehicles[1 - index], vehicles[index]);
            else if (kind == 6)
                response = vehicle_try_ram_contact(vehicles[1 - index], vehicles[index]);
            if (response & 2)
                apply_forces[index] = 0;
            if (response & 1)
                apply_forces[1 - index] = 0;
        }
        for (index = 0; index < 2; ++index)
        {
            VEHICLE_STATE *state = &vehicles[index]->vehicle;
            VEHICLE_CONTACT *node = state->contacts;
            while (node && node->other != vehicles[1 - index])
            {
                node = node->next;
            }
            if (node)
                node->iteration = match_get_iteration();
            else
            {
                node = heap_allocate(12, sizeof(*node));
                if (node)
                {
                    node->other = vehicles[1 - index];
                    node->next = state->contacts;
                    node->iteration = match_get_iteration();
                    new_contact = 1;
                    state->contacts = node;
                }
            }
            if (apply_forces[index])
            {
                uint32 corner;
                for (corner = 0; corner < 8; ++corner)
                {
                    uint32 *force = forces[index][corner];
                    uint32 y = force[1];
                    uint32 z = force[2];
                    uint32 *destination = vehicles[index]->vehicle.particles[corner].external_force;
                    destination[0] = force[0];
                    destination[1] = y;
                    destination[2] = z;
                }
            }
        }
        if (!new_contact)
            return overlap;
        for (index = 0; index < 2; ++index)
        {
            GAME_OBJECT *vehicle = vehicles[index];
            uint32 y = vehicle->vehicle.pose.t[1];
            uint32 z = vehicle->vehicle.pose.t[2];
            uint32 old_y = vehicle->vehicle.previous_origin[1];
            uint32 old_z = vehicle->vehicle.previous_origin[2];
            sint16 *velocity = velocities[index];
            velocity[0] = vehicle->vehicle.pose.t[0] - vehicle->vehicle.previous_origin[0];
            velocity[1] = y - old_y;
            velocity[2] = z - old_z;
        }
        SVECTOR relative_velocity = {velocities[0][0] - velocities[1][0], velocities[0][1] - velocities[1][1], velocities[0][2] - velocities[1][2], 0};
        const MATRIX *first_pose = &first_vehicle->vehicle.pose;
        const MATRIX *second_pose = &second_vehicle->vehicle.pose;
        SVECTOR separation = {(sint16)((uint32)first_pose->t[0] - second_pose->t[0]), (sint16)((uint32)first_pose->t[1] - second_pose->t[1]), (sint16)((uint32)first_pose->t[2] - second_pose->t[2]), 0};
        VectorNormalSS(&separation, &separation);
        speed = gte_dot_q12(&relative_velocity, &separation);
        if ((sint32)speed < 0)
            speed = 0 - speed;
        for (index = 0; index < 2; ++index)
        {
            uint32 multiplier = vehicles[index]->vehicle.profile->defense * vehicles[1 - index]->vehicle.profile->attack + 2048;
            uint32 damage;
            const char *name;
            multiplier = (sint32)multiplier >> 12;
            damage = multiplier * speed + 2048;
            damage = (sint32)damage >> 12;
            damage = (sint32)(damage << 14) >> 12;
            name = vehicle_names[vehicles[1 - index]->vehicle.type];
            vehicle_apply_damage(vehicles[index], vehicles[1 - index], damage, 0, "RAMMED TO DEATH BY %s", name);
            if (vehicles[index]->vehicle.role == 1)
            {
                pad_player_feedback(vehicles[index]->vehicle.player, ((sint32)speed < 43 ? 7 : (sint32)speed < 85 ? 8 : (sint32)speed < 128 ? 9 : 10));
            }
        }
        match_random();
        {
            uint32 midpoint_x = (sint32)(first_vehicle->vehicle.pose.t[0] + ((uint32)second_vehicle->vehicle.pose.t[0])) / 2;
            uint32 midpoint_y = (sint32)(first_vehicle->vehicle.pose.t[1] + ((uint32)second_vehicle->vehicle.pose.t[1])) / 2;
            uint32 midpoint_z = (sint32)(first_vehicle->vehicle.pose.t[2] + ((uint32)second_vehicle->vehicle.pose.t[2])) / 2;
            object_create(22,
                          &(const SOUND_SPAWN){
                              .sample = 29, .flags = 26, .position = {midpoint_x, midpoint_y, midpoint_z},
                                      .volume = speed << 3
            });
        }
    }
    return overlap;
}

/* Vehicle destruction pieces, blast effects and retirement */
uint32 vehicle_explode(GAME_OBJECT *object, const uint32 *origin)
{
    FUNCTION_MARKER(0x80023628, "SCUS_942.49");
    uint32 position[4];
    uint32 velocity[4];
    uint32 color = 0x808080;
    SVECTOR effect_position = {0};
    MATRIX *matrix = &object->vehicle.pose;
    const VEHICLE_MODEL *model = object->vehicle.models[0];
    uint32 radius;
    uint32 origin_y;
    uint32 origin_z;

    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    for (uint32 index = 0; index < model->geometry->group_count; ++index)
    {
        uint32 piece_x;
        uint32 piece_y;
        sint32 random_x;
        sint32 random_y;
        sint32 random_z;
        uint32 delta_x;
        uint32 delta_y;
        uint32 delta_z;
        const VEHICLE_GROUP *group = &model->groups[index];
        SVECTOR center;
        VECTOR transformed;
        sint32 flags;
        memcpy(&center, (const uint8 *)group + offsetof(VEHICLE_GROUP, center), sizeof(center));
        RotTrans(&center, &transformed, &flags);
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            position[axis] = xport_gte_read_data(25 + axis);
        }
        origin_z = origin ? origin[2] : (uint32)matrix->t[2];
        origin_y = origin ? origin[1] : (uint32)matrix->t[1];
        velocity[0] = position[0] - (origin ? origin[0] : (uint32)matrix->t[0]);
        velocity[2] = position[2] - origin_z;
        velocity[1] = position[1] - origin_y;
        if ((sint32)velocity[1] > 0)
            velocity[1] = 0 - velocity[1];
        velocity[1] <<= 2;
        VectorNormal((VECTOR *)velocity, (VECTOR *)velocity);
        random_x = match_random();
        piece_x = velocity[0] * (random_x % 1024 + 512);
        random_y = match_random();
        piece_y = velocity[1] * (random_y % 1024 + 512);
        random_z = match_random();
        velocity[0] = piece_x;
        velocity[1] = piece_y;
        velocity[2] *= random_z % 1024 + 512;
        delta_x = object->vehicle.pose.t[0] - object->vehicle.previous_origin[0];
        delta_y = object->vehicle.pose.t[1] - object->vehicle.previous_origin[1];
        delta_z = object->vehicle.pose.t[2] - object->vehicle.previous_origin[2];
        velocity[0] += ((delta_x << 4) - delta_x) << 13;
        velocity[1] += ((delta_y << 4) - delta_y) << 13;
        velocity[2] += ((delta_z << 4) - delta_z) << 13;
        object_create(13, &(const WRECK_SPAWN){position, velocity, matrix, model, group});
    }
    radius = object->radius << 1;
    origin_y = origin ? origin[1] : (uint32)matrix->t[1];
    origin_z = origin ? origin[2] : (uint32)matrix->t[2];
    effect_position.vx = (origin ? origin[0] : (uint32)matrix->t[0]);
    effect_position.vy = origin_y;
    effect_position.vz = origin_z;
    impact_spawn(&effect_position, 0, radius, 0, 0, 0xFFFFFFFF);
    object_create(9, &(const RING_SPAWN){effect_position, color, 80, 0x555, 128, 30, NULL, 5, 512, 512});
    effect_position.vy -= (sint32)radius >> 1;
    impact_spawn(&effect_position, 2, radius, 0, 0, 0xFFFFFFFE);
    object_create(22, &(const SOUND_SPAWN){.sample = 21, .flags = 4, .pitch = 1100});
    if (object->vehicle.role == 1)
        pad_player_feedback(object->vehicle.player, 17);
    return object_request_removal(object);
}

/* Apply vehicle damage and trigger destruction */
uint32 vehicle_apply_damage(GAME_OBJECT *vehicle, GAME_OBJECT *attacker, uint32 damage, const uint32 *impact, const char *format, ...)
{
    FUNCTION_MARKER(0x800239C0, "SCUS_942.49");
    sint32 health;
    sint32 remaining;
    if (vehicle->vehicle.role == 1 && cheat_enabled(24))
    {
        if ((sint32)damage < vehicle->vehicle.health)
            return 1;
    }
    health = vehicle->vehicle.health;
    if (health <= 0)
        return 0;
#if USE_NET
    if (online_match)
    {
        damage = online_damage(vehicle, attacker, damage);
        if (!damage)
            return 1;
    }
#endif
    remaining = health - damage;
    if (match_settings.flow.display_mode != 2)
    {
        vehicle->vehicle.health = remaining;
        if (remaining > 0)
        {
            health = vehicle->vehicle.health;
            goto surviving;
        }
        if (match_settings.flow.current_mode == 1)
        {
            if (match_settings.flow.display_mode == 1 && vehicle->vehicle.actor < 2)
                vehicle->vehicle.health = match_settings.flow.display_mode;
        }
    }
    health = vehicle->vehicle.health;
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
#if USE_NET
        if (online_match)
            online_kill(vehicle, attacker);
#endif
        vehicle_explode(vehicle, impact);
        return 0;
    }
surviving:;
    if (vehicle->vehicle.max_health < health)
        vehicle->vehicle.health = vehicle->vehicle.max_health;
    vehicle_update_damage_appearance(vehicle);
    if (attacker)
        vehicle_record_damage(vehicle, attacker, damage);
    return 1;
}

/* Transform the eight vehicle particles to fixed-point world positions */
uint32 vehicle_transform_particles(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80023B38, "SCUS_942.49");
    uint32 index;
    SetRotMatrix(&vehicle->vehicle.pose);
    SetTransMatrix(&vehicle->vehicle.pose);
    for (index = 0; index < 8; ++index)
    {
        SVECTOR *source = &vehicle->vehicle.suspension.corners[index];
        VEHICLE_PARTICLE *particle = &vehicle->vehicle.particles[index];
        SVECTOR transformed;
        sint32 flags;
        sint16 y;
        RotTransSV(source, &transformed, &flags);
        particle->position[2] = transformed.vz;
        particle->position[0] = transformed.vx;
        particle->position[1] = transformed.vy;
        y = particle->position[1];
        particle->fixed_position[2] = (uint32)particle->position[2] << 12;
        particle->fixed_position[0] = (uint32)particle->position[0] << 12;
        particle->fixed_position[1] = (uint32)y << 12;
    }
    return 0;
}

/* Detect a fatal terrain surface at any vehicle particle */
uint32 vehicle_check_surfaces(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80023BFC, "SCUS_942.49");
    uint32 index;
    for (index = 0; index < 8; ++index)
    {
        VEHICLE_PARTICLE *particle = &vehicle->vehicle.particles[index];
        uint32 surface;
        particle_trace_terrain(particle);
        surface = particle->surface;
        if (surface >= terrain.material_count)
            game_fail("Invalid surface material");
        if (terrain.materials[surface].kind == 7)
        {
            uint32 health = vehicle->vehicle.health;
            return vehicle_apply_damage(vehicle, 0, health, 0, "FELL TO DEATH");
        }
    }
    return 0;
}

/* Resolve coincident vehicle particles and settle the body */
uint32 vehicle_reset_suspension(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80023CB8, "SCUS_942.49");
    uint32 coincident = 0;
    uint32 first;
    uint32 index;
    vehicle_transform_particles(vehicle);
    vehicle_check_surfaces(vehicle);
    for (first = 0; first < 7; ++first)
    {
        const sint16 *first_position = vehicle->vehicle.particles[first].position;
        sint16 first_x = first_position[0];
        uint32 second;
        for (second = first + 1; second < 8; ++second)
        {
            const sint16 *second_position = vehicle->vehicle.particles[second].position;
            if (first_x == second_position[0])
            {
                if (first_position[1] == second_position[1])
                {
                    if (first_position[2] == second_position[2])
                        coincident = 1;
                }
            }
        }
    }
    if (coincident)
    {
        for (index = 0; index < 8; ++index)
        {
            VEHICLE_PARTICLE *particle = &vehicle->vehicle.particles[index];
            vector_add_scaled_short(particle->velocity, (const uint16 *)particle->normal, (index < 4 ? 0x800000 : 0x1000000), 12);
        }
        return 0;
    }
    {
        uint16 counter = vehicle->vehicle.reset_cooldown + 4;
        vehicle->vehicle.reset_cooldown = counter;
        if ((sint16)counter < 128)
            return 128;
    }
    vehicle->vehicle.reset_cooldown = 128;
    for (index = 0; index < 8; ++index)
    {
        VEHICLE_PARTICLE *particle = &vehicle->vehicle.particles[index];
        particle->velocity[0] = 0;
        particle->velocity[1] = 0;
        particle->velocity[2] = 0;
        particle->normal[0] = (sint16)0;
        particle->normal[1] = (sint16)0;
        particle->normal[2] = (sint16)0;
    }
    return 0;
}

uint32 vehicle_right_chassis(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80023E54, "SCUS_942.49");
    sint16 x = vehicle->vehicle.pose.m[0][2];
    sint16 y = vehicle->vehicle.pose.m[1][2];
    sint16 z = vehicle->vehicle.pose.m[2][2];
    sint16 axis[3] = {x, y, z};
    MATRIX correction = {0};
    matrix_rotate_about_point(vehicle->vehicle.body_center, axis, 2048, &correction);
    CompMatrix(&correction, &vehicle->vehicle.pose, &vehicle->vehicle.pose);
    vehicle_transform_particles(vehicle);
    return vehicle_check_surfaces(vehicle);
}

/* Install a vehicle pose and reset particle and wheel motion */
uint32 vehicle_set_pose(GAME_OBJECT *vehicle, const MATRIX *matrix)
{
    hd_forget_object(vehicle);
    FUNCTION_MARKER(0x80023EC0, "SCUS_942.49");
    uint32 index;
    vehicle->vehicle.pose = *matrix;
    vehicle_transform_particles(vehicle);
    for (index = 0; index < 8; ++index)
    {
        VEHICLE_PARTICLE *particle = &vehicle->vehicle.particles[index];
        sint16 y = particle->position[1];
        sint16 z = particle->position[2];
        particle->previous[0] = particle->position[0];
        particle->previous[1] = y;
        particle->previous[2] = z;
        particle->velocity[0] = 0;
        particle->velocity[1] = 0;
        particle->velocity[2] = 0;
    }
    for (index = 0; index < 4; ++index)
    {
        vehicle->vehicle.wheels[index].travel = 0;
        vehicle->vehicle.wheels[index].rotation = 0;
    }
    return 0;
}
