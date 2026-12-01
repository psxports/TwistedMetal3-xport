#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* canonical SCUS_942.49 0x80042BCC; complete MIPS and pseudocode reviewed */
void sub_80042BCC(uint32 frame, uint32 ordering_table, uint32 player_index)
{
    FUNCTION_MARKER(0x80042BCC, "SCUS_942.49");
    uint32 text_storage[8];
    uint32 text = draft_local_address(text_storage, sizeof(text_storage));
    MATRIX rotation;
    MATRIX scale;
    sint32 saved_x, saved_y;
    uint32 cursor;
    uint32 vehicle;
    uint32 hud;
    uint32 red, green, blue;
    uint32 weapon;
    sint32 ammunition;
    uint32 width, height;
    uint32 product, value;
    sint32 divisor;
    uint32 tag, head, linked;
    uint32 x, y;
    uint32 index;
    uint32 target;
    uint32 name;

    /* decimal words need twelve bytes; canonical weapon names need ten */
    if (r_u32(0x800D2F20))
        return;
    if (r_u32(0x800D2F18) == 3)
    {
        if (r_u32(0x800D3004 + player_index * 144) || r_s32(0x800D2E88) >= 3)
        {
            sub_80042614(frame, ordering_table, player_index);
            return;
        }
    }
    sub_800417CC(player_index, frame, ordering_table);
    vehicle = r_u32(0x800D1E28 + player_index * 108);
    if (!vehicle)
        return;
    hud = frame + player_index * 1728 + 0x21C88;
    sub_800496E0(text, 0x80089844, r_u32(vehicle + 4048));
    if (r_u32(vehicle + 3944))
    {
        red = 160;
        green = 80;
        blue = 0;
    }
    else
    {
        red = 28;
        green = 112;
        blue = 128;
    }
    height = r_u16(0x80089E02);
    sub_80049284(text, 0x8007F234, 53, height - 36, frame, ordering_table, 10, red, green, blue);
    weapon = r_u32(vehicle + 3968);
    ammunition = r_s16(vehicle + (weapon << 4) + 4120);
    if (ammunition)
    {
        if (ammunition > 0)
        {
            sub_800496E0(text, 0x80089844, (uint32)ammunition);
            width = r_u16(0x80089E00);
            height = r_u16(0x80089E02);
            sub_80049284(text, 0x8007F24C, width - 61, height - 35, frame, ordering_table, 4);
        }
        if (sub_80033CFC(vehicle))
        {
            if (sub_80039FC8() & 16)
            {
                uint32 first = r_u32(0x80088244);
                uint32 second = r_u32(0x80088248);
                sint8 last = r_s8(0x8008824C);
                text_storage[0] = first;
                text_storage[1] = second;
                ((uint8 *)text_storage)[8] = last;
            }
            else
            {
                uint16 blank = r_u16(0x80089848);
                memcpy(text_storage, &blank, sizeof(blank));
            }
        }
        else
        {
            weapon = r_u32(vehicle + 3968);
            name = r_u32(0x8007E130 + weapon * 20);
            sub_800496E0(text, 0x8008984C, name);
        }
        PushMatrix();
        ReadGeomOffset(&saved_x, &saved_y);
        width = r_u16(0x80089E00);
        height = r_u16(0x80089E02);
        SetGeomOffset(width - 35, height - 39);
        sub_8001434C(r_u32(0x80089DF8), &rotation);
        rotation.t[0] = 0;
        rotation.t[1] = 0;
        rotation.t[2] = 0;
        memcpy(&scale, psx_addr(0x8007E9EC, sizeof(scale)), sizeof(scale));
        scale.t[0] = (sint16)scale.t[0];
        scale.t[1] = (sint16)scale.t[1];
        scale.t[2] = (sint16)scale.t[2];
        CompMatrixLV(&rotation, &scale, &rotation);
        SetRotMatrix(&rotation);
        SetTransMatrix(&rotation);
        cursor = hud + 128;
        weapon = r_u32(vehicle + 3968);
        index = r_u32(0x8007E13C + weapon * 20);
        name = r_u32(0x80089CF8);
        width = r_u32(name + 144);
        height = r_u32(name + 148);
        sub_80041FA4(name + (index << 3), width, height, ordering_table, &cursor, hud + 1280);
        SetGeomOffset(saved_x, saved_y);
        PopMatrix();
    }
    else
    {
        uint32 first = r_u32(0x80089850);
        sint16 last = r_s16(0x80089854);
        text_storage[0] = first;
        memcpy((uint8 *)text_storage + 4, &last, sizeof(last));
    }
    width = r_u16(0x80089E00);
    height = r_u16(0x80089E02);
    sub_80049284(text, 0x8007F24C, width - 39, height - 22, frame, ordering_table, 4);
    tag = r_u32(hud + 1280);
    head = r_u32(ordering_table);
    w_u32(hud + 1280, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_table);
    linked = (head & 0xFF000000) | ((hud + 1280) & 0xFFFFFF);
    w_u32(ordering_table, linked);
    tag = r_u32(hud + 1300);
    w_u32(hud + 1300, (tag & 0xFF000000) | (linked & 0xFFFFFF));
    head = r_u32(ordering_table);
    w_u32(ordering_table, (head & 0xFF000000) | ((hud + 1300) & 0xFFFFFF));
    product = r_u32(vehicle + 4084);
    divisor = r_s32(vehicle + 4088);
    product *= 25;
    if (divisor)
        value = (sint64)(sint32)product / divisor;
    else
        value = (sint32)product < 0 ? 1 : 0xFFFFFFFF;
    width = r_u16(0x80089E00);
    height = r_u16(0x80089E02);
    x = width + 0xFFEF;
    y = height - 28 - value;
    w_u16(hud + 1318, y);
    w_u16(hud + 1326, y);
    y += value;
    tag = r_u32(hud + 1308);
    width += 0xFFF3;
    w_u16(hud + 1316, x);
    w_u16(hud + 1324, width);
    w_u16(hud + 1332, x);
    w_u16(hud + 1340, width);
    w_u16(hud + 1334, y);
    w_u16(hud + 1342, y);
    head = r_u32(ordering_table);
    w_u32(hud + 1308, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_table);
    w_u32(ordering_table, (head & 0xFF000000) | ((hud + 1308) & 0xFFFFFF));
    if (r_s8(vehicle + 3328) == 1)
    {
        product = r_u32(vehicle + 4076) * 99;
        divisor = r_s32(vehicle + 4080);
        if (divisor)
            value = (sint64)(sint32)product / divisor;
        else
            value = (sint32)product < 0 ? 1 : 0xFFFFFFFF;
        sub_800496E0(text, 0x80089844, value);
        height = r_u16(0x80089E02);
        sub_80049284(text, 0x8007F24C, 72, height - 22, frame, ordering_table, 4);
    }
    tag = r_u32(hud + 1344);
    head = r_u32(ordering_table);
    w_u32(hud + 1344, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_table);
    linked = (head & 0xFF000000) | ((hud + 1344) & 0xFFFFFF);
    w_u32(ordering_table, linked);
    tag = r_u32(hud + 1364);
    w_u32(hud + 1364, (tag & 0xFF000000) | (linked & 0xFFFFFF));
    head = r_u32(ordering_table);
    w_u32(ordering_table, (head & 0xFF000000) | ((hud + 1364) & 0xFFFFFF));
    product = r_u32(vehicle + 4092) * 48;
    divisor = r_s32(vehicle + 4096);
    if (divisor)
        value = (sint64)(sint32)product / divisor;
    else
        value = (sint32)product < 0 ? 1 : 0xFFFFFFFF;
    w_u16(hud + 1380, 13);
    w_u16(hud + 1396, 13);
    height = r_u16(0x80089E02);
    w_u16(hud + 1382, height + 0xFFEB);
    w_u16(hud + 1390, height + 0xFFEB);
    height += 0xFFF1;
    w_u16(hud + 1398, height);
    w_u16(hud + 1406, height);
    tag = r_u32(hud + 1372);
    w_u16(hud + 1388, value + 13);
    w_u16(hud + 1404, value + 13);
    head = r_u32(ordering_table);
    w_u32(hud + 1372, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_table);
    w_u32(ordering_table, (head & 0xFF000000) | ((hud + 1372) & 0xFFFFFF));
    index = 0;
    if (r_s32(0x800D300C + player_index * 144) > 0)
    {
        do
        {
            uint32 packet = hud + 1408 + index * 16;
            uint8 flags = r_u8(packet + 7);
            ++index;
            w_u8(packet + 4, 192);
            w_u8(packet + 5, 192);
            w_u8(packet + 6, 0);
            w_u8(packet + 7, flags & 0xFD);
            tag = r_u32(packet);
            head = r_u32(ordering_table);
            w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(ordering_table);
            w_u32(ordering_table, (head & 0xFF000000) | (packet & 0xFFFFFF));
        } while ((sint32)index < r_s32(0x800D300C + player_index * 144));
    }
    while ((sint32)index < 2)
    {
        uint32 packet = hud + 1408 + index * 16;
        uint8 flags;
        ++index;
        flags = r_u8(packet + 7);
        w_u8(packet + 4, 0);
        w_u8(packet + 5, 0);
        w_u8(packet + 6, 0);
        w_u8(packet + 7, flags | 2);
        tag = r_u32(packet);
        head = r_u32(ordering_table);
        w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_table);
        w_u32(ordering_table, (head & 0xFF000000) | (packet & 0xFFFFFF));
    }
    target = r_u32(vehicle + 3684);
    if (!sub_800470DC(target))
        target = 0;
    sub_80042250(vehicle, target, hud, ordering_table);
    if (target)
        name = r_u32(0x8007FE8C + r_u32(target + 3928) * 4);
    else
        name = 0x80088250;
    sub_80049284(name, 0x8007F24C, 54, 16, frame, ordering_table, 20, 1, 1);
    value = sub_800468F4(player_index);
    sub_800496E0(text, 0x80089844, value);
    sub_80049284(text, 0x8007F24C, 66, 39, frame, ordering_table, 4);
    tag = r_u32(hud + 1440);
    head = r_u32(ordering_table);
    w_u32(hud + 1440, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_table);
    linked = (head & 0xFF000000) | ((hud + 1440) & 0xFFFFFF);
    w_u32(ordering_table, linked);
    tag = r_u32(hud + 1460);
    w_u32(hud + 1460, (tag & 0xFF000000) | (linked & 0xFFFFFF));
    head = r_u32(ordering_table);
    w_u32(ordering_table, (head & 0xFF000000) | ((hud + 1460) & 0xFFFFFF));
    if (!target)
        return;
    product = r_u32(target + 4092);
    divisor = r_s32(target + 4096);
    product *= 77;
    if (divisor)
        value = (sint64)(sint32)product / divisor;
    else
        value = (sint32)product < 0 ? 1 : 0xFFFFFFFF;
    w_u16(hud + 1620, 14);
    w_u16(hud + 1636, 14);
    tag = r_u32(hud + 1612);
    w_u16(hud + 1622, 15);
    w_u16(hud + 1630, 15);
    w_u16(hud + 1638, 22);
    w_u16(hud + 1646, 22);
    w_u16(hud + 1628, value + 14);
    w_u16(hud + 1644, value + 14);
    head = r_u32(ordering_table);
    w_u32(hud + 1612, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(ordering_table);
    w_u32(ordering_table, (head & 0xFF000000) | ((hud + 1612) & 0xFFFFFF));
}
