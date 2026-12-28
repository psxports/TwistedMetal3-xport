#include "game.h"
#include "psx_spu.h"

uint32 pause_menu(uint32 player, uint32 remote_pause);

uint32 pause_run(uint32 options)
{
    FUNCTION_MARKER(0x80039EC0, "SCUS_942.49");
    frame_clock_disconnect();
    if (match_settings.remote_players)
        serial_set_timeout(0, (SERIAL_TIMEOUT_CONFIG){NULL, 2, NULL});
    if (!match_settings.pause_player)
        match_settings.pause_player = 1;
    DrawSync(0);
    uint32 result = pause_menu(match_settings.pause_player - 1, options);
    DrawSync(0);
    uint32 mode = match_settings.remote_players;
    match_settings.pause_player = 0;
    if (mode)
        serial_set_timeout(1, (SERIAL_TIMEOUT_CONFIG){&frame_clock.ticks, 5, NULL});
    frame_clock_reset();
    return result;
}

uint32 pause_init_packets(FRAME_PACKETS *packets)
{
    FUNCTION_MARKER(0x8003AFA8, "SCUS_942.49");
    PAUSE_PACKETS *pause = &packets->pause;
    pause->environment = packets->overlay;
    const WORLD_TEXTURE *texture = &terrain.textures[0];
    SPRT *sprite = &pause->title;
    setSprt(sprite);
    setShadeTex(sprite, 1);
    setSemiTrans(sprite, 0);
    setWH(sprite, texture->right - texture->left + 1, texture->bottom - texture->top + 1);
    setUV0(sprite, texture->left, texture->top);
    sprite->p[0].attr = texture->clut;
    SetDrawMode1(&pause->mode, 0, match_settings.options.dither, texture->page);
    for (uint32 index = 0; index < 2; ++index)
    {
        POLY_G4 *quad = &pause->gradient[index];
        setPolyG4(quad);
        setSemiTrans(quad, 0);
        setRGB0(quad, 8, 8, index ? 255 : 8);
        setRGB1(quad, 8, 8, index ? 255 : 8);
        setRGB2(quad, 8, 8, index ? 8 : 255);
        setRGB3(quad, 8, 8, index ? 8 : 255);
    }
    for (uint32 index = 0; index < 3; ++index)
    {
        TILE *tile = &pause->borders[index];
        setTile(tile);
        setSemiTrans(tile, 0);
        setRGB0(tile, 128, 128, 128);
        if (index < 2)
            tile->w = 1;
        else
            setWH(tile, sprite->w - 2, 1);
    }
    for (uint32 index = 0; index < 2; ++index)
    {
        POLY_G4 *quad = &pause->volume[index];
        setPolyG4(quad);
        setSemiTrans(quad, 0);
        setRGB0(quad, 0, 128, 255);
        setRGB1(quad, 0, 255, 0);
        setRGB2(quad, 0, 64, 127);
        setRGB3(quad, 0, 127, 0);
    }
    return 0;
}

uint32 pause_menu(uint32 player, uint32 remote_pause)
{
    FUNCTION_MARKER(0x8003B2A0, "SCUS_942.49");
    static const char *const actions[6] = {"RESUME", "CAMERA", "SPLIT", "SOUND", "MUSIC", "QUIT"};
    static const char *const views[4] = {"IN CAR", "CLOSE", "MEDIUM", "FAR"};
    static const char *const choices[2] = {"YES", "NO"};
    PAD_INPUT saved_input_packets[8];
    uint16 hint_buttons[16];
    char hint_text[16];
    sint8 local_choice;
    sint8 remote_choice[3];
    uint32 phase = 0;
    uint32 selected = 0;
    uint32 submenu = 0;
    uint32 confirmation = 0;
    uint32 previous_selection = 0;
    uint32 result;
    uint32 i;

    memcpy(saved_input_packets, pad_inputs, sizeof(pad_inputs));
    pad_stop_feedback();
    sound_stop_all();
    disc_pause();
    frame_schedule_reset();
    result = remote_pause ? 0xFFFFFFFE : 0xFFFFFFFF;
    do
    {
        sint32 width;
        sint32 menu_height;
        sint32 extra_hint = 0;
        uint32 count;
        const PLAYER_VIEW *view;
        uint32 window_x;
        uint32 window_y;
        const PAD_INPUT *input;
        sint32 saved_id;

        if (!frame_step_begin())
            continue;
        frame_render_views();
        DrawSync(0);
        frame_clock.draw_complete = 1;
        frame_clock.elapsed = 2;
        frame_submit();
        frame_step_end();
        frame_advance();
        PAUSE_PACKETS *pause = &frame_render.draw->pause;
        width = pause->title.w;
        if (!match_settings.game_type)
        {
            if (match_settings.stage || match_settings.tournament.stage_cleared)
            {
                if ((sint32)(match_settings.human_players + match_settings.tournament.allies) < 2)
                    extra_hint = 1;
            }
        }
        menu_height = pause->title.h + 4 + (uint32)extra_hint * (button_font.height + 4);
        menu_height += frame_layout_count(match_settings.local_players) == 1 ? 57 : 68;
        window_x = frame_render.view_width;
        window_x = (sint32)(window_x - width) / 2;
        XASSERT(player < 4);
        view = &frame_current_layout()->views[player];
        window_x += view->x;
        if ((sint32)window_x < 8)
            window_x = 8;
        if (312 - width < (sint32)window_x)
            window_x = 312 - width;
        window_y = (frame_render.view_height - menu_height) / 2;
        window_y += view->y;
        if ((sint32)window_y < 8)
            window_y = 8;
        if (232 - menu_height < (sint32)window_y)
            window_y = 232 - menu_height;

        pad_poll(8);
        if (((sint8)pad_inputs[match_settings.local_players - 1].port) != -1 && (sint32)match_settings.local_players > 0)
        {
            /* The original polling loop has one count load and no further effects */
            (void)match_settings.local_players;
        }
        input = &pad_inputs[player];
        saved_id = (sint8)saved_pad_ids[player];
        if (saved_id != ((sint8)input->port))
        {
            input = NULL;
            for (i = 0; (sint32)i < (sint32)player; ++i)
            {
                PAD_INPUT *packet = &pad_inputs[i];
                if (saved_id == (sint8)packet->port)
                    input = packet;
            }
        }
        if (result == 0xFFFFFFFE)
        {
            hud_draw_text("OTHER CONSOLE PAUSED", &small_font, 160, 120, frame_render.draw->ordering, 20, 3, 2);
            count = match_settings.local_players;
            if ((sint32)count > 0)
            {
                count = match_settings.local_players;
                i = 0;
                do
                {
                    PAD_INPUT *packet = &pad_inputs[i];
                    uint32 interrupted = packet->pressed & 0x800;
                    if (!interrupted)
                    {
                        interrupted = ((sint8)saved_pad_ids[i]) != ((sint8)packet->port);
                        if (!interrupted)
                            interrupted = packet->disconnected_frames >= 10;
                    }
                    if (interrupted)
                    {
                        player = i;
                        result = 0xFFFFFFFF;
                        break;
                    }
                    ++i;
                } while ((sint32)i < (sint32)count);
            }
        }
        else
        {
            uint32 text_x;
            uint32 text_y;
            sint32 s;
            sint32 pulse;
            const char *hint;
            uint32 right;
            uint32 left;
            uint32 bottom;

            phase += match_settings.flow.display_mode == 2 ? 409 : 273;
            s = rsin(phase);
            text_y = window_y + pause->title.h + 4;
            pulse = s / 2 + 4096;
            text_x = window_x + 20;
            if (submenu == 0)
            {
                if (input)
                {
                    if (input->pressed & 0x40)
                    {
                        if (selected - 3 >= 2)
                            sound_play_sample(17, 0, 0x3FFF, 0x3FFF);
                        if (selected == 1)
                            submenu = 1;
                        else if (selected == 5)
                        {
                            submenu = 2;
                            confirmation = 1;
                        }
                        else if (selected == 0)
                            result = 0;
                    }
                    else
                    {
                        uint32 step = (uint32)input->pressed & 0x4000 ? 1 : (uint32)input->pressed & 0x1000 ? 0xFFFFFFFF : 0;
                        count = match_settings.local_players;
                        do
                        {
                            selected += step;
                            if ((sint32)selected < 0)
                                selected = 5;
                            else if (selected >= 6)
                                selected = 0;
                            if (selected != 2)
                                break;
                        } while (frame_layout_count(count) == 1);
                    }
                    if (selected == 2)
                    {
                        uint32 step = (uint32)input->pressed & 0x8000 ? 0xFFFFFFFF : (uint32)input->pressed & 0x2000 ? 1 : 0;
                        if (step)
                        {
                            uint32 *slot;
                            sint32 maximum;
                            sint32 current;
                            count = match_settings.local_players;
                            slot = &match_settings.layouts[count - 1];
                            *slot += step;
                            uint32 layout_count = frame_layout_count(count);
                            current = *slot;
                            maximum = layout_count - 1;
                            if (maximum < current)
                                *slot = 0;
                            else if (current < 0)
                                *slot = maximum;
                            menu_settings.layouts[count - 1] = *slot;
                            DrawSync(0);
                            frame_configure_views();
                            frame_init_hud_packets(&frame_packets[0]);
                            frame_init_hud_packets(&frame_packets[1]);
                        }
                    }
                    if (selected == 3)
                    {
                        if (input->buttons & 0x2000)
                        {
                            if ((sint32)match_settings.options.sound_volume < 16)
                                match_settings.options.sound_volume += 1;
                        }
                        if (input->buttons & 0x8000)
                        {
                            if ((sint32)match_settings.options.sound_volume > 0)
                                match_settings.options.sound_volume = (sint32)match_settings.options.sound_volume - 1;
                        }
                    }
                    if (selected == 4)
                    {
                        if (input->buttons & 0x2000)
                        {
                            if ((sint32)match_settings.options.music_volume < 16)
                                match_settings.options.music_volume += 1;
                        }
                        if (input->buttons & 0x8000)
                        {
                            if ((sint32)match_settings.options.music_volume > 0)
                                match_settings.options.music_volume = (sint32)match_settings.options.music_volume - 1;
                        }
                        if (previous_selection != 4)
                            disc_play();
                        music_set_volume(match_settings.options.music_volume);
                    }
                    else
                        disc_pause();
                    sound_set_effects_volume(match_settings.options.sound_volume);
                    if (selected == 3)
                    {
                        if (previous_selection == 3)
                            sound_set_voice_volume(0, 5119, 5119);
                        else
                            sound_play_sample(2, 0, 5119, 5119);
                    }
                    else if (previous_selection != selected)
                        sound_play_sample(18, 0, 0x3FFF, 0x3FFF);
                    if (previous_selection == 3 && selected != 3)
                        sound_stop_voice(0);
                }
                pause->gradient[1].p[3].xy.y = (sint16)(window_y + menu_height);
                pause->gradient[1].p[2].xy.y = (sint16)(window_y + menu_height);
                previous_selection = selected;
                if (!match_settings.game_type)
                {
                    uint32 hint_level = match_settings.stage;
                    if (hint_level || match_settings.tournament.stage_cleared)
                    {
                        if ((sint32)(match_settings.human_players + match_settings.tournament.allies) < 2 && input)
                        {
                            if (match_settings.tournament.stage_cleared)
                                ++hint_level;
                            password_generate(match_settings.difficulty, hint_level, match_settings.vehicle_types[0], hint_buttons);
                            uint32 button = hint_buttons[0];
                            hint_text[0] = 0;
                            for (i = 0; button; button = hint_buttons[++i])
                            {
                                uint32 button_type = input->profile;
                                const char *label = controls_icon_label(button, button_type);
                                if (label)
                                    strcat(hint_text, label);
                            }
                            hud_draw_text(hint_text, &button_font, window_x + width / 2 + 1, text_y, frame_render.draw->ordering, 4);
                            text_y += 4 + button_font.height;
                        }
                    }
                }
                for (i = 0; i < 6; ++i)
                {
                    const char *label = actions[i];
                    POLY_G4 *bar = &pause->volume[i == 3 ? 0 : 1];
                    uint32 has_bar = i == 3 || i == 4;
                    if (i == 2)
                    {
                        if (frame_layout_count(match_settings.local_players) == 1)
                            continue;
                    }
                    if (i == selected)
                    {
                        if (has_bar)
                        {
                            AddPrim(frame_render.draw->ordering, bar);
                        }
                        uint32 highlight_y = (small_font.line_height >> 1) + text_y;
                        uint32 brightness;
                        pause->gradient[1].p[1].xy.y = (sint16)highlight_y;
                        pause->gradient[1].p[0].xy.y = (sint16)highlight_y;
                        pause->gradient[0].p[3].xy.y = (sint16)highlight_y;
                        pause->gradient[0].p[2].xy.y = (sint16)highlight_y;
                        brightness = (sint32)(170 * (uint32)pulse) >> 12;
                        hud_draw_text(label, &small_font, text_x, text_y, frame_render.draw->ordering, 18, brightness, brightness, brightness, 1, 1);
                        hud_draw_text(label, &small_font, text_x - 1, text_y - 1, frame_render.draw->ordering, 2, 0, 0, 0);
                    }
                    else
                    {
                        hud_draw_text(label, &small_font, text_x, text_y, frame_render.draw->ordering, 0);
                        if (has_bar)
                        {
                            AddPrim(frame_render.draw->ordering, bar);
                        }
                    }
                    if (i == 3)
                        pause->volume[0].p[0].xy.y = (sint16)(text_y + 2);
                    if (i == 4)
                        pause->volume[1].p[0].xy.y = (sint16)(text_y + 2);
                    text_y += 11;
                }
                for (i = 0; i < 2; ++i)
                {
                    POLY_G4 *bar = &pause->volume[i];
                    uint32 bar_y;
                    uint32 bar_right;
                    bar->p[2].xy.x = (sint16)text_x;
                    bar->p[0].xy.x = (sint16)text_x;
                    bar->p[1].xy.x = (sint16)text_x;
                    bar_y = (uint16)bar->p[0].xy.y;
                    bar_right = (uint16)bar->p[1].xy.x + (sint32)((width - (bar->p[0].xy.x - window_x + 8)) * (i == 0 ? match_settings.options.sound_volume : match_settings.options.music_volume)) / 16;
                    bar->p[1].xy.x = (sint16)bar_right;
                    bar->p[3].xy.x = (sint16)bar_right;
                    bar->p[1].xy.y = (sint16)bar_y;
                    bar->p[3].xy.y = (sint16)(bar_y + 4);
                    bar->p[2].xy.y = (sint16)(bar_y + 4);
                }
            }
            else if (submenu == 1)
            {
                GAME_CAMERA *camera = &frame_render.cameras[player];
                if (input)
                {
                    if (input->pressed & 0x40)
                    {
                        sound_play_sample(17, 0, 0x3FFF, 0x3FFF);
                        submenu = 0;
                    }
                    if (input->pressed & 0x4000)
                    {
                        sound_play_sample(18, 0, 0x3FFF, 0x3FFF);
                        uint32 next_camera = camera->mode + 1;
                        camera->mode = next_camera;
                        if (next_camera >= 4)
                            camera->mode = 0;
                    }
                    if (input->pressed & 0x1000)
                    {
                        sound_play_sample(18, 0, 0x3FFF, 0x3FFF);
                        uint32 next_camera = camera->mode - 1;
                        camera->mode = next_camera;
                        if (next_camera >= 4)
                            camera->mode = 3;
                    }
                    uint32 current_camera = camera->mode;
                    match_settings.players[player].controls.camera = current_camera;
                }
                camera->reset = 1;
                camera_update(camera, &pad_inputs[player]);
                uint32 camera_bottom = (uint16)pause->title.h + window_y + 50;
                pause->gradient[1].p[3].xy.y = (sint16)camera_bottom;
                pause->gradient[1].p[2].xy.y = (sint16)camera_bottom;
                for (i = 0; i < 4; ++i)
                {
                    const char *label = views[i];
                    if (i == camera->mode)
                    {
                        uint32 highlight_y = (small_font.line_height >> 1) + text_y;
                        uint32 brightness;
                        pause->gradient[1].p[1].xy.y = (sint16)highlight_y;
                        pause->gradient[1].p[0].xy.y = (sint16)highlight_y;
                        pause->gradient[0].p[3].xy.y = (sint16)highlight_y;
                        pause->gradient[0].p[2].xy.y = (sint16)highlight_y;
                        brightness = (sint32)(170 * (uint32)pulse) >> 12;
                        hud_draw_text(label, &small_font, text_x, text_y, frame_render.draw->ordering, 18, brightness, brightness, brightness, 1, 1);
                        hud_draw_text(label, &small_font, text_x - 1, text_y - 1, frame_render.draw->ordering, 2, 0, 0, 0);
                    }
                    else
                        hud_draw_text(label, &small_font, text_x, text_y, frame_render.draw->ordering, 0);
                    text_y += 11;
                }
            }
            else if (submenu == 2)
            {
                if (input)
                {
                    if (input->pressed & 0x40)
                    {
                        sound_play_sample(17, 0, 0x3FFF, 0x3FFF);
                        if (confirmation)
                            submenu = 0;
                        else
                            result = selected;
                    }
                    else if (input->pressed & 0x5000)
                    {
                        sound_play_sample(18, 0, 0x3FFF, 0x3FFF);
                        confirmation ^= 1;
                    }
                }
                sint32 title_width = pause->title.w;
                uint32 confirmation_bottom = (uint16)pause->title.h + window_y + 61;
                pause->gradient[1].p[3].xy.y = (sint16)confirmation_bottom;
                pause->gradient[1].p[2].xy.y = (sint16)confirmation_bottom;
                hud_draw_text("CONFIRM", &small_font, window_x + title_width / 2, text_y, frame_render.draw->ordering, 22, 96, 96, 128, 1, 1);
                text_y += 11;
                hud_draw_text(actions[selected], &small_font, window_x + pause->title.w / 2, text_y, frame_render.draw->ordering, 22, 96, 96, 128, 1, 1);
                text_y += 22;
                for (i = 0; i < 2; ++i)
                {
                    const char *label = choices[i];
                    if (i == confirmation)
                    {
                        uint32 highlight_y = (small_font.line_height >> 1) + text_y;
                        uint32 brightness;
                        pause->gradient[1].p[1].xy.y = (sint16)highlight_y;
                        pause->gradient[1].p[0].xy.y = (sint16)highlight_y;
                        pause->gradient[0].p[3].xy.y = (sint16)highlight_y;
                        pause->gradient[0].p[2].xy.y = (sint16)highlight_y;
                        brightness = (sint32)(170 * (uint32)pulse) >> 12;
                        hud_draw_text(label, &small_font, text_x, text_y, frame_render.draw->ordering, 18, brightness, brightness, brightness, 1, 1);
                        hud_draw_text(label, &small_font, text_x - 1, text_y - 1, frame_render.draw->ordering, 2, 0, 0, 0);
                    }
                    else
                        hud_draw_text(label, &small_font, text_x, text_y, frame_render.draw->ordering, 0);
                    text_y += 11;
                }
            }

            setXY0(&pause->title, window_x, window_y);
            AddPrim(frame_render.draw->ordering, &pause->title);
            AddPrim(frame_render.draw->ordering, &pause->mode);
            if (!input)
            {
                sint32 highlight_y = pause->gradient[0].p[2].xy.y;
                uint32 glyph_height = small_font.line_height;
                hud_draw_text("?", &small_font, window_x + 5, highlight_y - (glyph_height >> 1), frame_render.draw->ordering, 18, 255, 255, 0, 1, 1);
            }
            else
            {
                if (!submenu && selected - 2 < 3)
                    hint = "j";
                else
                    hint = input->profile == 1 ? "a" : "h";
                hud_draw_text(hint, &button_font, window_x + 2, pause->gradient[0].p[2].xy.y - ((uint32)button_font.height >> 1), frame_render.draw->ordering, 0);
            }
            bottom = (uint16)window_y + (uint16)pause->title.h;
            left = window_x + 1;
            right = (uint16)pause->title.w + window_x - 1;
            pause->gradient[0].p[0].xy.y = (sint16)bottom;
            pause->gradient[0].p[1].xy.y = (sint16)bottom;
            for (i = 0; i < 2; ++i)
            {
                POLY_G4 *quad = &pause->gradient[i];
                quad->p[0].xy.x = quad->p[2].xy.x = (sint16)left;
                quad->p[1].xy.x = quad->p[3].xy.x = (sint16)right;
                AddPrim(frame_render.draw->ordering, quad);
            }
            uint32 frame_bottom = (uint16)pause->gradient[1].p[2].xy.y;
            setXY0(&pause->borders[0], window_x, bottom);
            setXY0(&pause->borders[1], right, bottom);
            pause->borders[0].h = pause->borders[1].h = (sint16)(frame_bottom - (uint16)bottom + 1);
            setXY0(&pause->borders[2], left, frame_bottom);
            for (i = 0; i < 3; ++i)
            {
                AddPrim(frame_render.draw->ordering, &pause->borders[i]);
            }
        }
        AddPrim(frame_render.draw->ordering, &frame_display_packets()->pause.environment);
        if (match_settings.remote_players && match_settings.flow.current_mode == 3)
        {
            local_choice = result;
            /* original receive-ownership repair: TM3-PAUSE-SERIAL-001 */
            uint32 serial_role = serial_get_role();
            uint32 exchanged = serial_transfer(&local_choice, 1, remote_choice, 1);
            if (exchanged && (serial_role == 1 || serial_role == 2))
            {
                if (local_choice == -1)
                    local_choice = 1;
                else if (local_choice == -2)
                    local_choice = 0;
                else if (local_choice == 0)
                    local_choice = 2;
                else if (local_choice == 5)
                    local_choice = 3;
                if (remote_choice[0] == -1)
                    remote_choice[0] = 1;
                else if (remote_choice[0] == -2)
                    remote_choice[0] = 0;
                else if (remote_choice[0] == 0)
                    remote_choice[0] = 2;
                else if (remote_choice[0] == 5)
                    remote_choice[0] = 3;
                static const sint8 pause_results[5][5] = {
                    {0,  -2, 0,  5, 0},
                    {-1, -1, -1, 5, 0},
                    {0,  -2, 0,  5, 0},
                    {5,  5,  5,  5, 0},
                    {0,  0,  0,  0, 0},
                };
                if ((uint32)local_choice >= 5 || (uint32)remote_choice[0] >= 5)
                    game_fail("Invalid link pause choice");
                result = pause_results[local_choice][remote_choice[0]];
            }
            else if (result != 5)
                result = 0xFFFFFFFF;
        }
    } while (result + 2 < 2);
    sound_stop_all();
    disc_play();
    pad_poll(8);
    {
        uint32 count = match_settings.local_players;
        sint32 last_id = (sint8)pad_inputs[count - 1].port;
        if (last_id != -1)
        {
            for (i = 0; (sint32)i < (sint32)count;)
            {
                uint32 id = pad_inputs[i].port;
                saved_pad_ids[i] = (uint8)id;
                count = match_settings.local_players;
                ++i;
            }
        }
        memcpy(pad_inputs, saved_input_packets, sizeof(pad_inputs));
        if (last_id != -1)
        {
            count = match_settings.local_players;
            for (i = 0; (sint32)i < (sint32)count;)
            {
                uint32 id = saved_pad_ids[i];
                ++i;
                pad_inputs[i - 1].port = (uint8)id;
                count = match_settings.local_players;
            }
        }
    }
    {
        sint32 count = match_settings.local_players;
        for (i = 0; (sint32)i < count;)
        {
            uint32 remote = 0;
            if (match_settings.flow.current_mode == 3)
                remote = match_settings.players[i].controls.vibration != 0;
            pad_enable_feedback(i, remote);
            count = match_settings.local_players;
            ++i;
        }
    }
    return result;
}
