#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "online.h"
#include "hd.h"
#include "psx_gpu.h"
#include "disc_toc.h"
#include "psx_spu.h"
#include "xport_trace.h"

#if defined(_WIN32)
__declspec(dllexport) __declspec(noinline)
#endif
void native_input_override(sint32 enabled, uint32 buttons)
{
    /* Keep the existing host input API callable in optimized native builds */
    xport_input_override(enabled, buttons);
}

void game_fail(const char *operation)
{
#if defined(_DEBUG)
    fprintf(stderr, "TM3 unsupported operation: %s\n", operation);
#endif
#if defined(_DEBUG)
    fflush(stderr);
#endif
    abort();
}

static void game_cleanup(void)
{
#if USE_NET
    online_close();
#endif
    hd_free();
}

void xport_main(void)
{
    xport_set_cleanup(game_cleanup);
    assets.staging_base = 0x800D8EA0;
    assets.effects_volume = 16;
    if (CdSetToc(disc_toc, DISC_TRACK_COUNT) != DISC_TRACK_COUNT)
    {
        xport_message_error("Twisted Metal 3", "Cannot configure the original disc TOC");
        xport_set_exit_code(2);
        return;
    }
    if (!psx_vblank_bind_host_counter(&display_vblanks))
        game_fail("Cannot bind VBlank counter");
    /* Fullscreen startup movies require initialized shared SPU state */
    SpuInit();
    game_run();
    frame_clock_disconnect();
    if (!psx_vblank_bind_host_counter(NULL))
        game_fail("Cannot release VBlank counter");
    xport_gte_bind_normalization_profile(NULL, 0, 0, 0);
    heap_reset(0);
    free(terrain.data);
    terrain.data = NULL;
    for (uint32 slot = 0; slot < 16; ++slot)
    {
        free(assets.vehicles[slot].data);
        assets.vehicles[slot] = (VEHICLE_RESOURCE){.kind = 0xFFFFFFFF};
    }
    assets.vehicle_count = 0;
    free(assets.menu.data);
    assets.menu = (MENU_RESOURCE){0};
}

/* Original movie selection order from the BCD table at 8007EF84 */
static const char *const movie_paths[16] = {
    "DATA/MOVIES/989STUDI.STR",
    "DATA/MOVIES/INTRO.STR",
    "DATA/MOVIES/AUGER.STR",
    "DATA/MOVIES/AXEL.STR",
    "DATA/MOVIES/CLUBKID.STR",
    "DATA/MOVIES/FIRE.STR",
    "DATA/MOVIES/FPOWER.STR",
    "DATA/MOVIES/GRIMM.STR",
    "DATA/MOVIES/HAMMER.STR",
    "DATA/MOVIES/MINION.STR",
    "DATA/MOVIES/OUTLAW.STR",
    "DATA/MOVIES/RDKILL.STR",
    "DATA/MOVIES/SPECTRE.STR",
    "DATA/MOVIES/SWEET.STR",
    "DATA/MOVIES/THUMPER.STR",
    "DATA/MOVIES/WARTHOG.STR",
};

GDB_DATA volatile uint32 g_movie_id;
GDB_DATA volatile uint32 g_movie_active;

uint32 movie_play(uint32 movie, uint32 skippable)
{
    DISPENV display;
    sint32 result;
    if (movie >= 16)
    {
#if defined(_DEBUG)
        fprintf(stderr, "TM3 movie: invalid selection %u\n", movie);
#endif
        abort();
    }
    /* use the shared Cross/Start policy for every fullscreen movie */
    g_movie_id = movie;
    g_movie_active = 1;
    result = xport_fmv_play(movie_paths[movie]);
    g_movie_active = 0;
    if (result != 1 && result != 2)
    {
#if defined(_DEBUG)
        fprintf(stderr, "TM3 movie: playback failed for %s\n", movie_paths[movie]);
#endif
        abort();
    }
    SetDefDispEnv(&display, 0, 0, 320, 240);
    PutDispEnv(&display);
    return 0;
}

uint32 clear_image_and_wait(uint32 x, uint32 y, uint32 width, uint32 height, uint32 red, uint32 green, uint32 blue);
uint32 movie_play_scene(uint32 movie, uint32 skippable);
void startup_run_initializers(void);

// normalization coefficients for signed indices -320 through 191, SCUS_942.49 at 0x8008171C
static const sint16 normalization_coefficients[512] = {
    4046, 4047, 4048, 4049, 4050, 4051, 4052, 4053, 4053, 4054, 4055, 4056, 4057, 4058, 4059, 4060, 4060, 4061, 4062, 4063, 4064, 4064, 4065, 4066, 4067, 4067, 4068, 4069, 4070, 4070, 4071, 4072, 4072, 4073, 4074, 4074, 4075, 4076, 4076, 4077, 4077, 4078, 4079, 4079, 4080, 4080, 4081, 4081, 4082, 4082, 4083, 4083, 4084, 4084, 4085, 4085, 4086, 4086, 4087, 4087, 4088, 4088, 4088, 4089, 4089, 4089, 4090, 4090, 4090, 4091, 4091, 4091, 4092, 4092, 4092, 4092, 4093, 4093, 4093, 4093, 4094, 4094, 4094, 4094, 4094, 4095, 4095, 4095, 4095, 4095, 4095, 4095, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    4096, 4127, 4159, 4190, 4222, 4252, 4283, 4314, 4344, 4374,
    4404, 4434, 4463, 4492, 4521, 4550, 4579, 4608, 4636, 4664, 4692, 4720, 4748, 4775, 4802, 4830, 4857, 4884, 4910, 4937, 4964, 4990, 5016, 5042, 5068, 5094, 5120, 5145, 5170, 5196, 5221, 5246, 5271, 5296, 5320, 5345, 5369, 5394, 5418, 5442, 5466, 5490, 5514, 5538, 5561, 5585, 5608, 5632, 5655, 5678, 5701, 5724, 5747, 5769, 5792, 5815, 5837, 5860, 5882, 5904, 5926, 5948, 5970, 5992, 6014, 6036, 6058, 6079, 6101, 6122, 6144, 6165, 6186, 6207, 6228, 6249, 6270, 6291, 6312, 6333, 6353, 6374, 6394, 6415, 6435, 6456, 6476, 6496, 6516, 6536, 6556, 6576, 6596, 6616, 6636, 6656, 6675, 6695, 6714, 6734, 6753, 6773, 6792, 6811, 6830, 6850, 6869, 6888, 6907, 6926, 6945, 6963, 6982, 7001, 7020, 7038, 7057, 7075, 7094, 7112, 7131, 7149, 7168, 7186, 7204, 7222, 7240, 7258,
    7276, 7294, 7312, 7330, 7348, 7366, 7384, 7401, 7419, 7437, 7454, 7472, 7489, 7507, 7524, 7542, 7559, 7576, 7594, 7611, 7628, 7645, 7662, 7680, 7697, 7714, 7731, 7747, 7764, 7781, 7798, 7815, 7832, 7848, 7865, 7882, 7898, 7915, 7931, 7948, 7964, 7981, 7997, 8014, 8030, 8046, 8062, 8079, 8095, 8111, 8127, 8143, 8159, 8175, 0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    4096, 4064, 4033, 4003, 3973, 3944, 3916, 3888, 3861, 3835, 3809, 3783, 3758, 3734, 3710, 3686, 3663, 3640, 3618, 3596, 3575, 3554, 3533, 3513, 3493, 3473, 3454, 3435, 3416, 3397, 3379, 3361, 3344, 3327, 3310, 3293, 3276, 3260, 3244, 3228, 3213, 3197, 3182, 3167, 3153, 3138, 3124, 3110, 3096, 3082, 3069, 3055, 3042, 3029, 3016, 3003, 2991, 2978, 2966, 2954, 2942, 2930, 2919, 2907,
    2896, 2885, 2873, 2862, 2852, 2841, 2830, 2820, 2809, 2799, 2789, 2779, 2769, 2759, 2749, 2740, 2730, 2721, 2711, 2702, 2693, 2684, 2675, 2666, 2657, 2649, 2640, 2631, 2623, 2615, 2606, 2598, 2590, 2582, 2574, 2566, 2558, 2550, 2543, 2535, 2528, 2520, 2513, 2505, 2498, 2491, 2484, 2477, 2469, 2462, 2456, 2449, 2442, 2435, 2428, 2422, 2415, 2409, 2402, 2396, 2389, 2383, 2377, 2371, 2364, 2358, 2352, 2346, 2340, 2334, 2328, 2322, 2317, 2311, 2305, 2299, 2294, 2288, 2283, 2277, 2272, 2266, 2261, 2255, 2250, 2245, 2239, 2234, 2229, 2224, 2219, 2214, 2209, 2204, 2199, 2194, 2189, 2184, 2179, 2174, 2170, 2165, 2160, 2155, 2151, 2146, 2142, 2137, 2133, 2128, 2124, 2119, 2115, 2110, 2106, 2102, 2097, 2093, 2089, 2084, 2080, 2076, 2072, 2068, 2064, 2060, 2056, 2052,
};

uint32 clear_image_and_wait(uint32 x, uint32 y, uint32 width, uint32 height, uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x80039F84, "SCUS_942.49");
    PSX_RECT rectangle = {x, y, width, height};
    ClearImage(&rectangle, red, green, blue);
    return DrawSync(0);
}

void game_run(void)
{
    FUNCTION_MARKER(0x8003A070, "SCUS_942.49");
    uint32 loading_environment;
    uint32 peer_pause;
    uint32 local_clock, peer_clock;
    uint32 local_checksum, peer_checksum;

    ResetCallback();
    InitGeom();
    xport_gte_bind_normalization_profile(normalization_coefficients, -320, 512, 1);
    FlushCache();
    ResetGraph(0);
    SetGraphDebug(0);
    SetDispMask(1);
    SetVideoMode(0);
    clear_image_and_wait(0, 0, 1024, 512, 0, 0, 0);
    sint32 startup_index = 0;
    pad_initialize();
    settings_initialize();
#if USE_NET
    online_menu_init();
    #if defined(_WIN32)
    const char *browser = getenv("TM3_ROOMS");
    if (browser && *browser)
        online_open();
    #endif
#endif
    disc_initialize();
    music_set_volume(16);
#if defined(AP_WEB)
    #if 0
    movie_play_scene(0, 0);
    #endif
#else
    if (!online_menu)
        movie_play_scene(0, 0);
#endif
    if (!online_menu)
        movie_play_scene(1, 1);
    loading_environment = ASSET_LEGAL;
    music_set_volume(match_settings.options.music_volume);
    music_read_toc();
    clear_image_and_wait(0, 0, 1024, 512, 0, 0, 0);
    sound_set_effects_volume(match_settings.options.sound_volume);
    GAME_CAMERA *startup_record = frame_render.cameras;
    do
    {
        startup_record->reset = 0;
        startup_record->mode = 3;
        startup_index = (uint32)startup_index + 1;
        ++startup_record;
    } while (startup_index < 5);

    for (;;)
    {
        frame_clock_disconnect();
        pad_stop_feedback();
        DrawSync(0);
        objects_clear();
        if (match_settings.tournament.ending_movie != 0xffffffff)
        {
            clear_image_and_wait(0, 0, 1024, 512, 0, 0, 0);
            music_set_volume(16);
            movie_play_scene(match_settings.tournament.ending_movie, 0);
            music_set_volume(match_settings.options.music_volume);
            clear_image_and_wait(0, 0, 1024, 512, 0, 0, 0);
            match_settings.tournament.ending_movie = 0xffffffff;
            match_settings.flow.current_mode = 0;
            uint32 bytes = asset_files[ASSET_TITLE].bytes;
            uint32 capacity = bytes + 2048 & ~2047;
            TIM_VIEW screen = {malloc(capacity), bytes};
            if (!screen.data)
                game_fail("Cannot allocate loading screen");
            assets_load_file(ASSET_TITLE, screen.data, capacity, NULL);
            DISPENV display_environment;
            SetDefDispEnv(&display_environment, 0, 0, 320, 240);
            uint32 screen_x = (uint16)match_settings.options.screen_x;
            uint32 screen_y = (uint16)match_settings.options.screen_y;
            display_environment.screen.w = 256;
            display_environment.screen.h = 256;
            display_environment.screen.x = screen_x;
            display_environment.screen.y = screen_y;
            PutDispEnv(&display_environment);
            DrawSync(0);
            tim_upload(screen);
            free(screen.data);
        }
#if USE_NET
        if (online_match)
            online_setup();
        else
#endif
            match_apply_settings();
        if (match_settings.flow.reset_display != 0)
        {
            clear_image_and_wait(0, 240, 1024, 272, 0, 0, 0);
            clear_image_and_wait(640, 0, 384, 512, 0, 0, 0);
            uint32 bytes = asset_files[loading_environment].bytes;
            uint32 capacity = bytes + 2048 & ~2047;
            TIM_VIEW screen = {malloc(capacity), bytes};
            if (!screen.data)
                game_fail("Cannot allocate loading screen");
            assets_load_file(loading_environment, screen.data, capacity, NULL);
            clear_image_and_wait(0, 0, 1024, 512, 0, 0, 0);
            tim_upload(screen);
            free(screen.data);
            loading_environment = ASSET_TITLE;
            assets_load_stage();
        }
        heap_reset(1);
        music_set_volume(match_settings.options.music_volume);
        if (match_settings.game_type == 0)
        {
            uint32 previous = music_track_count();
            uint32 parameter = match_settings.stage;
            music_play(2, MUSIC_WITH_INTRO, (const uint32[]){previous + parameter - 8, parameter});
        }
        else
        {
            uint32 parameter;
            if (match_settings.flow.display_mode == 2)
                parameter = 8;
            else
                parameter = match_settings.stage;
            music_play(1, MUSIC_STAGE, (const uint32[]){parameter});
        }
        sound_stop_all();
        uint32 state_player = 0;
        if ((sint32)match_settings.local_players > 0)
        {
            GAME_CAMERA *destination = frame_render.cameras;
            do
            {
                destination->orbit = 0;
                uint32 value = match_settings.players[state_player].controls.camera;
                ++state_player;
                destination->mode = value;
                sint32 count = match_settings.local_players;
                ++destination;
                if ((sint32)state_player >= count)
                    break;
            } while (1);
        }
        frame_buffers_init();
        hud_reset_messages();
        weapon_initialize_tables();
        world_init_navigation();
        world_spawn_objects();
        match_spawn_by_mode();
#if USE_NET
        if (online_match)
            online_loaded();
#endif
        if (match_settings.remote_players != 0)
        {
            serial_set_timeout(0, (SERIAL_TIMEOUT_CONFIG){NULL, 5, NULL});
            if (serial_handshake(match_settings.human_players, 0) == 0)
            {
                for (uint32 screen = 0; screen < 2; ++screen)
                {
                    DRAWENV draw_environment;
                    SetDefDrawEnv(&draw_environment, screen * 320, 0, 320, 240);
                    PutDrawEnv(&draw_environment);
                    frame_advance();
                    for (uint32 index = 0; index < 3; ++index)
                    {
                        AddPrim(frame_render.draw->ordering, &frame_render.draw->layers[index]);
                    }
                    uint32 red = terrain.environment.text.red;
                    uint32 green = terrain.environment.text.green;
                    uint32 y = 120 - ((uint32)small_font.line_height >> 1) - small_font.line_height;
                    uint32 blue = terrain.environment.text.blue;
                    hud_draw_text("WAITING FOR", &small_font, 160, y, frame_render.draw->ordering, 22, red, green, blue, 2u, 2u);
                    red = terrain.environment.text.red;
                    green = terrain.environment.text.green;
                    y = ((uint32)small_font.line_height >> 1) + 120;
                    blue = terrain.environment.text.blue;
                    hud_draw_text("OTHER CONSOLE", &small_font, 160, y, frame_render.draw->ordering, 22, red, green, blue, 2u, 2u);
                    menu_draw_help(&menu_help[HELP_QUIT]);
                    DrawOTag(&frame_render.draw->ordering[2047]);
                    DrawSync(0);
                }
                for (;;)
                {
                    /* keep cancellation responsive while waiting for a peer */
                    VSync(0);
                    if (serial_handshake(match_settings.human_players, 0) != 0)
                        break;
                    if (match_settings.flow.requested_mode != 0)
                        break;
                    pad_poll(8);
                    if ((pad_inputs[0].pressed & 16) != 0)
                    {
                        match_settings.flow.requested_mode = (match_settings.options.in_game_menu != 0 ? 1 : 4);
                    }
                }
            }
            serial_set_timeout(1, (SERIAL_TIMEOUT_CONFIG){&frame_clock.ticks, 5, NULL});
        }
        pad_poll(8);
        pad_poll(8);
        pad_poll(8);
        if (((sint8)pad_inputs[match_settings.local_players - 1].port) != -1 && (sint32)match_settings.local_players > 0)
        {
            uint32 player = 0;
            const PAD_INPUT *packet = pad_inputs;
            do
            {
                uint32 identifier = packet->port;
                saved_pad_ids[player] = (uint8)identifier;
                sint32 count = match_settings.local_players;
                ++player;
                ++packet;
                if ((sint32)player >= count)
                    break;
            } while (1);
        }
        if (match_settings.flow.display_mode != 0 || match_settings.remote_players != 0)
        {
            pad_reset_inputs();
        }
        if ((sint32)match_settings.local_players > 0)
        {
            uint32 player = 0;
            do
            {
                uint32 enabled = 0;
                if (match_settings.flow.current_mode == 3)
                    enabled = match_settings.players[player].controls.vibration != 0;
                pad_enable_feedback(player, enabled);
                sint32 count = match_settings.local_players;
                ++player;
                if ((sint32)player >= count)
                    break;
            } while (1);
        }
        peer_pause = 0;
        frame_clock_reset();
        uint32 main_cancellation = match_settings.flow.requested_mode;
        match_iteration = 0;
        uint32 main_render_this_iteration = 1;
        if (main_cancellation == 0)
        {
            for (;;)
            {
#if USE_NET
                if (room)
                {
                    online_poll();
                    if (match_settings.flow.requested_mode)
                        break;
                }
#endif
                if (!frame_step_begin())
                    continue;
                if (main_render_this_iteration != 0)
                {
                    frame_advance();
                }
                pad_poll(4);
#if USE_NET
                if (online_match)
                {
                    sint32 advance = online_begin();
                    if (match_settings.flow.requested_mode)
                        break;
                    if (advance)
                    {
                        if (advance == 1)
                        {
                            objects_update();
                            online_end();
                        }
                        GAME_CAMERA *camera = &frame_render.cameras[0];
                        if (camera->reset)
                            hd_camera_cut(0);
                        camera_update(camera, &pad_inputs[0]);
                        camera->reset = 0;
                        if (advance == 1)
                        {
                            sound_mix_voices();
                            world_animate_texture();
                            hud_tick_messages();
                            ++match_iteration;
                        }
                    }
                    frame_render_views();
                    frame_submit();
                    frame_step_end();
                    if (match_settings.flow.requested_mode)
                        break;
                    continue;
                }
#endif
                if (match_settings.flow.display_mode == 0)
                {
                    if (match_settings.flow.current_mode - 1 < 2)
                    {
                        uint32 pressed = pad_inputs[0].pressed & 0x800;
                        if (pressed != 0 || match_settings.flow.current_mode == 1 && pad_inputs[0].idle_frames >= 1800)
                        {
                            if (match_settings.options.in_game_menu != 0)
                            {
                                if (pressed != 0)
                                    match_settings.flow.display_mode = 1;
                                else
                                    match_settings.flow.requested_mode = 1;
                            }
                            else
                            {
                                match_settings.flow.requested_mode = 4;
                            }
                            uint32 buttons = pad_inputs[0].pressed;
                            pad_inputs[0].idle_frames = 0;
                            pad_inputs[0].pressed = (uint16)(buttons & 0xf7ff);
                        }
                    }
                    else
                    {
                        sint32 count = match_settings.local_players;
                        if (count > 0)
                        {
                            uint32 player = 0;
                            const PAD_INPUT *packet = pad_inputs;
                            do
                            {
                                uint32 changed = packet->pressed & 0x800;
                                if (changed == 0)
                                {
                                    if (((sint8)saved_pad_ids[player]) != ((sint8)packet->port))
                                        changed = 1;
                                    else if (packet->disconnected_frames >= 10)
                                        changed = 1;
                                }
                                if (changed != 0 && match_settings.flow.current_mode == 3)
                                {
                                    match_settings.pause_player = player + 1;
                                    break;
                                }
                                ++player;
                                ++packet;
                                if ((sint32)player >= count)
                                    break;
                            } while (1);
                        }
                    }
                }
                if (match_settings.remote_players != 0 && match_settings.flow.current_mode == 3)
                {
                    local_clock = match_get_iteration();
                    local_checksum = match_random_state();
                    for (;;)
                    {
                        /* original receive-ownership repair: TM3-MAIN-SERIAL-001 */
                        uint32 serial_role = serial_get_role();
                        uint32 success = serial_transfer(&match_settings.pause_player, 4, &peer_pause, 4);
                        if (success != 0 && (serial_role == 1 || serial_role == 2) && match_settings.pause_player == 0 && peer_pause == 0)
                        {
                            uint32 local_count = match_settings.local_players;
                            uint32 other_count = match_settings.remote_players;
                            if (local_count > 4 || other_count > 4)
                                game_fail("Invalid Link input count");
                            success = serial_transfer(pad_inputs, local_count * 24, pad_inputs + local_count, other_count * 24);
                            if (success != 0)
                            {
                                success = serial_transfer(&local_clock, 4, &peer_clock, 4);
                                if (success != 0)
                                    success = serial_transfer(&local_checksum, 4, &peer_checksum, 4);
                            }
                        }
                        else
                        {
                            success = 0;
                        }
                        if (success == 0)
                        {
                            if (match_settings.flow.requested_mode != 0)
                                break;
                            if (pause_run(peer_pause) == 5)
                            {
                                match_settings.flow.requested_mode = (match_settings.options.in_game_menu != 0 ? 1 : 4);
                            }
                            continue;
                        }
                        if (match_settings.flow.requested_mode != 0)
                            break;
                        uint32 received = peer_clock;
                        uint32 sent = local_clock;
                        if (received != sent)
                        {
                            match_handle_link_error(1);
                        }
                        else
                        {
                            received = peer_checksum;
                            sent = local_checksum;
                            if (received != sent)
                                match_handle_link_error(2);
                        }
                        break;
                    }
                }
                else if (match_settings.pause_player != 0)
                {
                    if (pause_run(0) == 5)
                    {
                        match_settings.flow.requested_mode = (match_settings.options.in_game_menu != 0 ? 1 : 4);
                    }
                }
                objects_update();
                if ((sint32)match_settings.local_players > 0)
                {
                    uint32 player = 0;
                    const PAD_INPUT *packet = pad_inputs;
                    GAME_CAMERA *record = frame_render.cameras;
                    do
                    {
                        /* the selection menu requests an absolute orbit every tick */
                        if (record->reset && !(match_settings.flow.display_mode == 2 && record->mode == 4))
                            hd_camera_cut(player);
                        camera_update(record, packet);
                        ++packet;
                        sint32 count = match_settings.local_players;
                        ++player;
                        ++record;
                        if ((sint32)player >= count)
                            break;
                    } while (1);
                }
                sound_mix_voices();
                world_animate_texture();
                hud_tick_messages();
                if (main_render_this_iteration != 0)
                {
                    frame_render_views();
                    frame_submit();
                }
                uint32 main_special_mode = match_settings.flow.display_mode;
                if (main_special_mode != 0)
                {
#if USE_NET
                    if (online_menu)
                        online_update();
                    else
#endif
                        menu_update();
                }
                else if ((sint32)match_settings.local_players > 0)
                {
                    uint32 player = 0;
                    const PAD_INPUT *packet = pad_inputs;
                    GAME_CAMERA *record = frame_render.cameras;
                    do
                    {
                        if ((packet->pressed & 0x100) != 0)
                        {
                            uint32 selection = record->mode + 1;
                            record->mode = selection;
                            if (selection >= 4)
                                record->mode = 0;
                            record->reset = 1;
                        }
                        else
                        {
                            record->reset = 0;
                        }
                        uint32 selection = record->mode;
                        ++record;
                        ++packet;
                        ++player;
                        match_settings.players[player - 1].controls.camera = selection;
                        if ((sint32)player >= (sint32)match_settings.local_players)
                            break;
                    } while (1);
                }
                if (main_special_mode == 0 && match_settings.flow.current_mode - 1 < 2)
                {
                    uint32 toggle_render = 0;
                    uint32 player = 0;
                    if ((sint32)match_settings.local_players > 0)
                    {
                        const PAD_INPUT *packet = pad_inputs;
                        GAME_CAMERA *record = frame_render.cameras;
                        do
                        {
                            GAME_OBJECT *selected = record->vehicle;
                            if (selected == 0)
                            {
                                if ((packet->pressed & 12) != 0)
                                {
                                    GAME_OBJECT *first = match_settings.registry.vehicles[0];
                                    record->reset = 1;
                                    record->vehicle = first;
                                }
                            }
                            else
                            {
                                sint32 length = match_settings.registry.count;
                                uint32 index = 0;
                                if (length > 0)
                                {
                                    do
                                    {
                                        if (selected == match_settings.registry.vehicles[index])
                                            break;
                                        ++index;
                                    } while ((sint32)index < length);
                                }
                                if ((packet->pressed & 4) != 0)
                                {
                                    --index;
                                    if ((sint32)index < 0)
                                        index = match_settings.registry.count - 1;
                                }
                                if ((packet->pressed & 8) != 0)
                                {
                                    length = match_settings.registry.count;
                                    ++index;
                                    if ((sint32)index >= length)
                                        index = 0;
                                }
                                XASSERT(index < VEHICLE_CAPACITY);
                                GAME_OBJECT *previous = record->vehicle;
                                GAME_OBJECT *next = match_settings.registry.vehicles[index];
                                if (previous != next)
                                {
                                    record->vehicle = next;
                                    record->reset = 1;
                                }
                            }
                            if ((packet->buttons & 2) != 0)
                                record->orbit -= 16;
                            if ((packet->buttons & 1) != 0)
                                record->orbit += 16;
                            if ((packet->buttons & 0x8000) != 0)
                            {
                                frame_delay_step(3);
                            }
                            if (((uint32)packet->buttons & 0x2000) != 0)
                                toggle_render = 1;
                            if (((uint32)packet->buttons & 0x4000) != 0)
                            {
                                sound_stop_all();
                                do
                                {
                                    if (frame_page_poll(2))
                                        pad_poll(8);
                                } while ((packet->buttons & 0x4000) != 0);
                            }
                            ++packet;
                            sint32 count = match_settings.local_players;
                            ++player;
                            ++record;
                            if ((sint32)player >= count)
                                break;
                        } while (1);
                    }
                    if (toggle_render != 0 && main_render_this_iteration != 0)
                        main_render_this_iteration = 0;
                    else
                        main_render_this_iteration = 1;
                }
                match_update_outcome();
                uint32 cancellation = match_settings.flow.requested_mode;
                match_iteration += 1;
                frame_step_end();
                /* repeat the inner loop only when cancellation is zero */
                if (cancellation != 0)
                    break;
            }
        }
        gpu_set_raster(1);
        sound_stop_all();
        match_end_noop();
    }
}

/* authorized fullscreen movie replacement through the shared player */
uint32 movie_play_scene(uint32 movie, uint32 skippable)
{
    FUNCTION_MARKER(0x800562C0, "SCUS_942.49");
    return movie_play(movie, skippable);
}

void startup_run_initializers(void)
{
    FUNCTION_MARKER(0x800625F4, "SCUS_942.49");
    /* The original linked initializer count is zero */
}
