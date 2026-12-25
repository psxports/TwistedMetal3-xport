#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Original SCUS_942.49 0x8001D888, complete MIPS and pseudocode reviewed */
AI_STATE vehicle_pursue_target(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001D888, "SCUS_942.49");
    AI_STATE transition = vehicle_check_stalled(vehicle);
    if (transition)
        return transition;
    transition = vehicle_check_route_loss(vehicle);
    if (transition)
        return transition;
    transition = vehicle_check_health_route(vehicle);
    if (transition)
        return transition;
    transition = vehicle_try_random_route(vehicle);
    if (transition)
        return transition;
    GAME_OBJECT *target = vehicle->vehicle.target;
    if (!target)
        return vehicle_choose_route(vehicle) ? AI_FOLLOW_ROUTE : AI_STAY;
    TARGET_RECORD *record = vehicle->vehicle.selected;
    if (!record)
    {
        sint32 target_node = target->vehicle.nearest_point;
        if (vehicle_route_to_point(vehicle, target_node) || vehicle_choose_route(vehicle))
            return AI_FOLLOW_ROUTE;
        return AI_STAY;
    }
    sint32 distance = record->distance;
    sint32 threshold = vehicle->vehicle.profile->pursuit_range;
    if (distance < threshold && !r_u32(target + 4100))
    {
        uint32 target_angle = (uint16)record->target_angle;
        if ((uint16)(target_angle + 3414) >= 6829)
            return AI_CLOSE_RANGE;
        if ((uint16)(target_angle + 682) < 1365)
            return AI_CLOSE_RANGE;
        sint32 limit = vehicle->vehicle.profile->attack_angle[1];
        sint32 angle = record->angle;
        if (angle < -limit || limit < angle)
            return AI_CLOSE_RANGE;
    }
    target = vehicle->vehicle.target;
    if (target->vehicle.input.turbo)
    {
        record = vehicle->vehicle.selected;
        uint32 angle = (uint16)record->angle;
        if ((uint16)(angle + 113) < 227)
            vehicle->vehicle.input.turbo = 1;
    }
    if (vehicle->vehicle.input.gear)
    {
        sint32 speed = vehicle->vehicle.predicted_speed;
        sint32 axis_x = r_s16(vehicle + 1540);
        sint32 velocity_x = speed * axis_x / 4096;
        sint32 axis_z = r_s16(vehicle + 1552);
        sint32 velocity_z = speed * axis_z / 4096;
        vehicle->vehicle.forward_probe[0] = (sint16)(velocity_x);
        vehicle->vehicle.forward_probe[1] = (sint16)(velocity_z);
        axis_x = r_s16(vehicle + 1540);
        axis_z = r_s16(vehicle + 1552);
        sint32 radius = vehicle->vehicle.profile->avoidance_radius;
        uint32 probe = (uint32)radius * (axis_x - axis_z);
        vehicle->vehicle.left_probe[0] = (sint16)((sint32)probe / 4096);
        axis_z = r_s16(vehicle + 1552);
        axis_x = r_s16(vehicle + 1540);
        radius = vehicle->vehicle.profile->avoidance_radius;
        probe = (uint32)radius * (axis_z + axis_x);
        vehicle->vehicle.left_probe[1] = (sint16)((sint32)probe / 4096);
        axis_x = r_s16(vehicle + 1540);
        axis_z = r_s16(vehicle + 1552);
        radius = vehicle->vehicle.profile->avoidance_radius;
        probe = (uint32)radius * (axis_x + axis_z);
        vehicle->vehicle.right_probe[0] = (sint16)((sint32)probe / 4096);
        axis_z = r_s16(vehicle + 1552);
        axis_x = r_s16(vehicle + 1540);
        radius = vehicle->vehicle.profile->avoidance_radius;
        probe = (uint32)radius * (axis_z - axis_x);
        vehicle->vehicle.right_probe[1] = (sint16)((sint32)probe / 4096);
        const NAV_LAYER *model = vehicle->vehicle.layer;
        const NAV_REGION *node = vehicle->vehicle.region;
        const NAV_BARRIER *main_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.forward_probe, vehicle->vehicle.barrier_hit);
        model = vehicle->vehicle.layer;
        node = vehicle->vehicle.region;
        const NAV_BARRIER *left_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.left_probe, NULL);
        model = vehicle->vehicle.layer;
        node = vehicle->vehicle.region;
        const NAV_BARRIER *right_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.right_probe, NULL);
        uint32 obstructed = left_blocked && right_blocked;
        if (!obstructed && main_blocked)
        {
            speed = vehicle->vehicle.predicted_speed;
            radius = vehicle->vehicle.profile->avoidance_radius;
            obstructed = speed < radius;
        }
        if (obstructed)
        {
            if (vehicle->vehicle.predicted_speed >= 201)
            {
                vehicle->vehicle.desired_acceleration = 0;
                vehicle->vehicle.desired_brake = 15;
                vehicle->vehicle.desired_steering = 0;
                return AI_STAY;
            }
            record = vehicle->vehicle.selected;
            uint32 acceleration = vehicle->vehicle.profile->braking;
            vehicle->vehicle.desired_brake = 0;
            vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
            sint32 angle = record->angle;
            vehicle->vehicle.desired_steering = (sint8)(angle < 0 ? 16 : -16);
            vehicle_select_reverse(vehicle);
            return AI_STAY;
        }
        record = vehicle->vehicle.selected;
        uint32 angle_bits = (uint16)record->angle;
        uint32 within_range = (uint16)(angle_bits + 2047) < 4095;
        sint32 angle = (sint16)angle_bits;
        if (within_range)
            vehicle->vehicle.desired_steering = (sint8)(angle / 128);
        else
            vehicle->vehicle.desired_steering = (sint8)(angle < 0 ? -16 : 16);
        if (main_blocked)
        {
            sub_8001C91C(vehicle);
            return AI_STAY;
        }
        if (within_range)
        {
            record = vehicle->vehicle.selected;
            distance = record->distance;
            threshold = vehicle->vehicle.profile->pursuit_range;
            if (distance < threshold)
            {
                vehicle->vehicle.desired_acceleration = 0;
                vehicle->vehicle.desired_brake = 15;
                return AI_STAY;
            }
        }
        else
        uint32 acceleration = vehicle->vehicle.profile->acceleration;
        vehicle->vehicle.desired_brake = 0;
        vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
        return AI_STAY;
    }
    sint32 speed = vehicle->vehicle.predicted_speed;
    sint32 axis_x = r_s16(vehicle + 1540);
    sint32 velocity_x = speed * axis_x;
    uint32 timer = (uint16)vehicle->vehicle.reverse_timer + 1;
    vehicle->vehicle.reverse_timer = (sint16)(timer);
    sint32 reverse_x = (velocity_x / 4096) * -2048 / 4096;
    speed = vehicle->vehicle.predicted_speed;
    sint32 axis_z = r_s16(vehicle + 1552);
    sint32 velocity_z = speed * axis_z;
    vehicle->vehicle.forward_probe[0] = (sint16)(reverse_x);
    sint32 reverse_z = (velocity_z / 4096) * -2048 / 4096;
    vehicle->vehicle.forward_probe[1] = (sint16)(reverse_z);
    vehicle->vehicle.left_probe[0] = (sint16)(0);
    vehicle->vehicle.left_probe[1] = (sint16)(0);
    vehicle->vehicle.right_probe[0] = (sint16)(0);
    vehicle->vehicle.right_probe[1] = (sint16)(0);
    const NAV_LAYER *model = vehicle->vehicle.layer;
    const NAV_REGION *node = vehicle->vehicle.region;
    const NAV_BARRIER *blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.forward_probe, vehicle->vehicle.barrier_hit);
    uint32 recover = vehicle->vehicle.reverse_timer >= 41 || blocked;
    if (!recover)
    {
        record = vehicle->vehicle.selected;
        uint32 angle = (uint16)record->angle;
        recover = (uint16)(angle + 682) < 1365;
    }
    if (recover)
        vehicle_select_forward(vehicle);
    return AI_STAY;
}
