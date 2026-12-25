#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* canonical SCUS_942.49 0x80045CF4; complete MIPS and pseudocode reviewed */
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
        uint32 total = match_settings.participant_count;
        uint32 type = match_settings.vehicle_types[total];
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
        uint32 players = match_settings.human_players;
        uint32 others = match_settings.tournament.allies;
        if ((sint32)(players + others) >= 2)
            return 0;
        uint32 difficulty = match_settings.difficulty;
        stage = match_settings.stage;
        uint32 type = match_settings.vehicle_types[0];
        password_generate(difficulty, stage + 1, type, buttons);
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

uint32 hud_draw_status_lines(const HUD_FONT *font, const char *const *lines, sint32 count)
{
    FUNCTION_MARKER(0x80045CD0, "SCUS_942.49");
    return hud_draw_centered_lines(font, lines, count, 120);
}
