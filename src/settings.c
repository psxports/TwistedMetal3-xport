#include <stddef.h>

#include "game.h"

/* little-endian save and Link layouts */
_Static_assert(sizeof(AXIS_CALIBRATION) == 3 && sizeof(CONTROL_PROFILE) == 38 && offsetof(CONTROL_PROFILE, axes) == 26, "Control profile layout");
_Static_assert(sizeof(PLAYER_CONTROLS) == 128 && offsetof(PLAYER_CONTROLS, vibration) == 116 && offsetof(PLAYER_CONTROLS, camera) == 124, "Save control layout");
_Static_assert(sizeof(PLAYER_SETTINGS) == 144 && offsetof(PLAYER_SETTINGS, lives) == 128 && offsetof(PLAYER_SETTINGS, eliminated) == 140, "Link player layout");

MATCH_SETTINGS match_settings;
MATCH_SETTINGS menu_settings;

const uint16 cheat_codes[CHEAT_COUNT][6] = {
    {0x2000, 0x2000, 0x2000, 0x4000, 0x4000, 0x0000},
    {0x4000, 0x4000, 0x4000, 0x0040, 0x0040, 0x0000},
    {0x0040, 0x0040, 0x0040, 0x4000, 0x4000, 0x0000},
    {0x4000, 0x4000, 0x4000, 0x1000, 0x1000, 0x0000},
    {0x1000, 0x1000, 0x1000, 0x4000, 0x4000, 0x0000},
    {0x8000, 0x8000, 0x1000, 0x1000, 0x8000, 0x0000},
    {0x0080, 0x8000, 0x8000, 0x0080, 0x0080, 0x0000},
    {0x0020, 0x0010, 0x2000, 0x1000, 0x8000, 0x0000},
    {0x0020, 0x4000, 0x8000, 0x1000, 0x2000, 0x0000},
    {0x0008, 0x0008, 0x0004, 0x0004, 0x0004, 0x0000},
    {0x0004, 0x0004, 0x0008, 0x0008, 0x0008, 0x0000},
    {0x0008, 0x0004, 0x0008, 0x0004, 0x0004, 0x0000},
    {0x2000, 0x1000, 0x8000, 0x4000, 0x2000, 0x0000},
    {0x2000, 0x8000, 0x2000, 0x8000, 0x2000, 0x0000},
    {0x4000, 0x1000, 0x4000, 0x1000, 0x2000, 0x0000},
    {0x0020, 0x0010, 0x8000, 0x4000, 0x2000, 0x0000},
    {0x0020, 0x2000, 0x0010, 0x1000, 0x0400, 0x0000},
    {0x0400, 0x0400, 0x0008, 0x0008, 0x0008, 0x0000},
    {0x0400, 0x0008, 0x0400, 0x0008, 0x0400, 0x0000},
    {0x0400, 0x0004, 0x0008, 0x0400, 0x0400, 0x0000},
    {0x0008, 0x0004, 0x0400, 0x0400, 0x0008, 0x0000},
    {0x0080, 0x0010, 0x0010, 0x0010, 0x0010, 0x0000},
    {0x2000, 0x2000, 0x0080, 0x0080, 0x2000, 0x0000},
    {0x4000, 0x0040, 0x0040, 0x0040, 0x4000, 0x0000},
    {0x0008, 0x0040, 0x0080, 0x0004, 0x0400, 0x0000},
    {0x0008, 0x0400, 0x0400, 0x0400, 0x0004, 0x0000},
    {0x0200, 0x0008, 0x0200, 0x0400, 0x0010, 0x0000},
    {0x8000, 0x0008, 0x8000, 0x0400, 0x0020, 0x0000},
    {0x0200, 0x0200, 0x0001, 0x0002, 0x0400, 0x0000},
    {0x0400, 0x0400, 0x0400, 0x0400, 0x0400, 0x0000},
};
uint32 cheat_flags[CHEAT_COUNT];

const MENU_HELP menu_help[HELP_COUNT] = {
    [HELP_SELECT] = {1, {{"h", "SELECT"}}                                              },
    [HELP_QUIT] = {1, {{"c", "TO QUIT"}}                                             },
    [HELP_NEXT_MATCH] = {1, {{"h", "TO CONTINUE"}}                                         },
    [HELP_GAME_OVER] = {2, {{NULL, "GAME OVER"}, {"h", "TO CONTINUE"}}                    },
    [HELP_BACK] = {1, {{"c", "BACK"}}                                                },
    [HELP_SELECT_BACK] = {2, {{"h", "SELECT"}, {"c", "BACK"}}                               },
    [HELP_NEXT_BACK] = {2, {{"h", "NEXT"}, {"c", "BACK"}}                                 },
    [HELP_SELECT_CANCEL] = {2, {{"h", "SELECT"}, {"c", "CANCEL CHANGES"}}                     },
    [HELP_ACCEPT_CANCEL] = {2, {{"h", "ACCEPT CHANGES"}, {"c", "CANCEL CHANGES"}}             },
    [HELP_ADJUST_CANCEL] = {2, {{"j", "ADJUST"}, {"c", "CANCEL CHANGES"}}                     },
    [HELP_CHANGE] = {1, {{"j", "CHANGE"}}                                              },
    [HELP_CHANGE_BACK] = {2, {{"j", "CHANGE"}, {"c", "BACK"}}                               },
    [HELP_CHANGE_DONE] = {3, {{"j", "CHANGE"}, {"c", "BACK"}, {"h", "DONE"}}                },
    [HELP_DONE] = {2, {{"h", "DONE"}, {"c", "BACK"}}                                 },
    [HELP_CHANGE_CANCEL] = {2, {{"j", "CHANGE"}, {"c", "CANCEL CHANGES"}}                     },
    [HELP_BIND] = {4, {{"h", "ADD"}, {"p", "CLEAR"}, {"r", "DEFAULT"}, {"c", "BACK"}}},
    [HELP_CAPTURE] = {1, {{NULL, "HIT A BUTTON TO ADD"}}                                },
    [HELP_PASSWORD] = {1, {{NULL, "ENTER PASSWORD"}}                                     },
    [HELP_SCREEN] = {2, {{"ej", "CENTER SCREEN"}, {"c", "BACK"}}                       },
};

const MENU_DETAIL detail_controls_draw_bindings = {.draw_frame = controls_draw_bindings};
const MENU_DETAIL detail_controls_draw_vibration = {.render = controls_draw_vibration};
const MENU_DETAIL detail_controls_draw_compact_hud = {.render = controls_draw_compact_hud};
const MENU_DETAIL detail_password = {.draw_frame = menu_draw_password};
const MENU_DETAIL detail_game_type = {.draw = menu_draw_game_type};
const MENU_DETAIL detail_player_count = {.draw = menu_draw_player_count};
const MENU_DETAIL detail_difficulty = {.draw = menu_draw_difficulty};
const MENU_DETAIL detail_remote_players = {.render = menu_draw_remote_players};
const MENU_DETAIL detail_allies = {.draw = menu_draw_allies};
const MENU_DETAIL detail_shared_lives = {.draw = menu_draw_shared_lives};
const MENU_DETAIL detail_stage = {.render = menu_draw_stage};
const MENU_DETAIL detail_stage_rotation = {.render = menu_draw_stage_rotation};
const MENU_DETAIL detail_match_limit = {.render = menu_draw_match_limit};
const MENU_DETAIL detail_scoring = {.render = menu_draw_scoring};
const MENU_DETAIL detail_opponent_count = {.render = menu_draw_opponent_count};
const MENU_DETAIL detail_opponent_selection = {.draw = menu_draw_opponent_selection};
const MENU_DETAIL detail_opponent = {.draw = menu_draw_opponent};
const MENU_DETAIL detail_ally = {.draw = menu_draw_ally};
const MENU_DETAIL detail_vehicle = {.draw = menu_draw_player_vehicle};
const MENU_DETAIL detail_screen = {.draw_frame = menu_draw_screen_adjustment};
const MENU_DETAIL detail_settings_draw_sound_volume = {.draw = settings_draw_sound_volume};
const MENU_DETAIL detail_settings_draw_music_volume = {.draw = settings_draw_music_volume};
const MENU_DETAIL detail_settings_draw_dither = {.draw = settings_draw_dither};
const MENU_DETAIL detail_settings_draw_in_game_menu = {.draw = settings_draw_in_game_menu};
const MENU_DETAIL detail_settings_draw_frame_skip = {.draw = settings_draw_frame_skip};

MENU_PAGE menu_pages[PAGE_COUNT] = {
    [PAGE_ROOT] = {NULL,
                   0,  -1,
                   108, 10,
                   NULL,                              {.update = serial_disconnect},
                   4, 0,
                   {
                       {"NEW GAME", &menu_pages[PAGE_NEW_GAME], &menu_help[HELP_SELECT], {.route = menu_route_new_game}, 0, NULL, NULL},
                       {"PASSWORD", &menu_pages[PAGE_PASSWORD], &menu_help[HELP_SELECT], {0}, 0, NULL, NULL},
                       {"SETTINGS", &menu_pages[PAGE_SETTINGS], &menu_help[HELP_SELECT], {0}, 0, NULL, NULL},
                       {"CREDITS", &menu_pages[PAGE_CREDITS], &menu_help[HELP_SELECT], {0}, 0, NULL, NULL},
                   }           },
    [PAGE_WAIT_START] = {"WAITING FOR OTHER CONSOLE",
                   80, -1,
                   120, 10,
                   NULL,                              {.run = menu_wait_for_start},
                   1, -1,
                   {
                             {"", NULL, &menu_help[HELP_BACK], {0}, 1, NULL, NULL},
                         }     },
    [PAGE_WAIT_LINK] = {"WAITING FOR OTHER CONSOLE",
                   80, -1,
                   120, 10,
                   &menu_pages[PAGE_LINK],
                   {.run = menu_wait_for_link},
                   2, -1,
                   {
                            {"YES", NULL, &menu_help[HELP_BACK], {0}, 1, NULL, NULL},
                            {"NO", NULL, &menu_help[HELP_BACK], {0}, 1, NULL, NULL},
                        }      },
    [PAGE_LINK] = {"LINKED GAME?",
                   80, -1,
                   120, 10,
                   &menu_pages[PAGE_ROOT],
                   {0},
                   2, 0,
                   {
                       {"YES", &menu_pages[PAGE_WAIT_LINK], &menu_help[HELP_SELECT_BACK], {0}, 1, NULL, NULL},
                       {"NO", &menu_pages[PAGE_NEW_GAME], &menu_help[HELP_SELECT_BACK], {0}, 1, NULL, NULL},
                   }           },
    [PAGE_NEW_GAME] = {"NEW GAME",
                   40, 20,
                   80,  10,
                   &menu_pages[PAGE_ROOT],
                   {.update = menu_configure_players},
                   3, 0,
                   {
                           {"GAME TYPE", &menu_pages[PAGE_TOURNAMENT], &menu_help[HELP_CHANGE_DONE], {.update = menu_adjust_game_type}, 1, &detail_game_type, menu_can_edit_match_rules},
                           {"PLAYERS", &menu_pages[PAGE_TOURNAMENT], &menu_help[HELP_CHANGE_DONE], {.update = menu_adjust_local_players}, 1, &detail_player_count, NULL},
                           {"DIFFICULTY", &menu_pages[PAGE_TOURNAMENT], &menu_help[HELP_CHANGE_DONE], {.update = menu_adjust_difficulty}, 1, &detail_difficulty, menu_can_edit_match_rules},
                       }       },
    [PAGE_TOURNAMENT] = {"TOURNAMENT",
                   40, 20,
                   80,  10,
                   &menu_pages[PAGE_NEW_GAME],
                   {.update = menu_configure_tournament},
                   2, 0,
                   {
                             {"CPU ALLY", &menu_pages[PAGE_PLAYER_1], &menu_help[HELP_CHANGE_DONE], {.update = menu_adjust_allies}, 1, &detail_allies, menu_allows_allies},
                             {"POOL LIVES", &menu_pages[PAGE_PLAYER_1], &menu_help[HELP_CHANGE_DONE], {.update = menu_adjust_shared_lives}, 1, &detail_shared_lives, menu_allows_shared_lives},
                         }     },
    [PAGE_ALLY] = {"ALLY",
                   30, 20,
                   165, 10,
                   &menu_pages[PAGE_TOURNAMENT],
                   {.update = menu_configure_ally},
                   2, 0,
                   {
                       {"VEHICLE", &menu_pages[PAGE_PLAYER_1], &menu_help[HELP_CHANGE_DONE], {.update = menu_select_opponent_vehicle}, 1, &detail_ally, NULL},
                       {"INFO", &menu_pages[PAGE_INFO], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                   }           },
    [PAGE_BATTLE] = {"DEATHMATCH",
                   30, 20,
                   81,  10,
                   &menu_pages[PAGE_NEW_GAME],
                   {.update = menu_configure_opponents},
                   3, 0,
                   {
                         {"WORLD", &menu_pages[PAGE_PLAYER_1], &menu_help[HELP_CHANGE_DONE], {.update = menu_adjust_stage}, 1, &detail_stage, NULL},
                         {"CPU CARS", &menu_pages[PAGE_PLAYER_1], &menu_help[HELP_CHANGE_DONE], {.update = menu_adjust_opponent_count}, 1, &detail_opponent_count, NULL},
                         {"CUSTOM", &menu_pages[PAGE_CUSTOM], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                     }         },
    [PAGE_CUSTOM] = {"DEATHMATCH CUSTOM",
                   30, 20,
                   81,  10,
                   &menu_pages[PAGE_BATTLE],
                   {0},
                   4, 0,
                   {
                         {"CHOSEN WORLD", NULL, &menu_help[HELP_CHANGE_BACK], {.update = menu_adjust_stage_rotation}, 1, &detail_stage_rotation, NULL},
                         {"CPU CARS CHOSEN", NULL, &menu_help[HELP_CHANGE_BACK], {.update = menu_adjust_opponent_selection}, 1, &detail_opponent_selection, menu_has_opponents},
                         {"GAME ENDS WHEN", NULL, &menu_help[HELP_CHANGE_BACK], {.update = menu_adjust_battle_limit}, 1, &detail_match_limit, NULL},
                         {"      MATCHES ARE", NULL, &menu_help[HELP_CHANGE_BACK], {.update = menu_adjust_win_counting}, 1, &detail_scoring, NULL},
                     }         },
    [PAGE_OPPONENT_1] = {"OPPONENT 1",
                   30, 20,
                   165, 10,
                   &menu_pages[PAGE_BATTLE],
                   {.update = menu_configure_opponent_1},
                   2, 0,
                   {
                             {"VEHICLE", &menu_pages[PAGE_START], &menu_help[HELP_CHANGE_DONE], {.update = menu_cycle_opponent_vehicle}, 1, &detail_opponent, NULL},
                             {"INFO", &menu_pages[PAGE_INFO], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                         }     },
    [PAGE_OPPONENT_2] = {"OPPONENT 2",
                   30, 20,
                   165, 10,
                   &menu_pages[PAGE_BATTLE],
                   {.update = menu_configure_opponent_2},
                   2, 0,
                   {
                             {"VEHICLE", &menu_pages[PAGE_START], &menu_help[HELP_CHANGE_DONE], {.update = menu_cycle_opponent_vehicle}, 1, &detail_opponent, NULL},
                             {"INFO", &menu_pages[PAGE_INFO], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                         }     },
    [PAGE_OPPONENT_3] = {"OPPONENT 3",
                   30, 20,
                   165, 10,
                   &menu_pages[PAGE_BATTLE],
                   {.update = menu_configure_opponent_3},
                   2, 0,
                   {
                             {"VEHICLE", &menu_pages[PAGE_START], &menu_help[HELP_CHANGE_DONE], {.update = menu_cycle_opponent_vehicle}, 1, &detail_opponent, NULL},
                             {"INFO", &menu_pages[PAGE_INFO], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                         }     },
    [PAGE_OPPONENT_4] = {"OPPONENT 4",
                   30, 20,
                   165, 10,
                   &menu_pages[PAGE_BATTLE],
                   {.update = menu_configure_opponent_4},
                   2, 0,
                   {
                             {"VEHICLE", &menu_pages[PAGE_START], &menu_help[HELP_CHANGE_DONE], {.update = menu_cycle_opponent_vehicle}, 1, &detail_opponent, NULL},
                             {"INFO", &menu_pages[PAGE_INFO], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                         }     },
    [PAGE_OPPONENT_5] = {"OPPONENT 5",
                   30, 20,
                   165, 10,
                   &menu_pages[PAGE_BATTLE],
                   {.update = menu_configure_opponent_5},
                   2, 0,
                   {
                             {"VEHICLE", &menu_pages[PAGE_START], &menu_help[HELP_CHANGE_DONE], {.update = menu_cycle_opponent_vehicle}, 1, &detail_opponent, NULL},
                             {"INFO", &menu_pages[PAGE_INFO], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                         }     },
    [PAGE_OPPONENT_6] = {"OPPONENT 6",
                   30, 20,
                   165, 10,
                   &menu_pages[PAGE_BATTLE],
                   {.update = menu_configure_opponent_6},
                   2, 0,
                   {
                             {"VEHICLE", &menu_pages[PAGE_START], &menu_help[HELP_CHANGE_DONE], {.update = menu_cycle_opponent_vehicle}, 1, &detail_opponent, NULL},
                             {"INFO", &menu_pages[PAGE_INFO], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                         }     },
    [PAGE_OPPONENT_7] = {"OPPONENT 7",
                   30, 20,
                   165, 10,
                   &menu_pages[PAGE_BATTLE],
                   {.update = menu_configure_opponent_7},
                   2, 0,
                   {
                             {"VEHICLE", &menu_pages[PAGE_START], &menu_help[HELP_CHANGE_DONE], {.update = menu_cycle_opponent_vehicle}, 1, &detail_opponent, NULL},
                             {"INFO", &menu_pages[PAGE_INFO], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                         }     },
    [PAGE_PLAYER_1] = {"PLAYER 1",
                   30, 20,
                   148, 10,
                   &menu_pages[PAGE_NEW_GAME],
                   {.route = menu_configure_player_1},
                   3, 0,
                   {
                           {"VEHICLE", &menu_pages[PAGE_START], &menu_help[HELP_CHANGE_DONE], {.update = menu_select_player_vehicle}, 1, &detail_vehicle, NULL},
                           {"INFO", &menu_pages[PAGE_INFO], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                           {"PLAYER SETTINGS", &menu_pages[PAGE_PLAYER_SETTINGS], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                       }       },
    [PAGE_PLAYER_2] = {"PLAYER 2",
                   30, 20,
                   148, 10,
                   &menu_pages[PAGE_NEW_GAME],
                   {.route = menu_configure_player_2},
                   3, 0,
                   {
                           {"VEHICLE", &menu_pages[PAGE_START], &menu_help[HELP_CHANGE_DONE], {.update = menu_select_player_vehicle}, 1, &detail_vehicle, NULL},
                           {"INFO", &menu_pages[PAGE_INFO], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                           {"PLAYER SETTINGS", &menu_pages[PAGE_PLAYER_SETTINGS], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                       }       },
    [PAGE_PLAYER_3] = {"PLAYER 3",
                   30, 20,
                   148, 10,
                   &menu_pages[PAGE_NEW_GAME],
                   {.route = menu_configure_player_3},
                   3, 0,
                   {
                           {"VEHICLE", &menu_pages[PAGE_START], &menu_help[HELP_CHANGE_DONE], {.update = menu_select_player_vehicle}, 1, &detail_vehicle, NULL},
                           {"INFO", &menu_pages[PAGE_INFO], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                           {"PLAYER SETTINGS", &menu_pages[PAGE_PLAYER_SETTINGS], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                       }       },
    [PAGE_PLAYER_4] = {"PLAYER 4",
                   30, 20,
                   148, 10,
                   &menu_pages[PAGE_NEW_GAME],
                   {.route = menu_configure_player_4},
                   3, 0,
                   {
                           {"VEHICLE", &menu_pages[PAGE_START], &menu_help[HELP_CHANGE_DONE], {.update = menu_select_player_vehicle}, 1, &detail_vehicle, NULL},
                           {"INFO", &menu_pages[PAGE_INFO], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                           {"PLAYER SETTINGS", &menu_pages[PAGE_PLAYER_SETTINGS], &menu_help[HELP_SELECT_BACK], {0}, 0, NULL, NULL},
                       }       },
    [PAGE_INFO] = {NULL,
                   0,  -1,
                   0,   10,
                   NULL,                              {.run = menu_show_portrait},
                   1, -1,
                   {
                       {"", NULL, NULL, {0}, 1, NULL, NULL},
                   }           },
    [PAGE_PLAYER_SETTINGS] = {"PLAYER SETTINGS",
                   30, 20,
                   70,  10,
                   NULL,                              {.run = controls_cancel_edits},
                   4, 0,
                   {
                                  {"ACCEPT CHANGES", NULL, &menu_help[HELP_ACCEPT_CANCEL], {.run = controls_confirm_edits}, 0, NULL, NULL},
                                  {"BUTTON SETTINGS", &menu_pages[PAGE_BUTTONS], &menu_help[HELP_SELECT_CANCEL], {0}, 1, NULL, NULL},
                                  {"VIBRATION", NULL, &menu_help[HELP_CHANGE_CANCEL], {.update = controls_toggle_vibration}, 1, &detail_controls_draw_vibration, NULL},
                                  {"ABBREVIATED DISPLAY", NULL, &menu_help[HELP_CHANGE_CANCEL], {.update = controls_toggle_compact_hud}, 1, &detail_controls_draw_compact_hud, NULL},
                              }},
    [PAGE_BUTTONS] = {"BUTTON SETTINGS",
                   30, -1,
                   70,  10,
                   &menu_pages[PAGE_PLAYER_SETTINGS],
                   {.run = controls_edit_binding},
                   1, -1,
                   {
                          {"", NULL, &menu_help[HELP_BIND], {0}, 1, &detail_controls_draw_bindings, NULL},
                      }        },
    [PAGE_PASSWORD] = {"PASSWORD",
                   80, -1,
                   120, 10,
                   &menu_pages[PAGE_ROOT],
                   {.run = menu_update_password},
                   1, -1,
                   {
                           {"", NULL, &menu_help[HELP_PASSWORD], {0}, 1, &detail_password, NULL},
                       }       },
    [PAGE_SETTINGS] = {"SETTINGS",
                   34, 20,
                   76,  10,
                   &menu_pages[PAGE_ROOT],
                   {.run = settings_cancel_edits},
                   7, 0,
                   {
                           {"ACCEPT CHANGES", &menu_pages[PAGE_ROOT], &menu_help[HELP_ACCEPT_CANCEL], {.run = settings_confirm_edits}, 0, NULL, NULL},
                           {"SOUND FX VOLUME", NULL, &menu_help[HELP_ADJUST_CANCEL], {.sound = settings_adjust_sound_volume}, 1, &detail_settings_draw_sound_volume, NULL},
                           {"MUSIC VOLUME", NULL, &menu_help[HELP_ADJUST_CANCEL], {.run = settings_adjust_music_volume}, 1, &detail_settings_draw_music_volume, NULL},
                           {"ADJUST SCREEN", &menu_pages[PAGE_SCREEN], &menu_help[HELP_SELECT_CANCEL], {0}, 0, NULL, NULL},
                           {"DITHERED DISPLAY", NULL, &menu_help[HELP_CHANGE_CANCEL], {.run = settings_toggle_dither}, 1, &detail_settings_draw_dither, NULL},
                           {"IN-GAME MENU", NULL, &menu_help[HELP_CHANGE_CANCEL], {.update = settings_toggle_in_game_menu}, 1, &detail_settings_draw_in_game_menu, NULL},
                           {"SKIP DISPLAY FRAMES", NULL, &menu_help[HELP_CHANGE_CANCEL], {.update = settings_toggle_frame_skip}, 1, &detail_settings_draw_frame_skip, NULL},
                       }       },
    [PAGE_SCREEN] = {"ADJUST SCREEN",
                   80, -1,
                   120, 10,
                   &menu_pages[PAGE_SETTINGS],
                   {.run = settings_adjust_screen},
                   1, -1,
                   {
                         {"", NULL, &menu_help[HELP_SCREEN], {0}, 1, &detail_screen, NULL},
                     }         },
    [PAGE_CREDITS] = {NULL,
                   0,  -1,
                   0,   10,
                   &menu_pages[PAGE_ROOT],
                   {.run = menu_show_credits},
                   1, -1,
                   {
                          {"", &menu_pages[PAGE_ROOT], NULL, {0}, 1, NULL, NULL},
                      }        },
};

MENU_STATE menu_state = {.page = &menu_pages[PAGE_ROOT], .back_enabled = 1, .entered = 1, .init_lighting = 1};

const char *const menu_yes_no_labels[2] = {"NO", "YES"};
const char *const menu_switch_labels[2] = {"OFF", "ON"};
const char *const menu_game_type_labels[2] = {"TOURNAMENT", "DEATHMATCH"};
const char *const menu_rotation_labels[2] = {"REPEATS", "ADVANCES"};
const char *const menu_score_labels[2] = {"PLAYED", "WON"};
const char *const menu_difficulty_labels[3] = {"CREAM PUFF", "TWISTED METAL", "PURE LUNACY"};
const char *const menu_opponent_selection_labels[3] = {"ONLY ONCE", "EVERY WORLD", "ONCE BY THE PLAYER"};
const char *const menu_binding_labels[12] = {"STEER LEFT", "STEER RIGHT", "BRAKE", "EMERGENCY BRAKE", "GAS", "REVERSE", "WEAPON SELECT UP", "WEAPON SELECT DOWN", "MACHINE GUNS", "USE SELECTED WEAPON", "TURBO", "LOOK BACK"};

uint32 selected_binding;
uint32 capturing_binding;
static GAME_OPTIONS saved_options;
static PLAYER_CONTROLS saved_controls[4];

void controls_set_alternate(PLAYER_CONTROLS *controls, uint32 preset)
{
    FUNCTION_MARKER(0x80043C0C, "SCUS_942.49");
    static const CONTROL_PROFILE presets[3] = {
        {0, {0x8000, 0x2000, 0x0080, 0x4000, 0x0040, 0x0010, 0x0008, 0x0004, 0x0002, 0x0001, 0x1000, 0x0020}, {{128, 16, 116}, {0, 0, 255}, {0, 0, 255}, {0, 0, 255}}         },
        {0, {0x8000, 0x2000, 0, 0x4000, 0, 0x0010, 0x0020, 0, 0x0008, 0x0004, 0x1000, 0},                     {{128, 16, 116}, {128, 16, 116}, {128, 16, 116}, {128, 16, 116}}},
        {0, {0x8000, 0x2000, 0x0080, 0x4000, 0x0040, 0x0410, 0x0008, 0x0004, 0x0002, 0x0001, 0x1000, 0x0220}, {{128, 32, 116}, {128, 32, 116}, {128, 32, 116}, {128, 32, 116}}},
    };
    if (preset < 3)
        controls->profiles[preset] = presets[preset];
}

void controls_set_defaults(PLAYER_CONTROLS *controls, uint32 preset)
{
    FUNCTION_MARKER(0x80043E2C, "SCUS_942.49");
    static const CONTROL_PROFILE presets[3] = {
        {0, {0x8000, 0x2000, 0, 0x0040, 0x1080, 0x4000, 0x0008, 0x0004, 0x0002, 0x0001, 0x0010, 0x0020}, {{128, 16, 116}, {0, 0, 255}, {0, 0, 255}, {0, 0, 255}}         },
        {0, {0x8000, 0x2000, 0, 0x4000, 0, 0x0010, 0x0020, 0, 0x0008, 0x0004, 0x1000, 0},                {{128, 16, 116}, {128, 16, 116}, {128, 16, 116}, {128, 16, 116}}},
        {0, {0x8000, 0x2000, 0, 0x0040, 0x1080, 0x4200, 0x0008, 0x0004, 0x0002, 0x0001, 0x0410, 0x0020}, {{128, 32, 116}, {128, 32, 116}, {128, 32, 116}, {128, 32, 116}}},
    };
    if (preset < 3)
        controls->profiles[preset] = presets[preset];
}

void controls_cancel_edits(void)
{
    FUNCTION_MARKER(0x8004F3C4, "SCUS_942.49");
    uint32 controller = menu_controller;
    if (pad_inputs[controller].pressed & 0x10)
        menu_settings.players[controller].controls = match_settings.players[controller].controls;
}

void controls_confirm_edits(void)
{
    FUNCTION_MARKER(0x8004F454, "SCUS_942.49");
    uint32 controller = menu_controller;
    if (pad_inputs[controller].released & 0x40)
        match_settings.players[controller].controls = menu_settings.players[controller].controls;
}

void settings_begin_edit(void)
{
    saved_options = menu_settings.options;
    menu_settings.options = match_settings.options;
    for (uint32 i = 0; i < 4; ++i)
    {
        saved_controls[i] = menu_settings.players[i].controls;
        menu_settings.players[i].controls = match_settings.players[i].controls;
    }
}

sint32 settings_changed(void)
{
    sint32 changed = menu_settings.options.screen_x != saved_options.screen_x || menu_settings.options.screen_y != saved_options.screen_y || menu_settings.options.sound_volume != saved_options.sound_volume || menu_settings.options.music_volume != saved_options.music_volume || menu_settings.options.dither != saved_options.dither || menu_settings.options.in_game_menu != saved_options.in_game_menu || menu_settings.options.skip_display_frames != saved_options.skip_display_frames;
    for (uint32 i = 0; i < 4; ++i)
    {
        if (memcmp(&menu_settings.players[i].controls, &saved_controls[i], sizeof(PLAYER_CONTROLS)))
            changed = 1;
    }
    return changed;
}

sint32 save_settings(void)
{
    uint8 payload[540];
    const uint32 values[] = {
        menu_settings.options.screen_x,
        menu_settings.options.screen_y,
        menu_settings.options.sound_volume,
        menu_settings.options.music_volume,
        menu_settings.options.dither,
        menu_settings.options.in_game_menu,
        menu_settings.options.skip_display_frames,
    };
    for (uint32 index = 0; index < 7; ++index)
    {
        uint32 value = values[index];
        payload[index * 4] = (uint8)value;
        payload[index * 4 + 1] = (uint8)(value >> 8);
        payload[index * 4 + 2] = (uint8)(value >> 16);
        payload[index * 4 + 3] = (uint8)(value >> 24);
    }
    for (uint32 controller = 0; controller < 4; ++controller)
    {
        memcpy(payload + 28 + controller * 128, &menu_settings.players[controller].controls, sizeof(PLAYER_CONTROLS));
    }
    return xport_save(payload, sizeof(payload));
}

sint32 load_settings(void)
{
    uint8 payload[540];
    sint32 loaded = xport_load(payload, sizeof(payload));
    if (loaded == 0)
        return 0;
    if (loaded != 540)
        return -1;
    uint32 values[7];
    for (uint32 index = 0; index < 7; ++index)
    {
        uint32 offset = index * 4;
        uint32 value = payload[offset] | (uint32)payload[offset + 1] << 8 | (uint32)payload[offset + 2] << 16 | (uint32)payload[offset + 3] << 24;
        values[index] = value;
    }
    match_settings.options = (GAME_OPTIONS){
        .screen_x = values[0],
        .screen_y = values[1],
        .sound_volume = values[2],
        .music_volume = values[3],
        .dither = values[4],
        .in_game_menu = values[5],
        .skip_display_frames = values[6],
    };
    for (uint32 controller = 0; controller < 4; ++controller)
    {
        memcpy(&match_settings.players[controller].controls, payload + 28 + controller * 128, sizeof(PLAYER_CONTROLS));
    }
    return 1;
}

void settings_initialize(void)
{
    FUNCTION_MARKER(0x80044018, "SCUS_942.49");
    match_settings.local_players = 1;
    match_settings.remote_players = 0;
    match_settings.opponents = 1;
    for (uint32 i = 0; i < 8; ++i)
    {
        match_settings.vehicle_types[7 - i] = 0;
    }
    match_settings.flow.requested_mode = 4;
    match_settings.options.sound_volume = 8;
    match_settings.stage = 0;
    match_settings.difficulty = 1;
    match_settings.pause_player = 0;
    match_settings.link_error = 0;
    match_settings.flow.current_mode = 0;
    match_settings.options.screen_x = 0;
    match_settings.options.screen_y = 0;
    match_settings.options.music_volume = 9;
    match_settings.options.dither = 1;
    match_settings.options.in_game_menu = 0;
    match_settings.options.skip_display_frames = 0;
    for (uint32 i = 0; i < 4; ++i)
    {
        match_settings.layouts[3 - i] = 0;
    }
    match_settings.random_seed = 0x45;
    match_settings.battle.first_round = 1;
    match_settings.battle.reset_display = 1;
    match_settings.tournament.shared_lives = 1;
    match_settings.tournament.new_game = 1;
    match_settings.game_type = 0;
    match_settings.battle.rotate_stages = 0;
    match_settings.battle.count_wins = 0;
    match_settings.battle.limit = 0;
    match_settings.battle.rounds = 0;
    match_settings.battle.opponent_selection = 0;
    match_settings.tournament.allies = 0;
    match_settings.tournament.password_entered = 0;
    match_settings.tournament.wave_spawned = 0;
    match_settings.tournament.boss_pending = 0;
    match_settings.tournament.boss_active = 0;
    match_settings.tournament.ending_movie = 0xffffffff;
    match_settings.tournament.completed = 0;
    for (uint32 player = 0; player < 8; ++player)
    {
        PLAYER_SETTINGS *record = &match_settings.players[player];
        record->lives = 2;
        record->controls.vibration = 1;
        record->controls.compact_hud = 0;
        record->controls.camera = 3;
        for (uint32 preset = 0; preset < 3; ++preset)
        {
            controls_set_defaults(&record->controls, preset);
        }
    }
    /* keep defaults when the save is missing or has the wrong size */
    load_settings();
    menu_settings = match_settings;
}

void match_apply_settings(void)
{
    FUNCTION_MARKER(0x80044D64, "SCUS_942.49");
    uint32 mode = match_settings.flow.requested_mode;
    uint32 previous = match_settings.flow.current_mode;
    uint32 display = 0;
    if (mode == 4)
        display = 2;
    else if (mode == 1 && (!previous || previous == 3 || previous == mode))
        display = match_settings.options.in_game_menu != 0;
    match_settings.flow.display_mode = display;
    if (!match_settings.remote_players)
    {
        uint32 first = VSync(-1);
        uint32 second = VSync(-1);
        uint32 third = VSync(-1);
        uint32 fourth = VSync(-1);
        uint32 fifth = VSync(-1);
        uint32 seed = first * second * third * fourth * fifth;
        match_settings.random_seed = seed;
        match_seed_random(seed);
    }
    if (mode == 1)
    {
        match_settings.local_players = 1;
        match_settings.remote_players = 0;
        sint32 random = match_random();
        sint32 divisor = frame_layout_count(match_settings.local_players);
        uint32 layout = divisor ? (sint64)random % divisor : random;
        match_settings.layouts[match_settings.local_players - 1] = layout;
        match_settings.game_type = 1;
        match_settings.battle.rotate_stages = 0;
        match_settings.battle.count_wins = 0;
        match_settings.battle.limit = 0;
        match_settings.battle.first_round = 1;
        if (previous < 2)
        {
            match_settings.battle.opponent_selection = 0;
            random = match_random();
            match_settings.stage = random % 8;
            random = match_random();
            divisor = 8 - match_settings.local_players;
            match_settings.opponents = (uint32)(divisor ? (sint64)random % divisor : random) + 1;
            match_settings.vehicle_types[0] = match_choose_random_opponent();
        }
        else
        {
            uint32 total = match_settings.participant_count;
            uint32 players = match_settings.local_players;
            match_settings.battle.opponent_selection = 2;
            match_settings.opponents = total - players;
        }
    }
    else if (mode == 4)
    {
        mode = 1;
        match_settings.difficulty = 0;
        match_settings.local_players = 1;
        match_settings.battle.opponent_selection = 2;
        match_settings.remote_players = 0;
        match_settings.game_type = 1;
        match_settings.battle.rotate_stages = 0;
        match_settings.battle.count_wins = 0;
        match_settings.battle.limit = 0;
        match_settings.battle.first_round = 1;
        match_settings.opponents = 15;
        for (uint32 index = 0; index < 16; ++index)
        {
            if (index - 14 < 2)
                --match_settings.opponents;
            else
                match_settings.vehicle_types[index] = index;
        }
    }
    else if (previous != 3 || mode != 3)
    {
        match_settings = menu_settings;
        XASSERT(match_settings.local_players >= 1 && match_settings.local_players <= 4);
        XASSERT(match_settings.remote_players <= 4);
        if (match_settings.remote_players)
            match_seed_random(match_settings.random_seed);
    }
    uint32 players = match_settings.local_players;
    uint32 others = match_settings.remote_players;
    uint32 selection = match_settings.game_type;
    uint32 opponents = match_settings.opponents;
    match_settings.link_error = 0;
    match_settings.human_players = players + others;
    match_settings.participant_count = players + others + opponents;
    if (!selection)
        match_prepare_tournament();
    else if (selection == 1)
        match_prepare_battle();
    uint32 reset = 0;
    if (!previous || match_settings.flow.display_mode == 2)
        reset = 1;
    else if (mode == 3 && (previous - 1 < 2 || match_needs_reset()))
        reset = 1;
    else if (mode == 1 && previous == 1)
        reset = 1;
    match_settings.flow.reset_display = reset;
    display = match_settings.flow.display_mode;
    match_settings.flow.current_mode = mode;
    match_settings.flow.requested_mode = 0;
    match_settings.in_progress = 1;
    match_settings.registry.count = 0;
    match_settings.registry.opponents = 0;
    match_settings.registry.players = 0;
    if (display)
    {
        serial_initialize();
        serial_set_timeout(0, (SERIAL_TIMEOUT_CONFIG){NULL, 5, NULL});
    }
    else if (!match_settings.remote_players)
        serial_shutdown();
}

void settings_apply_screen(uint16 x, uint16 y)
{
    FUNCTION_MARKER(0x80054394, "SCUS_942.49");
    for (uint32 frame = 0; frame < 2; ++frame)
    {
        frame_packets[frame].display.screen = (PSX_RECT){(sint16)x, (sint16)y, 256, 256};
    }
}

void settings_apply_sound_volume(uint32 volume)
{
    FUNCTION_MARKER(0x800543CC, "SCUS_942.49");
    sound_set_effects_volume(volume);
}

void settings_apply_music_volume(uint32 volume)
{
    FUNCTION_MARKER(0x800543EC, "SCUS_942.49");
    music_set_volume(volume);
}

void settings_preview_dither(uint32 mode)
{
    FUNCTION_MARKER(0x8005440C, "SCUS_942.49");
    DrawSync(0);
    uint32 previous = match_settings.options.dither;
    match_settings.options.dither = mode;
    frame_configure_views();
    settings_apply_screen((uint16)menu_settings.options.screen_x, (uint16)menu_settings.options.screen_y);
    match_settings.options.dither = previous;
}

void settings_cancel_edits(void)
{
    FUNCTION_MARKER(0x8005447C, "SCUS_942.49");
    if (pad_inputs[menu_controller].pressed & 0x10)
    {
        match_settings.options.dither = menu_settings.options.dither;
        menu_settings.options = match_settings.options;
        settings_apply_screen((uint16)menu_settings.options.screen_x, (uint16)menu_settings.options.screen_y);
        settings_apply_sound_volume(menu_settings.options.sound_volume);
        settings_apply_music_volume(menu_settings.options.music_volume);
        settings_preview_dither(menu_settings.options.dither);
    }
    else
    {
        if (menu_state.page->items[menu_state.page->selected].action.sound == settings_adjust_sound_volume)
            return;
    }
    GAME_OBJECT *input = sound_find(0, 2);
    if (input)
        object_request_removal(input);
}

void settings_confirm_edits(void)
{
    FUNCTION_MARKER(0x800545A0, "SCUS_942.49");
    if (!(pad_inputs[menu_controller].released & 0x40))
        return;
    menu_settings.options.dither = match_settings.options.dither;
    match_settings.options = menu_settings.options;
}

void settings_adjust_screen(void)
{
    FUNCTION_MARKER(0x80054624, "SCUS_942.49");
    if (pad_inputs[0].buttons & 0x1000)
    {
        if ((sint32)menu_settings.options.screen_y > 0)
            menu_settings.options.screen_y -= 1;
    }
    if (pad_inputs[0].buttons & 0x4000)
    {
        if ((sint32)menu_settings.options.screen_y < 12)
            menu_settings.options.screen_y += 1;
    }
    if (pad_inputs[0].buttons & 0x8000)
    {
        if ((sint32)menu_settings.options.screen_x >= -11)
            menu_settings.options.screen_x -= 1;
    }
    if (pad_inputs[0].buttons & 0x2000)
    {
        if ((sint32)menu_settings.options.screen_x < 12)
            menu_settings.options.screen_x += 1;
    }
    settings_apply_screen((uint16)menu_settings.options.screen_x, (uint16)menu_settings.options.screen_y);
}

GAME_OBJECT *settings_adjust_sound_volume(void)
{
    FUNCTION_MARKER(0x800547A0, "SCUS_942.49");
    if (pad_inputs[0].buttons & 0x2000)
    {
        if ((sint32)menu_settings.options.sound_volume < 16)
            menu_settings.options.sound_volume += 1;
    }
    if (pad_inputs[0].buttons & 0x8000)
    {
        if ((sint32)menu_settings.options.sound_volume > 0)
            menu_settings.options.sound_volume -= 1;
    }
    settings_apply_sound_volume(menu_settings.options.sound_volume);
    GAME_OBJECT *input = sound_find(0, 2);
    return input ? input : object_create(22, &(const SOUND_SPAWN){.sample = 2, .flags = 0});
}

uint32 settings_draw_volume_bar(uint32 volume, uint32 unused, uint32 y, POLY_G4 *bar, POLY_F4 *shadow)
{
    FUNCTION_MARKER(0x80054848, "SCUS_942.49");
    uint32 scaled = volume << 7;
    if ((sint32)scaled < 0)
        scaled += 15;
    uint32 top = y - 2;
    for (uint32 corner = 0; corner < 4; ++corner)
    {
        bar->p[corner].xy.x = (sint16)((corner & 1) ? ((uint32)((sint32)scaled >> 4) + 160) : 160);
        bar->p[corner].xy.y = (sint16)((corner & 2) ? (top + 12) : top);
    }
    menu_make_shadow(bar, shadow, 2, 2);
    setSemiTrans(shadow, 1);
    uint32 *entry = &frame_render.draw->layers[1];
    AddPrim(entry, bar);
    AddPrim(entry, shadow);
    return *entry;
}

uint32 settings_draw_sound_volume(uint32 context, uint32 y)
{
    FUNCTION_MARKER(0x80054948, "SCUS_942.49");
    uint32 volume = menu_settings.options.sound_volume;
    return settings_draw_volume_bar(volume, context, y, &frame_render.draw->menu.bars[0], &frame_render.draw->menu.bar_shadows[0]);
}

void settings_adjust_music_volume(void)
{
    FUNCTION_MARKER(0x80054994, "SCUS_942.49");
    if (pad_inputs[0].buttons & 0x2000)
    {
        if ((sint32)menu_settings.options.music_volume < 16)
            menu_settings.options.music_volume += 1;
    }
    if (pad_inputs[0].buttons & 0x8000)
    {
        if ((sint32)menu_settings.options.music_volume > 0)
            menu_settings.options.music_volume -= 1;
    }
    settings_apply_music_volume(menu_settings.options.music_volume);
}

uint32 settings_draw_music_volume(uint32 context, uint32 y)
{
    FUNCTION_MARKER(0x80054A1C, "SCUS_942.49");
    uint32 volume = menu_settings.options.music_volume;
    return settings_draw_volume_bar(volume, context, y, &frame_render.draw->menu.bars[1], &frame_render.draw->menu.bar_shadows[1]);
}

void settings_toggle_dither(void)
{
    FUNCTION_MARKER(0x80054A68, "SCUS_942.49");
    uint32 previous = match_settings.options.dither;
    uint32 mode = menu_adjust_value(previous, 0, 1, 1);
    match_settings.options.dither = mode;
    if (mode != previous)
        settings_preview_dither(mode);
}

uint32 settings_draw_dither(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80054ABC, "SCUS_942.49");
    return menu_draw_option(y, &detail_settings_draw_dither, 2, menu_yes_no_labels, match_settings.options.dither, 3, 0);
}

uint32 settings_toggle_in_game_menu(void)
{
    FUNCTION_MARKER(0x80054B0C, "SCUS_942.49");
    uint32 value = menu_adjust_value(menu_settings.options.in_game_menu, 0, 1, 1);
    menu_settings.options.in_game_menu = value;
    return value;
}

uint32 settings_draw_in_game_menu(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80054B48, "SCUS_942.49");
    return menu_draw_option(y, &detail_settings_draw_in_game_menu, 2, menu_yes_no_labels, menu_settings.options.in_game_menu, 3, 0);
}

uint32 settings_toggle_frame_skip(void)
{
    FUNCTION_MARKER(0x80054B98, "SCUS_942.49");
    uint32 value = menu_adjust_value(menu_settings.options.skip_display_frames, 0, 1, 1);
    menu_settings.options.skip_display_frames = value;
    return value;
}

uint32 settings_draw_frame_skip(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80054BD4, "SCUS_942.49");
    return menu_draw_option(y, &detail_settings_draw_frame_skip, 2, menu_yes_no_labels, menu_settings.options.skip_display_frames, 3, 0);
}
