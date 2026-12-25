#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Record a vehicle hit by the target's forward lunge */
uint32 sub_800222C4(GAME_OBJECT *vehicle, GAME_OBJECT *target)
{
    FUNCTION_MARKER(0x800222C4, "SCUS_942.49");
    if (r_s32(target + 4384) <= 0)
        return 0;
    sint16 direction_x = r_s16(target + 1540);
    sint16 direction_y = r_s16(target + 1546);
    sint16 direction_z = r_s16(target + 1552);
    if (r_u32(target + 4388) == 1)
    {
        direction_x = -direction_x;
        direction_y = -direction_y;
        direction_z = -direction_z;
    }
    uint32 target_x = r_u32(target + 1556);
    uint32 target_y = r_u32(target + 1560);
    uint32 old_target_x = r_u32(target + 1568);
    uint32 target_z = r_u32(target + 1564);
    uint32 old_target_y = r_u32(target + 1572);
    uint32 old_target_z = r_u32(target + 1576);
    sint16 motion_x = target_x - old_target_x;
    sint16 motion_y = target_y - old_target_y;
    sint16 motion_z = target_z - old_target_z;
    uint32 forward = (uint32)(direction_x * motion_x) + direction_y * motion_y;
    forward += direction_z * motion_z;
    if ((sint32)forward <= 0)
        return 0;
    uint32 vehicle_x = r_u32(vehicle + 1556);
    uint32 vehicle_y = r_u32(vehicle + 1560);
    uint32 old_vehicle_x = r_u32(vehicle + 1568);
    uint32 vehicle_z = r_u32(vehicle + 1564);
    uint32 old_vehicle_y = r_u32(vehicle + 1572);
    uint32 old_vehicle_z = r_u32(vehicle + 1576);
    sint16 vehicle_motion_x = vehicle_x - old_vehicle_x;
    sint16 vehicle_motion_y = vehicle_y - old_vehicle_y;
    sint16 vehicle_motion_z = vehicle_z - old_vehicle_z;
    sint16 relative_x = motion_x - vehicle_motion_x;
    sint16 relative_y = motion_y - vehicle_motion_y;
    sint16 relative_z = motion_z - vehicle_motion_z;
    uint32 closing = (uint32)(direction_x * relative_x) + direction_y * relative_y;
    closing += direction_z * relative_z;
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
        uint32 kind = target->vehicle.type;
        const char *name = vehicle_names[kind];
        vehicle_apply_damage(vehicle, target, 600, 0, "KILLED BY %s'S LUNGE", name);
    }
    return 0;
}
