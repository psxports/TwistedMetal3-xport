#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Unverified listing-derived control flow */
uint32 sub_8004B638(uint32 vehicle, uint32 effect)
{
    FUNCTION_MARKER(0x8004B638, "SCUS_942.49");
    if (r_u32(effect) == vehicle)
        return 0;
    uint32 charge = r_u32(effect + 60);
    uint32 attacker = r_u32(effect);
    sint32 magnitude = (sint32)(charge + 2048) >> 12;
    sint16 direction[3];
    uint32 force[3];

    vehicle_apply_damage(vehicle, attacker, magnitude, 0, 0);
    direction[0] = r_s16(effect + 8);
    direction[1] = r_s16(effect + 14);
    direction[2] = r_s16(effect + 20);

    sub_80013F78(force, (uint32)magnitude << 3, direction);
    sub_80033D4C(vehicle, force);
    return 1;
}
