#ifndef FRAME_H
#define FRAME_H

#include "psx.h"
#include "settings.h"

typedef struct
{
    uint32 ticks;
    uint32 elapsed;
    uint32 draw_complete;
    uint32 connected;
} FRAME_CLOCK;

extern FRAME_CLOCK frame_clock;
extern uint32 display_vblanks;

typedef struct
{
    uint8 left, top, right, bottom;
} HUD_GLYPH;

typedef struct
{
    uint8 left, top;
    uint16 page, clut;
    const HUD_GLYPH *glyphs;
    uint8 height, width, step_x, step_y, columns, first;
    uint8 space_width, spacing, line_height;
} HUD_FONT;

typedef struct
{
    uint16 mask;
    char label[2];
} BUTTON_ICON;

extern const char *const stage_names[8];
extern HUD_FONT small_font;
extern HUD_FONT title_font;
extern HUD_FONT number_font;
extern HUD_FONT compact_font;
extern HUD_FONT button_font;
extern HUD_FONT symbol_font;

typedef struct
{
    SVECTOR right;
    SVECTOR up;
    SVECTOR forward;
    uint32 previous[3];
    uint32 position[3];
    MATRIX view;
    uint32 orbit;
    uint32 reset;
    uint32 mode;
    struct GAME_OBJECT *vehicle;
} GAME_CAMERA;

typedef struct
{
    uint32 count;
    uint32 remaining;
    char lines[3][64];
} HUD_MESSAGES;

typedef struct
{
    TILE overlay[2];
    DR_TPAGE overlay_mode;
    POLY_GT4 logo;
    POLY_FT4 logo_shadow;
    POLY_G4 title[2];
    DR_TPAGE title_mode;
    TILE title_edges[4];
    TILE option_edges[4];
    TILE option_box;
    TILE option_shadow;
    POLY_G4 bars[2];
    POLY_F4 bar_shadows[2];
    LINE_G2 guides[4];
    SPRT portrait;
    DR_TPAGE portrait_mode;
    POLY_G4 dividers[2];
    DR_TPAGE divider_mode;
} MENU_PACKETS;

typedef struct
{
    DR_ENV environment;
    SPRT title;
    DR_TPAGE mode;
    POLY_G4 gradient[2];
    TILE borders[3];
    POLY_G4 volume[2];
} PAUSE_PACKETS;

typedef struct
{
    POLY_G4 icon[32];
    uint32 icon_mesh;
    SPRT panels[3];
    DR_TPAGE modes[3];
    POLY_G4 command;
    POLY_G4 health;
    POLY_G4 target_health;
    TILE lives[2];
    TILE radar[VEHICLE_CAPACITY];
    TILE center;
    TILE borders[4];
    TILE message;
} PLAYER_HUD;

typedef struct
{
    PLAYER_HUD players[4];
    POLY_G4 preview[100];
    uint32 commands[2200 * 13];
    DISPENV display;
    DR_ENV overlay;
    DR_ENV scene[4];
    DR_ENV hud[4];
    PAUSE_PACKETS pause;
    uint32 ordering[2048];
    SPRT glyphs[512];
    DR_TPAGE text_modes[96];
    TILE borders[4];
    TILE flashes[2];
    DR_TPAGE flash_mode;
    uint32 layers[3];
    MENU_PACKETS menu;
    uint32 glyph_count;
    uint32 text_mode_count;
} FRAME_PACKETS;

extern FRAME_PACKETS frame_packets[2];

typedef struct
{
    FRAME_PACKETS *draw;
    HUD_MESSAGES messages[4];
    uint32 message_capacity;
    uint32 scoreboard_scale;
    uint32 icon_angle;
    GAME_CAMERA cameras[5];
    uint32 viewer;
    FRAME_PACKETS *display;
    uint32 first_player;
    uint32 packet_count;
    uint32 face_budget;
    uint32 minimum_faces;
    uint32 maximum_faces;
    uint32 skip_phase;
    uint32 ordering_count;
    uint16 view_width;
    uint16 view_height;
    uint32 flash_enabled;
    uint8 flash_red;
    uint8 flash_green;
    uint8 flash_blue;
} FRAME_RENDER_STATE;

extern FRAME_RENDER_STATE frame_render;

typedef struct
{
    uint16 x, y;
    uint16 border_x, border_y;
    uint16 border_width, border_height;
    sint16 clear_x, clear_y;
} PLAYER_VIEW;

typedef struct
{
    uint16 projection;
    uint8 border_count;
    uint8 clear_extra;
    uint16 width, height;
    PLAYER_VIEW views[4];
} SCREEN_LAYOUT;

uint32 frame_layout_count(uint32 players);
const SCREEN_LAYOUT *frame_current_layout(void);
uint32 frame_configure_views(void);
uint32 frame_init_hud_packets(FRAME_PACKETS *packets);

uint32 frame_buffers_init(void);
void frame_advance(void);
FRAME_PACKETS *frame_display_packets(void);
uint32 frame_contains_player(sint32 player);
uint32 frame_render_views(void);

void frame_clock_reset(void);
void frame_clock_connect(void);
void frame_clock_disconnect(void);
void frame_on_vblank(void);
void frame_on_draw_complete(void);

typedef struct
{
    uint64 processed;
    uint32 fields, remaining;
} FRAME_SCHEDULE;

uint32 frame_steps_due(FRAME_SCHEDULE *clock, uint64 field, uint32 fields);
float frame_phase(const FRAME_SCHEDULE *clock, uint64 field, float fraction);
void frame_schedule_reset(void);
sint32 frame_step_begin(void);
void frame_page_start(void);
sint32 frame_page_poll(uint32 fields);
void frame_delay_step(uint32 fields);
void frame_submit(void);
void frame_step_end(void);

#endif
