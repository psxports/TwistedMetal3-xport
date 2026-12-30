#include "game.h"
#include "online.h"
#include "hd.h"
#include "psx_gpu.h"

FRAME_PACKETS frame_packets[2];

FRAME_CLOCK frame_clock = {.draw_complete = 1};
uint32 display_vblanks;
FRAME_RENDER_STATE frame_render;
static FRAME_SCHEDULE schedule, rendered;
static sint32 page_active, pair_started;
static uint32 extra_fields;
static sint32 hd_frame, frame_ready;
static uint32 og_pixels[320 * 240];
static sint32 og_width, og_height;

static const HUD_GLYPH small_font_glyphs[64] = {
    {0,  0,  4,  8 },
    {9,  0,  12, 8 },
    {15, 0,  21, 8 },
    {22, 0,  30, 8 },
    {31, 0,  38, 9 },
    {39, 0,  50, 8 },
    {53, 0,  62, 8 },
    {64, 0,  67, 8 },
    {0,  10, 5,  18},
    {8,  10, 13, 18},
    {14, 10, 21, 18},
    {22, 10, 29, 18},
    {31, 10, 34, 18},
    {37, 10, 44, 18},
    {47, 10, 51, 18},
    {53, 10, 64, 18},
    {0,  20, 7,  28},
    {8,  20, 12, 28},
    {13, 20, 19, 28},
    {20, 20, 27, 28},
    {28, 20, 35, 28},
    {37, 20, 43, 28},
    {45, 20, 51, 28},
    {53, 20, 59, 28},
    {0,  30, 7,  38},
    {8,  30, 15, 38},
    {18, 30, 21, 38},
    {26, 30, 29, 38},
    {32, 30, 39, 38},
    {40, 30, 47, 38},
    {48, 30, 55, 38},
    {56, 30, 63, 38},
    {0,  40, 8,  48},
    {9,  40, 16, 48},
    {17, 40, 24, 48},
    {25, 40, 32, 48},
    {33, 40, 40, 48},
    {41, 40, 48, 48},
    {49, 40, 56, 48},
    {57, 40, 64, 48},
    {0,  50, 7,  58},
    {8,  50, 11, 58},
    {12, 50, 19, 58},
    {20, 50, 27, 58},
    {28, 50, 35, 58},
    {36, 50, 45, 58},
    {46, 50, 53, 58},
    {54, 50, 61, 58},
    {0,  60, 7,  68},
    {8,  60, 15, 68},
    {16, 60, 23, 68},
    {24, 60, 31, 68},
    {32, 60, 39, 68},
    {40, 60, 47, 68},
    {48, 60, 56, 68},
    {57, 60, 66, 68},
    {0,  70, 8,  78},
    {9,  70, 16, 78},
    {17, 70, 24, 78},
    {25, 70, 30, 78},
    {31, 70, 42, 78},
    {43, 70, 48, 78},
    {49, 70, 57, 78},
    {58, 70, 67, 78},
};

HUD_FONT small_font = {0, 0, 0, 0, small_font_glyphs, 8, 8, 0, 0, 0, 0, 4, 1, 8};

static const HUD_GLYPH title_font_glyphs[64] = {
    {158, 32, 169, 46},
    {120, 32, 123, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {136, 32, 143, 46},
    {146, 32, 149, 46},
    {158, 32, 169, 46},
    {106, 32, 117, 46},
    {0,   32, 5,   46},
    {8,   32, 17,  46},
    {20,  32, 30,  46},
    {32,  32, 43,  46},
    {46,  32, 54,  46},
    {56,  32, 67,  46},
    {70,  32, 79,  46},
    {82,  32, 92,  46},
    {94,  32, 104, 46},
    {152, 32, 155, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {126, 32, 134, 46},
    {158, 32, 169, 46},
    {0,   0,  10,  14},
    {12,  0,  23,  14},
    {26,  0,  35,  14},
    {38,  0,  50,  14},
    {52,  0,  61,  14},
    {64,  0,  73,  14},
    {76,  0,  87,  14},
    {90,  0,  101, 14},
    {104, 0,  108, 14},
    {110, 0,  117, 14},
    {120, 0,  131, 14},
    {134, 0,  142, 14},
    {144, 0,  156, 14},
    {158, 0,  169, 14},
    {0,   16, 13,  30},
    {16,  16, 26,  30},
    {28,  16, 40,  30},
    {42,  16, 54,  30},
    {56,  16, 65,  30},
    {68,  16, 78,  30},
    {80,  16, 91,  30},
    {94,  16, 105, 30},
    {108, 16, 125, 30},
    {128, 16, 139, 30},
    {142, 16, 154, 30},
    {156, 16, 166, 30},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
    {158, 32, 169, 46},
};

HUD_FONT title_font = {0, 0, 0, 0, title_font_glyphs, 16, 12, 0, 0, 0, 0, 6, 3, 16};

HUD_FONT number_font = {0, 0, 0, 0, NULL, 11, 7, 8, 12, 5, 48, 0, 0, 0};

HUD_FONT compact_font = {0, 0, 0, 0, NULL, 6, 6, 6, 6, 8, 32, 6, 1, 6};

HUD_FONT button_font = {0, 0, 0, 0, NULL, 16, 16, 16, 16, 5, 97, 0, 0, 0};

HUD_FONT symbol_font = {0, 0, 0, 0, NULL, 16, 16, 16, 16, 8, 65, 0, 0, 0};

const char *const stage_names[8] = {"HOLLYWOOD", "WASHINGTON", "HANGAR 18", "NORTH POLE", "LONDON", "TOKYO", "EGYPT", "BLIMP"};

/* screen layouts from SCUS_942.49 at 0x8007e5b4, including the vehicle preview */
static const SCREEN_LAYOUT layouts_for_1[] = {
    {300,
     0, 0,
     320, 240,
     {
         {0, 0, 0, 0, 0, 0, 0, 0},
     }},
    {240,
     0, 0,
     160, 240,
     {
         {160, 0, 0, 0, 0, 0, 0, 0},
     }},
};

static const SCREEN_LAYOUT layouts_for_2[] = {
    {240,
     1, 0,
     320, 120,
     {
         {0, 0, 0, 119, 320, 2, 0, 0},
         {0, 120, 0, 0, 0, 0, 0, 0},
     }},
    {180,
     1, 0,
     160, 240,
     {
         {0, 0, 159, 0, 2, 240, 0, 0},
         {160, 0, 0, 0, 0, 0, 0, 0},
     }},
    {125,
     0, 1,
     160, 120,
     {
         {0, 0, 0, 0, 0, 0, 160, 0},
         {160, 120, 0, 0, 0, 0, 0, 120},
     }},
    {125,
     1, 1,
     160, 120,
     {
         {0, 0, 159, 0, 2, 120, 0, 120},
         {160, 0, 0, 0, 0, 0, 160, 120},
     }},
    {125,
     1, 1,
     160, 120,
     {
         {0, 0, 0, 119, 160, 2, 160, 0},
         {0, 120, 0, 0, 0, 0, 160, 120},
     }},
};

static const SCREEN_LAYOUT layouts_for_3[] = {
    {125,
     3, 0,
     160, 120,
     {
         {0, 0, 159, 119, 161, 121, 0, 0},
         {160, 0, 159, 0, 2, 120, 0, 0},
         {0, 120, 0, 119, 160, 2, 0, 0},
     }},
    {96,
     2, 0,
     106, 240,
     {
         {0, 0, 105, 0, 2, 240, 0, 0},
         {106, 0, 211, 0, 2, 240, 0, 0},
         {212, 0, 0, 0, 0, 0, 0, 0},
     }},
};

static const SCREEN_LAYOUT layouts_for_4[] = {
    {125,
     2, 0,
     160, 120,
     {
         {0, 0, 159, 0, 2, 240, 0, 0},
         {160, 0, 0, 119, 320, 2, 0, 0},
         {0, 120, 0, 0, 0, 0, 0, 0},
         {160, 120, 0, 0, 0, 0, 0, 0},
     }},
};

static const SCREEN_LAYOUT *const layouts_by_players[] = {layouts_for_1, layouts_for_2, layouts_for_3, layouts_for_4};

uint32 frame_layout_count(uint32 players)
{
    static const uint32 choices[] = {1, 5, 2, 1};
    XASSERT(players >= 1 && players <= 4);
    return choices[players - 1];
}

const SCREEN_LAYOUT *frame_current_layout(void)
{
    uint32 players = match_settings.local_players;
    XASSERT(players >= 1 && players <= 4);
    uint32 selection = match_settings.layouts[players - 1];
    XASSERT(selection < frame_layout_count(players) || (players == 1 && selection == 1));
    return &layouts_by_players[players - 1][selection];
}

static void frame_set_clear_color(DRAWENV *environment)
{
    FUNCTION_MARKER(0x8003E190, "SCUS_942.49");
    const WORLD_COLOR *clear = &terrain.backdrop.clear;
    uint8 green = clear->green;
    uint8 blue = clear->blue;
    if (clear->red || green || blue)
    {
        environment->r0 = clear->red;
        environment->g0 = green;
        environment->b0 = blue;
    }
    else
    {
        environment->r0 = 50;
        environment->g0 = 54;
        environment->b0 = 55;
    }
}

uint32 frame_configure_views(void)
{
    FUNCTION_MARKER(0x8003CD8C, "SCUS_942.49");
    DRAWENV environment;
    sint32 count;
    const SCREEN_LAYOUT *layout = frame_current_layout();
    uint32 height;
    uint32 width;
    uint32 video_mode;
    uint32 frame;

    SetGeomScreen(layout->projection);
    width = layout->width;
    frame_render.view_height = layout->height;
    video_mode = match_settings.flow.display_mode;
    frame_render.view_width = (uint16)width;
    if (video_mode == 2)
    {
        width = frame_render.view_width;
        height = frame_render.view_height;
        width >>= 1;
        height >>= 1;
    }
    else
    {
        height = frame_render.view_height * 4;
        width = frame_render.view_width >> 1;
        height /= 5;
    }
    SetGeomOffset(width, height);
    for (frame = 0; frame < 2; ++frame)
    {
        FRAME_PACKETS *packets = &frame_packets[frame];
        sint32 surface_x = frame ? 320 : 0;
        uint32 color;
        uint32 player;
        SetDefDrawEnv(&environment, surface_x, 0, 320, 240);
        SetDefDispEnv(&packets->display, 320 - surface_x, 0, 320, 240);
        packets->display.screen.x = (sint16)match_settings.options.screen_x;
        packets->display.screen.y = (sint16)match_settings.options.screen_y;
        packets->display.screen.w = 256;
        packets->display.screen.h = 256;
        color = (uint8)match_settings.options.dither;
        environment.isbg = 0;
        environment.dfe = 0;
        environment.tw.x = 0;
        environment.tw.y = 0;
        environment.tw.w = 0;
        environment.tw.h = 0;
        environment.dtd = color;
        SetDrawEnv(&packets->overlay, &environment);
        count = match_settings.local_players;
        for (player = 0; (sint32)player < count;)
        {
            const PLAYER_VIEW *viewport = &layout->views[player];
            SetDefDrawEnv(&environment, viewport->x + surface_x, viewport->y, frame_render.view_width, frame_render.view_height);
            color = (uint8)match_settings.options.dither;
            environment.isbg = 1;
            environment.dfe = 0;
            environment.tw.x = 0;
            environment.tw.y = 0;
            environment.tw.w = 0;
            environment.tw.h = 0;
            environment.dtd = color;
            frame_set_clear_color(&environment);
            SetDrawEnv(&packets->scene[player], &environment);
            if (!layout->clear_extra)
                environment.isbg = 0;
            else
            {
                SetDefDrawEnv(&environment, viewport->clear_x + surface_x, viewport->clear_y, frame_render.view_width, frame_render.view_height);
                environment.isbg = 1;
                environment.r0 = 0;
                environment.g0 = 0;
                environment.b0 = 0;
            }
            SetDrawEnv(&packets->hud[player], &environment);
            count = match_settings.local_players;
            ++player;
        }
    }
    return 0;
}

uint32 frame_init_hud_packets(FRAME_PACKETS *packets)
{
    FUNCTION_MARKER(0x8003D0A8, "SCUS_942.49");
    const SCREEN_LAYOUT *layout = frame_current_layout();
    uint32 i;
    uint32 dither;
    static HUD_FONT *const font_targets[5] = {&small_font, &title_font, &button_font, &compact_font, &number_font};
    static const uint32 font_indices[5] = {3, 2, 5, 4, 1};

    if (layout->border_count)
    {
        i = 0;
        do
        {
            TILE *tile = &packets->borders[i];
            const PLAYER_VIEW *border = &layout->views[i];
            setTile(tile);
            setRGB0(tile, 0, 0, 0);
            setXY0(tile, border->border_x, border->border_y);
            setWH(tile, border->border_width, border->border_height);
            ++i;
        } while ((sint32)i < layout->border_count);
    }
    for (i = 0; i < 512; ++i)
    {
        SPRT *sprite = &packets->glyphs[i];
        setSprt(sprite);
        setShadeTex(sprite, 0);
    }
    for (i = 0; i < 5; ++i)
    {
        const WORLD_TEXTURE *source = &terrain.textures[font_indices[i]];
        HUD_FONT *target = font_targets[i];
        target->page = source->page;
        target->clut = source->clut;
        target->left = source->left;
        target->top = source->top;
    }
    pause_init_packets(packets);
    menu_init_packets(&packets->menu);
    for (i = 0; i < 2; ++i)
    {
        TILE *tile = &packets->flashes[i];
        setTile(tile);
        setSemiTrans(tile, 1);
        setRGB0(tile, terrain.environment.overlay.red, terrain.environment.overlay.green, terrain.environment.overlay.blue);
        setWH(tile, 320, 240);
        setXY0(tile, 0, 0);
    }
    dither = match_settings.options.dither;
    SetDrawMode1(&packets->flash_mode, 0, dither, 96);
    for (i = 0; i < 4; ++i)
    {
        PLAYER_HUD *hud = &packets->players[i];
        sint32 x = frame_render.view_width;
        sint32 y = frame_render.view_height;
        for (uint32 panel = 0; panel < 3; ++panel)
        {
            SPRT *sprite = &hud->panels[panel];
            const WORLD_TEXTURE *texture = &terrain.textures[6 + panel];
            setSprt(sprite);
            setShadeTex(sprite, 1);
            setSemiTrans(sprite, 1);
            setWH(sprite, texture->right - texture->left + 1, texture->bottom - texture->top + 1);
            setUV0(sprite, texture->left, texture->top);
            sprite->p[0].attr = texture->clut;
            SetDrawMode1(&hud->modes[panel], 0, dither, texture->page);
        }
        setXY0(&hud->panels[0], x - 70, y - 56);
        setXY0(&hud->panels[1], 10, y - 41);
        setXY0(&hud->panels[2], 10, 12);
        POLY_G4 *command = &hud->command;
        setPolyG4(command);
        setSemiTrans(command, 0);
        setRGB0(command, 96, 96, 192);
        setRGB1(command, 192, 192, 255);
        setRGB2(command, 96, 96, 192);
        setRGB3(command, 192, 192, 255);
        command->p[0].xy.x = command->p[2].xy.x = (sint16)(x - 17);
        command->p[1].xy.x = command->p[3].xy.x = (sint16)(x - 13);
        command->p[0].xy.y = command->p[1].xy.y = (sint16)(y - 53);
        command->p[2].xy.y = command->p[3].xy.y = (sint16)(y - 28);
        for (uint32 j = 0; j < 2; ++j)
        {
            POLY_G4 *bar = j ? &hud->target_health : &hud->health;
            setPolyG4(bar);
            setSemiTrans(bar, 0);
            setRGB0(bar, 255, 255, 0);
            setRGB1(bar, 0, 255, 0);
            setRGB2(bar, 128, 128, 0);
            setRGB3(bar, 0, 128, 0);
            bar->p[0].xy.x = bar->p[2].xy.x = j ? 14 : 13;
            bar->p[1].xy.x = bar->p[3].xy.x = j ? 91 : 61;
            bar->p[0].xy.y = bar->p[1].xy.y = (sint16)(j ? 15 : y - 21);
            bar->p[2].xy.y = bar->p[3].xy.y = (sint16)(j ? 22 : y - 15);
            TILE *life = &hud->lives[j];
            setTile(life);
            setXY0(life, 14 + j * 6, y - 30);
            setWH(life, 5, 5);
        }
        for (uint32 j = 0; j < VEHICLE_CAPACITY; ++j)
        {
            TILE *dot = &hud->radar[j];
            setTile(dot);
            setWH(dot, 2, 2);
        }
        setTile(&hud->center);
        setRGB0(&hud->center, 255, 255, 255);
        setXY0(&hud->center, 33, 48);
        setWH(&hud->center, 2, 2);
        setSemiTrans(&hud->center, 1);
        setTile(&hud->message);
        setSemiTrans(&hud->message, 1);
        setXY0(&hud->message, 102, 14);
        setRGB0(&hud->message, 0, 0, 0);
        for (uint32 j = 0; j < 4; ++j)
        {
            TILE *edge = &hud->borders[j];
            setTile(edge);
            setSemiTrans(edge, 1);
            setRGB0(edge, 255, 255, 255);
        }
        TILE *border = hud->borders;
        setXY0(&border[0], 101, 12);
        border[0].h = 2;
        border[1].p[0].y = 13;
        border[1].w = 2;
        border[2].p[0].x = 101;
        border[2].h = 2;
        setXY0(&border[3], 100, 13);
        border[3].w = 2;
    }
    return 0;
}

static uint32 frame_draw_overlay(void)
{
    FUNCTION_MARKER(0x80041C94, "SCUS_942.49");
    FRAME_PACKETS *packets = frame_render.draw;
    if (match_settings.flow.display_mode)
        menu_draw();
#if USE_NET
    if (online_match)
        online_hud();
    else
#endif
        match_draw_status();
    if (frame_clock.ticks >> 6 & 1)
    {
        if (match_settings.flow.current_mode == 2)
        {
            uint32 text_y = frame_render.view_height - 30;
            hud_draw_text("REPLAY", &small_font, 160, text_y, frame_render.draw->ordering, 22, 128, 128, 128, 3, 2);
        }
        if (match_settings.flow.current_mode == 1 && !match_settings.flow.display_mode)
            hud_draw_text("DEMO - PRESS START", &small_font, 160, 108, frame_render.draw->ordering, 22, 128, 128, 128, 3, 2);
    }
    for (uint32 index = 0; index < frame_current_layout()->border_count; ++index)
    {
        AddPrim(packets->ordering, &packets->borders[index]);
    }
    if (!frame_render.flash_enabled)
        return 0;
    TILE *tile = &packets->flashes[frame_render.flash_enabled];
    setRGB0(tile, frame_render.flash_red, frame_render.flash_green, frame_render.flash_blue);
    AddPrim(packets->ordering, tile);
    AddPrim(packets->ordering, &packets->flash_mode);
    return packets->ordering[0];
}

void frame_on_vblank(void)
{
    FUNCTION_MARKER(0x800434AC, "SCUS_942.49");
    ++frame_clock.ticks;
    ++frame_clock.elapsed;
}

void frame_on_draw_complete(void)
{
    FUNCTION_MARKER(0x800434DC, "SCUS_942.49");
    frame_clock.draw_complete = 1;
}

void frame_clock_reset(void)
{
    FUNCTION_MARKER(0x800434F0, "SCUS_942.49");
    frame_clock = (FRAME_CLOCK){.draw_complete = 1};
    frame_clock_connect();
    frame_schedule_reset();
}

void frame_clock_disconnect(void)
{
    FUNCTION_MARKER(0x8004352C, "SCUS_942.49");
    psx_native_set_vblank_present(1);
    psx_bios_vsync_callback(NULL);
    DrawSyncCallback(NULL);
    frame_clock.connected = 0;
}

void frame_clock_connect(void)
{
    FUNCTION_MARKER(0x80043554, "SCUS_942.49");
    psx_bios_vsync_callback(frame_on_vblank);
    DrawSyncCallback(frame_on_draw_complete);
    frame_clock.connected = 1;
}

uint32 frame_buffers_init(void)
{
    FUNCTION_MARKER(0x8003DA08, "SCUS_942.49");
    sint32 players = match_settings.local_players;
    if (players > 0)
    {
        uint32 divisor = players < 2 ? players : 2;
        frame_render.ordering_count = 2048 / divisor;
        frame_render.packet_count = 2200 / divisor;
    }
    else
    {
        frame_render.ordering_count = 2048;
        frame_render.packet_count = 2200;
    }
    const FACE_BUDGET *budget = &terrain.environment.face_budget[players > 1];
    frame_render.minimum_faces = budget->minimum;
    frame_render.maximum_faces = budget->maximum;
    frame_render.face_budget = frame_render.maximum_faces;
    if (!gpu_register_packet_range(frame_packets, sizeof(frame_packets)))
        game_fail("Cannot register frame packets");
    hd_reset();
    page_active = pair_started = 0;
    frame_ready = 0;
    hd_frame = xport_hd && !xport_is_headless();
    gpu_set_raster(!hd_frame);
    frame_render.draw = &frame_packets[0];
    frame_configure_views();
    for (uint32 index = 0; index < 2; ++index)
    {
        FRAME_PACKETS *packets = &frame_packets[index];
        frame_init_hud_packets(packets);
        packets->glyph_count = 0;
        packets->text_mode_count = 0;
        ClearOTagR(packets->ordering, 2048);
    }
    frame_render.display = &frame_packets[0];
    frame_render.first_player = 0;
    frame_render.skip_phase = 0;
    return 0;
}

void frame_advance(void)
{
    FUNCTION_MARKER(0x8003DB80, "SCUS_942.49");
    if (frame_render.skip_phase != 2)
    {
        uint32 phase = frame_render.first_player;
        sint32 players = match_settings.local_players;
        phase += 2;
        frame_render.first_player = phase;
        if ((sint32)phase >= players)
        {
            frame_render.first_player = 0;
            frame_render.display = &frame_packets[frame_render.display == &frame_packets[0]];
        }
        uint32 index = frame_render.draw == &frame_packets[0];
        frame_render.draw = &frame_packets[index];
        frame_render.draw->text_mode_count = 0;
        frame_render.draw->glyph_count = 0;
        ClearOTagR(frame_render.draw->ordering, 2048);
        if (frame_render.skip_phase == 2)
            frame_render.skip_phase = 0;
    }
    else
        frame_render.skip_phase = 0;
    if (frame_render.skip_phase == 1)
        frame_render.skip_phase = 2;
}

FRAME_PACKETS *frame_display_packets(void)
{
    FUNCTION_MARKER(0x8003DC9C, "SCUS_942.49");
    return frame_render.display;
}

uint32 frame_contains_player(sint32 player)
{
    FUNCTION_MARKER(0x8003DCA8, "SCUS_942.49");
    uint32 first = frame_render.first_player;
    if (player < (sint32)first)
        return 0;
    return player < (sint32)(first + 2);
}

uint32 frame_render_views(void)
{
    FUNCTION_MARKER(0x8003DCCC, "SCUS_942.49");
    uint32 paused = frame_render.skip_phase;
    uint32 order_cursor;
    uint32 *packet_cursor;
    uint32 player;
    uint32 limit;
    sint32 end;
    GAME_CAMERA *view;
    if (paused)
        return paused;
    if (frame_contains_player(match_settings.local_players - 1))
    {
        frame_draw_overlay();
        AddPrim(frame_render.draw->ordering, &frame_render.display->overlay);
    }
    player = frame_render.first_player;
    order_cursor = 0;
    packet_cursor = frame_render.draw->commands;
    limit = player + 2;
    end = (sint32)(limit - match_settings.local_players) < 0 ? limit : match_settings.local_players;
    view = &frame_render.cameras[player];
    while ((sint32)player < end)
    {
        uint32 *ordering_table = frame_render.draw->ordering + order_cursor;
        uint32 ordering_count = frame_render.ordering_count;
        uint32 packet_count = frame_render.packet_count;
        uint32 *packet_begin = packet_cursor;
        uint8 display_phase;
        frame_render.viewer = player;
        order_cursor += ordering_count;
        packet_cursor += packet_count * 13;
        SetRotMatrix(&view->view);
        SetTransMatrix(&view->view);
        hud_draw_player(ordering_table, player);
        AddPrim(ordering_table, &frame_render.display->hud[player]);
        ordering_count = frame_render.ordering_count;
        world_draw_cells(ordering_table, packet_begin, ordering_count, packet_cursor, frame_render.face_budget, view);
        display_phase = (uint8)(frame_render.draw - frame_packets + 2 * ((sint32)player % 2));
        uint32 *last = &frame_render.draw->ordering[order_cursor - 1];
        world_draw_backdrop(last, &view->view, display_phase);
        AddPrim(last, &frame_render.display->scene[player]);
        ++view;
        ++player;
    }
    return 0;
}

static uint32 frame_step_fields(void)
{
    return match_settings.flow.display_mode == 2 ? 3 : 2;
}

void frame_schedule_reset(void)
{
    psx_native_set_vblank_present(0);
    schedule = (FRAME_SCHEDULE){xport_frame(), frame_step_fields(), 0};
    extra_fields = 0;
    hd_cut_history();
}

uint32 frame_steps_due(FRAME_SCHEDULE *clock, uint64 field, uint32 fields)
{
    XASSERT(fields != 0);
    if (clock->fields != fields || field < clock->processed)
    {
        *clock = (FRAME_SCHEDULE){field, fields, 0};
        return 0;
    }
    uint64 elapsed = field - clock->processed;
    /* treat suspensions longer than two seconds as a new clock origin */
    if (elapsed > 120)
    {
        clock->processed = field - elapsed % fields;
        clock->remaining = 0;
        return 0;
    }
    uint32 due = (uint32)elapsed / fields;
    clock->remaining = due > 4 ? 4 : due;
    return clock->remaining;
}

float frame_phase(const FRAME_SCHEDULE *clock, uint64 field, float fraction)
{
    if (field < clock->processed)
        return 0;
    uint64 elapsed = field - clock->processed;
    if (elapsed >= clock->fields)
        return 1;
    return ((float)elapsed + fraction) / clock->fields;
}

static void frame_present(void)
{
    if (!frame_ready || xport_is_headless())
        return;
    if (page_active && xport_hd)
    {
        if (!hd_page_present() && !xport_isquit())
            game_fail("HD page presentation");
    }
    else if (!page_active && hd_frame)
    {
        uint64 field;
        float fraction = xport_frame_fract(&field);
        if (!hd_present(frame_phase(&rendered, field, fraction)) && !xport_isquit())
            game_fail("HD presentation");
    }
    else if (xport_present(og_pixels, og_width, og_height, 0, 0, og_width, og_height, NULL))
        xport_present_complete();
}

void frame_page_start(void)
{
    gpu_set_display(320, 0, 320, 240);
    frame_ready = gpu_read_display(og_pixels, 320 * 240, &og_width, &og_height);
    gpu_set_raster(!hd_frame);
    page_active = 1;
    frame_schedule_reset();
}

sint32 frame_page_poll(uint32 fields)
{
    psx_native_poll_events();
    frame_present();
    uint64 field = xport_frame();
    if (field >= schedule.processed && field - schedule.processed < fields)
        return 0;
    schedule.processed = field;
    schedule.remaining = 0;
    return 1;
}

void frame_delay_step(uint32 fields)
{
    extra_fields += fields;
    schedule.remaining = 0;
}

sint32 frame_step_begin(void)
{
    psx_native_poll_events();
    uint64 field = xport_frame();
    if (field < schedule.processed || field - schedule.processed > 120 || schedule.fields != frame_step_fields())
    {
        extra_fields = 0;
        hd_cut_history();
    }
    if (extra_fields)
    {
        if (field - schedule.processed < extra_fields)
        {
            frame_present();
            return 0;
        }
        schedule.processed += extra_fields;
        extra_fields = 0;
    }
    if (!schedule.remaining && !frame_steps_due(&schedule, field, frame_step_fields()))
    {
        frame_present();
        return 0;
    }
    --schedule.remaining;
    schedule.processed += schedule.fields;
    return 1;
}

void frame_step_end(void)
{
    if (!schedule.remaining)
        frame_present();
}

void frame_submit(void)
{
    FUNCTION_MARKER(0x8003DF8C, "SCUS_942.49");
    uint32 threshold = frame_step_fields();
    gpu_frame_begin();
    if (!frame_render.first_player)
        PutDispEnv(&frame_render.display->display);
    xport_bios_enter_critical();
    if (!frame_render.skip_phase)
        frame_clock.draw_complete = 0;
    uint32 overshoot = !online_match && frame_clock.elapsed > threshold;
    frame_clock.elapsed = overshoot;
    xport_bios_exit_critical();
    uint32 budget;
    uint32 bound;
    uint32 retain;
    if (overshoot)
    {
        if (match_settings.options.skip_display_frames && match_settings.flow.current_mode == 3 && !frame_render.skip_phase)
            frame_render.skip_phase = 1;
        budget = frame_render.face_budget;
        bound = frame_render.minimum_faces;
        budget -= 20;
        frame_render.face_budget = budget;
        retain = (sint32)bound < (sint32)budget;
    }
    else
    {
        budget = frame_render.face_budget;
        bound = frame_render.maximum_faces;
        budget += 20;
        frame_render.face_budget = budget;
        retain = (sint32)budget < (sint32)bound;
    }
    if (!retain)
        frame_render.face_budget = bound;
    if (frame_render.skip_phase != 2)
    {
        if (page_active)
        {
            page_active = 0;
            hd_reset();
            frame_schedule_reset();
        }
        if (!frame_render.first_player)
            pair_started = 1;
        if (!frame_render.first_player && hd_frame != (xport_hd && !xport_is_headless()))
        {
            hd_frame = !hd_frame;
            gpu_set_raster(!hd_frame);
            hd_reset();
            frame_ready = 0;
            frame_schedule_reset();
        }
        if (hd_frame)
            hd_ui_begin(frame_render.draw);
        DrawOTag(&frame_render.draw->ordering[2047]);
        DrawSync(0);
        if (hd_frame)
            hd_ui_end();
        if (pair_started && frame_contains_player(match_settings.local_players - 1))
        {
            pair_started = 0;
            rendered = schedule;
            if (match_settings.local_players > 2)
                rendered.fields *= 2;
            if (hd_frame)
            {
                hd_snapshot();
                frame_ready = 1;
            }
            else
            {
                gpu_set_display(frame_render.display == &frame_packets[1] ? 320 : 0, 0, 320, 240);
                frame_ready = gpu_read_display(og_pixels, 320 * 240, &og_width, &og_height);
            }
        }
    }
    gpu_frame_end();
}
