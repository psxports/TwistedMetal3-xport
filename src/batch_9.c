#include "batch.h"

/* canonical SCUS_942.49 public prefixes; reviewed shared bodies reused */
void sub_8004F4E4(void)
{
    FUNCTION_MARKER(0x8004F4E4, "SCUS_942.49");
    sub_8004F4E8(r_u32(0x80089C18));
}

void sub_80051320(void)
{
    FUNCTION_MARKER(0x80051320, "SCUS_942.49");
    uint32 menu = r_u32(0x80089BE4);
    sint32 entered = r_s32(0x80089C78);
    sub_80051328(entered, menu);
}

uint32 sub_80053F60(void)
{
    FUNCTION_MARKER(0x80053F60, "SCUS_942.49");
    return sub_80053F68(0x800D0000, r_u32(0x800D28B8));
}

uint32 sub_80054624(void)
{
    FUNCTION_MARKER(0x80054624, "SCUS_942.49");
    return sub_8005462C(r_u16(0x800D1D00));
}
