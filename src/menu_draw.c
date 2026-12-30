#include "game.h"
#include "hd.h"
#include "psx_gpu.h"
#include "psx_spu.h"

uint32 menu_draw_mesh(const MENU_MESH *mesh, FRAME_PACKETS *packets, const MATRIX *model);
uint32 menu_draw_vehicle(uint32 unused, uint32 y, uint32 player);
uint32 menu_show_image(uint32 index, const MENU_HELP *text);
void menu_draw_stage_preview(uint32 angle);

uint32 menu_draw_help(const MENU_HELP *help)
{
    FUNCTION_MARKER(0x8004D344, "SCUS_942.49");
    if (pad_inputs[menu_controller].disconnected_frames)
        return hud_draw_text("NO CONTROLLER", &small_font, 160, 208, &frame_render.draw->layers[1], 20, 1u, 1u);

    uint32 width = 0;
    for (uint32 index = 0; index < help->count; ++index)
    {
        const MENU_HINT *hint = &help->hints[index];
        if (hint->icons)
            width += hud_text_width(&button_font, hint->icons) + 4;
        if (hint->text)
            width += hud_text_width(&small_font, hint->text) + 8;
    }

    uint32 x = (sint32)(328 - width) / 2;
    for (uint32 index = 0; index < help->count; ++index)
    {
        const MENU_HINT *hint = &help->hints[index];
        if (hint->icons)
        {
            char icons[32];
            uint32 length = 0;
            uint8 type = pad_inputs[menu_controller].profile;
            /* retain the TM3-HELP-ICON-001 extent guard */
            while (length < sizeof(icons) - 1 && hint->icons[length])
            {
                char character = hint->icons[length];
                if (type == 1)
                {
                    if (character == 'h')
                        character = 'a';
                    else if (character == 'c')
                        character = 'f';
                }
                icons[length++] = character;
            }
            if (!hint->icons[length])
            {
                icons[length] = 0;
                x = hud_draw_text(icons, &button_font, x, 208 - (uint32)((button_font.height - small_font.line_height) / 2), frame_render.draw->ordering, 0) + 4;
            }
            else
                x += hud_text_width(&button_font, hint->icons) + 4;
        }
        if (hint->text)
            x = hud_draw_text(hint->text, &small_font, x, 208, frame_render.draw->ordering, 16, 1u, 1u) + 8;
    }
    return 0;
}

uint32 menu_draw_label_at(uint32 *ordering, const char *text, uint32 x, uint32 y, uint32 item, uint32 selected, uint32 button_mask, uint32 enabled, const HUD_FONT *font)
{
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 pressed = 0;
    uint32 shadow;
    uint32 flags;

    if (item != selected)
    {
        red = terrain.environment.text.red;
        green = terrain.environment.text.green;
        blue = terrain.environment.text.blue;
        return hud_draw_text(text, font, x, y, ordering, 18, red, green, blue, 1, 1);
    }
    {
        uint32 phase = menu_state.label_phase;
        sint32 factor;
        if (match_settings.flow.display_mode == 2)
            phase += 409;
        else
            phase += 273;
        menu_state.label_phase = phase;
        factor = rsin(phase) / 2 + 4096;
        red = (sint32)(terrain.environment.text.red * (uint32)factor) >> 12;
        green = (sint32)(terrain.environment.text.green * (uint32)factor) >> 12;
        blue = (sint32)(terrain.environment.text.blue * (uint32)factor) >> 12;
    }
    if (enabled)
    {
        if (((uint32)pad_inputs[menu_controller].buttons & (uint16)button_mask) != 0)
            pressed = selected != 0xFFFFFFFF;
    }
    if (pressed)
    {
        x += 1;
        y += 1;
        shadow = 0;
        flags = 2;
    }
    else
    {
        x -= 2;
        y -= 2;
        shadow = 3;
        flags = 18;
    }
    return hud_draw_text(text, font, x, y, ordering, flags, red, green, blue, shadow, shadow);
}

uint32 menu_draw_label(const char *text, uint32 x, uint32 y, uint32 item, uint32 selected, uint32 button_mask, uint32 enabled, const HUD_FONT *font)
{
    FUNCTION_MARKER(0x8004D628, "SCUS_942.49");
    return menu_draw_label_at(&frame_render.draw->layers[1], text, x, y, item, selected, button_mask, enabled, font);
}

uint32 menu_draw_choices_at(uint32 center, uint32 *ordering, const HUD_FONT *font, uint32 y, uint32 count, const char *const *strings, uint32 selected, uint32 flags)
{
    MENU_PACKETS *packets = &frame_render.draw->menu;
    TILE *box = &packets->option_box;
    uint32 width = 0;

    for (uint32 index = 0; (sint32)index < (sint32)count; ++index)
    {
        uint32 measured = hud_text_width(font, strings[index]);
        if (flags & 1)
            width += measured;
        else if ((sint32)width < (sint32)measured)
            width = measured;
    }
    if (flags & 1)
        setWH(box, 9 + width + 7 * count, 8 + font->line_height);
    else
        setWH(box, 16 + width, 3 + count * (font->line_height + 5));
    if (flags & 2)
        y -= (box->h + 2) / 2;
    {
        uint32 box_width = (uint16)box->w;
        uint32 box_height = (uint16)box->h;
        uint32 left = -20 - box_width;
        if (-20 - box->w < 0)
            left = frame_render.view_width - 20 - box_width;
        if (center)
            left = center - box_width / 2;
        uint32 top = (sint32)(y + box->h + 1) >= 202 ? 200 - box_height : y + 1;
        setXY0(box, left, top);
        TILE *shadow = &packets->option_shadow;
        setXY0(shadow, left + 5, top + 5);
        setWH(shadow, box_width + 2, box_height + 2);
        TILE *edges = packets->option_edges;
        setXY0(&edges[0], left - 1, top - 1);
        setWH(&edges[0], box_width + 2, 1);
        setXY0(&edges[1], left + box_width, top - 1);
        setWH(&edges[1], 1, box_height + 2);
        setXY0(&edges[2], left - 1, top + box_height);
        setWH(&edges[2], box_width + 2, 1);
        setXY0(&edges[3], left - 1, top - 1);
        setWH(&edges[3], 1, box_height + 2);
    }
    {
        uint32 phase = menu_state.option_phase;
        phase += match_settings.flow.display_mode == 2 ? 409 : 273;
        menu_state.option_phase = phase;
        sint32 s = rsin(phase);
        sint32 pulse = 127 * (uint32)(s / 2 + 4096);
        uint32 offset_x = 0;
        uint32 offset_y = 0;
        for (uint32 index = 0; (sint32)index < (sint32)count; ++index)
        {
            uint32 green = 40;
            uint32 red = 35;
            uint32 blue = 45;
            if (index == selected)
            {
                green = pulse >> 12;
                red = green;
                blue = green;
            }
            const char *text = strings[index];
            hud_draw_text(text, font, box->p[0].x + offset_x + 8, box->p[0].y + offset_y + 4, ordering, 2, red, green, blue, 0, 0);
            if (flags & 1)
            {
                uint32 measured = hud_text_width(font, strings[index]);
                offset_x += 7 + measured;
            }
            else
                offset_y += 5 + font->line_height;
        }
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        AddPrim(ordering, &packets->option_edges[index]);
    }
    AddPrim(ordering, box);
    AddPrim(ordering, &packets->option_shadow);
    return *ordering;
}

uint32 menu_draw_choices(uint32 *ordering, const HUD_FONT *font, uint32 y, uint32 count, const char *const *strings, uint32 selected, uint32 flags)
{
    FUNCTION_MARKER(0x8004E4B8, "SCUS_942.49");
    return menu_draw_choices_at(0, ordering, font, y, count, strings, selected, flags);
}

uint32 menu_draw_option(uint32 y, const MENU_DETAIL *callback, uint32 count, const char *const *strings, uint32 selected, uint32 box_flags, uint32 text_flags)
{
    FUNCTION_MARKER(0x8004E9B8, "SCUS_942.49");
    if (menu_is_selected_detail(callback))
    {
        if (box_flags & 2)
            y += small_font.height >> 1;
        else
            y -= 2;
        return menu_draw_choices(&frame_render.draw->layers[0], &small_font, y, count, strings, selected, box_flags);
    }
    if ((sint32)selected < 0)
        return box_flags & 2;
    const char *text = strings[selected];
    if (text_flags & 1)
        return hud_draw_text(text, &small_font, 300, y, &frame_render.draw->layers[1], 11, 63, 63, 63);
    return hud_draw_text(text, &small_font, 300, y, &frame_render.draw->layers[1], 24, 1, 1);
}

uint32 menu_show_image(uint32 index, const MENU_HELP *text)
{
    FUNCTION_MARKER(0x8004EE6C, "SCUS_942.49");
    if (index >= ASSET_COUNT)
        return 0;
    uint32 bytes = asset_files[index].bytes;
    uint32 capacity = bytes + 2048 & ~2047;
    TIM_VIEW image = {heap_allocate(capacity, capacity), bytes};
    if (!image.data)
        return 0;
    assets_load_file(index, image.data, capacity, NULL);
    DrawSync(0);
    tim_position(image, 0, 0, 0, 0);
    tim_upload(image);
    tim_position(image, 320, 0, 0, 0);
    tim_upload(image);
    heap_release(image.data);
    if (text)
    {
        DRAWENV environment = {0};
        for (uint32 page = 0; page < 2; ++page)
        {
            SetDefDrawEnv(&environment, page * 320, 0, 320, 240);
            if (PutDrawEnv(&environment))
                sdk_gpu_submission_complete();
            frame_advance();
            for (uint32 item = 0; item < 3; ++item)
            {
                AddPrim(frame_render.draw->ordering, &frame_render.draw->layers[item]);
            }
            menu_draw_help(text);
            /* reserve the first page for the original image and the second for software composition */
            gpu_set_raster(page != 0);
            if (!page && !xport_is_headless())
                hd_page_begin(frame_render.draw);
            DrawOTag(&frame_render.draw->ordering[2047]);
            DrawSync(0);
            if (!page && !xport_is_headless())
                hd_ui_end();
            DrawSync(0);
        }
    }
    frame_page_start();
    return 1;
}

void menu_show_credits(void)
{
    FUNCTION_MARKER(0x8004F028, "SCUS_942.49");
    sound_stop_all();
    frame_schedule_reset();
    sound_play_sample(17, 0, 0x3FFF, 0x3FFF);
    uint32 page = 0;
    for (;;)
    {
        if (!menu_show_image(ASSET_CREDITS + page, &menu_help[HELP_NEXT_BACK]))
        {
            PAD_INPUT *input = &pad_inputs[menu_controller];
            input->released = (uint16)(input->released | 0x40);
            return;
        }
        for (;;)
        {
            if (!frame_page_poll(1))
                continue;
            pad_poll(8);
            uint32 buttons = pad_inputs[menu_controller].pressed;
            if (buttons & 0x10)
            {
                --page;
                break;
            }
            if (buttons & 0x40)
                break;
        }
        uint32 slot = menu_controller;
        if (pad_inputs[slot].pressed & 0x40)
            ++page;
        if (page < 15)
            continue;
        if (pad_inputs[slot].pressed & 0x40)
        {
            do
            {
                if (frame_page_poll(1))
                    pad_poll(8);
            } while (!(pad_inputs[menu_controller].released & 0x40));
        }
        sound_stop_all();
        uint32 duration = match_settings.flow.display_mode == 2 ? 8 : match_settings.stage;
        music_play(1, MUSIC_STAGE, (const uint32[]){duration});
        return;
    }
}

void menu_show_portrait(void)
{
    FUNCTION_MARKER(0x8004F1EC, "SCUS_942.49");
    sound_stop_all();
    frame_schedule_reset();
    sound_play_sample(17, 0, 0x3FFF, 0x3FFF);
    uint32 category = menu_vehicle_category(menu_state.page->parent);
    uint32 index;
    if (category == 1)
        index = menu_controller;
    else
    {
        index = menu_settings.local_players + menu_settings.remote_players + menu_state.opponent;
    }
    uint32 selected_type = menu_settings.vehicle_types[index];
    uint32 image_type = selected_type;
    if (selected_type == 4 && cheat_enabled(23))
        image_type = 14;
    if (!menu_show_image(ASSET_PORTRAITS + image_type, &menu_help[HELP_BACK]))
    {
        PAD_INPUT *input = &pad_inputs[menu_controller];
        input->pressed = (uint16)(input->pressed | 0x10);
        return;
    }
    uint32 duration = match_settings.flow.display_mode == 2 ? 8 : match_settings.stage;
    uint32 phase = music_track_count();
    music_play(2, MUSIC_WITH_INTRO, (const uint32[]){phase + selected_type - 24, duration});
    do
    {
        if (frame_page_poll(1))
            pad_poll(8);
    } while (!(pad_inputs[menu_controller].pressed & 0x10));
    sound_stop_all();
    duration = match_settings.flow.display_mode == 2 ? 8 : match_settings.stage;
    music_play(1, MUSIC_STAGE, (const uint32[]){duration});
}

uint32 menu_draw_password(void)
{
    FUNCTION_MARKER(0x8005166C, "SCUS_942.49");
    uint32 x = 96;
    for (sint32 item = 0; item < 5; ++item)
    {
        uint32 buttons = menu_state.password[item];
        uint32 mode = pad_inputs[menu_controller].profile;
        const char *name = controls_icon_label(buttons, mode);
        if (item < (sint32)menu_state.password_count && name)
        {
            uint32 y = 120 - (button_font.height >> 1);
            hud_draw_text(name, &button_font, x, y, &frame_render.draw->layers[1], 0);
        }
        else
        {
            uint32 y = 120 - (small_font.height >> 1);
            hud_draw_text("?", &small_font, x, y, &frame_render.draw->layers[1], 18, 128u, 128u, 0u, 1u, 1u);
        }
        x += 28;
    }
    return 0;
}

uint32 menu_draw_game_type(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800522BC, "SCUS_942.49");
    return menu_draw_option(y, &detail_game_type, 2, menu_game_type_labels, menu_settings.game_type, 3, 0);
}

uint32 menu_draw_player_count(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800523C4, "SCUS_942.49");
    char labels[4][8];
    const char *strings[4];
    uint32 count = menu_player_capacity();
    /* every positive enumeration result is at most four */
    for (uint32 index = 0; (sint32)index < (sint32)count; ++index)
    {
        game_format(labels[index], sizeof(labels[index]), "%d", index + 1);
        strings[index] = labels[index];
    }
    uint32 selected = menu_settings.local_players - 1;
    /* skip an uninitialized label while menu settings are being normalized */
    if ((sint32)selected >= 0 && ((sint32)count <= 0 || selected >= count))
        selected = 0xFFFFFFFF;
    return menu_draw_option(y, &detail_player_count, count, strings, selected, 3, 0);
}

uint32 menu_draw_difficulty(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800524F4, "SCUS_942.49");
    return menu_draw_option(y, &detail_difficulty, 3, menu_difficulty_labels, menu_settings.difficulty, 0, 0);
}

void menu_draw_remote_players(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80052594, "SCUS_942.49");
    menu_draw_option(y, &detail_remote_players, 2, menu_yes_no_labels, menu_settings.remote_players, 3, 0);
}

uint32 menu_draw_allies(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80052908, "SCUS_942.49");
    uint32 enabled = menu_allows_allies();
    return menu_draw_option(y, &detail_allies, 2, menu_yes_no_labels, menu_settings.tournament.allies, 3, enabled == 0);
}

uint32 menu_draw_shared_lives(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800529DC, "SCUS_942.49");
    uint32 enabled = menu_allows_shared_lives();
    return menu_draw_option(y, &detail_shared_lives, 2, menu_yes_no_labels, menu_settings.tournament.shared_lives, 3, enabled == 0);
}

uint32 menu_draw_mesh(const MENU_MESH *mesh, FRAME_PACKETS *packets, const MATRIX *model)
{
    FUNCTION_MARKER(0x80052A88, "SCUS_942.49");
    SVECTOR normals[256] = {0};
    for (uint32 index = 0; index < mesh->face_count; ++index)
    {
        const MENU_FACE *face = &mesh->faces[index];
        const SVECTOR *a = &mesh->vertices[face->vertex[0]];
        const SVECTOR *b = &mesh->vertices[face->vertex[1]];
        const SVECTOR *c = &mesh->vertices[face->vertex[2]];
        VECTOR first = {a->vx - b->vx, a->vy - b->vy, a->vz - b->vz, 0};
        VECTOR second = {c->vx - b->vx, c->vy - b->vy, c->vz - b->vz, 0};
        VECTOR cross = {0};
        VectorNormal(&first, &first);
        VectorNormal(&second, &second);
        OuterProduct12(&second, &first, &cross);
        VectorNormalS(&cross, &normals[index]);
    }
    POLY_G4 *cursor = packets->preview;
    uint32 capacity = sizeof(packets->preview) / sizeof(packets->preview[0]);
    uint32 count = mesh->face_count;
    if (capacity < count)
        count = capacity;
    uint32 projection, flags, depth;
    for (uint32 index = 0; index < count; ++index)
    {
        const MENU_FACE *face = &mesh->faces[index];
        const SVECTOR *a = &mesh->vertices[face->vertex[0]];
        const SVECTOR *b = &mesh->vertices[face->vertex[1]];
        const SVECTOR *c = &mesh->vertices[face->vertex[2]];
        uint32 unclipped = face->other_colors[1] >> 24;
        uint32 corners;
        sint32 projected;
        POINT_C *points = cursor->p;
        if (face->color >> 24 == 56)
        {
            const SVECTOR *d = &mesh->vertices[face->vertex[3]];
            if (unclipped)
            {
                sint32 xy[4], parameter, status;
                projected = RotTransPers4(a, b, c, d, &xy[0], &xy[1], &xy[2], &xy[3], &parameter, &status);
                for (uint32 i = 0; i < 4; ++i)
                {
                    points[i].xy.xy = xy[i];
                }
            }
            else
                projected = gte_clip_four(a, b, c, d, &points[0].xy.xy, &points[1].xy.xy, &points[2].xy.xy, &points[3].xy.xy, &projection, &depth, &flags);
            corners = 4;
        }
        else
        {
            if (unclipped)
                projected = gte_project_three(a, b, c, &points[0].xy.xy, &points[1].xy.xy, &points[2].xy.xy, &projection, &flags);
            else
                projected = gte_clip_three(a, b, c, &points[0].xy.xy, &points[1].xy.xy, &points[2].xy.xy, &projection, &depth, &flags);
            corners = 3;
        }
        if (projected <= 0)
            continue;
        PushMatrix();
        for (uint32 corner = 0; corner < corners; ++corner)
        {
            uint32 vertex = face->vertex[corner];
            uint32 color = corner ? face->other_colors[corner - 1] : face->color;
            VECTOR average = {0};
            sint32 contributors = 0;
            for (uint32 other = 0; other < mesh->face_count; ++other)
            {
                const MENU_FACE *candidate = &mesh->faces[other];
                const uint8 *indices = candidate->vertex;
                if ((indices[0] == vertex || indices[1] == vertex || indices[2] == vertex || candidate->color >> 24 == 56 && indices[3] == vertex) && (sint32)gte_dot_q12(&normals[index], &normals[other]) >= 1060)
                {
                    ++contributors;
                    average.vx += normals[other].vx;
                    average.vy += normals[other].vy;
                    average.vz += normals[other].vz;
                }
            }
            if (contributors)
            {
                average.vx /= contributors;
                average.vy /= contributors;
                average.vz /= contributors;
            }
            else
                average.vx = average.vy = average.vz = -1;
            SVECTOR normal = {0};
            VectorNormalS(&average, &normal);
            points[corner].rgbc.rgbc = gte_normal_color_col(&normal, color);
        }
        PopMatrix();
        hd_preview_face((uint32)(cursor - packets->preview), model, mesh->vertices, face->vertex, corners);
        setlen(cursor, corners * 2);
        AddPrim(&packets->layers[2], cursor);
        ++cursor;
    }
    return 0;
}

void menu_draw_stage_preview(uint32 angle)
{
    FUNCTION_MARKER(0x80053128, "SCUS_942.49");
    MATRIX model = {0}, light = {0};
    sint32 old_x, old_y;
    PushMatrix();
    ReadGeomOffset(&old_x, &old_y);
    SetGeomOffset(160, 120);
    matrix_yaw(angle, &model);
    model.t[0] = model.t[1] = 0;
    model.t[2] = 3000;
    for (uint32 row = 0; row < 3; ++row)
    {
        SVECTOR normal = {0};
        uint32 scaled[3];
        VectorNormalS(&assets.preview_lights[row], &normal);
        sint16 direction[3] = {normal.vx, normal.vy, normal.vz};
        gte_scale_q12(scaled, assets.preview_scale[row], direction);
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            light.m[row][axis] = (sint16)scaled[axis];
        }
    }
    MulMatrix0(&light, &model, &light);
    SetLightMatrix(&light);
    SetBackColor(48, 48, 48);
    SetColorMatrix(&assets.preview_color);
    SetRotMatrix(&model);
    SetTransMatrix(&model);
    uint32 level = menu_settings.stage;
    if (!assets.menu.data || level >= 8)
        game_fail("Invalid stage preview");
    menu_draw_mesh(&assets.menu.meshes[level], frame_render.draw, &model);
    SetGeomOffset(old_x, old_y);
    PopMatrix();
}

void menu_draw_stage(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800533A0, "SCUS_942.49");
    uint32 level = menu_settings.stage;
    hud_draw_text(stage_names[level], &small_font, 300, y, &frame_render.draw->layers[1], 24, 1u, 1u);
    if (match_settings.flow.display_mode == 2)
    {
        uint32 buttons = pad_inputs[menu_controller].buttons;
        if (!(buttons & 0x800) || buttons & 4)
            assets.preview_angle += 51;
        else if (buttons & 8)
            assets.preview_angle -= 51;
        else if (buttons & 1)
            assets.preview_angle += 12;
        else if (buttons & 2)
            assets.preview_angle -= 12;
        uint32 angle = assets.preview_angle & 0xFFF;
        assets.preview_angle = angle;
        menu_draw_stage_preview(angle);
    }
}

void menu_draw_stage_rotation(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x8005351C, "SCUS_942.49");
    menu_draw_option(y, &detail_stage_rotation, 2, menu_rotation_labels, menu_settings.battle.rotate_stages, 3, 0);
}

void menu_draw_match_limit(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800535B0, "SCUS_942.49");
    uint32 value = menu_settings.battle.limit - 2;
    if ((sint32)value <= 0)
    {
        if (menu_settings.battle.count_wins == 1)
            value = menu_settings.battle.limit - 3;
        if ((sint32)value < 0)
            value += 100;
    }
    char strings[5][12];
    const char *labels[5];
    for (uint32 item = 0; item < 5; ++item)
    {
        if (value)
        {
            game_format(strings[item], sizeof(strings[item]), "%d", value);
            labels[item] = strings[item];
        }
        else
            labels[item] = "INFINITE";
        ++value;
        if ((sint32)value >= 100)
            value = 0;
        if (!value && menu_settings.battle.count_wins == 1)
            value = 1;
    }
    menu_draw_option(y, &detail_match_limit, 5, labels, 2, 3, 0);
}

void menu_draw_scoring(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80053774, "SCUS_942.49");
    menu_draw_option(y, &detail_scoring, 2, menu_score_labels, menu_settings.battle.count_wins, 3, 0);
}

void menu_draw_opponent_count(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80053844, "SCUS_942.49");
    uint32 local = menu_settings.local_players;
    uint32 remote = menu_settings.remote_players;
    uint32 minimum = 0;
    if (local + remote == 1 && !cheat_enabled(21))
        minimum = 1;
    uint32 count = 8 - (menu_settings.local_players + menu_settings.remote_players) - minimum + 1;
    char strings[9][12];
    const char *labels[9];
    for (sint32 index = 0; index < (sint32)count; ++index)
    {
        game_format(strings[index], sizeof(strings[index]), "%d", minimum + index);
        labels[index] = strings[index];
    }
    menu_draw_option(y, &detail_opponent_count, count, labels, menu_settings.opponents - minimum, 3, 0);
}

uint32 menu_draw_opponent_selection(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800539D0, "SCUS_942.49");
    uint32 disabled = menu_has_opponents() == 0;
    return menu_draw_option(y, &detail_opponent_selection, 3, menu_opponent_selection_labels, menu_settings.battle.opponent_selection, 0, disabled);
}

uint32 menu_draw_vehicle(uint32 unused, uint32 y, uint32 player)
{
    FUNCTION_MARKER(0x80053C40, "SCUS_942.49");
    uint32 vehicle = menu_settings.vehicle_types[player];
    const char *text = vehicle_names[vehicle];
    uint32 buttons;
    GAME_OBJECT *object;
    uint32 result;

    hud_draw_text(text, &small_font, 300, y, &frame_render.draw->layers[1], 24, 1, 1);
    if (match_settings.flow.display_mode != 2)
        return 2;
    buttons = pad_inputs[menu_controller].buttons;
    if (!(buttons & 0x800) || buttons & 4)
        frame_render.cameras[0].orbit += 25;
    else if (buttons & 8)
        frame_render.cameras[0].orbit -= 25;
    XASSERT(vehicle < VEHICLE_CAPACITY);
    object = match_settings.registry.vehicles[vehicle];
    frame_render.cameras[0].reset = 1;
    frame_render.cameras[0].mode = 4;
    frame_render.cameras[0].vehicle = object;
    object = match_settings.registry.vehicles[vehicle];
    object->vehicle.input.weapon = 15;
    result = vehicle_weapon_is_active(object);
    object->vehicle.input.fire_weapon = result == 0;
    return result;
}

uint32 menu_draw_opponent(uint32 context, uint32 y)
{
    FUNCTION_MARKER(0x80053DB8, "SCUS_942.49");
    return menu_draw_vehicle(context, y, menu_settings.local_players + menu_settings.remote_players + menu_state.opponent);
}

uint32 menu_draw_ally(uint32 context, uint32 y)
{
    FUNCTION_MARKER(0x80053DF4, "SCUS_942.49");
    return menu_draw_opponent(context, y);
}

uint32 menu_draw_player_vehicle(uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x80053E90, "SCUS_942.49");
    return menu_draw_vehicle(x, y, menu_controller);
}

/* canonical SCUS_942.49 0x80054720..0x800547A0; four menu packet links */
uint32 menu_draw_screen_adjustment(void)
{
    FUNCTION_MARKER(0x80054720, "SCUS_942.49");
    FRAME_PACKETS *draw = frame_render.draw;
    for (uint32 index = 0; index < 4; ++index)
    {
        AddPrim(&draw->layers[1], &draw->menu.guides[index]);
    }
    return 0;
}
