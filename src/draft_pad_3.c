#include "game_draft_support.h"
#include "game_draft_signatures.h"

/* Unverified draft; TODO items require later review */
uint32 match_draw_battle_results(void)
{
    FUNCTION_MARKER(0x800460C8, "SCUS_942.49");
    uint32 displayed = match_settings.battle.results_visible;
    if (!displayed)
        return displayed;

    char text[64];
    uint32 winner = match_settings.battle.winner;
    const char *lines[2] = {text, winner != 0xFFFFFFFF ? "WON THE MATCH!" : "LOST THE MATCH..."};
    if (match_settings.human_players == 1)
        lines[0] = "YOU";
    else if (winner != 0xFFFFFFFF)
        game_format(text, sizeof(text), "PLAYER %d", winner + 1);
    else
        lines[0] = "YOU ALL";
    uint32 y = hud_draw_score_lines(&title_font, lines, 2, 160, 24, 4);
    y += title_font.line_height >> 1;

    uint32 matches = match_settings.battle.rounds;
    if (matches == 1)
        lines[0] = "1 MATCH -";
    else
    {
        lines[0] = text;
        game_format(text, sizeof(text), "%d MATCHES -", matches);
    }
    hud_draw_score_lines(&title_font, lines, 1, 16, y, 0);
    lines[0] = "WON";
    hud_draw_score_lines(&title_font, lines, 1, 200, y, 4);
    lines[0] = "LOST";
    y = hud_draw_score_lines(&title_font, lines, 1, 280, y, 4);

    /* original initialization repair: TM3-SCOREBOARD-HIGHLIGHT-001 */
    uint32 highlighted = 0xFFFFFFFF;
    if (match_settings.battle.next_mode == 3)
        highlighted = 0xFFFFFFFF;
    else
    {
        uint32 count = match_settings.human_players;
        if (count == 1)
            highlighted = 0xFFFFFFFF;
        else if ((sint32)count > 0)
        {
            uint32 index = 0;
            do
            {
                if ((sint32)match_settings.players[index].wins > -1)
                    highlighted = index;
                ++index;
            } while ((sint32)index < (sint32)count);
        }
    }

    if ((sint32)match_settings.human_players > 0)
    {
        uint32 index = 0;
        do
        {
            lines[0] = text;
            if (match_settings.human_players == 1)
                lines[0] = "YOU";
            else
                game_format(text, sizeof(text), "PLAYER %d", index + 1);
            uint32 flags = 0;
            if (index == highlighted)
            {
                flags = 2;
                uint32 clock = match_get_iteration();
                uint32 pulse = sub_8005AF24((clock & 0xFFF) << 8);
                pulse += pulse >> 31;
                pulse = (uint32)((sint32)pulse >> 1) + 4096;
                frame_render.scoreboard_scale = pulse;
            }
            hud_draw_score_lines(&small_font, lines, 1, 16, y, flags);
            lines[0] = text;
            uint32 wins = match_settings.players[index].wins;
            game_format(text, sizeof(text), "%d", wins);
            flags |= 4;
            hud_draw_score_lines(&small_font, lines, 1, 200, y, flags);
            uint32 losses = match_settings.players[index].losses;
            ++index;
            game_format(text, sizeof(text), "%d", losses);
            y = hud_draw_score_lines(&small_font, lines, 1, 280, y, flags);
        } while ((sint32)index < (sint32)match_settings.human_players);
    }

    if (match_settings.battle.can_continue)
    {
        uint32 clock = match_get_iteration();
        if (((clock / 15) & 1) == 0)
        {
            const MENU_HELP *help = match_settings.battle.next_mode == 3 ? &menu_help[HELP_NEXT_MATCH] : &menu_help[HELP_GAME_OVER];
            menu_draw_help(help);
        }
    }

    FRAME_PACKETS *draw = frame_render.draw;
    AddPrim(draw->ordering, &draw->menu.overlay[0]);
    AddPrim(draw->ordering, &draw->menu.overlay[1]);
    AddPrim(draw->ordering, &draw->menu.overlay_mode);
    return draw->ordering[0];
}

/* Unverified draft; TODO items require later review */
uint32 menu_configure_players(void)
{
    FUNCTION_MARKER(0x80051D04, "SCUS_942.49");
    PAD_INPUT peer_input;
    uint32 exchange_failed = 0;
    menu_settings.tournament.password_entered = 0;
    MENU_PAGE *first = &menu_pages[PAGE_PLAYER_1];
    MENU_PAGE *setup = &menu_pages[PAGE_NEW_GAME];
    first->items[0].help = &menu_help[HELP_CHANGE_DONE];
    setup->parent = &menu_pages[PAGE_ROOT];
    sub_80051C04();
    if (serial_get_role())
    {
        uint32 outgoing = serial_get_role() == 2 ? 4 : 0;
        uint32 incoming = serial_get_role() != 2 ? 4 : 0;
        if (serial_transfer(&menu_settings.game_type, outgoing, &menu_settings.game_type, incoming) != 1)
            goto exchange_error;
        if (serial_transfer(&menu_settings.local_players, 4, &menu_settings.remote_players, 4) != 1)
            goto exchange_error;
        outgoing = serial_get_role() == 2 ? 4 : 0;
        incoming = serial_get_role() != 2 ? 4 : 0;
        if (serial_transfer(&menu_settings.difficulty, outgoing, &menu_settings.difficulty, incoming) != 1)
            goto exchange_error;
        outgoing = serial_get_role() == 2 ? 24 : 0;
        incoming = serial_get_role() != 2 ? 24 : 0;
        uint32 controller = menu_controller;
        PAD_INPUT *input = &pad_inputs[controller];
        if (serial_transfer(input, outgoing, &peer_input, incoming) != 1)
            goto exchange_error;
        sub_80051C04();
        if (serial_get_role() == 1)
        {
            uint32 released = peer_input.released;
            setup->parent = NULL;
            if (released & 0x40)
            {
                controller = menu_controller;
                input = &pad_inputs[controller];
                released = input->released;
                input->released = (uint16)(released | 0x40);
            }
            else if (peer_input.pressed & 0x10)
            {
                controller = menu_controller;
                input = &pad_inputs[controller];
                uint32 held = input->buttons;
                uint32 pressed = input->pressed;
                input->idle_frames = (uint32)(0);
                input->buttons = (uint16)(held | 0x10);
                input->pressed = (uint16)(pressed | 0x10);
                setup->parent = &menu_pages[PAGE_ROOT];
            }
        }
        goto exchange_done;
    exchange_error:
        exchange_failed = 1;
    }
exchange_done:
    for (uint32 item = 0; item < setup->count; ++item)
    {
        MENU_ITEM *entry = &setup->items[item];
        if (serial_get_role() == 1 && !exchange_failed)
        {
            if (entry->help == &menu_help[HELP_CHANGE_DONE])
                entry->help = &menu_help[HELP_CHANGE];
            if (entry->help == &menu_help[HELP_CHANGE])
                entry->target = (peer_input.released & 0x40) ? first : NULL;
        }
        else
        {
            if (entry->help == &menu_help[HELP_CHANGE])
                entry->help = &menu_help[HELP_CHANGE_DONE];
            if (entry->help == &menu_help[HELP_CHANGE_DONE])
                entry->target = &menu_pages[menu_settings.game_type ? PAGE_BATTLE : PAGE_TOURNAMENT];
        }
    }
    if (serial_get_role() == 1)
        first->parent = &menu_pages[PAGE_ROOT];
    else
    {
        first->parent = &menu_pages[menu_settings.game_type ? PAGE_BATTLE : PAGE_TOURNAMENT];
        uint32 role = serial_get_role();
        MENU_PAGE *child = &menu_pages[menu_settings.game_type ? PAGE_BATTLE : PAGE_TOURNAMENT];
        child->parent = role ? &menu_pages[PAGE_ROOT] : setup;
    }
    uint32 page_index = 0;
    XASSERT(menu_settings.local_players <= 4);
    while ((sint32)page_index < (sint32)(menu_settings.local_players - 1))
    {
        MENU_PAGE *page = &menu_pages[PAGE_PLAYER_1 + page_index];
        for (uint32 item = 0; item < page->count; ++item)
        {
            MENU_ITEM *row = &page->items[item];
            if (menu_vehicle_category(row->target) || row->target == &menu_pages[PAGE_START])
                row->target = &menu_pages[PAGE_PLAYER_1 + page_index + 1];
        }
        if (page_index > 0)
            page->parent = &menu_pages[PAGE_PLAYER_1 + page_index - 1];
        ++page_index;
    }
    MENU_PAGE *last = &menu_pages[PAGE_PLAYER_1 + page_index];
    for (uint32 item = 0; item < last->count; ++item)
    {
        MENU_ITEM *row = &last->items[item];
        if (menu_vehicle_category(row->target) || row->target == &menu_pages[PAGE_START])
            row->target = &menu_pages[PAGE_START];
    }
    return 0;
}

/* Original SCUS_942.49 0x8001E430, complete MIPS and pseudocode reviewed */
uint32 sub_8001E430(GAME_OBJECT *vehicle, const sint16 *position, const sint16 *heading)
{
    FUNCTION_MARKER(0x8001E430, "SCUS_942.49");
    if (r_u32(0x800896DC))
    {
        w_u32(0x80089CE0, 1888);
        w_u32(0x80089CE4, 65536);
        w_u32(0x80089CD8, 256);
        w_u32(0x80089CDC, 1638);
        w_u32(0x8008A370, 31744);
        w_u32(0x8008A374, 31744);
        w_u32(0x8008A378, 12288);
        w_u32(0x8008A37C, 12288);
        w_u32(0x8008A380, 12288);
        w_u32(0x8008A384, 12288);
        w_u32(0x8008A388, 6144);
        w_u32(0x8008A38C, 0);
        w_u32(0x8008A390, 12288);
        w_u32(0x8008A398, 8192);
        w_u32(0x8008A39C, 8192);
        w_u32(0x8008A3A0, 6144);
        w_u32(0x8008A3A4, 6144);
        w_u32(0x8008A3A8, 6144);
        w_u32(0x8008A3AC, 6144);
        w_u32(0x8008A3B0, 2048);
        w_u32(0x8008A3B4, 0);
        w_u32(0x8008A3B8, 6144);
        w_u32(0x8008A2D0, 30720);
        w_u32(0x8008A2D4, 30720);
        w_u32(0x8008A2D8, 12288);
        w_u32(0x8008A2DC, 12288);
        w_u32(0x8008A2E0, 12288);
        w_u32(0x8008A2E4, 12288);
        w_u32(0x8008A2E8, 6144);
        w_u32(0x8008A2EC, 0);
        w_u32(0x8008A2F0, 12288);
        w_u32(0x8008A320, 8192);
        w_u32(0x800896DC, 0);
        w_u32(0x8008A324, 8192);
        w_u32(0x8008A328, 6144);
        w_u32(0x8008A32C, 6144);
        w_u32(0x8008A330, 6144);
        w_u32(0x8008A334, 6144);
        w_u32(0x8008A338, 2048);
        w_u32(0x8008A33C, 0);
        w_u32(0x8008A340, 6144);
        w_u32(0x8008A2F8, 3072);
        w_u32(0x8008A2FC, 3072);
        w_u32(0x8008A300, 3072);
        w_u32(0x8008A304, 3072);
        w_u32(0x8008A308, 3072);
        w_u32(0x8008A30C, 3072);
        w_u32(0x8008A310, 3072);
        w_u32(0x8008A314, 0);
        w_u32(0x8008A318, 3072);
        w_u32(0x8008A348, 1536);
        w_u32(0x8008A34C, 1536);
        w_u32(0x8008A350, 1536);
        w_u32(0x8008A354, 1536);
        w_u32(0x8008A358, 1536);
        w_u32(0x8008A35C, 1536);
        w_u32(0x8008A360, 1536);
        w_u32(0x8008A364, 0);
        w_u32(0x8008A368, 1536);
        w_u32(0x8008A3C0, 0);
        w_u32(0x8008A3C4, 0);
        w_u32(0x8008A3C8, 0);
        w_u32(0x8008A3CC, 48);
        w_u32(0x8008A3D0, 48);
        w_u32(0x8008A3D4, 0);
        w_u32(0x8008A3D8, 0);
        w_u32(0x8008A3DC, 0);
        w_u32(0x8008A3E0, 0);
    }
    if (cheat_enabled(22))
    {
        for (uint32 index = 0; index < 9; ++index)
        {
            uint32 offset = 4 * index;
            uint32 value = r_u32(0x8008A388);
            w_u32(0x8008A370 + offset, value);
            value = r_u32(0x8008A3B0);
            w_u32(0x8008A398 + offset, value);
            value = r_u32(0x8008A2E8);
            w_u32(0x8008A2D0 + offset, value);
            value = r_u32(0x8008A338);
            w_u32(0x8008A320 + offset, value);
            value = r_u32(0x8008A310);
            w_u32(0x8008A2F8 + offset, value);
            value = r_u32(0x8008A360);
            w_u32(0x8008A348 + offset, value);
            value = r_u32(0x8008A3D8);
            w_u32(0x8008A3C0 + offset, value);
        }
    }
    w_u32(vehicle + 1592, vehicle->vehicle.profile->wheel_size);
    w_u32(vehicle + 1704, vehicle->vehicle.profile->wheel_size);
    w_u32(vehicle + 1816, vehicle->vehicle.profile->wheel_size);
    w_u32(vehicle + 1928, vehicle->vehicle.profile->wheel_size);
    w_u32(vehicle + 2376, vehicle->vehicle.profile->particle_size);
    w_u32(vehicle + 2264, vehicle->vehicle.profile->particle_size);
    w_u32(vehicle + 2152, vehicle->vehicle.profile->particle_size);
    w_u32(vehicle + 2040, vehicle->vehicle.profile->particle_size);
    if (position)
    {
        w_u32(vehicle + 1556, position[0]);
        w_u32(vehicle + 1560, position[1]);
        sint32 input_z = position[2];
        uint32 y = r_u32(vehicle + 1560);
        w_u32(vehicle + 1564, input_z);
        uint32 x = r_u32(vehicle + 1556);
        uint32 z = r_u32(vehicle + 1564);
        w_u32(vehicle + 1572, y);
        w_u32(vehicle + 1568, x);
        w_u32(vehicle + 1576, z);
    }
    if (heading)
    {
        uint32 axis = (uint16)heading[2];
        w_u16(vehicle + 1542, 0);
        w_u16(vehicle + 1536, axis);
        axis = (uint16)heading[0];
        w_u16(vehicle + 1538, 0);
        w_u16(vehicle + 1544, 4096);
        w_u16(vehicle + 1550, 0);
        w_u16(vehicle + 1548, 0 - axis);
        axis = (uint16)heading[0];
        w_u16(vehicle + 1546, 0);
        w_u16(vehicle + 1540, axis);
        axis = (uint16)heading[2];
        w_u16(vehicle + 1552, axis);
    }
    for (uint32 index = 0; index < 2; ++index)
    {
        vehicle->vehicle.wheels[index].steered = 1;
    }
    sint32 coefficient = vehicle->vehicle.profile->drive_force;
    vehicle->vehicle.rotation_scale = 4;
    sint32 divisor = vehicle->vehicle.profile->mass;
    sint32 ratio = divisor ? 0x40000000 / divisor : -1;
    vehicle->vehicle.travel_scale = ratio;
    divisor = sub_80015684(coefficient, ratio, 18);
    ratio = divisor ? 0x40000000 / divisor : -1;
    vehicle->vehicle.travel_scale = ratio / 2;
    sint32 mode = vehicle->vehicle.profile->drive_mode;
    if (!mode)
    {
        sint32 count = (sint32)vehicle->vehicle.rotation_scale;
        vehicle->vehicle.wheels[0].driven = 1;
        vehicle->vehicle.wheels[1].driven = 1;
        vehicle->vehicle.wheels[2].driven = 1;
        vehicle->vehicle.wheels[3].driven = 1;
        sint32 scale = (sint32)vehicle->vehicle.travel_scale;
        vehicle->vehicle.rotation_scale = count / 4;
        sint32 result = scale / 4;
        vehicle->vehicle.travel_scale = result;
        return result;
    }
    if (mode == 1 || mode == -1)
    {
        sint32 count = (sint32)vehicle->vehicle.rotation_scale;
        vehicle->vehicle.wheels[0].driven = mode == 1;
        vehicle->vehicle.wheels[1].driven = mode == 1;
        vehicle->vehicle.wheels[2].driven = mode == -1;
        vehicle->vehicle.wheels[3].driven = mode == -1;
        sint32 scale = (sint32)vehicle->vehicle.travel_scale;
        vehicle->vehicle.rotation_scale = count / 2;
        sint32 result = scale / 2;
        vehicle->vehicle.travel_scale = result;
        return result;
    }
    return 1;
}
