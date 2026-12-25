#ifndef GAME_SETTINGS_H
#define GAME_SETTINGS_H

#include "psx.h"

enum
{
    PAGE_ROOT,
    PAGE_WAIT_START,
    PAGE_WAIT_LINK,
    PAGE_LINK,
    PAGE_NEW_GAME,
    PAGE_TOURNAMENT,
    PAGE_ALLY,
    PAGE_BATTLE,
    PAGE_CUSTOM,
    PAGE_OPPONENT_1,
    PAGE_OPPONENT_2,
    PAGE_OPPONENT_3,
    PAGE_OPPONENT_4,
    PAGE_OPPONENT_5,
    PAGE_OPPONENT_6,
    PAGE_OPPONENT_7,
    PAGE_PLAYER_1,
    PAGE_PLAYER_2,
    PAGE_PLAYER_3,
    PAGE_PLAYER_4,
    PAGE_INFO,
    PAGE_PLAYER_SETTINGS,
    PAGE_BUTTONS,
    PAGE_PASSWORD,
    PAGE_SETTINGS,
    PAGE_SCREEN,
    PAGE_CREDITS,
    PAGE_START,
    PAGE_COUNT
};

enum
{
    HELP_SELECT,
    HELP_QUIT,
    HELP_NEXT_MATCH,
    HELP_GAME_OVER,
    HELP_BACK,
    HELP_SELECT_BACK,
    HELP_NEXT_BACK,
    HELP_SELECT_CANCEL,
    HELP_ACCEPT_CANCEL,
    HELP_ADJUST_CANCEL,
    HELP_CHANGE,
    HELP_CHANGE_BACK,
    HELP_CHANGE_DONE,
    HELP_DONE,
    HELP_CHANGE_CANCEL,
    HELP_BIND,
    HELP_CAPTURE,
    HELP_PASSWORD,
    HELP_SCREEN,
    HELP_COUNT
};

typedef struct MENU_PAGE MENU_PAGE;

typedef struct
{
    const char *icons;
    const char *text;
} MENU_HINT;

typedef struct
{
    uint32 count;
    MENU_HINT hints[4];
} MENU_HELP;

typedef struct
{
    uint32 (*draw)(uint32 x, uint32 y);
    void (*render)(uint32 x, uint32 y);
    uint32 (*draw_frame)(void);
} MENU_DETAIL;

typedef struct
{
    uint32 (*update)(void);
    void (*run)(void);
    MENU_PAGE *(*route)(void);
    struct GAME_OBJECT *(*sound)(void);
} MENU_ACTION;

typedef struct
{
    const char *title;
    MENU_PAGE *target;
    const MENU_HELP *help;
    MENU_ACTION action;
    uint32 always_draw;
    const MENU_DETAIL *detail;
    uint32 (*enabled)(void);
} MENU_ITEM;

struct MENU_PAGE
{
    const char *title;
    sint16 title_y, x, y;
    uint8 spacing;
    MENU_PAGE *parent;
    MENU_ACTION action;
    uint8 count;
    sint8 selected;
    MENU_ITEM items[7];
};

typedef struct
{
    MENU_PAGE *page;
    MENU_PAGE *previous;
    struct
    {
        uint8 current[3];
        uint8 target[3];
        uint32 velocity[3];
    } logo[4];
    uint32 label_phase;
    uint32 option_phase;
    uint32 back_enabled;
    uint32 opponent;
    uint32 entered;
    uint32 init_lighting;
    uint32 preview_active;
    uint16 password[6];
    uint32 password_count;
    uint32 wait_for_release;
} MENU_STATE;

enum { CHEAT_COUNT = 30 };
extern const uint16 cheat_codes[CHEAT_COUNT][6];
extern uint32 cheat_flags[CHEAT_COUNT];

extern MENU_STATE menu_state;
extern MENU_PAGE menu_pages[PAGE_COUNT];
extern const MENU_HELP menu_help[HELP_COUNT];
extern const MENU_DETAIL detail_controls_draw_bindings;
extern const MENU_DETAIL detail_controls_draw_vibration;
extern const MENU_DETAIL detail_controls_draw_compact_hud;
extern const MENU_DETAIL detail_password;
extern const MENU_DETAIL detail_game_type;
extern const MENU_DETAIL detail_player_count;
extern const MENU_DETAIL detail_difficulty;
extern const MENU_DETAIL detail_remote_players;
extern const MENU_DETAIL detail_allies;
extern const MENU_DETAIL detail_shared_lives;
extern const MENU_DETAIL detail_stage;
extern const MENU_DETAIL detail_stage_rotation;
extern const MENU_DETAIL detail_match_limit;
extern const MENU_DETAIL detail_scoring;
extern const MENU_DETAIL detail_opponent_count;
extern const MENU_DETAIL detail_opponent_selection;
extern const MENU_DETAIL detail_opponent;
extern const MENU_DETAIL detail_ally;
extern const MENU_DETAIL detail_vehicle;
extern const MENU_DETAIL detail_screen;
extern const MENU_DETAIL detail_settings_draw_sound_volume;
extern const MENU_DETAIL detail_settings_draw_music_volume;
extern const MENU_DETAIL detail_settings_draw_dither;
extern const MENU_DETAIL detail_settings_draw_in_game_menu;
extern const MENU_DETAIL detail_settings_draw_frame_skip;

extern const char *const menu_yes_no_labels[2];
extern const char *const menu_switch_labels[2];
extern const char *const menu_game_type_labels[2];
extern const char *const menu_rotation_labels[2];
extern const char *const menu_score_labels[2];
extern const char *const menu_difficulty_labels[3];
extern const char *const menu_opponent_selection_labels[3];
extern const char *const menu_binding_labels[12];


typedef struct
{
    uint32 screen_x;
    uint32 screen_y;
    uint32 sound_volume;
    uint32 music_volume;
    uint32 dither;
    uint32 in_game_menu;
    uint32 skip_display_frames;
} GAME_OPTIONS;

typedef struct
{
    uint32 current_mode;
    uint32 requested_mode;
    uint32 display_mode;
    uint32 reset_display;
} MATCH_FLOW;

typedef struct
{
    uint32 shared_lives;
    uint32 allies;
    uint32 password_entered;
    uint32 completed;
    uint32 stage_cleared;
    uint32 regeneration_notice;
    uint32 new_game;
    uint32 wave_spawned;
    uint32 boss_pending;
    uint32 boss_active;
    uint32 ending_movie;
} TOURNAMENT_SETTINGS;

typedef struct
{
    uint32 rotate_stages;
    uint32 count_wins;
    uint32 limit;
    uint32 opponent_selection;
    uint32 winner;
    uint32 results_visible;
    uint32 next_mode;
    uint32 can_continue;
    uint32 rounds;
    uint32 first_round;
    uint32 reset_display;
} BATTLE_SETTINGS;

typedef struct
{
    uint8 center;
    uint8 deadzone;
    uint8 limit;
} AXIS_CALIBRATION;

typedef struct
{
    sint16 swap_pedals;
    uint16 buttons[12];
    AXIS_CALIBRATION axes[4];
} CONTROL_PROFILE;

typedef struct
{
    CONTROL_PROFILE profiles[3];
    uint16 reserved;
    uint32 vibration;
    uint32 compact_hud;
    uint32 camera;
} PLAYER_CONTROLS;

typedef struct
{
    PLAYER_CONTROLS controls;
    uint32 lives;
    uint32 wins;
    uint32 losses;
    uint32 eliminated;
} PLAYER_SETTINGS;

enum { VEHICLE_CAPACITY = 16 };

typedef struct
{
    uint32 count;
    uint32 opponents;
    uint32 players;
    struct GAME_OBJECT *vehicles[VEHICLE_CAPACITY];
} VEHICLE_REGISTRY;

typedef struct
{
    uint32 local_players;
    uint32 remote_players;
    uint32 human_players;
    uint32 opponents;
    uint32 participant_count;
    uint32 stage;
    uint32 vehicle_types[16];
    uint32 layouts[4];
    uint32 random_seed;
    uint32 difficulty;
    uint32 pause_player;
    uint32 link_error;
    uint32 game_type;
    uint32 in_progress;
    TOURNAMENT_SETTINGS tournament;
    BATTLE_SETTINGS battle;
    PLAYER_SETTINGS players[8];
    MATCH_FLOW flow;
    GAME_OPTIONS options;
    VEHICLE_REGISTRY registry;
} MATCH_SETTINGS;

extern MATCH_SETTINGS match_settings;
extern MATCH_SETTINGS menu_settings;
extern uint32 selected_binding;
extern uint32 capturing_binding;

void controls_set_defaults(PLAYER_CONTROLS *controls, uint32 preset);
void controls_set_alternate(PLAYER_CONTROLS *controls, uint32 preset);
void controls_cancel_edits(void);
void controls_confirm_edits(void);

void settings_reset(void);
void settings_begin_edit(void);
sint32 settings_changed(void);

sint32 save_settings(void);
sint32 load_settings(void);
void settings_initialize(void);
void match_apply_settings(void);
uint32 settings_apply_screen(uint16 x, uint16 y);
void settings_apply_sound_volume(uint32 volume);
uint32 settings_apply_music_volume(uint32 volume);
uint32 settings_preview_dither(uint32 mode);
uint32 settings_cancel_edits(void);
uint32 settings_confirm_edits(void);
uint32 settings_adjust_screen(void);
struct GAME_OBJECT *settings_adjust_sound_volume(void);
uint32 settings_draw_volume_bar(uint32 volume, uint32 unused, uint32 y, POLY_G4 *bar, POLY_F4 *shadow);
uint32 settings_draw_sound_volume(uint32 context, uint32 y);
uint32 settings_adjust_music_volume(void);
uint32 settings_draw_music_volume(uint32 context, uint32 y);
uint32 settings_toggle_dither(void);
uint32 settings_draw_dither(uint32 unused, uint32 y);
uint32 settings_toggle_in_game_menu(void);
uint32 settings_draw_in_game_menu(uint32 unused, uint32 y);
uint32 settings_toggle_frame_skip(void);
uint32 settings_draw_frame_skip(uint32 unused, uint32 y);


#endif
