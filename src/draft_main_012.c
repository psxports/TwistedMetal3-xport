#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* canonical SCUS_942.49 0x80045CF4; complete MIPS and pseudocode reviewed */
uint32 sub_80045CF4(uint32 context)
{
    FUNCTION_MARKER(0x80045CF4, "SCUS_942.49");
    uint32 text_storage[16];
    uint32 lines[4];
    uint16 buttons[16];
    char label[40];
    uint32 text = draft_local_address(text_storage, sizeof(text_storage));
    uint32 list = draft_local_address(lines, sizeof(lines));
    /* five button glyphs fit the label; the longest battle title uses nineteen bytes */
    if (r_u32(0x800D2F54))
    {
        lines[0] = 0x80088270;
        lines[1] = text;
        uint32 total = r_u32(0x800D2E98);
        uint32 type = r_u32(0x800D2EA0 + total * 4);
        uint32 name = r_u32(0x8007FE8C + type * 4);
        sub_800496E0(text, 0x8008827C, name);
        return sub_80045CD0(context, 0x8007F11C, list, 2);
    }
    if (r_u32(0x800D2F40))
    {
        uint32 first = r_u32(0x80088288);
        uint32 second = r_u32(0x8008828C);
        uint32 third = r_u32(0x80088290);
        text_storage[0] = first;
        text_storage[1] = second;
        text_storage[2] = third;
        first = r_u32(0x80088294);
        second = r_u32(0x80088298);
        sint16 ending = r_s16(0x8008829C);
        text_storage[3] = first;
        text_storage[4] = second;
        memcpy((uint8 *)text_storage + 20, &ending, sizeof(ending));
        ((uint8 *)text_storage)[22] = r_s8(0x8008829E);
        uint32 players = r_u32(0x800D2E90);
        uint32 others = r_u32(0x800D2F38);
        lines[0] = text;
        if (players + others == 1)
        {
            if (r_u32(0x800D2F10))
                return sub_80045CD0(context, 0x8007F11C, list, 1);
            lines[1] = 0x800882E4;
            lines[2] = 0x800882CC;
            return sub_80045CD0(context, 0x8007F11C, list, 3);
        }
        lines[1] = 0x800882A0;
        if (r_u32(0x800D2F10))
        {
            lines[2] = 0x800882CC;
            return sub_80045CD0(context, 0x8007F11C, list, 3);
        }
        lines[2] = 0x800882B4;
        lines[3] = 0x800882CC;
        return sub_80045CD0(context, 0x8007F11C, list, 4);
    }
    if (r_u32(0x800D2F44))
    {
        memset(lines, 0, 8);
        uint32 stage = r_u32(0x800D2E9C) + 1;
        lines[0] = 0x80088300;
        if (stage == 7)
            lines[1] = 0x8008830C;
        else
            lines[1] = r_u32(0x8007FE6C + stage * 4);
        sub_80045CD0(context, 0x8007F11C, list, 2);
        uint32 players = r_u32(0x800D2E90);
        uint32 others = r_u32(0x800D2F38);
        if ((sint32)(players + others) >= 2)
            return 0;
        uint32 difficulty = r_u32(0x800D2F10);
        stage = r_u32(0x800D2E9C);
        uint32 type = r_u32(0x800D2EA0);
        sub_800512BC(difficulty, stage + 1, type, buttons);
        uint32 button = buttons[0];
        label[0] = 0;
        if (button)
        {
            uint32 index = 0;
            do
            {
                button = buttons[index];
                uint32 mode = r_u8(0x800D1D0D);
                uint32 name = sub_8004F78C(button, mode);
                if (name)
                    sub_800566D4(draft_local_address(label, sizeof(label)), name);
                ++index;
            } while (buttons[index]);
        }
        return sub_80049284(draft_local_address(label, sizeof(label)), 0x8007F264, 160, 180, context, context + 88, 4);
    }
    uint32 regeneration = r_u32(0x800D2F48);
    if (!regeneration)
        return regeneration;
    lines[0] = 0x80088320;
    lines[1] = 0x80088330;
    return sub_80045CD0(context, 0x8007F11C, list, 2);
}

uint32 sub_80045CD0(uint32 context, uint32 font, uint32 lines, sint32 count)
{
    FUNCTION_MARKER(0x80045CD0, "SCUS_942.49");
    return sub_80045B84(context, font, lines, count, 120);
}
