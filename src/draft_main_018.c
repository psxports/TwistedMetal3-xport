#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Unverified listing-derived control flow */
uint32 sub_80027B00(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end)
{
    FUNCTION_MARKER(0x80027B00u, "SCUS_942.49");
    uint32 animation = r_u32(object + 28u);
    uint32 frame = r_u8(object + 27u);
    sint32 frame_count = r_s16(animation);
    if ((sint32)frame >= frame_count)
        return 0u;
    uint32 texture = r_u32(animation + 4u * frame + 8u);
    sint32 width = r_s16(object + 20u);
    sint32 height = r_s16(object + 22u);
    uint32 color = r_u32(object + 24u);
    return sub_8002A190(object + 8u, width, height, color, texture, ordering_table, cursor, 1u, end);
}
