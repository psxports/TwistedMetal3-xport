#include "game_draft_support.h"
#include "game_draft_signatures.h"

/* Original SCUS_942.49 0x8001CA04, complete MIPS and pseudocode reviewed */
uint32 sub_8001CA04(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001CA04, "SCUS_942.49");
    uint32 transition = sub_8001AE7C(vehicle);
    if (transition)
        return transition;
    transition = sub_8001AE3C(vehicle);
    if (transition)
        return transition;
    transition = sub_8001AF24(vehicle);
    if (transition)
        return transition;
    sint32 state = r_s8(vehicle + 3329);
    if (state == 1 || state == 3)
    {
        uint32 target = r_u32(vehicle + 3684);
        if (!target)
            return sub_8001C23C(vehicle) ? 0x8001CA04 : 0;
        if (r_u32(vehicle + 3688))
            return 0x8001D888;
        if (state == 3)
            sub_8001C2E0(vehicle);
    }
    else if (state == 4)
    {
        uint32 record = r_u32(vehicle + 3692);
        while (record)
        {
            uint32 resource = r_u32(vehicle + 4040);
            sint32 distance = r_s16(record + 4);
            sint32 threshold = r_s16(resource + 104);
            if (threshold < distance)
            {
                uint32 target = r_u32(record);
                sint32 kind = r_s8(target + 3328);
                if (kind == 0 || kind == 1)
                {
                    if (r_s8(vehicle + 3328) == 2)
                    {
                        uint32 users = r_u8(target + 3700);
                        uint32 available;
                        if (kind == 1)
                            available = users < r_u8(target + 3701);
                        else
                            available = !users;
                        if (available)
                        {
                            sub_8001A8C4(vehicle, target, record);
                            w_u8(vehicle + 3329, 3);
                            return 0x8001D888;
                        }
                    }
                }
                else if (kind == 2)
                {
                    sint32 own_kind = r_s8(vehicle + 3328);
                    if (!r_u8(target + 3700))
                    {
                        if (own_kind != 2)
                        {
                            uint32 head = r_u32(vehicle + 3692);
                            uint32 first_target = r_u32(head);
                            sub_8001A8C4(vehicle, first_target, head);
                            target = r_u32(record);
                        }
                        sub_8001A8C4(vehicle, target, record);
                        w_u8(vehicle + 3329, 1);
                        return 0x8001D888;
                    }
                }
            }
            record = r_u32(record + 12);
        }
    }
    sint32 node_id = r_s16(vehicle + 3390);
    uint32 nodes = r_u32(0x80089F00);
    uint32 node_x = r_u16(nodes + 28 * node_id);
    uint32 own_x = r_u16(vehicle + 3348);
    w_u16(vehicle + 3376, node_x - own_x);
    sint32 dx = r_s16(vehicle + 3376);
    uint32 squared_x = dx * dx;
    node_id = r_s16(vehicle + 3390);
    nodes = r_u32(0x80089F00);
    uint32 node_z = r_u16(nodes + 28 * node_id + 2);
    uint32 own_z = r_u16(vehicle + 3350);
    uint32 delta_z = node_z - own_z;
    sint32 dz = (sint16)delta_z;
    uint32 squared_z = dz * dz;
    w_u16(vehicle + 3378, delta_z);
    sint32 length = sub_8005B124(squared_x + squared_z);
    sint16 direction_x;
    sint16 direction_z;
    if (length)
    {
        dx = r_s16(vehicle + 3376);
        direction_x = dx * 4096 / length;
        dz = r_s16(vehicle + 3378);
        direction_z = dz * 4096 / length;
    }
    else
    {
        direction_x = 0;
        direction_z = 0;
    }
    sint32 capped_distance = length;
    if (length >= 8193)
    {
        w_u16(vehicle + 3376, direction_x * 2);
        w_u16(vehicle + 3378, direction_z * 2);
        capped_distance = 8192;
    }
    uint32 model = r_u32(vehicle + 3396);
    uint32 node = r_u32(vehicle + 3400);
    if (sub_800163A0(model, node, vehicle + 3348, (const sint16 *)psx_addr(vehicle + 3376, 4), 0))
    {
        uint32 last_index = r_u8(vehicle + 3394) - 1;
        sint32 last_node = r_s16(vehicle + 3716 + 2 * last_index);
        return sub_8001BD70(vehicle, last_node) ? 0x8001CA04 : 0;
    }
    node_id = r_s16(vehicle + 3390);
    nodes = r_u32(0x80089F00);
    uint32 target_node = nodes + 28 * node_id;
    sint32 node_radius = r_u16(target_node + 12);
    if (node_radius >= capped_distance)
    {
        uint32 selected = r_u8(vehicle + 3395);
        uint32 count = r_u8(vehicle + 3394);
        uint32 next = selected + 1;
        if (next >= count)
        {
            sub_8001C23C(vehicle);
            return 0;
        }
        uint32 kind = r_u8(target_node + 9);
        uint32 advance = 1;
        if (kind == 1)
        {
            uint32 next_node = r_u16(vehicle + 3716 + 2 * next);
            advance = r_u8(nodes + 28 * next_node + 9) != 1;
        }
        if (advance)
        {
            w_u8(vehicle + 3395, next);
            uint32 next_node = r_u16(vehicle + 3716 + 2 * next);
            w_u16(vehicle + 3390, next_node);
            sub_8001C354(vehicle);
            return 0;
        }
    }
    sint32 forward_x = r_s16(vehicle + 1540);
    sint32 forward_z = r_s16(vehicle + 1552);
    uint32 cross_x = direction_x * forward_z;
    uint32 cross_z = direction_z * forward_x;
    sint32 cross = (sint32)(cross_x - cross_z) / 4096;
    if (cross < -4096)
        cross = -4096;
    else if (cross > 4096)
        cross = 4096;
    sint32 steering;
    if (cross < 0)
        steering = -r_s16(0x8007BCF4 - 2 * cross);
    else
        steering = r_s16(0x8007BCF4 + 2 * cross);
    if (r_u32(vehicle + 3948))
    {
        sint32 speed = r_s16(vehicle + 3392);
        sint32 axis_x = r_s16(vehicle + 1540);
        sint32 velocity_x = speed * axis_x / 4096;
        sint32 axis_z = r_s16(vehicle + 1552);
        sint32 velocity_z = speed * axis_z / 4096;
        w_u16(vehicle + 3356, velocity_x);
        uint32 resource = r_u32(vehicle + 4040);
        w_u16(vehicle + 3358, velocity_z);
        axis_x = r_s16(vehicle + 1540);
        axis_z = r_s16(vehicle + 1552);
        sint32 radius = r_s16(resource + 90);
        uint32 probe = (uint32)radius * (axis_x - axis_z);
        resource = r_u32(vehicle + 4040);
        w_u16(vehicle + 3360, (sint32)probe / 4096);
        axis_z = r_s16(vehicle + 1552);
        axis_x = r_s16(vehicle + 1540);
        radius = r_s16(resource + 90);
        probe = (uint32)radius * (axis_z + axis_x);
        resource = r_u32(vehicle + 4040);
        w_u16(vehicle + 3362, (sint32)probe / 4096);
        axis_x = r_s16(vehicle + 1540);
        axis_z = r_s16(vehicle + 1552);
        radius = r_s16(resource + 90);
        probe = (uint32)radius * (axis_x + axis_z);
        resource = r_u32(vehicle + 4040);
        w_u16(vehicle + 3364, (sint32)probe / 4096);
        axis_z = r_s16(vehicle + 1552);
        axis_x = r_s16(vehicle + 1540);
        radius = r_s16(resource + 90);
        probe = (uint32)radius * (axis_z - axis_x);
        w_u16(vehicle + 3366, (sint32)probe / 4096);
        model = r_u32(vehicle + 3396);
        node = r_u32(vehicle + 3400);
        uint32 main_blocked = sub_800163A0(model, node, vehicle + 3348, (const sint16 *)psx_addr(vehicle + 3356, 4), vehicle + 3372);
        model = r_u32(vehicle + 3396);
        node = r_u32(vehicle + 3400);
        uint32 left_blocked = sub_800163A0(model, node, vehicle + 3348, (const sint16 *)psx_addr(vehicle + 3360, 4), 0);
        model = r_u32(vehicle + 3396);
        node = r_u32(vehicle + 3400);
        uint32 right_blocked = sub_800163A0(model, node, vehicle + 3348, (const sint16 *)psx_addr(vehicle + 3364, 4), 0);
        uint32 obstructed = left_blocked && right_blocked;
        if (!obstructed && main_blocked)
        {
            resource = r_u32(vehicle + 4040);
            speed = r_s16(vehicle + 3392);
            radius = r_s16(resource + 90);
            obstructed = speed < radius;
        }
        if (obstructed)
        {
            if (r_s16(vehicle + 3392) < 201)
            {
                resource = r_u32(vehicle + 4040);
                uint32 acceleration = r_u8(resource + 85);
                w_u8(vehicle + 3332, 0);
                w_u8(vehicle + 3331, acceleration);
                w_u8(vehicle + 3330, steering < 0 ? 16 : -16);
                sub_8001C9EC(vehicle);
                return 0;
            }
        }
        else
        {
            uint32 dot_x = direction_x * forward_x;
            uint32 dot_z = direction_z * forward_z;
            sint32 dot = (sint32)(dot_x + dot_z) / 4096;
            if (dot < -4096)
                dot = -4096;
            else if (dot > 4096)
                dot = 4096;
            if (dot > 0)
            {
                node_id = r_s16(vehicle + 3390);
                w_u8(vehicle + 3330, steering / 128);
                nodes = r_u32(0x80089F00);
                uint32 radius_bits = r_u16(nodes + 28 * node_id + 12);
                uint32 remaining = (uint32)capped_distance - radius_bits;
                sub_8001C79C(vehicle, (sint16)remaining);
                return 0;
            }
            if ((uint32)(steering + 682) >= 1365)
            {
                w_u8(vehicle + 3330, steering < 0 ? -16 : 16);
                resource = r_u32(vehicle + 4040);
                uint32 acceleration = r_u8(resource + 84);
                w_u8(vehicle + 3332, 0);
                w_u8(vehicle + 3331, acceleration);
                return 0;
            }
            if (r_s16(vehicle + 3392) < 201)
            {
                resource = r_u32(vehicle + 4040);
                uint32 acceleration = r_u8(resource + 85);
                w_u8(vehicle + 3332, 0);
                w_u8(vehicle + 3331, acceleration);
                w_u8(vehicle + 3330, steering < 0 ? -16 : 16);
                sub_8001C9EC(vehicle);
                return 0;
            }
        }
        w_u8(vehicle + 3331, 0);
        w_u8(vehicle + 3332, 15);
        w_u8(vehicle + 3330, 0);
        return 0;
    }
    sint32 speed = r_s16(vehicle + 3392);
    sint32 axis_x = r_s16(vehicle + 1540);
    sint32 velocity_x = speed * axis_x;
    uint32 timer = r_u16(vehicle + 3338) + 1;
    w_u16(vehicle + 3338, timer);
    sint32 reverse_x = (velocity_x / 4096) * -2048 / 4096;
    speed = r_s16(vehicle + 3392);
    sint32 axis_z = r_s16(vehicle + 1552);
    sint32 velocity_z = speed * axis_z;
    w_u16(vehicle + 3356, reverse_x);
    sint32 reverse_z = (velocity_z / 4096) * -2048 / 4096;
    w_u16(vehicle + 3358, reverse_z);
    w_u16(vehicle + 3360, 0);
    w_u16(vehicle + 3362, 0);
    w_u16(vehicle + 3364, 0);
    w_u16(vehicle + 3366, 0);
    model = r_u32(vehicle + 3396);
    node = r_u32(vehicle + 3400);
    uint32 blocked = sub_800163A0(model, node, vehicle + 3348, (const sint16 *)psx_addr(vehicle + 3356, 4), vehicle + 3372);
    uint32 dot_x = direction_x * forward_x;
    uint32 dot_z = direction_z * forward_z;
    sint32 dot = (sint32)(dot_x + dot_z) / 4096;
    if (dot < -4096)
        dot = -4096;
    else if (dot > 4096)
        dot = 4096;
    if (r_s16(vehicle + 3338) >= 41 || blocked || (dot > 0 && steering >= -682 && steering < 683))
        sub_8001C9F8(vehicle);
    return 0;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8003D0A8(uint32 renderer)
{
    FUNCTION_MARKER(0x8003D0A8, "SCUS_942.49");
    uint32 count = r_u32(0x800D2E88);
    uint32 slot = (count - 1) * 4;
    uint32 selection = r_u32(0x800D2E88 + slot + 116);
    uint32 table = r_u32(0x8007E894 + slot);
    uint32 layout = table + selection * 72 + 4;
    uint32 atlas;
    uint32 i;
    uint32 dither;
    static const uint32 font_targets[5] = {0x8007F004, 0x8007F11C, 0x8007F264, 0x8007F24C, 0x8007F234};
    static const uint32 font_offsets[5] = {24, 16, 40, 32, 8};

    if (r_u8(layout + 2))
    {
        i = 0;
        do
        {
            uint32 packet = renderer + 133696 + i * 16;
            uint32 border = layout + i * 16;
            setTile((TILE *)psx_addr(packet, sizeof(TILE)));
            w_u8(packet + 4, 0);
            w_u8(packet + 5, 0);
            w_u8(packet + 6, 0);
            w_u16(packet + 8, r_u16(border + 12));
            w_u16(packet + 10, r_u16(border + 14));
            w_u16(packet + 12, r_u16(border + 16));
            w_u16(packet + 14, r_u16(border + 18));
            ++i;
        } while ((sint32)i < r_u8(layout + 2));
    }
    for (i = 0; i < 512; ++i)
    {
        SPRT *sprite = (SPRT *)psx_addr(renderer + 122680 + i * 20, sizeof(SPRT));
        setSprt(sprite);
        setShadeTex(sprite, 0);
    }
    atlas = r_u32(0x80089CA0);
    for (i = 0; i < 5; ++i)
    {
        uint32 source = atlas + font_offsets[i];
        uint32 target = font_targets[i];
        w_u16(target + 2, r_u16(source + 6));
        w_u16(target + 4, r_u16(source + 2));
        w_u8(target, r_u8(source));
        w_u8(target + 1, r_u8(source + 1));
    }
    sub_8003AFA8(renderer);
    sub_8004BAC0(renderer);
    for (i = 0; i < 2; ++i)
    {
        uint32 packet = renderer + 133760 + i * 16;
        TILE *tile = (TILE *)psx_addr(packet, sizeof(TILE));
        uint32 color;
        uint32 blue;
        setTile(tile);
        setSemiTrans(tile, 1);
        color = r_u32(0x80089CBC);
        w_u8(packet + 4, r_u8(color));
        color = r_u32(0x80089CBC);
        w_u8(packet + 5, r_u8(color + 1));
        color = r_u32(0x80089CBC);
        blue = r_u8(color + 2);
        w_u16(packet + 12, 320);
        w_u16(packet + 14, 240);
        w_u16(packet + 8, 0);
        w_u16(packet + 10, 0);
        w_u8(packet + 6, blue);
    }
    dither = r_u32(0x800D2EF0);
    SetDrawMode1((DR_TPAGE *)psx_addr(renderer + 133792, sizeof(DR_TPAGE)), 0, dither, 96);
    for (i = 0; i < 4; ++i)
    {
        uint32 player_data = renderer + 138376 + i * 1728;
        uint32 sprite_address = player_data + 1280;
        uint32 gradient = player_data + 1308;
        uint32 right;
        uint32 left;
        uint32 top;
        uint32 bottom;
        uint32 tpage;
        uint32 x;
        uint32 y;
        uint32 j;
        SPRT *sprite = (SPRT *)psx_addr(sprite_address, sizeof(SPRT));
        POLY_G4 *background;
        setSprt(sprite);
        setShadeTex(sprite, 1);
        setSemiTrans(sprite, 1);
        atlas = r_u32(0x80089CA0);
        right = r_u8(atlas + 52);
        left = r_u8(atlas + 48);
        w_u16(sprite_address + 16, right - left + 1);
        bottom = r_u8(atlas + 53);
        top = r_u8(atlas + 49);
        w_u16(sprite_address + 18, bottom - top + 1);
        w_u8(sprite_address + 12, r_u8(atlas + 48));
        atlas = r_u32(0x80089CA0);
        w_u8(sprite_address + 13, r_u8(atlas + 49));
        atlas = r_u32(0x80089CA0);
        w_u16(sprite_address + 14, r_u16(atlas + 50));
        dither = r_u32(0x800D2EF0);
        tpage = r_u16(atlas + 54);
        SetDrawMode1((DR_TPAGE *)psx_addr(player_data + 1300, sizeof(DR_TPAGE)), 0, dither, tpage);
        x = r_u16(0x80089E00);
        y = r_u16(0x80089E02);
        w_u16(sprite_address + 8, x - 70);
        w_u16(sprite_address + 10, y - 56);
        background = (POLY_G4 *)psx_addr(gradient, sizeof(POLY_G4));
        setPolyG4(background);
        setSemiTrans(background, 0);
        w_u8(gradient + 4, 96);
        w_u8(gradient + 5, 96);
        w_u8(gradient + 20, 96);
        w_u8(gradient + 21, 96);
        w_u8(gradient + 6, 192);
        w_u8(gradient + 12, 192);
        w_u8(gradient + 13, 192);
        w_u8(gradient + 22, 192);
        w_u8(gradient + 28, 192);
        w_u8(gradient + 29, 192);
        w_u8(gradient + 14, 255);
        w_u8(gradient + 30, 255);
        x = r_u16(0x80089E00);
        y = r_u16(0x80089E02);
        left = x - 17;
        top = y - 53;
        right = x - 13;
        bottom = y - 28;
        w_u16(gradient + 8, left);
        w_u16(gradient + 10, top);
        w_u16(gradient + 16, right);
        w_u16(gradient + 18, top);
        w_u16(gradient + 24, left);
        w_u16(gradient + 26, bottom);
        w_u16(gradient + 32, right);
        w_u16(gradient + 34, bottom);

        sprite_address = player_data + 1344;
        sprite = (SPRT *)psx_addr(sprite_address, sizeof(SPRT));
        setSprt(sprite);
        setShadeTex(sprite, 1);
        setSemiTrans(sprite, 1);
        atlas = r_u32(0x80089CA0);
        right = r_u8(atlas + 60);
        left = r_u8(atlas + 56);
        w_u16(sprite_address + 16, right - left + 1);
        bottom = r_u8(atlas + 61);
        top = r_u8(atlas + 57);
        w_u16(sprite_address + 18, bottom - top + 1);
        w_u8(sprite_address + 12, r_u8(atlas + 56));
        atlas = r_u32(0x80089CA0);
        w_u8(sprite_address + 13, r_u8(atlas + 57));
        atlas = r_u32(0x80089CA0);
        w_u16(sprite_address + 14, r_u16(atlas + 58));
        dither = r_u32(0x800D2EF0);
        tpage = r_u16(atlas + 62);
        SetDrawMode1((DR_TPAGE *)psx_addr(player_data + 1364, sizeof(DR_TPAGE)), 0, dither, tpage);
        y = r_u16(0x80089E02);
        w_u16(sprite_address + 8, 10);
        w_u16(sprite_address + 10, y - 41);
        gradient = player_data + 1372;
        background = (POLY_G4 *)psx_addr(gradient, sizeof(POLY_G4));
        setPolyG4(background);
        setSemiTrans(background, 0);
        w_u8(gradient + 20, 128);
        w_u8(gradient + 21, 128);
        w_u8(gradient + 29, 128);
        w_u8(gradient + 4, 255);
        w_u8(gradient + 5, 255);
        w_u8(gradient + 6, 0);
        w_u8(gradient + 12, 0);
        w_u8(gradient + 13, 255);
        w_u8(gradient + 14, 0);
        w_u8(gradient + 22, 0);
        w_u8(gradient + 28, 0);
        w_u8(gradient + 30, 0);
        y = r_u16(0x80089E02);
        w_u16(gradient + 16, 61);
        w_u16(gradient + 32, 61);
        w_u16(gradient + 8, 13);
        w_u16(gradient + 24, 13);
        w_u16(gradient + 10, y - 21);
        w_u16(gradient + 18, y - 21);
        w_u16(gradient + 26, y - 15);
        w_u16(gradient + 34, y - 15);
        for (j = 0; j < 2; ++j)
        {
            uint32 packet = player_data + 1408 + j * 16;
            setTile((TILE *)psx_addr(packet, sizeof(TILE)));
            w_u16(packet + 8, 14 + j * 6);
            y = r_u16(0x80089E02);
            w_u16(packet + 12, 5);
            w_u16(packet + 14, 5);
            w_u16(packet + 10, y - 30);
        }

        sprite_address = player_data + 1440;
        sprite = (SPRT *)psx_addr(sprite_address, sizeof(SPRT));
        setSprt(sprite);
        setShadeTex(sprite, 1);
        setSemiTrans(sprite, 1);
        atlas = r_u32(0x80089CA0);
        right = r_u8(atlas + 68);
        left = r_u8(atlas + 64);
        w_u16(sprite_address + 16, right - left + 1);
        bottom = r_u8(atlas + 69);
        top = r_u8(atlas + 65);
        w_u16(sprite_address + 18, bottom - top + 1);
        w_u8(sprite_address + 12, r_u8(atlas + 64));
        atlas = r_u32(0x80089CA0);
        w_u8(sprite_address + 13, r_u8(atlas + 65));
        atlas = r_u32(0x80089CA0);
        w_u16(sprite_address + 14, r_u16(atlas + 66));
        dither = r_u32(0x800D2EF0);
        tpage = r_u16(atlas + 70);
        SetDrawMode1((DR_TPAGE *)psx_addr(player_data + 1460, sizeof(DR_TPAGE)), 0, dither, tpage);
        w_u16(sprite_address + 8, 10);
        w_u16(sprite_address + 10, 12);
        gradient = player_data + 1612;
        background = (POLY_G4 *)psx_addr(gradient, sizeof(POLY_G4));
        setPolyG4(background);
        setSemiTrans(background, 0);
        w_u8(gradient + 20, 128);
        w_u8(gradient + 21, 128);
        w_u8(gradient + 29, 128);
        w_u16(gradient + 10, 15);
        w_u16(gradient + 18, 15);
        w_u8(gradient + 4, 255);
        w_u8(gradient + 5, 255);
        w_u8(gradient + 6, 0);
        w_u8(gradient + 12, 0);
        w_u8(gradient + 13, 255);
        w_u8(gradient + 14, 0);
        w_u8(gradient + 22, 0);
        w_u8(gradient + 28, 0);
        w_u8(gradient + 30, 0);
        w_u16(gradient + 8, 14);
        w_u16(gradient + 16, 91);
        w_u16(gradient + 24, 14);
        w_u16(gradient + 26, 22);
        w_u16(gradient + 32, 91);
        w_u16(gradient + 34, 22);
        for (j = 0; j < 9; ++j)
        {
            uint32 packet = player_data + 1468 + j * 16;
            setTile((TILE *)psx_addr(packet, sizeof(TILE)));
            w_u16(packet + 12, 2);
            w_u16(packet + 14, 2);
        }
        {
            uint32 packet = player_data + 1596;
            uint32 code = r_u8(packet + 7);
            w_u8(packet + 4, 255);
            w_u8(packet + 5, 255);
            w_u8(packet + 6, 255);
            w_u16(packet + 8, 33);
            w_u16(packet + 12, 2);
            w_u16(packet + 14, 2);
            w_u16(packet + 10, 48);
            w_u8(packet + 7, code | 2);
        }
        {
            uint32 packet = player_data + 1712;
            TILE *tile = (TILE *)psx_addr(packet, sizeof(TILE));
            setTile(tile);
            setSemiTrans(tile, 1);
            w_u16(packet + 8, 102);
            w_u8(packet + 4, 0);
            w_u8(packet + 5, 0);
            w_u8(packet + 6, 0);
            w_u16(packet + 10, 14);
        }
        for (j = 0; j < 4; ++j)
        {
            uint32 packet = player_data + 1648 + j * 16;
            TILE *tile = (TILE *)psx_addr(packet, sizeof(TILE));
            setTile(tile);
            setSemiTrans(tile, 1);
            w_u8(packet + 4, 255);
            w_u8(packet + 5, 255);
            w_u8(packet + 6, 255);
        }
        w_u16(player_data + 1656, 101);
        w_u16(player_data + 1658, 12);
        w_u16(player_data + 1674, 13);
        w_u16(player_data + 1662, 2);
        w_u16(player_data + 1676, 2);
        w_u16(player_data + 1688, 101);
        w_u16(player_data + 1694, 2);
        w_u16(player_data + 1704, 100);
        w_u16(player_data + 1706, 13);
        w_u16(player_data + 1708, 2);
    }
    return 0;
}

/* Original SCUS_942.49 0x8002D624, complete MIPS and pseudocode reviewed */
uint32 sub_8002D624(uint32 object, const uint32 *parameters)
{
    FUNCTION_MARKER(0x8002D624, "SCUS_942.49");
    uint32 category = parameters[0];
    uint32 kind = parameters[1];
    uint32 owner = parameters[2];
    uint32 context = parameters[3];
    uint32 position_address = parameters[4];
    const SVECTOR *position = (const SVECTOR *)psx_addr(position_address, sizeof(SVECTOR));
    MATRIX *matrix = (MATRIX *)psx_addr(parameters[5], sizeof(MATRIX));
    uint32 suppress_recoil = parameters[6];
    w_u32(object + 164, context);
    w_u8(object + 327, category);
    w_u32(object + 160, owner);
    w_u8(object + 326, kind);
    w_u32(object + 156, 0x8007E270 + kind * 28);
    SVECTOR direction = {0};
    direction.vx = matrix->m[0][2];
    direction.vy = matrix->m[1][2];
    direction.vz = matrix->m[2][2];
    SVECTOR offset = {0};
    offset.vx = r_s16(0x8008AAD8 + kind * 2);
    offset.vy = r_s16(0x8008AB08 + kind * 2);
    offset.vz = r_s16(0x8008AB38 + kind * 2);
    SVECTOR rotated;
    ApplyMatrixSV(matrix, &offset, &rotated);
    sint32 sum[3];
    sum[0] = direction.vx + rotated.vx;
    sum[1] = direction.vy + rotated.vy;
    sum[2] = direction.vz + rotated.vz;
    uint32 direction_address = draft_local_address(&direction, sizeof(direction));
    VectorNormalS((VECTOR *)sum, &direction);
    w_u16(object + 120, direction.vx);
    w_u16(object + 126, direction.vy);
    w_u16(object + 132, direction.vz);
    if (direction.vx && direction.vz)
    {
        w_u16(object + 116, direction.vz);
        w_u16(object + 122, 0);
        w_u16(object + 128, -direction.vx);
    }
    sub_800150FC((MATRIX *)psx_addr(object + 116, 18), 2, 0);
    w_u32(object + 148, 0);
    w_u16(object + 104, r_u16(0x8008A980 + kind * 2));
    w_u16(object + 108, r_u16(0x8008A9B0 + kind * 2));
    uint32 lifetime = r_u32(0x8008ABF0 + kind * 4);
    w_u8(object + 328, 0);
    w_u32(object + 152, (lifetime * 30 + 2048) >> 12);
    uint32 speed;
    if (sub_80048078(10))
        speed = r_u32(0x8008AC50 + kind * 4) << 1;
    else
        speed = r_u16(0x8008AC50 + kind * 4);
    w_u16(object + 112, speed);
    uint32 force;
    if (sub_80048078(15))
        force = r_u32(0x8008A6A8 + kind * 4) << 1;
    else
        force = r_u16(0x8008A6A8 + kind * 4);
    w_u16(object + 114, force);
    w_u8(object + 334, r_u8(0x8008AA68 + kind * 2));
    w_u16(object + 322, r_u16(0x8008AB80 + kind * 2));
    if (!suppress_recoil)
    {
        SVECTOR opposite = {0};
        opposite.vx = -direction.vx;
        opposite.vz = -direction.vz;
        opposite.vy = -direction.vy;
        uint32 recoil[3];
        sub_80013F78(recoil, r_u32(0x8008A920 + kind * 4), &opposite.vx);
        sub_80033D4C(owner, recoil);
    }
    SVECTOR axis = direction;
    sint32 velocity[3];
    for (uint32 i = 0; i < 3; ++i)
    {
        uint32 total = r_u32(owner + 2408 + i * 4);
        total += r_u32(owner + 2296 + i * 4);
        velocity[i] = (sint32)(total + (total >> 31)) >> 1;
    }
    uint32 projection = sub_80013A90((const uint32 *)velocity, (const uint16 *)&axis.vx);
    uint32 added_speed = (sint32)(projection + 2048) >> 12;
    uint16 launch_speed = r_u16(object + 112) + added_speed;
    w_u16(object + 112, launch_speed);
    sub_80013FB4((uint32 *)velocity, launch_speed, &axis.vx);
    w_u16(object + 16, velocity[0]);
    w_u16(object + 18, velocity[1]);
    w_u16(object + 20, velocity[2]);
    uint32 length = r_u16(object + 112);
    uint32 current_owner = r_u32(object + 160);
    sub_80026F64(object, current_owner, position_address, direction_address, length);
    uint32 damage;
    if (sub_80048078(14))
        damage = (uint32)r_s16(0x8008A760 + kind * 2) << 1;
    else
        damage = r_u16(0x8008A760 + kind * 2);
    w_u16(object + 106, damage);
    uint32 current_damage = r_u16(object + 106);
    sint32 x = r_s16(object + 8);
    sint32 y = r_s16(object + 10);
    uint32 ordinary_category = r_u8(object + 327) < 15;
    sint32 z = r_s16(object + 12);
    w_u32(object - 24, current_damage);
    w_u32(object + 136, x);
    w_u32(object + 140, y);
    w_u32(object + 144, z);
    uint32 label = 0x800896F4;
    if (ordinary_category)
    {
        uint32 current_category = r_u8(object + 327);
        label = r_u32(0x8007E130 + current_category * 20 + 4);
    }
    w_u32(object + 44, label);
    uint32 trail = r_u8(0x8008A748 + kind);
    w_u8(object + 321, trail);
    if (trail == 1)
    {
        if (r_u16(0x8008A8F0 + kind * 2) && (r_u8(0x8008AB68 + kind) || r_u8(0x8008A7C0 + kind) || r_u8(0x8008ACB0 + kind)))
        {
            w_u8(object + 316, r_u8(0x8008A8F0 + kind * 2));
            w_u8(object + 317, r_u8(0x8008A790 + kind * 2));
            w_u16(object + 266, r_u16(0x8008A820 + kind * 2));
            uint32 red = r_u8(0x8008AB68 + kind);
            uint32 divisor = r_u8(object + 316);
            red = divisor ? red / divisor : 0xFFFFFFFF;
            uint32 green = r_u8(0x8008A7C0 + kind);
            divisor = r_u8(object + 316);
            green = divisor ? green / divisor : 0xFFFFFFFF;
            uint32 blue = r_u8(0x8008ACB0 + kind);
            divisor = r_u8(object + 316);
            blue = divisor ? blue / divisor : 0xFFFFFFFF;
            uint32 count = r_u8(object + 316);
            w_u8(object + 318, red);
            w_u8(object + 319, green);
            w_u8(object + 320, blue);
            if (count)
            {
                uint32 entry = object;
                uint32 i = 0;
                do
                {
                    w_u16(entry + 168, (uint16)position->vx);
                    w_u16(entry + 170, (uint16)position->vy);
                    w_u16(entry + 172, (uint16)position->vz);
                    w_u16(entry + 218, (uint16)position->vx);
                    w_u16(entry + 220, (uint16)position->vy);
                    w_u16(entry + 222, (uint16)position->vz);
                    w_u16(entry + 268, (uint16)position->vx);
                    w_u16(entry + 270, (uint16)position->vy);
                    w_u16(entry + 272, (uint16)position->vz);
                    ++i;
                    count = r_u8(object + 316);
                    entry += 6;
                } while (i < count);
            }
            w_u16(object + 216, r_u8(object + 316) - 1);
        }
        else
            w_u8(object + 321, 0);
    }
    else
    {
        w_u8(object + 316, r_u8(0x8008A8F0 + kind * 2));
        w_u8(object + 317, r_u8(0x8008A790 + kind * 2));
        w_u16(object + 266, r_u16(0x8008A820 + kind * 2));
    }
    x = position->vx;
    y = position->vy;
    z = position->vz;
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    uint32 sound = r_u16(r_u32(object + 156));
    w_u16(object + 330, sound);
    if (!(sound & 0x8000))
    {
        uint32 descriptor = r_u32(object + 156);
        sint32 sound_id = r_s16(object + 330);
        uint32 sound_parameter = r_u16(descriptor + 2);
        w_u16(object + 332, sound_parameter);
        descriptor = r_u32(object + 156);
        sint32 sound_length = r_s16(descriptor + 4);
        sub_8004A294(22, (uint32)sound_id, 13, object, (uint32)(sint16)sound_parameter, (uint32)sound_length);
    }
    uint32 sound_count_address = 0x8008A760 + kind * 2;
    w_u8(object + 336, r_u8(sound_count_address));
    w_u8(object + 337, r_u8(sound_count_address));
    uint32 geometry = r_u32(0x80089CF0);
    w_u16(object + 110, 0);
    w_u8(object + 329, 0);
    w_u32(object + 340, geometry + 312);
    uint32 active_effect = r_u8(0x8008A808 + kind) && r_u8(0x8008A9E0 + kind) && r_u16(0x8008A9F8 + kind * 2);
    w_u8(object + 335, active_effect);
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80024648(uint32 groups, uint32 ordering, uint32 *cursor, uint32 limit, uint32 model, uint32 level)
{
    uint32 model_slot = model + (level << 2);
    uint32 geometry = r_u32(model_slot);
    uint32 face_capacity = r_u32(geometry + 4);
    uint32 packet = *cursor;
    uint32 records, primitives, vertices, color, triangle_color, semitransparent, variant;
    uint32 remaining_groups, last_matrix = 0, result;
    FUNCTION_MARKER(0x80024648, "SCUS_942.49");
    if (packet + face_capacity * 76 + 8 >= limit)
        return 0;
    result = r_u32(model + 56);
    records = geometry + 36;
    color = (result << 16) | (result << 8) | result;
    uint32 brightness_delta = result - 127;
    uint32 negative_mask = (sint32)brightness_delta >> 31;
    uint32 glow = ((brightness_delta & negative_mask) + 127) << 1;
    primitives = r_u32(model_slot + 12);
    vertices = r_u32(model_slot + 24);
    semitransparent = r_u32(model + 64);
    if (semitransparent)
        color |= 0x02000000;
    remaining_groups = r_u8(groups);
    variant = r_u32(model + 52);
    triangle_color = color | 0x24000000;
    ++groups;
    while (remaining_groups != 0)
    {
        uint32 record = records + 24 * r_u8(groups);
        sint32 kind = r_s8(record + 23);
        uint32 descriptor = record + (variant << 3);
        uint32 matrix = 0x1F800080;
        if (kind >= 0 && kind < 4)
        {
            uint32 part, destination;
            sint32 x, y, z, y_offset, angle, other_angle;
            if (kind == 0)
            {
                part = model + 68;
                destination = 0x1F800040;
            }
            else if (kind == 1)
            {
                part = model + 148;
                destination = 0x1F800000;
            }
            else if (kind == 2)
            {
                part = model + 308;
                destination = 0x1F800060;
            }
            else
            {
                part = model + 228;
                destination = 0x1F800020;
            }
            x = r_s16(record + 16);
            y = r_s16(record + 18);
            y_offset = r_s8(part + 19);
            z = r_s16(record + 20);
            w_u32(destination + 20, x);
            w_u32(destination + 24, y + y_offset);
            w_u32(destination + 28, z);
            angle = r_s16(part + 44);
            if (kind == 2)
                sub_800142E4(angle, destination);
            else
            {
                if (kind == 0 || kind == 1)
                {
                    other_angle = r_s16(part + 46);
                    if (kind == 1)
                    {
                        angle = -angle;
                        other_angle += 2048;
                    }
                }
                else
                {
                    angle = -angle;
                    other_angle = 2048;
                }
                sub_8001441C(angle, other_angle, destination);
            }
            sub_8005B614(0x1F800080, destination, destination);
            matrix = destination;
        }
        else if (kind >= 4)
        {
            uint32 callback = r_u32(model + 48);
            if (callback)
            {
                matrix = draft_indirect(callback, 3, model, (uint32)kind, record);
                if (!matrix)
                    goto next_group;
            }
        }
        if (matrix != last_matrix)
        {
            uint32 words[4];
            for (uint32 block = 0; block < 2; ++block)
            {
                for (uint32 i = 0; i < 4; ++i)
                    words[i] = r_u32(matrix + block * 16 + i * 4);
                for (uint32 i = 0; i < 4; ++i)
                    xport_gte_write_control(block * 4 + i, words[i]);
            }
            last_matrix = matrix;
        }
        sint32 first_vertex = r_s16(descriptor + 4);
        sint32 remaining_vertices = r_s16(descriptor + 6);
        uint32 vertex = vertices + (uint32)first_vertex * 8;
        uint32 projected = 0x1F8000E0;
        while (remaining_vertices > 0)
        {
            for (uint32 i = 0; i < 6; ++i)
                xport_gte_write_data(i, r_u32(vertex + i * 4));
            xport_gte_execute(0x4A280030);
            for (uint32 i = 0; i < 3; ++i)
                w_u32(projected + i * 4, xport_gte_read_data(12 + i));
            remaining_vertices -= 3;
            vertex += 24;
            projected += 12;
        }
        sint32 first_face = r_s16(descriptor);
        sint32 remaining_faces = r_s16(descriptor + 2);
        uint32 face = primitives + (uint32)first_face * 20;
        while (remaining_faces > 0)
        {
            uint32 code = r_u8(face + 3);
            uint32 command = code & 0x7F;
            if (command == 0x24 || command == 0x2C)
            {
                if (!(code & 0x80))
                {
                    uint32 indices[3];
                    for (uint32 i = 0; i < 3; ++i)
                        indices[i] = r_u8(face + 16 + i);
                    for (uint32 i = 0; i < 3; ++i)
                        xport_gte_write_data(12 + i, r_u32(0x1F8000E0 + 4 * indices[i]));
                    xport_gte_execute(0x4B400006);
                    sint32 area = xport_gte_read_data(24);
                    if (area <= 0)
                    {
                        if (command == 0x24)
                            goto next_face;
                        uint32 fourth = r_u8(face + 19);
                        xport_gte_write_data(12, r_u32(0x1F8000E0 + 4 * fourth));
                        xport_gte_execute(0x4B400006);
                        area = xport_gte_read_data(24);
                        if (area > 0)
                            goto next_face;
                    }
                }
                uint32 indices[4], xy[4];
                uint32 count = command == 0x24 ? 3 : 4;
                uint32 current_packet = packet;
                for (uint32 i = 0; i < count; ++i)
                    indices[i] = r_u8(face + 16 + i);
                for (uint32 i = 0; i < count; ++i)
                    xy[i] = r_u32(0x1F8000E0 + 4 * indices[i]);
                for (uint32 i = 0; i < count; ++i)
                    w_u32(current_packet + 8 + i * 8, xy[i]);
                uint32 uv0 = r_u32(face + 4);
                uint32 uv1 = r_u32(face + 8);
                sint16 uv2 = r_s16(face + 12);
                sint16 uv3;
                if (count == 4)
                    uv3 = r_s16(face + 14);
                w_u32(current_packet + 4, count == 3 ? triangle_color : color | (command << 24));
                w_u32(current_packet + 12, uv0);
                w_u32(current_packet + 20, uv1);
                w_u16(current_packet + 28, uv2);
                if (count == 4)
                    w_u16(current_packet + 36, uv3);
                uint32 overlay = current_packet + (count == 3 ? 32 : 40);
                w_u8(overlay + 3, count == 3 ? 6 : 8);
                w_u8(overlay + 7, count == 3 ? 0x32 : 0x3A);
                for (uint32 i = 0; i < count; ++i)
                    w_u32(overlay + 8 + i * 8, xy[i]);
                if (count == 3)
                {
                    w_u8(overlay + 4, glow);
                    w_u8(overlay + 5, glow);
                    w_u8(overlay + 6, glow);
                    w_u8(overlay + 12, 0);
                    w_u8(overlay + 13, glow);
                    w_u8(overlay + 14, glow);
                    w_u8(overlay + 20, 0);
                    w_u8(overlay + 21, 0);
                    w_u8(overlay + 22, glow);
                }
                else
                {
                    w_u8(overlay + 4, 0);
                    w_u8(overlay + 5, glow);
                    w_u8(overlay + 6, glow);
                    w_u8(overlay + 12, 0);
                    w_u8(overlay + 13, 0);
                    w_u8(overlay + 14, glow);
                    w_u8(overlay + 20, 0);
                    w_u8(overlay + 21, glow);
                    w_u8(overlay + 22, glow);
                    w_u8(overlay + 28, glow);
                    w_u8(overlay + 29, glow);
                    w_u8(overlay + 30, glow);
                }
                uint32 overlay_tag = r_u32(overlay);
                uint32 old_link = r_u32(ordering);
                w_u32(overlay, (overlay_tag & 0xFF000000) | (old_link & 0xFFFFFF));
                old_link = r_u32(ordering);
                uint32 intermediate_head = (old_link & 0xFF000000) | (overlay & 0xFFFFFF);
                uint32 base_tag = (intermediate_head & 0xFFFFFF) | (count == 3 ? 0x07000000 : 0x09000000);
                w_u32(ordering, intermediate_head);
                w_u32(current_packet, base_tag);
                w_u32(ordering, current_packet & 0xFFFFFF);
                packet = overlay + (count == 3 ? 28 : 36);
            }
        next_face:
            face += 20;
            --remaining_faces;
        }
    next_group:
        --remaining_groups;
        result = remaining_groups;
        ++groups;
    }
    w_u8(packet + 3, 1);
    result = r_u32(0x800D2EF0);
    w_u32(packet + 4, result ? 0xE1000220 : 0xE1000020);
    *cursor = packet + 8;
    return result;
}

/* Original SCUS_942.49 0x8001978C, complete MIPS and pseudocode reviewed */
uint32 sub_8001978C(uint32 vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x8001978C, "SCUS_942.49");
    if (mode == 1)
        w_u32(vehicle + 3316, 0x80018D60);
    else if (mode == 0 || mode == 2)
        w_u32(vehicle + 3316, r_u32(0x800896A0) ? 0x8001A40C : 0x8001A3F8);
    uint32 count = r_u32(0x800D2E98);
    uint32 allocation = sub_8004A000(count << 2);
    w_u32(vehicle + 3440, allocation);
    count = r_u32(0x800D2E98);
    allocation = sub_8004A000(count << 4);
    sint32 actor_id = r_s32(vehicle + 3920);
    w_u32(vehicle + 3696, allocation);
    w_u8(vehicle + 3328, mode);
    sint32 phase = actor_id % 4;
    uint32 x = r_u16(vehicle + 1556);
    uint32 z = r_u16(vehicle + 1564);
    w_u16(vehicle + 3334, phase);
    w_u16(vehicle + 3336, phase);
    w_u16(vehicle + 3340, 40);
    w_u16(vehicle + 3342, 0);
    w_u16(vehicle + 3352, 0);
    w_u16(vehicle + 3354, 0);
    w_u16(vehicle + 3392, 0);
    w_u16(vehicle + 3706, 1000);
    w_u16(vehicle + 3710, 1000);
    w_u16(vehicle + 3348, x);
    w_u16(vehicle + 3350, z);
    uint32 model = sub_80015F2C(0);
    w_u32(vehicle + 3396, model);
    uint32 tree = r_u32(model + 36);
    w_u16(vehicle + 3390, 0);
    w_u16(vehicle + 3386, 0xFFFF);
    w_u16(vehicle + 3388, 0xFFFF);
    w_u16(vehicle + 3412, 0);
    w_u16(vehicle + 3414, 0xFFFF);
    w_u16(vehicle + 3418, 0xFFFF);
    w_u8(vehicle + 3404, 0);
    w_u8(vehicle + 3405, 0);
    w_u16(vehicle + 3406, 0xFFFF);
    w_u32(vehicle + 3400, tree);
    if (r_s32(0x800D2E98) > 0)
    {
        uint32 index = 0;
        do
        {
            uint32 table = r_u32(vehicle + 3440);
            w_u32(table + (index << 2), 0);
            sint32 current_count = r_s32(0x800D2E98);
            ++index;
            if ((sint32)index >= current_count)
                break;
        } while (1);
    }
    uint32 total_weight = 0;
    uint32 offset = 0;
    uint32 group = vehicle;
    w_u32(vehicle + 3684, 0);
    w_u32(vehicle + 3688, 0);
    w_u32(vehicle + 3692, 0);
    w_u8(vehicle + 3700, 0);
    do
    {
        uint32 resource = r_u32(vehicle + 4040);
        uint32 tuning = r_u32(0x80089CBC);
        uint32 resource_weight = r_u32(resource + offset + 140);
        uint32 tuning_weight = r_u32(tuning + offset + 24);
        sint32 product = resource_weight * tuning_weight;
        sint32 weight = product / 100;
        total_weight += weight;
        w_u32(group + 3444, weight);
        uint32 byte_total = 0;
        for (uint32 i = 0; i < 16; ++i)
        {
            resource = r_u32(vehicle + 4040);
            tuning = r_u32(0x80089CBC);
            uint32 resource_byte = r_u8(resource + offset + i + 144);
            uint32 tuning_byte = r_u8(tuning + offset + i + 28);
            uint32 scaled = resource_byte * tuning_byte / 100;
            w_u8(vehicle + offset + i + 3448, scaled);
            byte_total += scaled & 255;
        }
        for (uint32 i = 0; i < 16; ++i)
        {
            uint32 value = r_u8(vehicle + offset + i + 3448);
            uint32 normalized = byte_total ? value * 100 / byte_total : 0xFFFFFFFF;
            w_u8(vehicle + offset + i + 3448, normalized);
        }
        group += 20;
        offset += 20;
    } while ((sint32)group < (sint32)(vehicle + 240));
    for (uint32 i = 0; i < 12; ++i)
    {
        uint32 weight = r_u32(vehicle + i * 20 + 3444);
        sint32 numerator = weight * 100;
        sint32 denominator = total_weight;
        uint32 normalized;
        if (!denominator)
            normalized = numerator < 0 ? 1 : 0xFFFFFFFF;
        else if (numerator == (-2147483647 - 1) && denominator == -1)
            normalized = 0x80000000;
        else
            normalized = numerator / denominator;
        w_u32(vehicle + i * 20 + 3444, normalized);
    }
    uint32 current_health = r_u32(vehicle + 4092);
    sint32 maximum_health = r_s32(vehicle + 4096);
    sint32 health_numerator = current_health << 12;
    uint32 health_ratio;
    if (!maximum_health)
        health_ratio = health_numerator < 0 ? 1 : 0xFFFFFFFF;
    else if (health_numerator == (-2147483647 - 1) && maximum_health == -1)
        health_ratio = 0x80000000;
    else
        health_ratio = health_numerator / maximum_health;
    w_u8(vehicle + 3329, 1);
    w_u32(vehicle + 3324, 0);
    w_u32(vehicle + 3320, 0x8001D888);
    w_u16(vehicle + 3344, health_ratio);
    uint32 difficulty = r_u32(0x800D2F10);
    uint32 difficulty_case = difficulty == 0 ? 0 : difficulty == 1 ? 1 : 2;
    if (!r_u32(0x800D2F2C))
    {
        uint32 tuning = r_u32(0x80089CBC);
        uint32 value = r_u16(tuning + 290 + difficulty_case * 2);
        w_u16(vehicle + 3916, value);
        value = r_u8(tuning + 284 + difficulty_case * 2);
        w_u8(vehicle + 3701, value);
    }
    else
    {
        w_u16(vehicle + 3916, difficulty_case == 0 ? 0 : difficulty_case == 1 ? 819 : 1229);
        w_u8(vehicle + 3701, difficulty_case == 2 ? 2 : 1);
    }
    uint32 resource = r_u32(vehicle + 4040);
    uint32 tuning = r_u32(0x80089CBC);
    sint32 resource_factor = r_s16(resource + 112 + difficulty_case * 2);
    sint32 tuning_factor = r_s16(tuning + 264);
    sint32 factor = resource_factor * tuning_factor / 4096;
    w_u16(vehicle + 3408, factor);
    sint32 divisor = r_s16(tuning + 266);
    sint32 numerator = (sint16)factor * 4096;
    sint32 scaled_factor = divisor ? numerator / divisor : numerator < 0 ? 1 : -1;
    w_u16(vehicle + 3416, difficulty_case == 0 ? 22 : difficulty_case == 1 ? 15 : 4);
    w_u16(vehicle + 3420, difficulty_case == 0 ? 0xFFFF : difficulty_case == 1 ? 225 : 150);
    uint32 timing;
    if (difficulty_case == 0)
    {
        w_u16(vehicle + 3424, 0xFFFF);
        w_u16(vehicle + 3410, scaled_factor);
        timing = r_u16(tuning + 278);
    }
    else
    {
        w_u16(vehicle + 3410, scaled_factor);
        sint32 random = sub_80039FD4();
        divisor = r_s16(vehicle + 3420);
        sint32 remainder = divisor ? random % divisor : random;
        w_u16(vehicle + 3424, difficulty_case == 1 ? 675 : 337);
        w_u16(vehicle + 3422, remainder);
        random = sub_80039FD4();
        divisor = r_s16(vehicle + 3424);
        remainder = divisor ? random % divisor : random;
        tuning = r_u32(0x80089CBC);
        w_u16(vehicle + 3426, (uint32)remainder + 225);
        timing = r_u16(tuning + 278 + difficulty_case * 2);
    }
    w_u16(vehicle + 3428, timing);
    sint32 random = sub_80039FD4();
    sint32 jitter = random % 300 / 4;
    uint32 base_timing = r_u16(vehicle + 3428);
    w_u16(vehicle + 3430, base_timing + jitter);
    if (sub_80048078(11))
        w_u8(vehicle + 3701, 8);
    return 8;
}
