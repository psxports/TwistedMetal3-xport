#include "game.h"
#include "psx_spu.h"

MENU_PAGE *menu_configure_player(uint32 player);
uint32 menu_adjust_remote_players(void);
uint32 menu_configure_opponent(uint32 index);
uint32 menu_copy_background(void);
uint32 menu_limit_players_to_controllers(void);
uint32 menu_skip_locked_vehicles(uint32 controller, uint32 player);

void menu_update_password(void)
{
    FUNCTION_MARKER(0x80051320, "SCUS_942.49");
    menu_enter_password(menu_state.password_count, menu_state.page);
}

MENU_PAGE *menu_route_new_game(void)
{
    FUNCTION_MARKER(0x800517F8, "SCUS_942.49");
    MENU_PAGE *target = serial_is_ready() ? &menu_pages[PAGE_LINK] : &menu_pages[PAGE_NEW_GAME];
    MENU_PAGE *menu = menu_state.page;
    menu->items[menu->selected].target = target;
    return target;
}

void menu_wait_for_link(void)
{
    FUNCTION_MARKER(0x80051878, "SCUS_942.49");
    MENU_PAGE *menu = menu_state.page;
    menu->items[0].target = NULL;
    if (serial_handshake(0x45, 1) == 1)
    {
        menu = menu_state.page;
        uint32 controller = menu_controller;
        menu->items[0].target = &menu_pages[PAGE_NEW_GAME];
        PAD_INPUT *input = &pad_inputs[controller];
        input->released = (uint16)(input->released | 0x40);
    }
}

void menu_wait_for_start(void)
{
    FUNCTION_MARKER(0x800518E8, "SCUS_942.49");
    menu_state.page->items[0].target = NULL;
    if (serial_get_role() == 2)
    {
        uint32 first = VSync(-1);
        uint32 second = VSync(-1);
        uint32 third = VSync(-1);
        uint32 fourth = VSync(-1);
        uint32 fifth = VSync(-1);
        menu_settings.random_seed = first * second * third * fourth * fifth;
    }
    if (serial_handshake(0x47, 1) != 1)
        return;
    uint32 outgoing = serial_get_role() == 2 ? 4 : 0;
    uint32 incoming = serial_get_role() != 2 ? 4 : 0;
    if (serial_transfer(&menu_settings.game_type, outgoing, &menu_settings.game_type, incoming) != 1)
        return;
    if (serial_transfer(&menu_settings.local_players, 4, &menu_settings.remote_players, 4) != 1)
        return;
    outgoing = serial_get_role() == 2 ? 4 : 0;
    incoming = serial_get_role() != 2 ? 4 : 0;
    if (serial_transfer(&menu_settings.difficulty, outgoing, &menu_settings.difficulty, incoming) != 1)
        return;
    outgoing = serial_get_role() == 2 ? 4 : 0;
    incoming = serial_get_role() != 2 ? 4 : 0;
    if (serial_transfer(&menu_settings.random_seed, outgoing, &menu_settings.random_seed, incoming) != 1)
        return;
    outgoing = menu_settings.local_players << 2;
    incoming = menu_settings.remote_players << 2;
    if (menu_settings.local_players > 4 || menu_settings.remote_players > 4)
        game_fail("Invalid Link roster size");
    if (serial_transfer(menu_settings.vehicle_types, outgoing, menu_settings.vehicle_types + menu_settings.local_players, incoming) != 1)
        return;
    if (serial_transfer(menu_settings.players, menu_settings.local_players * 144, menu_settings.players + menu_settings.local_players, menu_settings.remote_players * 144) != 1)
        return;
    if (serial_transfer_game_type_settings() != 1)
        return;
    uint32 enabled;
    for (uint32 feature = 0; feature < CHEAT_COUNT; ++feature)
    {
        enabled = cheat_enabled(feature);
        outgoing = serial_get_role() == 2 ? 4 : 0;
        incoming = serial_get_role() != 2 ? 4 : 0;
        if (!serial_transfer(&enabled, outgoing, &enabled, incoming))
            return;
        if (serial_get_role() == 1)
        {
            if (enabled)
                cheat_enable(feature);
            else
                cheat_disable(feature);
        }
    }
    MENU_PAGE *menu = menu_state.page;
    uint32 controller = menu_controller;
    menu->items[0].target = &menu_pages[PAGE_START];
    PAD_INPUT *input = &pad_inputs[controller];
    input->released = (uint16)(input->released | 0x40);
}

uint32 menu_limit_players_to_controllers(void)
{
    FUNCTION_MARKER(0x80051C04, "SCUS_942.49");
    uint32 limit;
    if (menu_settings.game_type == 1)
        limit = 4;
    else
    {
        if ((sint32)menu_settings.remote_players >= 2)
            menu_settings.remote_players = 1;
        limit = 2 - menu_settings.remote_players;
    }
    if ((sint32)limit <= 0)
        limit = 1;
    if ((sint32)limit < (sint32)menu_settings.local_players)
        menu_settings.local_players = limit;
    sint32 available = 0;
    while (available < 4)
    {
        if (pad_inputs[available].disconnected_frames)
            break;
        ++available;
    }
    if ((sint32)menu_settings.local_players >= available + 1)
        menu_settings.local_players = available ? available : 1;
    if (menu_settings.game_type != 1)
        return 1;
    uint32 result = (sint32)(menu_settings.local_players + menu_settings.remote_players) < 2;
    if (!result)
        menu_settings.opponents = 0;
    return result;
}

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
    menu_limit_players_to_controllers();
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
        menu_limit_players_to_controllers();
        if (serial_get_role() == 1)
        {
            uint32 released = peer_input.released;
            setup->parent = NULL;
            if (released & 0x40)
            {
                controller = menu_controller;
                input = &pad_inputs[controller];
                input->released = (uint16)(input->released | 0x40);
            }
            else if (peer_input.pressed & 0x10)
            {
                controller = menu_controller;
                input = &pad_inputs[controller];
                uint32 held = input->buttons;
                uint32 pressed = input->pressed;
                input->idle_frames = 0;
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

uint32 menu_adjust_game_type(void)
{
    FUNCTION_MARKER(0x80052280, "SCUS_942.49");
    uint32 result = menu_adjust_value(menu_settings.game_type, 0, 1, 1);
    menu_settings.game_type = result;
    return result;
}

uint32 menu_player_capacity(void)
{
    FUNCTION_MARKER(0x8005230C, "SCUS_942.49");
    uint32 limit;
    sint32 available = 0;
    const PAD_INPUT *controller = pad_inputs;

    if (menu_settings.game_type == 1)
        limit = 4;
    else
        limit = 2 - menu_settings.remote_players;
    while (available < 4)
    {
        if (controller->disconnected_frames)
            break;
        ++available;
        ++controller;
    }
    if ((sint32)limit < available + 1)
        return limit;
    return available > 0 ? available : 1;
}

uint32 menu_adjust_local_players(void)
{
    FUNCTION_MARKER(0x80052388, "SCUS_942.49");
    uint32 maximum = menu_player_capacity();
    uint32 result = menu_adjust_value(menu_settings.local_players, 1, maximum, 1);
    menu_settings.local_players = result;
    return result;
}

uint32 menu_adjust_difficulty(void)
{
    FUNCTION_MARKER(0x800524B8, "SCUS_942.49");
    uint32 result = menu_adjust_value(menu_settings.difficulty, 0, 2, 1);
    menu_settings.difficulty = result;
    return result;
}

uint32 menu_adjust_remote_players(void)
{
    FUNCTION_MARKER(0x80052540, "SCUS_942.49");
    if ((sint32)menu_settings.remote_players >= 2)
        menu_settings.remote_players = 1;
    uint32 value = menu_adjust_value(menu_settings.remote_players, 0, 1, 1);
    menu_settings.remote_players = value;
    return value;
}

uint32 menu_configure_tournament(void)
{
    FUNCTION_MARKER(0x800525E4, "SCUS_942.49");
    MENU_PAGE *player = &menu_pages[PAGE_PLAYER_1];
    MENU_PAGE *tournament = &menu_pages[PAGE_TOURNAMENT];
    MENU_PAGE *ally = &menu_pages[PAGE_ALLY];
    MENU_PAGE *start = &menu_pages[PAGE_START];
    menu_controller = 0;
    if (!menu_allows_allies())
        menu_settings.tournament.allies = 0;
    if (!menu_allows_shared_lives())
        menu_settings.tournament.shared_lives = 0;

    uint32 selected = 0;
    for (uint32 index = 0; index < player->count; ++index)
    {
        MENU_PAGE *target = player->items[index].target;
        if (menu_vehicle_category(target) || target == start)
        {
            selected = index;
            break;
        }
    }
    for (uint32 index = 0; index < tournament->count; ++index)
    {
        MENU_ITEM *row = &tournament->items[index];
        if (menu_vehicle_category(row->target) || row->target == start)
        {
            if ((sint32)menu_settings.tournament.allies > 0)
                row->target = ally;
            else
            {
                row->target = menu_settings.tournament.password_entered ? player->items[selected].target : player;
                row->target->parent = tournament;
            }
        }
    }
    for (uint32 index = 0; index < ally->count; ++index)
    {
        MENU_ITEM *row = &ally->items[index];
        if ((menu_vehicle_category(row->target) || row->target == start) && (sint32)menu_settings.tournament.allies > 0)
        {
            row->target = menu_settings.tournament.password_entered ? player->items[selected].target : player;
            row->target->parent = ally;
        }
    }
    return 0;
}

uint32 menu_allows_allies(void)
{
    FUNCTION_MARKER(0x80052874, "SCUS_942.49");
    if ((sint32)(menu_settings.local_players + menu_settings.remote_players) < 2)
        return 1;
    return cheat_enabled(5) != 0;
}

uint32 menu_adjust_allies(void)
{
    FUNCTION_MARKER(0x800528CC, "SCUS_942.49");
    uint32 result = menu_adjust_value(menu_settings.tournament.allies, 0, 1, 1);
    menu_settings.tournament.allies = result;
    return result;
}

uint32 menu_allows_shared_lives(void)
{
    FUNCTION_MARKER(0x80052978, "SCUS_942.49");
    return (sint32)(menu_settings.local_players + menu_settings.remote_players + menu_settings.tournament.allies) >= 2;
}

uint32 menu_adjust_shared_lives(void)
{
    FUNCTION_MARKER(0x800529A0, "SCUS_942.49");
    uint32 result = menu_adjust_value(menu_settings.tournament.shared_lives, 0, 1, 1);
    menu_settings.tournament.shared_lives = result;
    return result;
}

uint32 menu_adjust_stage(void)
{
    FUNCTION_MARKER(0x80052A4C, "SCUS_942.49");
    uint32 value = menu_adjust_value(menu_settings.stage, 0, 7, 1);
    menu_settings.stage = value;
    return value;
}

uint32 menu_adjust_stage_rotation(void)
{
    FUNCTION_MARKER(0x800534E0, "SCUS_942.49");
    uint32 value = menu_adjust_value(menu_settings.battle.rotate_stages, 0, 1, 1);
    menu_settings.battle.rotate_stages = value;
    return value;
}

uint32 menu_adjust_battle_limit(void)
{
    FUNCTION_MARKER(0x8005356C, "SCUS_942.49");
    uint32 value = menu_settings.battle.limit;
    value = menu_adjust_value(value, menu_settings.battle.count_wins == 1, 99, 1);
    menu_settings.battle.limit = value;
    return value;
}

uint32 menu_adjust_win_counting(void)
{
    FUNCTION_MARKER(0x8005370C, "SCUS_942.49");
    uint32 mode = menu_settings.battle.count_wins;
    if (mode == 1 && !menu_settings.battle.limit)
        menu_settings.battle.limit = mode;
    mode = menu_adjust_value(menu_settings.battle.count_wins, 0, 1, 1);
    menu_settings.battle.count_wins = mode;
    return mode;
}

uint32 menu_adjust_opponent_count(void)
{
    FUNCTION_MARKER(0x800537C4, "SCUS_942.49");
    uint32 minimum = 0;
    if (menu_settings.local_players + menu_settings.remote_players == 1)
        minimum = cheat_enabled(21) == 0;
    uint32 value = menu_settings.opponents;
    value = menu_adjust_value(value, minimum, 8 - (menu_settings.local_players + menu_settings.remote_players), 1);
    menu_settings.opponents = value;
    return value;
}

uint32 menu_has_opponents(void)
{
    FUNCTION_MARKER(0x80053984, "SCUS_942.49");
    return (sint32)menu_settings.opponents > 0;
}

uint32 menu_adjust_opponent_selection(void)
{
    FUNCTION_MARKER(0x80053994, "SCUS_942.49");
    uint32 value = menu_adjust_value(menu_settings.battle.opponent_selection, 0, 2, 1);
    menu_settings.battle.opponent_selection = value;
    return value;
}

uint32 menu_skip_locked_vehicles(uint32 controller, uint32 player)
{
    FUNCTION_MARKER(0x80053A3C, "SCUS_942.49");
    uint32 step = (pad_inputs[controller].pressed & 0x8000) ? 0xFFFFFFFF : 1;
    XASSERT(player < 16);
    uint32 *selection = &menu_settings.vehicle_types[player];
    uint32 vehicle;

    for (;;)
    {
        vehicle = *selection;
        if (vehicle == 11)
        {
            if (!cheat_enabled(3))
                goto advance;
            vehicle = *selection;
        }
        if (vehicle == 7)
        {
            if (!cheat_enabled(4))
                goto advance;
        }
        vehicle = *selection;
        if (vehicle - 14 >= 2)
            return 0;
    advance:
        vehicle = *selection + step;
        *selection = vehicle;
        if (vehicle >= 16)
            *selection = 0;
    }
}

uint32 menu_cycle_opponent_vehicle(void)
{
    FUNCTION_MARKER(0x80053B1C, "SCUS_942.49");
    uint32 local = menu_settings.local_players;
    uint32 remote = menu_settings.remote_players;
    uint32 selected = menu_state.opponent;
    XASSERT(local + remote + selected < 16);
    uint32 *field = &menu_settings.vehicle_types[local + remote + selected];
    uint32 value = menu_adjust_value(*field, 0, 15, 1);
    uint32 controller = menu_controller;
    *field = value;
    uint32 direction = (pad_inputs[controller].pressed & 0x8000) ? 0xFFFFFFFF : 1;
    if (value - 14 < 2)
    {
        do
        {
            uint32 next = *field + direction;
            *field = next;
            if (next >= 16)
                *field = 0;
            value = *field;
        } while (value - 14 < 2);
    }
    return 0;
}

uint32 menu_select_opponent_vehicle(void)
{
    FUNCTION_MARKER(0x80053BF8, "SCUS_942.49");
    menu_cycle_opponent_vehicle();
    return menu_skip_locked_vehicles(menu_controller, menu_settings.local_players + menu_settings.remote_players + menu_state.opponent);
}

uint32 menu_select_player_vehicle(void)
{
    FUNCTION_MARKER(0x80053E14, "SCUS_942.49");
    uint32 controller;
    uint32 value;

    if (menu_settings.game_type == 0)
    {
        uint32 linked = menu_settings.tournament.password_entered;
        if (linked)
            return linked;
    }
    value = menu_adjust_value(menu_settings.vehicle_types[menu_controller], 0, 15, 1);
    controller = menu_controller;
    menu_settings.vehicle_types[controller] = value;
    return menu_skip_locked_vehicles(controller, controller);
}

uint32 menu_copy_background(void)
{
    FUNCTION_MARKER(0x80053EB4, "SCUS_942.49");
    PSX_RECT rectangle = {0, 240, 320, 240};
    sint32 result = MoveImage(&rectangle, 320, 0);
    if (result >= 0)
        sdk_gpu_submission_complete();
    return result;
}

uint32 menu_configure_ally(void)
{
    FUNCTION_MARKER(0x80053EF4, "SCUS_942.49");
    MENU_PAGE *menu = menu_state.page;
    menu_controller = 0;
    menu_state.opponent = 0;
    for (uint32 index = 0; index < menu->count; ++index)
    {
        MENU_PAGE *child = menu_pages[PAGE_ALLY].items[index].target;
        if (child && child != &menu_pages[PAGE_START])
            child->parent = &menu_pages[PAGE_ALLY];
    }
    return 0;
}

uint32 menu_configure_opponents(void)
{
    FUNCTION_MARKER(0x80053F60, "SCUS_942.49");
    uint32 total = menu_settings.local_players + menu_settings.remote_players;
    uint32 maximum = 8 - total;
    uint32 difference = menu_settings.opponents - maximum;
    uint32 count = maximum + ((sint32)difference < 0 ? difference : 0);
    menu_settings.opponents = count;
    if (total == 1 && !count && !cheat_enabled(21))
        menu_settings.opponents = total;
    MENU_PAGE *root = &menu_pages[PAGE_BATTLE];
    for (uint32 item = 0; item < root->count; ++item)
    {
        MENU_ITEM *entry = &root->items[item];
        if (!menu_vehicle_category(entry->target))
            continue;
        MENU_PAGE *player = &menu_pages[PAGE_PLAYER_1];
        if (menu_settings.battle.opponent_selection == 2 && (sint32)menu_settings.opponents > 0)
        {
            XASSERT(menu_settings.opponents <= 7);
            entry->target = &menu_pages[PAGE_OPPONENT_1];
            MENU_PAGE *last = entry->target;
            for (uint32 index = 1; index < menu_settings.opponents; ++index)
            {
                last->items[0].target = &menu_pages[PAGE_OPPONENT_1 + index];
                last = last->items[0].target;
            }
            last->items[0].target = player;
            player->parent = last;
        }
        else
        {
            entry->target = player;
            player->parent = root;
        }
    }
    return 0;
}

uint32 menu_configure_opponent(uint32 index)
{
    FUNCTION_MARKER(0x80054124, "SCUS_942.49");
    MENU_PAGE *menu = menu_state.page;
    menu_state.opponent = index;
    for (uint32 item = 0; item < menu->count; ++item)
    {
        MENU_PAGE *child = menu->items[item].target;
        if (child && child != &menu_pages[PAGE_START])
            child->parent = &menu_pages[PAGE_OPPONENT_1 + index];
    }
    return 0;
}

uint32 menu_configure_opponent_1(void)
{
    FUNCTION_MARKER(0x800541A4, "SCUS_942.49");
    return menu_configure_opponent(0);
}

uint32 menu_configure_opponent_2(void)
{
    FUNCTION_MARKER(0x800541C4, "SCUS_942.49");
    return menu_configure_opponent(1);
}

uint32 menu_configure_opponent_3(void)
{
    FUNCTION_MARKER(0x800541E4, "SCUS_942.49");
    return menu_configure_opponent(2);
}

uint32 menu_configure_opponent_4(void)
{
    FUNCTION_MARKER(0x80054204, "SCUS_942.49");
    return menu_configure_opponent(3);
}

uint32 menu_configure_opponent_5(void)
{
    FUNCTION_MARKER(0x80054224, "SCUS_942.49");
    return menu_configure_opponent(4);
}

uint32 menu_configure_opponent_6(void)
{
    FUNCTION_MARKER(0x80054244, "SCUS_942.49");
    return menu_configure_opponent(5);
}

uint32 menu_configure_opponent_7(void)
{
    FUNCTION_MARKER(0x80054264, "SCUS_942.49");
    return menu_configure_opponent(6);
}

MENU_PAGE *menu_configure_player(uint32 player)
{
    FUNCTION_MARKER(0x80054284, "SCUS_942.49");
    MENU_PAGE *menu = menu_state.page;
    menu_controller = player;
    for (uint32 index = 0; index < menu->count; ++index)
    {
        MENU_PAGE *child = menu->items[index].target;
        if (child && child != &menu_pages[PAGE_START])
            child->parent = &menu_pages[PAGE_PLAYER_1 + player];
    }
    selected_binding = 0;
    MENU_PAGE *settings = &menu_pages[PAGE_PLAYER_SETTINGS];
    settings->items[0].target = settings->parent;
    return settings;
}

MENU_PAGE *menu_configure_player_1(void)
{
    FUNCTION_MARKER(0x80054314, "SCUS_942.49");
    return menu_configure_player(0);
}

MENU_PAGE *menu_configure_player_2(void)
{
    FUNCTION_MARKER(0x80054334, "SCUS_942.49");
    return menu_configure_player(1);
}

MENU_PAGE *menu_configure_player_3(void)
{
    FUNCTION_MARKER(0x80054354, "SCUS_942.49");
    return menu_configure_player(2);
}

MENU_PAGE *menu_configure_player_4(void)
{
    FUNCTION_MARKER(0x80054374, "SCUS_942.49");
    return menu_configure_player(3);
}
