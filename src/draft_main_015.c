#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Unverified listing-derived control flow */
uint32 sub_8004E9B8(uint32 frame, uint32 y, uint32 callback, uint32 count, uint32 strings, uint32 selected, uint32 box_flags, uint32 text_flags)
{
    FUNCTION_MARKER(0x8004E9B8, "SCUS_942.49");
    if (sub_8004E478(callback))
    {
        if (box_flags & 2)
            y += r_u8(0x8007F010) >> 1;
        else
            y -= 2;
        return sub_8004E4B8(frame, frame + 0x20BC4, 0x8007F004, y, count, strings, selected, box_flags);
    }
    if ((sint32)selected < 0)
        return box_flags & 2;
    uint32 text = r_u32(strings + 4 * selected);
    if (text_flags & 1)
        return sub_80049284(text, 0x8007F004, 300, y, frame, frame + 0x20BC8, 11, 63, 63, 63);
    return sub_80049284(text, 0x8007F004, 300, y, frame, frame + 0x20BC8, 24, 1, 1);
}
