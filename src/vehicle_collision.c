#include "game.h"
#include "psx_spu.h"

uint32 vehicle_intersect_bullet(GAME_OBJECT *vehicle, GAME_OBJECT *projectile)
{
    FUNCTION_MARKER(0x8004AAD4, "SCUS_942.49");
    if (projectile->projectile.owner == vehicle)
        return 0;
    /* native padding is ignored by GTE rotation/vector register writes */
    MATRIX inverse = {0};
    SVECTOR delta = {0};
    sint32 previous[6];
    sint32 current[6];
    sint32 intersection[4];
    sint16 point[4] = {0};
    sint32 flags;
    TransposeMatrix(&vehicle->vehicle.pose, &inverse);
    SetRotMatrix(&inverse);
    delta.vx = (sint16)(projectile->projectile.current.vx - ((uint32)vehicle->vehicle.pose.t[0]));
    delta.vy = (sint16)(projectile->projectile.current.vy - ((uint32)vehicle->vehicle.pose.t[1]));
    delta.vz = (sint16)(projectile->projectile.current.vz - ((uint32)vehicle->vehicle.pose.t[2]));
    gte_rotate_vector(&delta, current);
    delta.vx = (sint16)(projectile->projectile.previous.vx - ((uint32)vehicle->vehicle.pose.t[0]));
    delta.vz = (sint16)(projectile->projectile.previous.vz - ((uint32)vehicle->vehicle.pose.t[2]));
    delta.vy = (sint16)(projectile->projectile.previous.vy - ((uint32)vehicle->vehicle.pose.t[1]));
    gte_rotate_vector(&delta, previous);
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        previous[axis + 3] = current[axis] - (uint32)previous[axis];
        current[axis + 3] = previous[axis] - (uint32)current[axis];
    }
    const VEHICLE_BOX *bounds = &vehicle->vehicle.bounds;
    for (uint32 face = 0;; ++face)
    {
        const CollisionPolygon *plane = &bounds->faces[face];
        if ((sint32)collision_intersect_segment(plane, (const uint32 *)previous, 0, (uint32 *)intersection) >= 0 || (sint32)collision_intersect_segment(plane, (const uint32 *)current, 0, (uint32 *)intersection) >= 0)
            break;
        sint32 *inside = 0;
        if (bounds->minimum[0] < previous[0] && previous[0] < bounds->maximum[0] && bounds->minimum[2] < previous[2] && previous[2] < bounds->maximum[2] && bounds->minimum[1] < previous[1] && previous[1] < bounds->maximum[1])
            inside = previous;
        else if (bounds->minimum[0] < current[0] && current[0] < bounds->maximum[0] && bounds->minimum[2] < current[2] && current[2] < bounds->maximum[2] && bounds->minimum[1] < current[1] && current[1] < bounds->maximum[1])
            inside = current;
        if (inside != 0)
        {
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                intersection[axis] = (uint32)inside[axis] << 12;
            }
            break;
        }
        if (face >= 5)
            return 0;
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        point[axis] = (sint16)((sint32)((uint32)intersection[axis] + 2048) >> 12);
    }
    if (projectile->projectile.victim != 0)
    {
        uint32 dx = projectile->projectile.impact[0] - projectile->projectile.previous.vx;
        uint32 dy = projectile->projectile.impact[1] - projectile->projectile.previous.vy;
        uint32 dz = projectile->projectile.impact[2] - projectile->projectile.previous.vz;
        sint32 old_distance = dx * dx + dy * dy + dz * dz;
        dx = point[0] - projectile->projectile.previous.vx;
        dy = point[1] - projectile->projectile.previous.vy;
        dz = point[2] - projectile->projectile.previous.vz;
        if ((sint32)(dx * dx + dy * dy + dz * dz) >= old_distance)
            return 0;
    }
    projectile->projectile.victim = vehicle;
    SetRotMatrix(&vehicle->vehicle.pose);
    SetTransMatrix(&vehicle->vehicle.pose);
    VECTOR transformed;
    RotTrans((SVECTOR *)point, &transformed, &flags);
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        projectile->projectile.impact[axis] = xport_gte_read_data(25 + axis);
    }
    if (vehicle->vehicle.role == 1)
        pad_player_feedback(vehicle->vehicle.player, 15);
    return 1;
}

uint32 vehicle_intersect_projectile(GAME_OBJECT *vehicle, GAME_OBJECT *projectile)
{
    FUNCTION_MARKER(0x8004AF28, "SCUS_942.49");
    if (projectile->projectile.collision_radius == 0)
        return vehicle_intersect_bullet(vehicle, projectile);
    if (projectile->projectile.owner != vehicle || projectile->projectile.age >= 16)
    {
        projectile->projectile.victim = vehicle;
        uint32 y = vehicle->vehicle.pose.t[1];
        uint32 z = vehicle->vehicle.pose.t[2];
        projectile->projectile.impact[0] = vehicle->vehicle.pose.t[0];
        projectile->projectile.impact[1] = y;
        projectile->projectile.impact[2] = z;
    }
    return 1;
}

uint32 vehicle_touch_charge(GAME_OBJECT *vehicle, GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x8004B16C, "SCUS_942.49");
    if (effect->charge.owner != vehicle && effect->charge.mode == 0)
        object_request_removal(effect);
    return 1;
}

uint32 vehicle_ignite(GAME_OBJECT *vehicle, GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x8004B500, "SCUS_942.49");
    GAME_OBJECT *active = vehicle->vehicle.fire;
    vehicle->vehicle.burning = 1;
    if (active)
    {
        if (active == effect)
            return 0;
        active->fire.tick = 0;
        active->fire.cycles = 0;
        vehicle_schedule_turbo(vehicle);
        return 1;
    }
    FIRE_SPAWN spawn = {
        {vehicle->position[0], vehicle->position[1], vehicle->position[2], 0},
        120, 120, 4, 0
    };
    vehicle->vehicle.fire = object_create(6, &spawn);
    return 1;
}
