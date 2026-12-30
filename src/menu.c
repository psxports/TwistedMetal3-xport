#include "game.h"
#include "online.h"
#include "psx_spu.h"

void menu_enter_password(sint32 entered, MENU_PAGE *menu)
{
    menu->items[0].target = NULL;
    if (entered < 5)
    {
        menu_set_back_enabled(0);
        uint32 controller = menu_controller;
        PAD_INPUT *input = &pad_inputs[controller];
        uint32 pressed = input->pressed;
        if (pressed)
        {
            uint32 count = menu_state.password_count;
            menu_state.password[count] = (uint16)pressed;
            uint32 held = input->buttons;
            ++count;
            menu_state.password_count = count;
            if (held & 0x40 && count == 5)
                menu_state.wait_for_release = 1;
        }
        return;
    }
    if (menu_state.wait_for_release)
    {
        PAD_INPUT *input = &pad_inputs[menu_controller];
        if (input->released & 0x40)
        {
            input->released = (uint16)(input->released & 0xFFBF);
            menu_state.wait_for_release = 0;
        }
        if (menu_state.wait_for_release)
            return;
    }
    menu_state.password[5] = 0;
    uint32 sound = 11;
    if (cheat_activate(menu_state.password) == 0xFFFFFFFF)
    {
        uint32 matches = 0;
        uint16 candidate[8];
        for (uint32 seed = 0; seed < 3; ++seed)
        {
            for (uint32 level = 1; level < 8; ++level)
            {
                for (uint32 vehicle = 0; vehicle < 16; ++vehicle)
                {
                    if (vehicle >= 14)
                        continue;
                    password_generate(seed, level, vehicle, candidate);
                    if (!password_matches(menu_state.password, candidate))
                        continue;
                    menu_settings.stage = level;
                    menu_settings.vehicle_types[0] = vehicle;
                    menu_settings.difficulty = seed;
                    menu_settings.tournament.password_entered = 1;
                    menu_settings.game_type = 0;
                    menu_settings.tournament.allies = 0;
                    menu_settings.local_players = 1;
                    menu_settings.remote_players = 0;
                    MENU_PAGE *root = &menu_pages[PAGE_PLAYER_1];
                    root->parent = &menu_pages[PAGE_ROOT];
                    ++matches;
                    for (uint32 item = 0; item < root->count; ++item)
                    {
                        MENU_ITEM *row = &root->items[item];
                        if (menu_vehicle_category(row->target) || row->target == &menu_pages[PAGE_START])
                            row->target = &menu_pages[PAGE_START];
                    }
                    root->items[0].help = &menu_help[HELP_DONE];
                    menu_state.page->items[0].target = root;
                    PAD_INPUT *input = &pad_inputs[menu_controller];
                    input->released = (uint16)(input->released | 0x40);
                }
            }
        }
        sound = matches ? 0 : 21;
    }
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 0});
    menu_state.password_count = 0;
    menu_set_back_enabled(1);
    PAD_INPUT *input = &pad_inputs[menu_controller];
    uint32 held = input->buttons;
    input->pressed = (uint16)(input->pressed | 0x10);
    input->buttons = (uint16)(held | 0x10);
}

/* original SCUS_942.49 8004BAC0, full MIPS and pseudocode reviewed */
uint32 menu_init_packets(MENU_PACKETS *packets)
{
    FUNCTION_MARKER(0x8004BAC0, "SCUS_942.49");

    if (menu_state.init_lighting)
    {
        assets.preview_lights[0] = (VECTOR){1, 1, 0, 0};
        assets.preview_lights[1] = (VECTOR){0, 1, 0, 0};
        assets.preview_lights[2] = (VECTOR){-1, -1, 0, 0};
        assets.preview_scale[0] = 0xB00;
        assets.preview_scale[1] = 0;
        assets.preview_scale[2] = 0x188A;
        assets.preview_color = (MATRIX){
            {{0xB05, 0, 0x75}, {0x1C0, 0x1000, 0x2B3}, {0, 0, 0xE7F}}
        };
        menu_state.init_lighting = 0;
    }
    TILE *tile = &packets->overlay[0];
    setTile(tile);
    setSemiTrans(tile, 1);
    setRGB0(tile, terrain.environment.overlay.red, terrain.environment.overlay.green, terrain.environment.overlay.blue);
    setXY0(tile, 0, 0);
    setWH(tile, 320, 240);
    packets->overlay[1] = *tile;
    SetDrawMode1(&packets->overlay_mode, 0, match_settings.options.dither, 0);

    const WORLD_TEXTURE *descriptor = &terrain.textures[match_settings.flow.display_mode == 2 ? 26 : 0];
    POLY_GT4 *poly = &packets->logo;
    setPolyGT4(poly);
    poly->p[0].attr = descriptor->clut;
    poly->p[1].attr = descriptor->page;
    sint32 u = descriptor->left;
    sint32 v = descriptor->top;
    sint32 width = descriptor->right - u + 1;
    sint32 height = descriptor->bottom - v + 1;
    setUV4(poly, u, v, u + width, v, u, v + height, u + width, v + height);
    if (match_settings.flow.display_mode != 2 && cheat_enabled(6))
    {
        width *= 3;
        height *= 2;
    }
    sint32 left = 160 - width / 2;
    sint32 top = 60 - height / 2;
    sint32 right = left + width + 1;
    sint32 bottom = top + height + 1;
    POLY_FT4 *shadow = &packets->logo_shadow;
    setPolyFT4(shadow);
    setSemiTrans(shadow, 1);
    setRGB0(shadow, 0, 0, 0);
    shadow->p[0].attr = descriptor->clut;
    shadow->p[1].attr = descriptor->page;
    setUV4(shadow, u, v, u + width, v, u, v + height, u + width, v + height);
    for (uint32 index = 0; index < 4; ++index)
    {
        sint16 x = (sint16)((index & 1) ? right : left);
        sint16 y = (sint16)((index & 2) ? bottom : top);
        poly->p[index].xy.x = x;
        poly->p[index].xy.y = y;
        shadow->p[index].xy.x = (sint16)(x + 4);
        shadow->p[index].xy.y = (sint16)(y + 3);
        for (uint32 channel = 0; channel < 3; ++channel)
        {
            menu_state.logo[index].target[channel] = 0;
            menu_state.logo[index].current[channel] = 0;
        }
    }

    for (uint32 index = 0; index < 2; ++index)
    {
        POLY_G4 *gradient = &packets->title[index];
        setPolyG4(gradient);
        setSemiTrans(gradient, 1);
        uint32 first = index * 2;
        uint32 last = first + 1;
        setRGB0(gradient, terrain.environment.gradient[first].red, terrain.environment.gradient[first].green, terrain.environment.gradient[first].blue);
        setRGB1(gradient, terrain.environment.gradient[first].red, terrain.environment.gradient[first].green, terrain.environment.gradient[first].blue);
        setRGB2(gradient, terrain.environment.gradient[last].red, terrain.environment.gradient[last].green, terrain.environment.gradient[last].blue);
        setRGB3(gradient, terrain.environment.gradient[last].red, terrain.environment.gradient[last].green, terrain.environment.gradient[last].blue);
    }
    uint32 page = GetTPage(0, 0, 0, 0);
    SetDrawMode1(&packets->title_mode, 0, match_settings.options.dither, page);
    for (uint32 index = 0; index < 4; ++index)
    {
        tile = &packets->title_edges[index];
        setTile(tile);
        setSemiTrans(tile, 0);
        setRGB0(tile, terrain.environment.gradient[1].red, terrain.environment.gradient[1].green, terrain.environment.gradient[1].blue);
    }
    tile = &packets->option_box;
    setTile(tile);
    setSemiTrans(tile, 0);
    setRGB0(tile, 0, 0, 0);
    tile = &packets->option_shadow;
    setTile(tile);
    setSemiTrans(tile, 1);
    setRGB0(tile, 0, 0, 0);
    for (uint32 index = 0; index < 4; ++index)
    {
        tile = &packets->option_edges[index];
        setTile(tile);
        setSemiTrans(tile, 0);
        setRGB0(tile, 255, 255, 255);
        if (index & 1)
            tile->w = 2;
        else
            tile->h = 2;
    }
    for (uint32 index = 0; index < 2; ++index)
    {
        POLY_G4 *bar = &packets->bars[index];
        setPolyG4(bar);
        setRGB0(bar, 220, 0, 0);
        setRGB1(bar, 220, 64, 0);
        setRGB2(bar, 55, 0, 0);
        setRGB3(bar, 55, 16, 0);
    }
    static const XY corners[4] = {
        {.x = 16,  .y = 16 },
        {.x = 304, .y = 16 },
        {.x = 304, .y = 224},
        {.x = 16,  .y = 224},
    };
    for (uint32 index = 0; index < 4; ++index)
    {
        LINE_G2 *line = &packets->guides[index];
        setLineG2(line);
        uint32 red = (index & 1) ? 0 : 255;
        uint32 blue = 255 - red;
        setRGB0(line, red, 0, blue);
        setRGB1(line, blue, 0, red);
        line->p[0].xy = corners[index];
        line->p[1].xy = corners[index + 1 & 3];
    }
    {
        const WORLD_TEXTURE *source = &terrain.textures[24];
        symbol_font.page = source->page;
        symbol_font.clut = source->clut;
        symbol_font.left = source->left;
        symbol_font.top = source->top;
    }
    if (match_settings.flow.display_mode != 2)
        return 2;
    SPRT *sprite = &packets->portrait;
    const WORLD_TEXTURE *source = &terrain.textures[25];
    setSprt(sprite);
    setShadeTex(sprite, 1);
    setWH(sprite, source->right - source->left + 1, source->bottom - source->top + 1);
    setUV0(sprite, source->left, source->top);
    sprite->p[0].attr = source->clut;
    SetDrawMode1(&packets->portrait_mode, 0, match_settings.options.dither, source->page);
    setXY0(sprite, 0, 0);
    for (uint32 index = 0; index < 2; ++index)
    {
        POLY_G4 *divider = &packets->dividers[index];
        setPolyG4(divider);
        setSemiTrans(divider, 1);
        uint32 start = index ? 32 : 0;
        uint32 end = index ? 0 : 128;
        setRGB0(divider, start, start, start);
        setRGB1(divider, end, end, end);
        setRGB2(divider, start, start, start);
        setRGB3(divider, end, end, end);
        for (uint32 corner = 0; corner < 4; ++corner)
        {
            divider->p[corner].xy.x = (sint16)(152 + 8 * (index + (corner & 1)));
            divider->p[corner].xy.y = (corner & 2) ? 240 : 0;
        }
    }
    page = GetTPage(0, 2, 0, 0);
    SetDrawMode1(&packets->divider_mode, 0, match_settings.options.dither, page);
    return packets->divider_mode.code[0];
}

void menu_set_back_enabled(uint32 action)
{
    FUNCTION_MARKER(0x8004C620, "SCUS_942.49");
    menu_state.back_enabled = action;
}

/* original SCUS_942.49 8004C6C0, full MIPS and pseudocode reviewed */
uint32 menu_vehicle_category(const MENU_PAGE *address)
{
    FUNCTION_MARKER(0x8004C6C0, "SCUS_942.49");
    for (uint32 index = 0; index < 4; ++index)
    {
        if (address == &menu_pages[PAGE_PLAYER_1 + index])
            return 1;
    }
    for (uint32 index = 0; index < 7; ++index)
    {
        if (address == &menu_pages[PAGE_OPPONENT_1 + index])
            return 2;
    }
    return address == &menu_pages[PAGE_ALLY] ? 3 : 0;
}

uint32 menu_update(void)
{
    FUNCTION_MARKER(0x8004C73C, "SCUS_942.49");
    if (menu_state.entered)
    {
        settings_begin_edit();
    }
    uint32 leave_root = pad_inputs[0].pressed & 0x800;
    if (!leave_root)
    {
        leave_root = match_settings.flow.display_mode == 2 ? pad_inputs[0].idle_frames >= 0x4B0 : pad_inputs[0].idle_frames >= 0x708;
    }
    if (leave_root)
    {
        MENU_PAGE *menu = menu_state.page;
        if (menu == &menu_pages[PAGE_ROOT] && match_settings.flow.display_mode != 2)
        {
            pad_inputs[0].idle_frames = 0;
            match_settings.flow.display_mode = 0;
            return 0;
        }
    }
    MENU_PAGE *menu = menu_state.page;
    const MENU_ACTION *action = &menu->action;
    if (action->run)
        action->run();
    else if (action->update)
        action->update();
    else if (action->route)
        action->route();
    menu = menu_state.page;
    uint32 selected_index = menu->selected == -1 ? 0 : (uint32)menu->selected;
    action = &menu->items[selected_index].action;
    if (action->run)
        action->run();
    else if (action->update)
        action->update();
    else if (action->route)
        action->route();
    else if (action->sound)
        action->sound();
    uint32 (*callback)(void);
    uint32 controller = menu_controller;
    PAD_INPUT *input = &pad_inputs[controller];
    uint32 sound;
    if (input->released & 0x40)
    {
        menu = menu_state.page;
        selected_index = menu->selected == -1 ? 0 : (uint32)menu->selected;
        MENU_PAGE *target = menu->items[selected_index].target;
        if (!target)
            goto finish_navigation;
        uint32 changed = 0;
        if (target == &menu_pages[PAGE_START] && menu != &menu_pages[PAGE_WAIT_START])
        {
            changed = settings_changed();
        }
        if (changed && save_settings() != 1)
            goto finish_navigation;
        if (serial_get_role())
        {
            menu = menu_state.page;
            target = menu->items[selected_index].target;
            if (target == &menu_pages[PAGE_START] && menu != &menu_pages[PAGE_WAIT_START])
            {
                menu_pages[PAGE_WAIT_START].parent = menu;
                target = &menu_pages[PAGE_WAIT_START];
                goto switch_menu;
            }
        }
        target = menu_state.page->items[selected_index].target;
    switch_menu:
        menu_state.page = target;
        pad_poll(8);
        pad_poll(8);
        pad_poll(8);
        sound = 17;
        goto play_navigation_sound;
    }
    if (input->pressed & 0x10 && menu_state.back_enabled)
    {
        menu = menu_state.page;
        MENU_PAGE *parent = menu->parent;
        if (!parent)
            goto finish_navigation;
        menu_state.page = parent;
        pad_poll(8);
        pad_poll(8);
        pad_poll(8);
        sound = 19;
        goto play_navigation_sound;
    }
    if (menu_state.page->selected == -1)
        goto finish_navigation;
    uint32 pressed = pad_inputs[menu_controller].pressed;
    if (pressed & 0x1000)
    {
        for (;;)
        {
            menu = menu_state.page;
            menu->selected = (sint8)((sint32)menu->selected ? (uint32)((uint8)menu->selected) - 1 : menu->count - 1);
            callback = menu_state.page->items[menu_state.page->selected].enabled;
            if (!callback || callback())
                break;
        }
    }
    else
    {
        if (!(pressed & 0x4000))
            goto finish_navigation;
        do
        {
            menu = menu_state.page;
            menu->selected = menu->selected == (sint32)((uint32)menu->count - 1) ? 0 : (sint8)((uint32)((uint8)menu->selected) + 1);
            callback = menu_state.page->items[menu_state.page->selected].enabled;
        } while (callback && !callback());
    }
    sound = 18;
play_navigation_sound:
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 0});
finish_navigation:
    menu = menu_state.page;
    if (menu == &menu_pages[PAGE_START])
        match_settings.flow.requested_mode = 3;
    else
    {
        if (match_settings.flow.display_mode == 2)
            goto check_demo_timeout;
        if (menu == &menu_pages[PAGE_ROOT] && (pad_inputs[0].buttons & 0xF) == 15)
        {
            match_settings.flow.requested_mode = 4;
            goto check_finish;
        }
        if (match_settings.flow.display_mode != 2)
            goto check_finish;
    check_demo_timeout:
        menu = menu_state.page;
        if (menu == &menu_pages[PAGE_ROOT])
        {
            if (match_settings.flow.display_mode == 2 ? pad_inputs[0].idle_frames >= 0x4B0 : pad_inputs[0].idle_frames >= 0x708)
                match_settings.flow.requested_mode = 1;
        }
    }
check_finish:
    if (match_settings.flow.requested_mode)
    {
        pad_inputs[0].idle_frames = 0;
        menu_state.page = &menu_pages[PAGE_ROOT];
        menu_controller = 0;
        assets.displayed_vehicle = 0xFFFFFFFF;
        match_settings.flow.display_mode = 0;
        menu_state.entered = 1;
        return 1;
    }
    menu = menu_state.page;
    if (menu->selected != -1 && menu->items[menu->selected].enabled)
    {
        for (;;)
        {
            callback = menu->items[menu->selected].enabled;
            if (callback())
                break;
            menu = menu_state.page;
            menu->selected = menu->selected == (sint32)((uint32)menu->count - 1) ? 0 : (sint8)((uint32)((uint8)menu->selected) + 1);
            menu = menu_state.page;
            if (!menu->items[menu->selected].enabled)
                break;
        }
    }
    if (match_settings.flow.display_mode == 2)
    {
        if (menu_state.entered)
            menu_state.previous = NULL;
        if (menu_vehicle_category(menu_state.page))
        {
            if (!menu_state.preview_active)
            {
                match_settings.layouts[0] = 1;
                DrawSync(0);
                frame_configure_views();
                frame_init_hud_packets(&frame_packets[0]);
                frame_init_hud_packets(&frame_packets[1]);
                menu_state.preview_active = 1;
            }
            uint32 player;
            if (menu_vehicle_category(menu_state.page) == 1)
                player = menu_controller;
            else
            {
                player = menu_settings.local_players + menu_settings.remote_players + menu_state.opponent;
            }
            uint32 vehicle = menu_settings.vehicle_types[player];
            if (vehicle >= 14)
                game_fail("Invalid menu portrait");
            if (assets.displayed_vehicle != vehicle)
            {
                tim_upload(assets.menu.portraits[vehicle]);
                assets.displayed_vehicle = vehicle;
            }
        }
        else
        {
            if (menu_state.preview_active)
            {
                match_settings.layouts[0] = 0;
                DrawSync(0);
                frame_configure_views();
                frame_init_hud_packets(&frame_packets[0]);
                frame_init_hud_packets(&frame_packets[1]);
                menu_state.preview_active = 0;
            }
            if (menu_state.previous == menu_state.page)
                goto finish;
            frame_render.cameras[0].vehicle = 0;
            sint32 angle = (sint32)match_random() % 4096;
            sint32 radius = (sint32)match_random() % 5976 + 1024;
            uint32 height = (sint32)match_random() % 1024 - 2048;
            uint32 position[3];
            sint32 s = rsin(angle);
            position[0] = (sint32)(radius * (uint32)s + 2048) >> 12;
            sint32 c = rcos(angle);
            position[1] = height;
            position[2] = (sint32)(radius * (uint32)c + 2048) >> 12;
            uint32 target[3] = {0, 0, 0};
            camera_look_at(&frame_render.cameras[0], position, target);
        }
        menu = menu_state.page;
        if (menu_state.previous != menu)
            menu_state.previous = menu;
    }
finish:
{
    uint32 entered = menu_state.entered;
    if (entered)
        menu_state.entered = 0;
    return entered;
}
}

uint32 menu_make_shadow(const POLY_G4 *source, POLY_F4 *destination, uint32 x_offset, uint32 y_offset)
{
    FUNCTION_MARKER(0x8004D260, "SCUS_942.49");
    setPolyF4(destination);
    setSemiTrans(destination, 1);
    setRGB0(destination, 0, 0, 0);
    uint32 last_y = 0;
    for (uint32 corner = 0; corner < 4; ++corner)
    {
        const XY *xy = &source->p[corner].xy;
        destination->p[corner].x = (sint16)(xy->x + x_offset);
        last_y = (uint16)xy->y + y_offset;
        destination->p[corner].y = (sint16)last_y;
    }
    return last_y;
}

uint32 menu_draw(void)
{
    FUNCTION_MARKER(0x8004D838, "SCUS_942.49");
    uint32 text_x_storage;
    FRAME_PACKETS *draw = frame_render.draw;
    MENU_PACKETS *packets = &draw->menu;
    for (uint32 layer = 0; layer < 3; ++layer)
    {
        AddPrim(draw->ordering, &draw->layers[layer]);
    }
    MENU_PAGE *menu = menu_state.page;
    uint32 title_y = menu->title_y;
    const char *title = menu->title;
#if USE_NET
    if (online_menu)
    {
        title = online_title();
        title_y = 10;
    }
#endif
    if (!online_menu && menu == &menu_pages[PAGE_ROOT])
    {
        static const uint8 palette[8][3] = {
            {255, 128, 128},
            {255, 192, 128},
            {255, 255, 128},
            {128, 128, 128},
            {128, 171, 255},
            {149, 128, 255},
            {123, 73,  149},
            {64,  64,  64 },
        };
        for (uint32 corner = 0; corner < 4; ++corner)
        {
            uint8 *current = menu_state.logo[corner].current;
            uint8 *target = menu_state.logo[corner].target;
            uint32 *velocity = menu_state.logo[corner].velocity;
            if (current[0] == target[0] && current[1] == target[1] && current[2] == target[2])
            {
                const uint8 *color = palette[match_random() % 8];
                memcpy(target, color, 3);
                for (uint32 channel = 0; channel < 3; ++channel)
                {
                    sint32 difference = target[channel] - current[channel];
                    sint32 step = (difference * (match_settings.flow.display_mode == 2 ? 204 : 136) + 2048) >> 12;
                    if (!step)
                        step = (difference > 0) - (difference < 0);
                    velocity[channel] = step;
                }
            }
            for (uint32 channel = 0; channel < 3; ++channel)
            {
                sint32 difference = current[channel] - target[channel];
                uint32 sign = 0 - (velocity[channel] >> 31);
                if ((sint32)(difference < 0 ? (uint32)-difference : (uint32)difference) < (sint32)((velocity[channel] ^ sign) - sign))
                    current[channel] = target[channel];
                else
                    current[channel] = (uint8)(current[channel] + (uint8)velocity[channel]);
            }
        }
        POLY_GT4 *poly = &packets->logo;
        const uint8 *color = menu_state.logo[0].current;
        setRGB0(poly, color[0], color[1], color[2]);
        color = menu_state.logo[1].current;
        setRGB1(poly, color[0], color[1], color[2]);
        color = menu_state.logo[2].current;
        setRGB2(poly, color[0], color[1], color[2]);
        color = menu_state.logo[3].current;
        setRGB3(poly, color[0], color[1], color[2]);
        AddPrim(&draw->layers[1], poly);
        AddPrim(&draw->layers[1], &packets->logo_shadow);
    }
    else if (title)
    {
        uint32 center = 160;
#if USE_NET
        if (online_preview())
            center = 240;
        else
#endif
            if (!online_menu && match_settings.flow.display_mode == 2 && menu_vehicle_category(menu))
            center = 240;
        uint32 title_width = hud_measure_centered_text(&text_x_storage, &title_font, title, 2 * center);
        uint32 title_x;
        uint32 edge_y = title_y - 1;
        hud_draw_text(title, &title_font, text_x_storage, title_y, &draw->layers[1], 18, (uint32)terrain.environment.title.red, (uint32)terrain.environment.title.green, (uint32)terrain.environment.title.blue, 1u, 1u);

        title_x = (uint16)text_x_storage;
        uint32 left = title_x - 12;
        uint32 right = title_x + title_width + 12;
        uint32 top = edge_y - 2;
        uint32 half_height = (title_font.line_height + 4) >> 1;
        uint32 bottom = top + 2 * half_height;
        for (uint32 index = 0; index < 2; ++index)
        {
            POLY_G4 *poly = &packets->title[index];
            for (uint32 corner = 0; corner < 4; ++corner)
            {
                poly->p[corner].xy.x = (sint16)((corner & 1) ? right : left);
                poly->p[corner].xy.y = (sint16)(top + (index + (corner >> 1)) * half_height);
            }
            AddPrim(&draw->layers[1], poly);
        }
        AddPrim(&draw->layers[1], &packets->title_mode);
        TILE *edges = packets->title_edges;
        setXY0(&edges[0], left - 1, top - 1);
        setWH(&edges[0], right - left + 1, 1);
        setXY0(&edges[1], right, top - 1);
        setWH(&edges[1], 1, bottom - top + 1);
        setXY0(&edges[2], left, bottom);
        setWH(&edges[2], right - left + 1, 1);
        setXY0(&edges[3], left - 1, top);
        setWH(&edges[3], 1, bottom - top + 1);
        for (uint32 edge = 0; edge < 4; ++edge)
        {
            AddPrim(&draw->layers[1], &edges[edge]);
        }
    }
#if USE_NET
    if (online_menu)
    {
        online_draw();
        return 1;
    }
#endif
    menu = menu_state.page;
    sint32 selected;
    uint32 help_index = menu->selected == -1 ? 0 : (uint32)menu->selected;
    const MENU_HELP *help = menu->items[help_index].help;
    if (help)
        menu_draw_help(help);
    menu = menu_state.page;
    uint32 count = menu->count;
    uint32 y = menu->y;
    if (count)
    {
        uint32 index = 0;
        do
        {
            if (menu->x == -1)
            {
                const char *title = menu->items[index].title;
                hud_measure_centered_text(&text_x_storage, &small_font, title, 320);
            }
            else
                text_x_storage = menu->x;
            MENU_PAGE *current_menu = menu_state.page;
            uint32 (*predicate)(void) = current_menu->items[index].enabled;
            uint32 enabled = predicate ? predicate() : 1;
            if (enabled)
            {
                current_menu = menu_state.page;
                uint32 text_x = text_x_storage;
                selected = current_menu->selected;
                /* with no selection the original link load aliases the page title */
                const char *title = current_menu->items[index].title;
                menu_draw_label(title, text_x, y, index, selected, 64, (uint32)(selected == -1 ? current_menu->title != NULL : current_menu->items[selected].target != NULL) != 0, &small_font);
            }
            else
            {
                current_menu = menu_state.page;
                const char *title = current_menu->items[index].title;
                hud_draw_text(title, &small_font, text_x_storage, y, &draw->layers[1], 3, (uint32)(terrain.environment.text.red >> 1), (uint32)(terrain.environment.text.green >> 1), (uint32)(terrain.environment.text.blue >> 1));
            }
            current_menu = menu_state.page;
            if (index == (uint32)current_menu->selected || current_menu->items[index].always_draw)
            {
                const MENU_DETAIL *detail = current_menu->items[index].detail;
                if (detail)
                {
                    const char *title = current_menu->items[index].title;
                    uint32 width = hud_text_width(&small_font, title);
                    current_menu = menu_state.page;
                    uint32 text_x = text_x_storage;
                    detail = current_menu->items[index].detail;
                    if (detail->draw)
                        detail->draw(text_x + width, y);
                    else if (detail->render)
                        detail->render(text_x + width, y);
                    else
                        detail->draw_frame();
                }
            }
            ++index;
            menu = menu_state.page;
            count = menu->count;
            y += small_font.line_height + menu->spacing;
        } while (index < count);
    }
    if (match_settings.flow.display_mode == 2)
    {
        if (!menu_vehicle_category(menu_state.page))
            return 0;
        AddPrim(draw->ordering, &packets->dividers[0]);
        AddPrim(draw->ordering, &packets->dividers[1]);
        AddPrim(draw->ordering, &packets->divider_mode);
        AddPrim(draw->ordering, &packets->portrait);
        AddPrim(draw->ordering, &packets->portrait_mode);
    }
    else
    {
        AddPrim(draw->ordering, &packets->overlay[0]);
        AddPrim(draw->ordering, &packets->overlay[1]);
        AddPrim(draw->ordering, &packets->overlay_mode);
    }
    return draw->ordering[0];
}

uint32 menu_is_selected_detail(const MENU_DETAIL *callback)
{
    FUNCTION_MARKER(0x8004E478, "SCUS_942.49");
    MENU_PAGE *menu = menu_state.page;
    sint32 selected = menu->selected;
    if (selected < 0)
        return 0;
    return menu->items[selected].detail == callback;
}

uint32 menu_adjust_value(uint32 value, uint32 minimum, uint32 maximum, uint32 wrap)
{
    FUNCTION_MARKER(0x8004EB10, "SCUS_942.49");
    if (pad_inputs[menu_controller].pressed & 0x2000 && (wrap || (sint32)value < (sint32)maximum))
    {
        ++value;
        object_create(22, &(const SOUND_SPAWN){.sample = 18, .flags = 0});
    }
    if ((sint32)maximum < (sint32)value)
        value = minimum;
    if (pad_inputs[menu_controller].pressed & 0x8000 && (wrap || (sint32)minimum < (sint32)value))
    {
        --value;
        object_create(22, &(const SOUND_SPAWN){.sample = 18, .flags = 0});
    }
    if ((sint32)value < (sint32)minimum)
        value = maximum;
    return value;
}

uint32 menu_can_edit_match_rules(void)
{
    FUNCTION_MARKER(0x8004EE48, "SCUS_942.49");
    return serial_get_role() != 1;
}
