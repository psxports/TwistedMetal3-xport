#include "game_draft_signatures.h"

/* Continued unverified drafts without guest register or stack bookkeeping */

uint32 sub_80060794(uint32 value)
{
    FUNCTION_MARKER(0x80060794u, "SCUS_942.49");
    uint32 previous = r_u32(0x80087bb8u);
    w_u32(0x80087bb8u, value);
    return previous;
}

uint32 sub_80056EC4(void)
{
    FUNCTION_MARKER(0x80056EC4u, "SCUS_942.49");
    /* User-authorized unimplemented BIOS boundary */
    abort();
}
