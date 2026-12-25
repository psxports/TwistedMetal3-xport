#include "game_draft_signatures.h"

/* Round signed fixed point products toward zero after 32 bit wrapping */
static sint32 ai_shift_zero(uint32 value, uint32 shift)
{
    if ((sint32)value < 0)
        value += (1u << shift) - 1u;
    return (sint32)value >> shift;
}

static uint32 ai_product(sint32 left, sint32 right)
{
    return (uint32)((sint64)left * right);
}

/* Preserve MIPS signed division result including its hardware corner cases */
static sint32 ai_divide(uint32 numerator, sint32 denominator)
{
    if (!denominator)
        return (sint32)numerator < 0 ? 1 : -1;
    if (numerator == 0x80000000u && denominator == -1)
        return (sint32)0x80000000u;
    return (sint32)numerator / denominator;
}

/* Original SCUS_942.49 0x8001D390, complete MIPS and pseudocode reviewed */
AI_STATE vehicle_return_to_route(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001D390, "SCUS_942.49");
    AI_STATE transition = vehicle_check_stalled(vehicle);
    if (transition)
        return transition;
    if (vehicle->vehicle.nearest_point >= 0)
    {
        AI_STATE previous = vehicle->vehicle.saved_state;
        vehicle->vehicle.saved_state = AI_STAY;
        return previous;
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
        if (!obstructed)
        {
            if (!main_blocked)
            {
                uint32 acceleration = vehicle->vehicle.profile->acceleration;
                sint32 turn = left_blocked ? 1 : right_blocked ? -1 : 0;
                vehicle->vehicle.desired_brake = 0;
                vehicle->vehicle.desired_steering = (sint8)(turn);
                vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
                return AI_STAY;
            }
            speed = vehicle->vehicle.predicted_speed;
            radius = vehicle->vehicle.profile->avoidance_radius;
            if (speed >= radius)
            {
                uint32 target_x = (uint16)vehicle->vehicle.barrier_hit[0];
                uint32 own_x = (uint16)vehicle->vehicle.location[0];
                sint32 dx = (sint16)(target_x - own_x);
                uint32 squared_x = dx * dx;
                uint32 target_z = (uint16)vehicle->vehicle.barrier_hit[1];
                uint32 own_z = (uint16)vehicle->vehicle.location[1];
                sint32 dz = (sint16)(target_z - own_z);
                uint32 squared_z = dz * dz;
                uint32 root = sub_8005B124(squared_x + squared_z);
                sint32 divisor = vehicle->vehicle.predicted_speed;
                sint32 numerator = root << 12;
                sint32 ratio;
                if (!divisor)
                    ratio = numerator < 0 ? 1 : -1;
                else if (numerator == -2147483647 - 1 && divisor == -1)
                    ratio = numerator;
                else
                    ratio = numerator / divisor;
                if (ratio < 0)
                    ratio = 0;
                else if (ratio > 4096)
                    ratio = 4096;
                sint32 maximum = vehicle->vehicle.profile->acceleration;
                sint32 acceleration = maximum * ratio / 4096;
                vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
                vehicle->vehicle.desired_brake = 0;
                sint32 turn = ratio / 256;
                if (!left_blocked)
                {
                    if (right_blocked)
                        turn = -turn;
                    else
                    {
                const NAV_VERTEX *end = &model->vertices[main_blocked->second];
                const NAV_VERTEX *begin = &model->vertices[main_blocked->first];
                sint32 end_x = end->x;
                sint32 begin_x = begin->x;
                        sint32 velocity_x = vehicle->vehicle.forward_probe[0];
                        uint32 dot_x = velocity_x * (end_x - begin_x);
                sint32 begin_z = begin->z;
                sint32 end_z = end->z;
                        sint32 velocity_z = vehicle->vehicle.forward_probe[1];
                        uint32 dot_z = velocity_z * (end_z - begin_z);
                        if ((sint32)(dot_x + dot_z) > 0)
                            turn = -turn;
                    }
                }
                vehicle->vehicle.desired_steering = (sint8)(turn);
                return AI_STAY;
            }
        }
        if (vehicle->vehicle.predicted_speed >= 201)
        {
            vehicle->vehicle.desired_acceleration = 0;
            vehicle->vehicle.desired_brake = 15;
            vehicle->vehicle.desired_steering = 0;
            return AI_STAY;
        }
        uint32 acceleration = vehicle->vehicle.profile->braking;
        vehicle->vehicle.desired_brake = 0;
        vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
        uint32 random = match_random();
        vehicle->vehicle.desired_steering = (sint8)((random & 1) ? 16 : -16);
        vehicle_select_reverse(vehicle);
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
    if (vehicle->vehicle.reverse_timer >= 41 || blocked)
        vehicle_select_forward(vehicle);
    return AI_STAY;
}

/* Original SCUS_942.49 0x8001E2BC, complete MIPS and pseudocode reviewed */
AI_STATE vehicle_recover_motion(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001E2BC, "SCUS_942.49");
    if (vehicle->vehicle.predicted_speed >= 200)
    {
        AI_STATE previous = vehicle->vehicle.saved_state;
        vehicle->vehicle.recovery_timer = 10;
        vehicle->vehicle.saved_state = AI_STAY;
        return previous;
    }
    uint32 remaining = (uint16)vehicle->vehicle.recovery_timer - 1;
    vehicle->vehicle.recovery_timer = (sint16)(remaining);
    if ((sint16)remaining > 0)
        return AI_STAY;
    sint32 phase = vehicle->vehicle.recovery_phase;
    if ((uint32)phase < 8)
    {
        switch (phase)
        {
            case 0:
            case 2:
            case 4:
            {
                vehicle->vehicle.desired_steering = (sint8)(phase == 0 ? 0 : phase == 2 ? -16 : 16);
                vehicle_select_reverse(vehicle);
                uint32 acceleration = vehicle->vehicle.profile->braking;
                vehicle->vehicle.desired_brake = 0;
                vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
                break;
            }
            case 1:
            case 3:
            case 5:
            {
                vehicle->vehicle.desired_steering = (sint8)(phase == 1 ? 0 : -16);
                vehicle_select_forward(vehicle);
                uint32 acceleration = vehicle->vehicle.profile->acceleration;
                vehicle->vehicle.desired_brake = 0;
                vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
                break;
            }
            case 6:
                vehicle->vehicle.input.command = COMMAND_JUMP;
                break;
            case 7:
                vehicle->vehicle.turbo_time = 30;
                break;
        }
    }
    uint32 next_phase = (uint16)vehicle->vehicle.recovery_phase + 1;
    vehicle->vehicle.recovery_phase = (sint16)(next_phase);
    if ((sint16)next_phase >= 8)
        vehicle->vehicle.recovery_phase = 0;
    vehicle->vehicle.recovery_timer = 10;
    return AI_STAY;
}
