#include "game_draft_signatures.h"

/* Continued unverified drafts without guest register or stack bookkeeping */

uint32 sub_80044018(void)
{
    FUNCTION_MARKER(0x80044018u, "SCUS_942.49");
    const uint32 base = 0x800d2e88u;
    w_u32(base, 1u);
    w_u32(base + 4u, 0u);
    w_u32(base + 12u, 1u);
    for (uint32 i = 0; i < 8u; ++i)
        w_u32(base + 0x34u - 4u * i, 0u);
    w_u32(base + 0x94u, 4u);
    w_u32(base + 0x60u, 8u);
    w_u32(base + 0x14u, 0u);
    w_u32(base + 0x88u, 1u);
    w_u32(base + 0x8cu, 0u);
    w_u32(base + 0xa0u, 0u);
    w_u32(base + 0x90u, 0u);
    w_u32(base + 0x58u, 0u);
    w_u32(base + 0x5cu, 0u);
    w_u32(base + 0x64u, 9u);
    w_u32(base + 0x68u, 1u);
    w_u32(base + 0x6cu, 0u);
    w_u32(base + 0x70u, 0u);
    for (uint32 i = 0; i < 4u; ++i)
        w_u32(base + 0x80u - 4u * i, 0u);
    w_u32(base + 0x84u, 0x45u);
    w_u32(base + 0xfcu, 1u);
    w_u32(base + 0x100u, 1u);
    w_u32(base + 0xacu, 1u);
    w_u32(base + 0xc4u, 1u);
    w_u32(base + 0xa4u, 0u);
    w_u32(base + 0xd8u, 0u);
    w_u32(base + 0xdcu, 0u);
    w_u32(base + 0xe0u, 0u);
    w_u32(base + 0xf8u, 0u);
    w_u32(base + 0xe4u, 0u);
    w_u32(base + 0xb0u, 0u);
    w_u32(base + 0xb4u, 0u);
    w_u32(base + 0xc8u, 0u);
    w_u32(base + 0xccu, 0u);
    w_u32(base + 0xd0u, 0u);
    w_u32(base + 0xd4u, 0xffffffffu);
    w_u32(base + 0xb8u, 0u);
    for (uint32 player = 0; player < 8u; ++player)
    {
        uint32 record = base + player * 0x90u;
        w_u32(record + 0x184u, 2u);
        w_u32(record + 0x178u, 1u);
        w_u32(record + 0x17cu, 0u);
        w_u32(record + 0x180u, 3u);
        sub_80043E2C(base, player, 0u);
        sub_80043E2C(base, player, 1u);
        sub_80043E2C(base, player, 2u);
    }
    /* Missing or invalid storage leaves the initialized defaults intact */
    load_settings();
    for (uint32 offset = 0; offset < 0x5d0u; offset += 16u)
    {
        uint32 t0 = r_u32(base + offset);
        uint32 t1 = r_u32(base + offset + 4u);
        uint32 t2 = r_u32(base + offset + 8u);
        uint32 t3 = r_u32(base + offset + 12u);
        w_u32(0x800d28b8u + offset, t0);
        w_u32(0x800d28b8u + offset + 4u, t1);
        w_u32(0x800d28b8u + offset + 8u, t2);
        w_u32(0x800d28b8u + offset + 12u, t3);
    }
    return base + 0x5d0u;
}

uint32 sub_80043E2C(uint32 base, uint32 player, uint32 preset)
{
    FUNCTION_MARKER(0x80043E2C, "SCUS_942.49");
    uint32 address = base + player * 144 + 0x104 + preset * 38;
    uint32 color;
    if (preset == 1)
    {
        w_u16(address + 2, 0x8000);
        w_u16(address + 4, 0x2000);
        w_u16(address + 8, 0x4000);
        w_u16(address + 14, 32);
        w_u16(address + 18, 8);
        w_u16(address + 20, 4);
        w_u16(address + 22, 0x1000);
        w_u16(address, 0);
        w_u16(address + 6, 0);
        w_u16(address + 10, 0);
        w_u16(address + 24, 0);
        w_u16(address + 12, 16);
        w_u16(address + 16, 0);
        color = 16;
    }
    else if (preset == 0)
    {
        w_u16(address + 2, 0x8000);
        w_u16(address + 4, 0x2000);
        w_u16(address + 8, 64);
        w_u16(address + 10, 0x1080);
        w_u16(address + 24, 32);
        w_u16(address + 12, 0x4000);
        w_u16(address + 14, 8);
        w_u16(address + 16, 4);
        w_u16(address + 20, 1);
        w_u16(address + 18, 2);
        w_u8(address + 26, 0x80);
        w_u8(address + 28, 0x74);
        w_u16(address, 0);
        w_u16(address + 6, 0);
        w_u16(address + 22, 16);
        w_u8(address + 27, 16);
        w_u8(address + 29, 0);
        w_u8(address + 30, 0);
        w_u8(address + 31, 0xff);
        w_u8(address + 32, 0);
        w_u8(address + 33, 0);
        w_u8(address + 34, 0xff);
        w_u8(address + 35, 0);
        w_u8(address + 36, 0);
        w_u8(address + 37, 0xff);
        return 0xff;
    }
    else if (preset == 2)
    {
        w_u16(address + 2, 0x8000);
        w_u16(address + 4, 0x2000);
        w_u16(address + 8, 64);
        w_u16(address + 10, 0x1080);
        w_u16(address + 12, 0x4200);
        w_u16(address + 14, 8);
        w_u16(address + 16, 4);
        w_u16(address + 20, 1);
        w_u16(address + 22, 0x410);
        w_u16(address, 0);
        w_u16(address + 6, 0);
        w_u16(address + 24, 32);
        w_u16(address + 18, 2);
        color = 32;
    }
    else
    {
        return 0x8000;
    }
    w_u8(address + 26, 0x80);
    w_u8(address + 27, color);
    w_u8(address + 28, 0x74);
    w_u8(address + 29, 0x80);
    w_u8(address + 30, color);
    w_u8(address + 31, 0x74);
    w_u8(address + 32, 0x80);
    w_u8(address + 33, color);
    w_u8(address + 34, 0x74);
    w_u8(address + 35, 0x80);
    w_u8(address + 36, color);
    w_u8(address + 37, 0x74);
    return 0x74;
}

uint32 sub_8003E778(void)
{
    FUNCTION_MARKER(0x8003E778, "SCUS_942.49");
    uint32 i;
    for (i = 0; i < 8; ++i)
    {
        uint32 record = 0x800D1C20 + i * 28;
        w_u8(record, 0);
        w_u8(record + 1, 0);
        w_u8(record + 2, 0);
        w_u8(record + 3, 1);
        w_u32(record + 4, 0xFFFFFFFF);
        w_u32(record + 8, 0xFFFFFFFF);
        w_u32(record + 12, 0xFFFFFFFF);
        w_u32(record + 16, 0xFFFFFFFF);
        w_u16(record + 24, 0);
        w_u32(record + 20, 0);
        w_u16(record + 26, 255);
    }
    return 0;
}

uint32 sub_8003E660(void)
{
    FUNCTION_MARKER(0x8003E660, "SCUS_942.49");
    /* Multitap is omitted by user instruction; retain ordinary controller input */
    PadInitDirect((uint8 *)psx_addr(0x800D1BD8, 34), (uint8 *)psx_addr(0x800D1BFA, 34));
    PadStartCom();
    return sub_8003E6D8();
}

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
