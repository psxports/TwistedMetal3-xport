#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Unverified listing-derived control flow */
uint32 menu_draw_option(uint32 y, const MENU_DETAIL *callback, uint32 count, const char *const *strings, uint32 selected, uint32 box_flags, uint32 text_flags)
{
    FUNCTION_MARKER(0x8004E9B8, "SCUS_942.49");
    if (menu_is_selected_detail(callback))
    {
        if (box_flags & 2)
            y += small_font.height >> 1;
        else
            y -= 2;
        return menu_draw_choices(&frame_render.draw->layers[0], &small_font, y, count, strings, selected, box_flags);
    }
    if ((sint32)selected < 0)
        return box_flags & 2;
    const char *text = strings[selected];
    if (text_flags & 1)
        return hud_draw_text(text, &small_font, 300, y, &frame_render.draw->layers[1], 11, 63, 63, 63);
    return hud_draw_text(text, &small_font, 300, y, &frame_render.draw->layers[1], 24, 1, 1);
}
