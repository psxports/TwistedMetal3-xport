#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Unverified listing-derived control flow */
uint32 skid_set_start(GAME_OBJECT *object, const VECTOR *position, const SVECTOR *axis, uint32 width)
{
    FUNCTION_MARKER(0x80038444, "SCUS_942.49");
    return skid_set_edge(&object->skid.vertices[0], &object->skid.vertices[1], position, axis, width);
}
