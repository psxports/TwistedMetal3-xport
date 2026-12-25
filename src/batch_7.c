#include "batch.h"

/* canonical SCUS_942.49 0x80054720..0x800547A0; four menu packet links */
uint32 menu_draw_screen_adjustment(void)
{
    FUNCTION_MARKER(0x80054720, "SCUS_942.49");
    FRAME_PACKETS *draw = frame_render.draw;
    for (uint32 index = 0; index < 4; ++index)
    {
        AddPrim(&draw->layers[1], &draw->menu.guides[index]);
    }
    return 0;
}
