#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Original SCUS_942.49 0x80030EF4, complete MIPS and Ghidra pseudocode reviewed */
uint32 sub_80030EF4(uint32 object, uint32 mode)
{
    FUNCTION_MARKER(0x80030EF4, "SCUS_942.49");
    return sub_800276AC(object + 8, 0, 256, mode, 0, 0xFFFFFFFF);
}
