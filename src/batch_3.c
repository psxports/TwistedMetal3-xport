#include "batch.h"

sint32 controls_icon_character(uint16 buttons, uint32 mode)
{
    FUNCTION_MARKER(0x8004F7C4, "SCUS_942.49");
    const BUTTON_ICON *icon = controls_find_icon(buttons, mode);
    return icon ? icon->label[0] : -1;
}

uint32 controls_draw_bindings(void)
{
    FUNCTION_MARKER(0x8004F7FC, "SCUS_942.49");
    uint32 controller = menu_controller;
    PAD_INPUT *input = &pad_inputs[controller];
    uint32 disabled = input->disconnected_frames;
    if (disabled)
        return disabled;
    uint32 preset = input->profile;
    XASSERT(preset < 3);
    const CONTROL_PROFILE *profile = &menu_settings.players[controller].controls.profiles[preset];
    for (uint32 item = 0; item < 12; ++item)
    {
        uint32 mask = profile->buttons[item];
        uint32 count = 0;
        for (uint32 bit = 0; bit < 16; ++bit)
        {
            count += (mask >> bit) & 1;
        }
        uint32 displayed_button = 0;
        if (count)
        {
            uint32 ordinal = (match_get_iteration() / 10) % count + 1;
            mask = profile->buttons[item];
            uint32 found = 0;
            for (uint32 bit = 0; bit < 16; ++bit)
            {
                found += (mask >> bit) & 1;
                if (found == ordinal)
                {
                    displayed_button = (uint32)1 << bit;
                    break;
                }
            }
        }
        uint32 column = item / 6;
        uint32 label_x = column * 160;
        if (!column)
            label_x += 16;
        uint32 primary_height = compact_font.height;
        uint32 alternate_height = button_font.height;
        uint32 line_height = (primary_height < alternate_height ? alternate_height : primary_height) + 4;
        uint32 label_y = (item % 6) * line_height + 64;
        uint32 selected = selected_binding;
        uint32 tint = capturing_binding ? 0xFFFF : 0x840;
        menu_draw_label(menu_binding_labels[item], label_x, label_y, item, selected, tint, 1, &compact_font);
        controller = menu_controller;
        uint32 mode = pad_inputs[controller].profile;
        const char *name = controls_icon_label(displayed_button, mode);
        const HUD_FONT *font = name ? &button_font : &small_font;
        uint32 half_width = ((uint32)font->width + 16) >> 1;
        uint32 name_x = label_x - (column ? 16 : 32) + 160 - half_width;
        sint32 height = font->height;
        sint32 base_height = compact_font.height;
        uint32 name_y = label_y - (uint32)((height - base_height) / 2);
        if (name)
            hud_draw_text(name, font, name_x, name_y, &frame_render.draw->layers[1], 0);
        else
            hud_draw_text("?", font, name_x, name_y, &frame_render.draw->layers[1], 18, 128u, 128u, 0u, 1u, 1u);
    }
    return 0;
}

uint32 controls_toggle_vibration(void)
{
    FUNCTION_MARKER(0x8004FB4C, "SCUS_942.49");
    uint32 controller = menu_controller;
    uint32 value = menu_settings.players[controller].controls.vibration;
    value = menu_adjust_value(value, 0, 1, 1);
    controller = menu_controller;
    menu_settings.players[controller].controls.vibration = value;
    return value;
}

uint32 controls_toggle_compact_hud(void)
{
    FUNCTION_MARKER(0x8004FC1C, "SCUS_942.49");
    uint32 controller = menu_controller;
    uint32 value = menu_settings.players[controller].controls.compact_hud;
    value = menu_adjust_value(value, 0, 1, 1);
    controller = menu_controller;
    menu_settings.players[controller].controls.compact_hud = value;
    return value;
}

void controls_draw_vibration(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x8004FBB4, "SCUS_942.49");
    uint32 controller = menu_controller;
    uint32 value = menu_settings.players[controller].controls.vibration;
    menu_draw_option(y, &detail_controls_draw_vibration, 2, menu_switch_labels, value, 3, 0);
}

void controls_draw_compact_hud(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x8004FC84, "SCUS_942.49");
    uint32 controller = menu_controller;
    uint32 value = menu_settings.players[controller].controls.compact_hud;
    menu_draw_option(y, &detail_controls_draw_compact_hud, 2, menu_switch_labels, value, 3, 0);
}

uint32 sub_8005006C(uint32 text)
{
    FUNCTION_MARKER(0x8005006C, "SCUS_942.49");
    uint32 high = r_u8(text);
    uint32 low = r_u8(text + 1);
    return sub_800564A4((high << 8) | low);
}

uint32 sub_80050098(uint32 text, uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x80050098, "SCUS_942.49");
    uint32 characters = 0;
    uint16 rectangle[4];
    uint32 rectangle_address = DRAFT_LOCAL_ADDRESS(rectangle, sizeof(rectangle));
    for (uint32 strip = 0; strip < 4; ++strip)
    {
        sub_800566A4(0x800D3970, 0, 1024);
        for (uint32 column = 0; column < 8; ++column)
        {
            if (!r_u8(text))
                break;
            ++characters;
            uint32 glyph = sub_8005006C(text);
            if (glyph != 0xFFFFFFFF)
            {
                for (uint32 row = 0; row < 15; ++row)
                {
                    uint32 output = 0x800D3970 + column * 8 + row * 64;
                    for (sint32 bit = 7; bit > 0; bit -= 2)
                    {
                        uint32 value = (r_u16(glyph) >> bit) & 1;
                        w_u8(output, value);
                        if ((r_u16(glyph) >> (bit - 1)) & 1)
                            value |= 0x10;
                        w_u8(output++, value);
                    }
                    for (sint32 bit = 15; bit >= 9; bit -= 2)
                    {
                        uint32 value = (r_u16(glyph) >> bit) & 1;
                        w_u8(output, value);
                        if ((r_u16(glyph) >> (bit - 1)) & 1)
                            value |= 0x10;
                        w_u8(output++, value);
                    }
                    glyph += 2;
                }
            }
            text += 2;
        }
        rectangle[1] = (uint16)(y + strip * 16);
        rectangle[2] = 32;
        rectangle[0] = (uint16)x;
        rectangle[3] = 16;
        sub_800579FC(rectangle_address, 0x800D3970);
        sub_80057750(0);
    }
    return characters;
}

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
            if ((held & 0x40) && count == 5)
                menu_state.wait_for_release = 1;
        }
        return;
    }
    if (menu_state.wait_for_release)
    {
        PAD_INPUT *input = &pad_inputs[menu_controller];
        uint32 released = input->released;
        if (released & 0x40)
        {
            input->released = (uint16)(released & 0xFFBF);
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
    uint32 pressed = input->pressed;
    uint32 held = input->buttons;
    input->pressed = (uint16)(pressed | 0x10);
    input->buttons = (uint16)(held | 0x10);
}

uint32 menu_draw_password(void)
{
    FUNCTION_MARKER(0x8005166C, "SCUS_942.49");
    uint32 x = 96;
    for (sint32 item = 0; item < 5; ++item)
    {
        uint32 controller = menu_controller;
        uint32 buttons = menu_state.password[item];
        uint32 mode = pad_inputs[controller].profile;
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

void menu_wait_for_link(void)
{
    FUNCTION_MARKER(0x80051878, "SCUS_942.49");
    MENU_PAGE *menu = menu_state.page;
    menu->items[0].target = NULL;
    if (serial_handshake(0x45, 1) == 1)
    {
        menu = menu_state.page;
        uint32 controller = menu_controller;
        menu->items[0].target = &menu_pages[PAGE_NEW_GAME];
        PAD_INPUT *input = &pad_inputs[controller];
        input->released = (uint16)(input->released | 0x40);
    }
}

void menu_wait_for_start(void)
{
    FUNCTION_MARKER(0x800518E8, "SCUS_942.49");
    menu_state.page->items[0].target = NULL;
    if (serial_get_role() == 2)
    {
        uint32 first = sub_8005FA24(0xFFFFFFFF);
        uint32 second = sub_8005FA24(0xFFFFFFFF);
        uint32 third = sub_8005FA24(0xFFFFFFFF);
        uint32 fourth = sub_8005FA24(0xFFFFFFFF);
        uint32 fifth = sub_8005FA24(0xFFFFFFFF);
        menu_settings.random_seed = first * second * third * fourth * fifth;
    }
    if (serial_handshake(0x47, 1) != 1)
        return;
    uint32 outgoing = serial_get_role() == 2 ? 4 : 0;
    uint32 incoming = serial_get_role() != 2 ? 4 : 0;
    if (serial_transfer(&menu_settings.game_type, outgoing, &menu_settings.game_type, incoming) != 1)
        return;
    if (serial_transfer(&menu_settings.local_players, 4, &menu_settings.remote_players, 4) != 1)
        return;
    outgoing = serial_get_role() == 2 ? 4 : 0;
    incoming = serial_get_role() != 2 ? 4 : 0;
    if (serial_transfer(&menu_settings.difficulty, outgoing, &menu_settings.difficulty, incoming) != 1)
        return;
    outgoing = serial_get_role() == 2 ? 4 : 0;
    incoming = serial_get_role() != 2 ? 4 : 0;
    if (serial_transfer(&menu_settings.random_seed, outgoing, &menu_settings.random_seed, incoming) != 1)
        return;
    outgoing = menu_settings.local_players << 2;
    incoming = menu_settings.remote_players << 2;
    if (menu_settings.local_players > 4 || menu_settings.remote_players > 4)
        draft_unimplemented("Invalid Link roster size");
    if (serial_transfer(menu_settings.vehicle_types, outgoing, menu_settings.vehicle_types + menu_settings.local_players, incoming) != 1)
        return;
    outgoing = menu_settings.local_players * 144;
    incoming = menu_settings.remote_players * 144;
    if (serial_transfer(menu_settings.players, outgoing, menu_settings.players + menu_settings.local_players, incoming) != 1)
        return;
    if (serial_transfer_game_type_settings() != 1)
        return;
    uint32 enabled;
    for (uint32 feature = 0; feature < CHEAT_COUNT; ++feature)
    {
        enabled = cheat_enabled(feature);
        outgoing = serial_get_role() == 2 ? 4 : 0;
        incoming = serial_get_role() != 2 ? 4 : 0;
        if (!serial_transfer(&enabled, outgoing, &enabled, incoming))
            return;
        if (serial_get_role() == 1)
        {
            if (enabled)
                cheat_enable(feature);
            else
                cheat_disable(feature);
        }
    }
    MENU_PAGE *menu = menu_state.page;
    uint32 controller = menu_controller;
    menu->items[0].target = &menu_pages[PAGE_START];
    PAD_INPUT *input = &pad_inputs[controller];
    input->released = (uint16)(input->released | 0x40);
}

uint32 sub_80052540(void)
{
    FUNCTION_MARKER(0x80052540, "SCUS_942.49");
    if ((sint32)menu_settings.remote_players >= 2)
        menu_settings.remote_players = 1;
    uint32 value = menu_adjust_value(menu_settings.remote_players, 0, 1, 1);
    menu_settings.remote_players = value;
    return value;
}

void menu_draw_remote_players(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80052594, "SCUS_942.49");
    uint32 value = menu_settings.remote_players;
    menu_draw_option(y, &detail_remote_players, 2, menu_yes_no_labels, value, 3, 0);
}

uint32 sub_80052A4C(void)
{
    FUNCTION_MARKER(0x80052A4C, "SCUS_942.49");
    uint32 value = menu_adjust_value(menu_settings.stage, 0, 7, 1);
    menu_settings.stage = value;
    return value;
}

uint32 menu_draw_mesh(const MENU_MESH *mesh, FRAME_PACKETS *packets)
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
        uint32 corners, projected;
        POINT_C *points = cursor->p;
        if ((face->color >> 24) == 56)
        {
            const SVECTOR *d = &mesh->vertices[face->vertex[3]];
            if (unclipped)
            {
                sint32 xy[4], parameter, status;
                projected = RotTransPers4(a, b, c, d, &xy[0], &xy[1], &xy[2], &xy[3], &parameter, &status);
                for (uint32 i = 0; i < 4; ++i)
                {
                    points[i].xy.xy = (uint32)xy[i];
                }
            }
            else
                projected = sub_8005C504(a, b, c, d, &points[0].xy.xy, &points[1].xy.xy, &points[2].xy.xy, &points[3].xy.xy, &projection, &depth, &flags);
            corners = 4;
        }
        else
        {
            if (unclipped)
                projected = sub_8005C364(a, b, c, &points[0].xy.xy, &points[1].xy.xy, &points[2].xy.xy, &projection, &flags);
            else
                projected = sub_8005C474(a, b, c, &points[0].xy.xy, &points[1].xy.xy, &points[2].xy.xy, &projection, &depth, &flags);
            corners = 3;
        }
        if ((sint32)projected <= 0)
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
                if ((indices[0] == vertex || indices[1] == vertex || indices[2] == vertex ||
                     ((candidate->color >> 24) == 56 && indices[3] == vertex)) &&
                    (sint32)sub_80013E5C(&normals[index], &normals[other]) >= 1060)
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
    sub_8001434C(angle, &model);
    model.t[0] = model.t[1] = 0;
    model.t[2] = 3000;
    for (uint32 row = 0; row < 3; ++row)
    {
        SVECTOR normal = {0};
        uint32 scaled[3];
        VectorNormalS(&assets.preview_lights[row], &normal);
        sint16 direction[3] = {normal.vx, normal.vy, normal.vz};
        sub_80013FB4(scaled, (uint32)assets.preview_scale[row], direction);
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
        draft_unimplemented("Invalid stage preview");
    menu_draw_mesh(&assets.menu.meshes[level], frame_render.draw);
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
        if (!(buttons & 0x800) || (buttons & 4))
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

uint32 sub_800534E0(void)
{
    FUNCTION_MARKER(0x800534E0, "SCUS_942.49");
    uint32 value = menu_adjust_value(menu_settings.battle.rotate_stages, 0, 1, 1);
    menu_settings.battle.rotate_stages = value;
    return value;
}

void menu_draw_stage_rotation(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x8005351C, "SCUS_942.49");
    menu_draw_option(y, &detail_stage_rotation, 2, menu_rotation_labels, menu_settings.battle.rotate_stages, 3, 0);
}

uint32 sub_8005356C(void)
{
    FUNCTION_MARKER(0x8005356C, "SCUS_942.49");
    uint32 mode = menu_settings.battle.count_wins;
    uint32 value = menu_settings.battle.limit;
    value = menu_adjust_value(value, mode == 1, 99, 1);
    menu_settings.battle.limit = value;
    return value;
}

void menu_draw_match_limit(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800535B0, "SCUS_942.49");
    uint32 current = menu_settings.battle.limit;
    uint32 value = current - 2;
    if ((sint32)value <= 0)
    {
        if (menu_settings.battle.count_wins == 1)
            value = current - 3;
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

uint32 sub_8005370C(void)
{
    FUNCTION_MARKER(0x8005370C, "SCUS_942.49");
    uint32 mode = menu_settings.battle.count_wins;
    if (mode == 1 && !menu_settings.battle.limit)
        menu_settings.battle.limit = mode;
    mode = menu_adjust_value(menu_settings.battle.count_wins, 0, 1, 1);
    menu_settings.battle.count_wins = mode;
    return mode;
}

void menu_draw_scoring(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80053774, "SCUS_942.49");
    menu_draw_option(y, &detail_scoring, 2, menu_score_labels, menu_settings.battle.count_wins, 3, 0);
}

uint32 sub_800537C4(void)
{
    FUNCTION_MARKER(0x800537C4, "SCUS_942.49");
    uint32 local = menu_settings.local_players;
    uint32 remote = menu_settings.remote_players;
    uint32 minimum = 0;
    if (local + remote == 1)
        minimum = cheat_enabled(21) == 0;
    local = menu_settings.local_players;
    remote = menu_settings.remote_players;
    uint32 value = menu_settings.opponents;
    value = menu_adjust_value(value, minimum, 8 - (local + remote), 1);
    menu_settings.opponents = value;
    return value;
}

void menu_draw_opponent_count(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80053844, "SCUS_942.49");
    uint32 local = menu_settings.local_players;
    uint32 remote = menu_settings.remote_players;
    uint32 minimum = 0;
    if (local + remote == 1 && !cheat_enabled(21))
        minimum = 1;
    local = menu_settings.local_players;
    remote = menu_settings.remote_players;
    uint32 maximum = 8 - (local + remote);
    uint32 count = maximum - minimum + 1;
    char strings[9][12];
    const char *labels[9];
    for (sint32 index = 0; index < (sint32)count; ++index)
    {
        game_format(strings[index], sizeof(strings[index]), "%d", minimum + (uint32)index);
        labels[index] = strings[index];
    }
    uint32 selected = menu_settings.opponents - minimum;
    menu_draw_option(y, &detail_opponent_count, count, labels, selected, 3, 0);
}

uint32 sub_80053984(void)
{
    FUNCTION_MARKER(0x80053984, "SCUS_942.49");
    return (sint32)menu_settings.opponents > 0;
}

uint32 sub_80053994(void)
{
    FUNCTION_MARKER(0x80053994, "SCUS_942.49");
    uint32 value = menu_adjust_value(menu_settings.battle.opponent_selection, 0, 2, 1);
    menu_settings.battle.opponent_selection = value;
    return value;
}

uint32 menu_draw_opponent_selection(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800539D0, "SCUS_942.49");
    uint32 disabled = sub_80053984() == 0;
    uint32 selected = menu_settings.battle.opponent_selection;
    return menu_draw_option(y, &detail_opponent_selection, 3, menu_opponent_selection_labels, selected, 0, disabled);
}

uint32 sub_80053B1C(void)
{
    FUNCTION_MARKER(0x80053B1C, "SCUS_942.49");
    uint32 local = menu_settings.local_players;
    uint32 remote = menu_settings.remote_players;
    uint32 selected = menu_state.opponent;
    XASSERT(local + remote + selected < 16);
    uint32 *field = &menu_settings.vehicle_types[local + remote + selected];
    uint32 value = menu_adjust_value(*field, 0, 15, 1);
    uint32 controller = menu_controller;
    *field = value;
    uint32 direction = (pad_inputs[controller].pressed & 0x8000) ? 0xFFFFFFFF : 1;
    if (value - 14 < 2)
    {
        do
        {
            uint32 next = *field + direction;
            *field = next;
            if (next >= 16)
                *field = 0;
            value = *field;
        } while (value - 14 < 2);
    }
    return 0;
}

uint32 sub_80053BF8(void)
{
    FUNCTION_MARKER(0x80053BF8, "SCUS_942.49");
    sub_80053B1C();
    uint32 local = menu_settings.local_players;
    uint32 remote = menu_settings.remote_players;
    uint32 selected = menu_state.opponent;
    uint32 controller = menu_controller;
    return sub_80053A3C(controller, local + remote + selected);
}

uint32 menu_draw_opponent(uint32 context, uint32 y)
{
    FUNCTION_MARKER(0x80053DB8, "SCUS_942.49");
    uint32 local = menu_settings.local_players;
    uint32 remote = menu_settings.remote_players;
    uint32 selected = menu_state.opponent;
    return menu_draw_vehicle(context, y, local + remote + selected);
}

uint32 menu_draw_ally(uint32 context, uint32 y)
{
    FUNCTION_MARKER(0x80053DF4, "SCUS_942.49");
    return menu_draw_opponent(context, y);
}

uint32 sub_80053EB4(void)
{
    FUNCTION_MARKER(0x80053EB4, "SCUS_942.49");
    sint16 rectangle[4] = {0, 240, 320, 240};
    uint32 rectangle_address = DRAFT_LOCAL_ADDRESS(rectangle, sizeof(rectangle));
    return sub_80057ABC(rectangle_address, 320, 0);
}

uint32 menu_configure_opponents(void)
{
    FUNCTION_MARKER(0x80053F60, "SCUS_942.49");
    uint32 total = menu_settings.local_players + menu_settings.remote_players;
    uint32 maximum = 8 - total;
    uint32 difference = menu_settings.opponents - maximum;
    uint32 count = maximum + ((sint32)difference < 0 ? difference : 0);
    menu_settings.opponents = count;
    if (total == 1 && !count && !cheat_enabled(21))
        menu_settings.opponents = total;
    MENU_PAGE *root = &menu_pages[PAGE_BATTLE];
    for (uint32 item = 0; item < root->count; ++item)
    {
        MENU_ITEM *entry = &root->items[item];
        if (!menu_vehicle_category(entry->target))
            continue;
        MENU_PAGE *player = &menu_pages[PAGE_PLAYER_1];
        if (menu_settings.battle.opponent_selection == 2 && (sint32)menu_settings.opponents > 0)
        {
            XASSERT(menu_settings.opponents <= 7);
            entry->target = &menu_pages[PAGE_OPPONENT_1];
            MENU_PAGE *last = entry->target;
            for (uint32 index = 1; index < menu_settings.opponents; ++index)
            {
                last->items[0].target = &menu_pages[PAGE_OPPONENT_1 + index];
                last = last->items[0].target;
            }
            last->items[0].target = player;
            player->parent = last;
        }
        else
        {
            entry->target = player;
            player->parent = root;
        }
    }
    return 0;
}

uint32 menu_configure_opponent(uint32 index)
{
    FUNCTION_MARKER(0x80054124, "SCUS_942.49");
    MENU_PAGE *menu = menu_state.page;
    menu_state.opponent = index;
    for (uint32 item = 0; item < menu->count; ++item)
    {
        MENU_PAGE *child = menu->items[item].target;
        if (child && child != &menu_pages[PAGE_START])
            child->parent = &menu_pages[PAGE_OPPONENT_1 + index];
    }
    return 0;
}

uint32 sub_800541A4(void)
{
    FUNCTION_MARKER(0x800541A4, "SCUS_942.49");
    return menu_configure_opponent(0);
}

uint32 sub_800541C4(void)
{
    FUNCTION_MARKER(0x800541C4, "SCUS_942.49");
    return menu_configure_opponent(1);
}

uint32 sub_800541E4(void)
{
    FUNCTION_MARKER(0x800541E4, "SCUS_942.49");
    return menu_configure_opponent(2);
}

uint32 sub_80054204(void)
{
    FUNCTION_MARKER(0x80054204, "SCUS_942.49");
    return menu_configure_opponent(3);
}

uint32 sub_80054224(void)
{
    FUNCTION_MARKER(0x80054224, "SCUS_942.49");
    return menu_configure_opponent(4);
}

uint32 sub_80054244(void)
{
    FUNCTION_MARKER(0x80054244, "SCUS_942.49");
    return menu_configure_opponent(5);
}

uint32 sub_80054264(void)
{
    FUNCTION_MARKER(0x80054264, "SCUS_942.49");
    return menu_configure_opponent(6);
}

MENU_PAGE *sub_80054334(void)
{
    FUNCTION_MARKER(0x80054334, "SCUS_942.49");
    return menu_configure_player(1);
}

MENU_PAGE *sub_80054354(void)
{
    FUNCTION_MARKER(0x80054354, "SCUS_942.49");
    return menu_configure_player(2);
}

MENU_PAGE *sub_80054374(void)
{
    FUNCTION_MARKER(0x80054374, "SCUS_942.49");
    return menu_configure_player(3);
}

uint32 sub_80055EEC(uint8 character)
{
    FUNCTION_MARKER(0x80055EEC, "SCUS_942.49");
    uint32 linear = 0, punctuation = 0;
    if ((uint8)(character - 32) < 16)
        punctuation = 1;
    else if ((uint8)(character - 48) < 10)
        linear = 0;
    else if ((uint8)(character - 58) < 7)
        punctuation = 11;
    else if ((uint8)(character - 65) < 26)
        linear = 1;
    else if ((uint8)(character - 91) < 6)
        punctuation = 37;
    else if ((uint8)(character - 97) < 26)
        linear = 2;
    else if ((uint8)(character - 123) < 4)
        punctuation = 63;
    else
        return 0;
    if (punctuation)
        return r_u16(0x80080D44 + ((uint32)character - punctuation - 31) * 2);
    uint32 entry = 0x80080D38 + linear * 4;
    uint32 start = r_u16(entry);
    uint32 ascii_start = r_u16(entry + 2);
    return start + character - ascii_start;
}

uint32 sub_80055FF4(uint32 character)
{
    FUNCTION_MARKER(0x80055FF4, "SCUS_942.49");
    if (((sint32)character >> 8) == 0x81)
    {
        for (uint32 index = 0; index < 32; ++index)
        {
            if (character == r_u16(0x80080D44 + index * 2))
            {
                uint32 ascii;
                if (index < 16)
                    ascii = index + 32;
                else if (index < 23)
                    ascii = index + 42;
                else if (index < 29)
                    ascii = index + 68;
                else
                    ascii = index + 94;
                return ascii & 0xFF;
            }
        }
        return 0;
    }
    return (character + ((character & 0xFF) < 0x81 ? 0xE1 : 0xE0)) & 0xFF;
}

uint32 sub_800560B0(uint32 text)
{
    FUNCTION_MARKER(0x800560B0, "SCUS_942.49");
    sint32 score = 0;
    uint32 length = sub_80056844(text);
    if ((sint32)length >= 65)
        length = 64;
    uint32 end = text + length;
    for (uint32 cursor = text; cursor < end; ++cursor)
    {
        uint32 character = r_u8(cursor);
        if (!(r_u8(0x80080D89 + character) & 0x97))
            return 0;
        if (character - 65 < 26 || character - 97 < 26 || character - 48 < 10)
            ++score;
        character = r_u8(cursor);
        if (character == 0x82 || character == 0x60)
            --score;
    }
    return score >= 4;
}

uint32 sub_80056198(uint32 source, uint32 destination)
{
    FUNCTION_MARKER(0x80056198, "SCUS_942.49");
    if (sub_800560B0(source))
    {
        uint32 length = sub_80056844(source) + 1;
        memcpy(psx_addr(destination, length), psx_addr(source, length), length);
        return destination;
    }
    for (uint32 offset = 0; offset < 64; offset += 2)
    {
        uint32 first = r_u8(source + offset);
        if (first)
        {
            uint32 second = r_u8(source + offset + 1);
            w_u8(destination, (uint8)sub_80055FF4((first << 8) | second));
        }
        else
            w_u8(destination, 0);
        ++destination;
    }
    return 0;
}

uint32 sub_80056234(uint32 source, uint32 destination)
{
    FUNCTION_MARKER(0x80056234, "SCUS_942.49");
    memset(psx_addr(destination, 64), 0, 64);
    uint32 character = r_u8(source);
    uint32 index = 0;
    if (character)
    {
        do
        {
            uint32 encoded = sub_80055EEC(r_u8(source + (index & 0xFFFF)));
            ++index;
            w_u8(destination, (uint8)(encoded >> 8));
            ++destination;
            w_u8(destination, (uint8)encoded);
            character = r_u8(source + (index & 0xFFFF));
            ++destination;
        } while (character);
    }
    return character;
}

void sub_800625F4(void)
{
    FUNCTION_MARKER(0x800625F4, "SCUS_942.49");
    /* The original linked initializer count is zero */
}
