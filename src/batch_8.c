#include "batch.h"

uint32 sub_80053EF4(void)
{
    FUNCTION_MARKER(0x80053EF4, "SCUS_942.49");
    uint32 menu = r_u32(0x80089BE4);
    w_u32(0x80089BEC, 0);
    w_u32(0x80089BF0, 0);
    if (!r_u8(menu + 20))
        return 0;

    uint32 entry = 0x8008012C;
    uint32 index = 0;
    uint32 count;
    do
    {
        uint32 child = r_u32(entry + 28);
        if (child && child != 0x800D36E0)
            w_u32(child + 12, 0x8008012C);
        count = r_u8(menu + 20);
        ++index;
        entry += 28;
    }
    while (index < count);
    return 0;
}

uint32 sub_800545A0(void)
{
    FUNCTION_MARKER(0x800545A0, "SCUS_942.49");
    uint32 controller = r_u32(0x80089BEC);
    uint32 released = r_u16(0x800D1D0A + controller * 24);
    if (!(released & 0x40))
        return 0;

    uint32 mode = r_u32(0x800D2EF0);
    w_u32(0x800D2920, mode);
    uint32 x = r_u32(0x800D2910);
    uint32 y = r_u32(0x800D2914);
    uint32 sound = r_u32(0x800D2918);
    uint32 music = r_u32(0x800D291C);
    w_u32(0x800D2EE0, x);
    w_u32(0x800D2EE4, y);
    w_u32(0x800D2EE8, sound);
    w_u32(0x800D2EEC, music);
    mode = r_u32(0x800D2920);
    uint32 repeat = r_u32(0x800D2924);
    uint32 extra = r_u32(0x800D2928);
    w_u32(0x800D2EF0, mode);
    w_u32(0x800D2EF4, repeat);
    w_u32(0x800D2EF8, extra);
    return 0x800D2E88;
}
