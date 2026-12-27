#include "game.h"
#include "psx_spu.h"

uint32 match_count_other_players(uint32 owner);
uint32 serial_transfer_battle_settings(void);
uint32 serial_transfer_tournament_settings(void);

/* Original SCUS_942.49 0x80015904, reviewed empty return body */
void match_end_noop(void)
{
    FUNCTION_MARKER(0x80015904, "SCUS_942.49");
}

uint32 timer_initialize(GAME_OBJECT *object, const uint32 *payload)
{
    FUNCTION_MARKER(0x8003614C, "SCUS_942.49");
    GAME_TIMER *timer = &object->timer;
    timer->remaining = payload[0];
    timer->action = (TIMER_ACTION)payload[1];
    timer->count = payload[2];
    if (timer->count > 8)
        game_fail("Invalid timer payload");
    for (uint32 index = 0; index < timer->count; ++index)
    {
        timer->arguments[index] = payload[index + 3];
    }
    return 1;
}

/* dispatch before requesting removal */
uint32 timer_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x800361A8, "SCUS_942.49");
    GAME_TIMER *timer = &object->timer;
    --timer->remaining;
    if ((sint32)timer->remaining > 0)
        return timer->remaining;
    uint32 count = timer->count;
    if (count <= 8)
    {
        uint32 arguments[8];
        for (uint32 index = 0; index < count; ++index)
        {
            arguments[index] = timer->arguments[index];
        }
        switch (timer->action)
        {
            case TIMER_REQUEST_MODE:
                XASSERT(count == 1);
                match_request_mode(arguments[0]);
                break;
            case TIMER_SET_FLAG:
                XASSERT(count == 2);
                match_set_timed_flag((MATCH_TIMED_FLAG)arguments[0], arguments[1]);
                break;
            case TIMER_GROUP_VISIBILITY:
                XASSERT(count == 3);
                if (arguments[0] >= terrain.sector_count)
                    game_fail("Invalid delayed sector visibility");
                world_set_stage_visibility(&terrain.sectors[arguments[0]], arguments[1], (uint8)arguments[2]);
                break;
            case TIMER_PLAY_MUSIC:
                XASSERT(count == 4 && arguments[0] == 2);
                music_play(arguments[0], (MUSIC_MODE)arguments[1], &arguments[2]);
                break;
            case TIMER_SPAWN_EFFECTS:
                XASSERT(count == 5);
                impact_burst((sint16)arguments[0], (sint16)arguments[1], (sint16)arguments[2], arguments[3], arguments[4]);
                break;
            case TIMER_SPAWN_VEHICLE:
                XASSERT(count == 8);
                match_spawn_vehicle(arguments[0], arguments[1], arguments[2], arguments[3], arguments[4], arguments[5], arguments[6], arguments[7]);
                break;
        }
    }
    return object_request_removal(object);
}

uint32 match_spawn_by_mode(void)
{
    FUNCTION_MARKER(0x800452C4, "SCUS_942.49");
    if (!match_settings.game_type)
        return match_spawn_initial_wave();
    if (match_settings.game_type == 1)
        return match_spawn_all();
    return 1;
}

uint32 match_draw_tournament_status(void)
{
    FUNCTION_MARKER(0x80045CF4, "SCUS_942.49");
    char text[64];
    const char *lines[4];
    uint16 buttons[16];
    char label[40];
    if (match_settings.tournament.boss_pending)
    {
        lines[0] = "PREPARE TO";
        lines[1] = text;
        uint32 type = match_settings.vehicle_types[match_settings.participant_count];
        const char *name = vehicle_names[type];
        game_format(text, sizeof(text), "BATTLE %s", name);
        return hud_draw_status_lines(&title_font, lines, 2);
    }
    if (match_settings.tournament.completed)
    {
        uint32 players = match_settings.human_players;
        uint32 others = match_settings.tournament.allies;
        lines[0] = "YOU WON TWISTED METAL!";
        if (players + others == 1)
        {
            if (match_settings.difficulty)
                return hud_draw_status_lines(&title_font, lines, 1);
            lines[1] = "PLAY A HARDER DIFFICULTY";
            lines[2] = "TO SEE ENDING MOVIES";
            return hud_draw_status_lines(&title_font, lines, 3);
        }
        lines[1] = "PLAY SINGLE PLAYER";
        if (match_settings.difficulty)
        {
            lines[2] = "TO SEE ENDING MOVIES";
            return hud_draw_status_lines(&title_font, lines, 3);
        }
        lines[2] = "ON A HARDER DIFFICULTY";
        lines[3] = "TO SEE ENDING MOVIES";
        return hud_draw_status_lines(&title_font, lines, 4);
    }
    if (match_settings.tournament.stage_cleared)
    {
        uint32 stage = match_settings.stage + 1;
        lines[0] = "PREPARE FOR";
        if (stage == 7)
            lines[1] = "THE FINAL BATTLE";
        else
            lines[1] = stage_names[stage];
        hud_draw_status_lines(&title_font, lines, 2);
        if ((sint32)(match_settings.human_players + match_settings.tournament.allies) >= 2)
            return 0;
        password_generate(match_settings.difficulty, match_settings.stage + 1, match_settings.vehicle_types[0], buttons);
        uint32 button = buttons[0];
        label[0] = 0;
        if (button)
        {
            uint32 index = 0;
            do
            {
                button = buttons[index];
                uint32 mode = pad_inputs[0].profile;
                const char *name = controls_icon_label(button, mode);
                if (name)
                    strcat(label, name);
                ++index;
            } while (buttons[index]);
        }
        return hud_draw_text(label, &button_font, 160, 180, frame_render.draw->ordering, 4);
    }
    uint32 regeneration = match_settings.tournament.regeneration_notice;
    if (!regeneration)
        return regeneration;
    lines[0] = "REGENERATION";
    lines[1] = "ACTIVATED";
    return hud_draw_status_lines(&title_font, lines, 2);
}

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
                uint32 pulse = rsin((clock & 0xFFF) << 8);
                pulse += pulse >> 31;
                pulse = ((sint32)pulse >> 1) + 4096;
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
        if ((match_get_iteration() / 15 & 1) == 0)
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

uint32 match_draw_status(void)
{
    FUNCTION_MARKER(0x80046694, "SCUS_942.49");
    if (serial_get_role() && match_settings.remote_players && match_settings.link_error)
    {
        static const char *const time_error[] = {"GAME OUT OF", "TIME SYNC -", "INVALIDATING"};
        static const char *const random_error[] = {"GAME OUT OF", "RANDOM SYNC -", "INVALIDATING"};
        const char *const *lines = match_settings.link_error == 1 ? time_error : random_error;
        hud_draw_status_lines(&title_font, lines, 3);
        FRAME_PACKETS *draw = frame_render.draw;
        AddPrim(draw->ordering, &draw->menu.overlay[0]);
        AddPrim(draw->ordering, &draw->menu.overlay[1]);
        AddPrim(draw->ordering, &draw->menu.overlay_mode);
        return draw->ordering[0];
    }
    if (!match_settings.game_type)
        return match_draw_tournament_status();
    if (match_settings.game_type == 1)
        return match_draw_battle_results();
    return 1;
}

uint32 match_count_cpu_opponents(void)
{
    FUNCTION_MARKER(0x80046840, "SCUS_942.49");
    sint32 total = match_settings.registry.count;
    uint32 count = 0;
    if (total > 0)
    {
        uint32 index = 0;
        do
        {
            GAME_OBJECT *vehicle = match_settings.registry.vehicles[index];
            if (vehicle->vehicle.role == 2)
                ++count;
            ++index;
        } while ((sint32)index < total);
    }
    return count;
}

uint32 match_count_other_players(uint32 owner)
{
    FUNCTION_MARKER(0x8004689C, "SCUS_942.49");
    sint32 count = match_settings.registry.count;
    uint32 different = 0;
    for (sint32 index = 0; index < count; ++index)
    {
        GAME_OBJECT *player = match_settings.registry.vehicles[index];
        if (player->vehicle.player != owner)
            ++different;
    }
    return different;
}

uint32 match_count_opponents(uint32 player)
{
    FUNCTION_MARKER(0x800468F4, "SCUS_942.49");
    if (!match_settings.game_type)
        return match_count_cpu_opponents();
    if (match_settings.game_type == 1)
        return match_count_other_players(player);
    return 0xFFFFFFFF;
}

uint32 vehicle_is_registered(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x800470DC, "SCUS_942.49");
    sint32 count = match_settings.registry.count;
    for (uint32 index = 0; (sint32)index < count; ++index)
    {
        if (match_settings.registry.vehicles[index] == vehicle)
            return 1;
    }
    return 0;
}

uint32 serial_transfer_tournament_settings(void)
{
    FUNCTION_MARKER(0x80047128, "SCUS_942.49");
    uint32 outgoing = serial_get_role() == 2 ? 44 : 0;
    uint32 incoming = serial_get_role() != 2 ? 44 : 0;
    TOURNAMENT_SETTINGS *data = &menu_settings.tournament;
    return serial_transfer(data, outgoing, data, incoming);
}

uint32 serial_transfer_battle_settings(void)
{
    FUNCTION_MARKER(0x80047190, "SCUS_942.49");
    uint32 outgoing = serial_get_role() == 2 ? 44 : 0;
    uint32 incoming = serial_get_role() != 2 ? 44 : 0;
    BATTLE_SETTINGS *data = &menu_settings.battle;
    if (serial_transfer(data, outgoing, data, incoming) != 1)
        return 0;
    outgoing = serial_get_role() == 2 ? 4 : 0;
    incoming = serial_get_role() != 2 ? 4 : 0;
    if (serial_transfer(&menu_settings.stage, outgoing, &menu_settings.stage, incoming) != 1)
        return 0;
    outgoing = serial_get_role() == 2 ? 4 : 0;
    incoming = serial_get_role() != 2 ? 4 : 0;
    if (serial_transfer(&menu_settings.opponents, outgoing, &menu_settings.opponents, incoming) != 1)
        return 0;
    if (menu_settings.battle.opponent_selection != 2)
        return 1;
    outgoing = 0;
    if (serial_get_role() == 2)
        outgoing = menu_settings.opponents << 2;
    incoming = 0;
    if (serial_get_role() != 2)
        incoming = menu_settings.opponents << 2;
    uint32 players = menu_settings.local_players + menu_settings.remote_players;
    if (players > 8 || menu_settings.opponents > 8 - players)
        game_fail("Invalid Link opponent count");
    uint32 *vehicles = menu_settings.vehicle_types + players;
    return serial_transfer(vehicles, outgoing, vehicles, incoming) == 1;
}

uint32 serial_transfer_game_type_settings(void)
{
    FUNCTION_MARKER(0x80047314, "SCUS_942.49");
    if (!menu_settings.game_type)
        return serial_transfer_tournament_settings();
    if (menu_settings.game_type == 1)
        return serial_transfer_battle_settings();
    return 1;
}
