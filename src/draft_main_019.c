#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Unverified listing-derived control flow */
uint32 sub_8004B5DC(uint32 vehicle, uint32 effect)
{
    FUNCTION_MARKER(0x8004B5DC, "SCUS_942.49");
    if (r_u32(effect) == vehicle)
        return 0;
    sub_8004B500(vehicle, 0);
    vehicle_apply_damage(vehicle, 0, r_u16(effect + 18), 0, 0);
    return 1;
}
