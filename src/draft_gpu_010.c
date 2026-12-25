#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Original SCUS_942.49 0x8001BD70, complete MIPS and pseudocode reviewed */
uint32 vehicle_route_to_point(GAME_OBJECT *vehicle, uint32 target)
{
    FUNCTION_MARKER(0x8001BD70, "SCUS_942.49");
    sint32 start = vehicle->vehicle.nearest_point;
    if (start < 0)
        return 0;
    sint32 target_id = (sint16)target;
    if (target_id < 0)
        return 0;
    uint32 count = world_find_target_path(vehicle->vehicle.route, (sint16)start, (sint16)target_id);
    vehicle->vehicle.route_count = (uint8)(count);
    count &= 255;
    if (!count)
        return 0;
    if (count >= 2)
    {
        uint32 index = vehicle->vehicle.route[1];
        const NAV_POINT *nodes = terrain.navigation.points;
        uint32 node_x = (uint16)nodes[index].x;
        uint32 own_x = (uint16)vehicle->vehicle.location[0];
        sint32 dx = (sint16)(node_x - own_x);
        uint32 squared_x = dx * dx;
        index = vehicle->vehicle.route[1];
        uint32 node_z = (uint16)nodes[index].z;
        uint32 own_z = (uint16)vehicle->vehicle.location[1];
        sint32 dz = (sint16)(node_z - own_z);
        uint32 squared_z = dz * dz;
        sint32 distance = sub_8005B124(squared_x + squared_z);
        sint16 direction_x;
        sint16 direction_z;
        if (distance)
        {
            sint32 normalized_x = dx * 4096 / distance;
            sint32 normalized_z = dz * 4096 / distance;
            direction_x = normalized_x;
            direction_z = normalized_z;
        }
        else
        {
            direction_x = 0;
            direction_z = 0;
        }
        sint16 delta[2];
        delta[0] = dx;
        delta[1] = dz;
        if (distance >= 8193)
        {
            delta[0] = direction_x * 2;
            delta[1] = direction_z * 2;
        }
        const NAV_LAYER *model = vehicle->vehicle.layer;
        const NAV_REGION *node = vehicle->vehicle.region;
        const NAV_BARRIER *blocked = world_trace_barriers(model, node, vehicle->vehicle.location, delta, NULL);
        vehicle->vehicle.route_index = (uint8)(blocked ? 0 : 1);
    }
    else
        vehicle->vehicle.route_index = 0;
    uint32 selected = vehicle->vehicle.route_index;
    uint32 next_node = vehicle->vehicle.route[selected];
    vehicle->vehicle.next_point = (sint16)(next_node);
    vehicle_plan_route_speed(vehicle);
    return 1;
}
