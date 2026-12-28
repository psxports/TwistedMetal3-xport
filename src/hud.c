#include "game.h"
#include "psx_spu.h"

uint32 game_format_args(char *output, uint32 capacity, const char *format, va_list *arguments);
uint32 hud_draw_centered_lines(const HUD_FONT *font, const char *const *strings, sint32 count, uint32 center_y);
uint32 hud_draw_messages(sint32 player, uint32 *head);
uint32 hud_draw_pickup(const PICKUP_MESH *mesh, uint32 *ordering_table, PLAYER_HUD *hud);
uint32 hud_draw_radar(GAME_OBJECT *player, GAME_OBJECT *target, PLAYER_HUD *hud, uint32 *ordering_table);
uint32 hud_remove_message(uint32 player);
uint32 hud_set_grid_glyph(SPRT *sprite, const HUD_FONT *font, uint32 character);
uint32 hud_set_proportional_glyph(SPRT *sprite, const HUD_FONT *font, uint32 character);
void hud_draw_compact(uint32 *ordering_table, uint32 player_index);

uint32 hud_remove_message(uint32 player)
{
    FUNCTION_MARKER(0x800415A8, "SCUS_942.49");
    HUD_MESSAGES *messages = &frame_render.messages[player];
    for (uint32 i = 1; i < messages->count; ++i)
    {
        strcpy(messages->lines[i - 1], messages->lines[i]);
    }
    return --messages->count;
}

void hud_message_args(sint32 player, const char *format, va_list *arguments)
{
    FUNCTION_MARKER(0x800416A0, "SCUS_942.49");
    if ((uint32)player >= 4)
        return;
    if (player >= (sint32)match_settings.local_players)
        return;
    HUD_MESSAGES *messages = &frame_render.messages[player];
    if (!frame_render.message_capacity)
        game_fail("HUD message queue not initialized");
    if (messages->count == frame_render.message_capacity)
    {
        hud_remove_message(player);
        messages->remaining = 60;
    }
    else if (!messages->count)
        messages->remaining = 60;
    if (messages->count >= 3)
        game_fail("Invalid HUD message count");
    game_format_args(messages->lines[messages->count], sizeof(messages->lines[0]), format, arguments);
    ++messages->count;
}

void hud_message(uint32 player, const char *format, ...)
{
    FUNCTION_MARKER(0x8004179C, "SCUS_942.49");
    va_list arguments;
    va_start(arguments, format);
    hud_message_args(player, format, &arguments);
    va_end(arguments);
}

uint32 hud_draw_messages(sint32 player, uint32 *head)
{
    FUNCTION_MARKER(0x800417CC, "SCUS_942.49");
    uint32 index;
    uint32 visible = 0;
    sint32 maximum_width = 0;
    sint32 count;
    uint32 text_y;
    if ((uint32)player >= 4)
        return 0;
    const HUD_MESSAGES *messages = &frame_render.messages[player];
    count = messages->count;
    if (count <= 0)
        return count;
    index = 0;
    do
    {
        sint32 text_width = hud_text_width(&compact_font, messages->lines[index]);
        if ((sint32)((uint32)text_width + 108) < frame_render.view_width - 16)
        {
            ++visible;
            if (maximum_width < text_width)
                maximum_width = text_width;
        }
        ++index;
    } while ((sint32)index < (sint32)messages->count);
    if (!visible)
        return 0;
    PLAYER_HUD *hud = &frame_render.draw->players[player];
    uint16 width = (uint16)(maximum_width + 4);
    uint16 height = (uint16)(visible * (compact_font.line_height + 2) + 2);
    setWH(&hud->message, width, height);
    TILE *border = hud->borders;
    border[0].w = border[2].w = (sint16)(width + 2);
    border[1].p[0].x = (sint16)(width + 102);
    border[1].h = border[3].h = (sint16)(height + 2);
    border[2].p[0].y = (sint16)(height + 14);
    text_y = 16;
    if ((sint32)messages->count > 0)
    {
        index = 0;
        do
        {
            const char *text = messages->lines[index];
            uint32 text_width = hud_text_width(&compact_font, text);
            if ((sint32)(text_width + 108) < frame_render.view_width - 16)
            {
                hud_draw_text(text, &compact_font, 104, text_y, head, 18, 128, 128, 128, 1, 1);
                text_y += 2 + compact_font.line_height;
            }
            ++index;
        } while ((sint32)index < (sint32)messages->count);
    }
    for (index = 0; index < 4; ++index)
    {
        AddPrim(head, &border[index]);
    }
    AddPrim(head, &hud->message);
    return *head & 0xFFFFFF;
}

uint32 hud_reset_messages(void)
{
    FUNCTION_MARKER(0x80041B8C, "SCUS_942.49");
    sint32 player;
    uint32 capacity = 1;
    for (player = 3; player >= 0; --player)
    {
        frame_render.messages[player].count = 0;
    }
    if ((sint32)match_settings.local_players >= 0 && (sint32)match_settings.local_players < 2)
        capacity = 3;
    frame_render.message_capacity = capacity;
    frame_render.icon_angle = 0;
    return capacity;
}

uint32 hud_tick_messages(void)
{
    FUNCTION_MARKER(0x80041BE0, "SCUS_942.49");
    uint32 paused = match_settings.pause_player;
    uint32 phase;
    sint32 player_count;
    uint32 player = 0;
    if (paused)
        return paused;
    phase = frame_render.icon_angle;
    player_count = match_settings.local_players;
    if (player_count > 4)
        game_fail("Invalid HUD player count");
    phase = phase + 68 & 0xFFF;
    frame_render.icon_angle = phase;
    if (player_count <= 0)
        return phase;
    do
    {
        HUD_MESSAGES *messages = &frame_render.messages[player];
        if (messages->count)
        {
            --messages->remaining;
            if ((sint32)messages->remaining <= 0)
            {
                hud_remove_message(player);
                messages->remaining = 60;
            }
        }
        player_count = match_settings.local_players;
        ++player;
    } while ((sint32)player < player_count);
    return 0;
}

uint32 hud_draw_pickup(const PICKUP_MESH *mesh, uint32 *ordering_table, PLAYER_HUD *hud)
{
    FUNCTION_MARKER(0x80041FA4, "SCUS_942.49");
    POLY_G4 *cursor = hud->icon;
    uint32 available = sizeof(hud->icon) / sizeof(hud->icon[0]);
    sint32 remaining = mesh->vertex_count;
    uint32 face_count;
    uint32 difference;
    uint32 result;
    uint32 projected[36];
    uint32 output = 0;
    uint32 index;
    const PICKUP_FACE *polygons = mesh->faces;
    const SVECTOR *vertices = mesh->vertices;
    difference = mesh->face_count - available;
    result = (sint32)difference < 0 ? difference : 0;
    face_count = available + result;
    while (remaining > 0)
    {
        SVECTOR input[3];
        sint32 screen[3];
        sint32 depth[3];
        memcpy(input, vertices, sizeof(input));
        input[0].pad = 0;
        input[1].pad = 0;
        input[2].pad = 0;
        gte_project3_full_depth(input, screen, depth, NULL);
        remaining -= 3;
        vertices += 3;
        for (index = 0; index < 3; ++index)
        {
            projected[output++] = screen[index];
        }
    }
    for (index = 0; index < face_count; ++index, ++polygons)
    {
        uint32 double_sided = polygons->other_colors[1] >> 24;
        uint32 type = polygons->color >> 24;
        uint32 first = projected[polygons->indices[0]];
        uint32 second = projected[polygons->indices[1]];
        uint32 third = projected[polygons->indices[2]];
        sint32 first_clip;
        sint32 second_clip;
        /* canonical icon resources contain only triangles and quads */
        XASSERT(type == 0x30 || type == 0x38);
        if (type == 0x38)
        {
            first_clip = NormalClip(first, second, third);
            uint32 fourth = projected[polygons->indices[3]];
            second_clip = NormalClip(fourth, second, third);
            if (!double_sided && second_clip > 0 && first_clip <= 0)
                continue;
            cursor->p[3].xy.xy = fourth;
            cursor->p[3].rgbc.rgbc = polygons->other_colors[2];
            setlen(cursor, 8);
        }
        else
        {
            first_clip = NormalClip(first, second, third);
            if (!double_sided && first_clip <= 0)
                continue;
            setlen(cursor, 6);
        }
        cursor->p[0].xy.xy = first;
        cursor->p[1].xy.xy = second;
        cursor->p[2].xy.xy = third;
        cursor->p[0].rgbc.rgbc = polygons->color;
        cursor->p[1].rgbc.rgbc = polygons->other_colors[0];
        cursor->p[2].rgbc.rgbc = polygons->other_colors[1];
        AddPrim(ordering_table, cursor);
        ++cursor;
    }
    return face_count ? 0 : result;
}

uint32 hud_draw_radar(GAME_OBJECT *player, GAME_OBJECT *target, PLAYER_HUD *hud, uint32 *ordering_table)
{
    FUNCTION_MARKER(0x80042250, "SCUS_942.49");
    SVECTOR forward;
    SVECTOR side;
    SVECTOR origin;
    sint32 count;
    uint32 team;
    uint32 index;
    /* producer bounds keep the horizontal squared norm below signed overflow */
    forward.vx = player->vehicle.pose.m[0][2];
    forward.vy = 0;
    forward.vz = player->vehicle.pose.m[2][2];
    forward.pad = 0;
    VectorNormalSS(&forward, &forward);
    side.vx = forward.vz;
    side.vy = 0;
    side.vz = -forward.vx;
    origin.vx = player->position[0];
    origin.vy = player->position[1];
    origin.vz = player->position[2];
    team = player->vehicle.layer->id;
    if (((sint32)match_settings.registry.count) <= 0)
        return team;
    index = 0;
    do
    {
        GAME_OBJECT *object = match_settings.registry.vehicles[index];
        TILE *dot;
        const uint8 *palette;
        uint32 forward_sum;
        uint32 side_sum;
        sint32 facing;
        sint32 x, y;
        sint32 squared;
        sint32 radius;
        if (object == player)
            goto next_object;
        if (object->vehicle.layer->id != team)
        {
            uint32 clock = match_get_iteration();
            uint32 step;
            if (match_settings.registry.count)
                step = 8 / (sint32)match_settings.registry.count;
            else
                step = 0xFFFFFFFF;
            if ((clock + index * step) >> 3 & 1)
                goto next_object;
        }
        sint32 dx = object->position[0] - origin.vx;
        sint32 dy = object->position[1] - origin.vy;
        sint32 dz = object->position[2] - origin.vz;
        forward_sum = forward.vx * dx;
        forward_sum += forward.vy * dy;
        forward_sum += forward.vz * dz;
        side_sum = side.vx * dx;
        side_sum += side.vy * dy;
        side_sum += side.vz * dz;
        facing = -((sint32)(forward_sum + 2048) >> 12);
        x = fixed_multiply_rounded((sint32)(side_sum + 2048) >> 12, 8, 12);
        y = fixed_multiply_rounded(facing, 8, 12);
        squared = x * x + y * y;
        if (squared >= 485)
        {
            radius = SquareRoot0(squared);
            x = 22 * x / radius;
            y = 22 * y / radius;
        }
        dot = &hud->radar[index];
        setSemiTrans(dot, object != target);
        palette = object->vehicle.profile->radar;
        setRGB0(dot, palette[0], palette[1], palette[2]);
        setXY0(dot, x + 33, y + 48);
        AddPrim(ordering_table, dot);
    next_object:
        count = match_settings.registry.count;
        ++index;
    } while ((sint32)index < count);
    return 0;
}

void hud_draw_compact(uint32 *ordering_table, uint32 player_index)
{
    FUNCTION_MARKER(0x80042614, "SCUS_942.49");
    GAME_OBJECT *player = frame_render.cameras[player_index].vehicle;
    if (!player)
        return;
    PLAYER_HUD *hud = &frame_render.draw->players[player_index];
    char text[32];
    const HUD_FONT *font = &compact_font;
    game_format(text, sizeof(text), "%d", player->vehicle.wheel_speed);
    uint32 red, green, blue;
    if (player->vehicle.input.reverse)
    {
        red = 160;
        green = 80;
        blue = 0;
    }
    else
    {
        red = 28;
        green = 112;
        blue = 128;
    }
    hud_draw_text(text, font, 28, (uint32)frame_render.view_height - 24, ordering_table, 26, red, green, blue, 1u, 1u);
    if (!match_settings.game_type)
    {
        game_format(text, sizeof(text), "%d", match_settings.players[player_index].lives);
        hud_draw_text(text, font, 28, (uint32)frame_render.view_height - 48, ordering_table, 26, 128u, 128u, 0u, 1u, 1u);
    }
    sint32 product = (uint32)player->vehicle.health * 99;
    uint32 percentage = player->vehicle.max_health ? (sint32)((sint64)product / player->vehicle.max_health) : (product < 0 ? 1 : -1);
    game_format(text, sizeof(text), "%d", percentage);
    hud_draw_text(text, font, 28, (uint32)frame_render.view_height - 40, ordering_table, 26, 64u, 128u, 0u, 1u, 1u);
    product = player->vehicle.turbo_energy * 99;
    percentage = player->vehicle.turbo_capacity ? (sint32)((sint64)product / (sint32)player->vehicle.turbo_capacity) : (product < 0 ? 1 : -1);
    game_format(text, sizeof(text), "%d", percentage);
    hud_draw_text(text, font, 28, (uint32)frame_render.view_height - 32, ordering_table, 24, 1u, 1u);
    sint32 ammunition = player->vehicle.weapons[player->vehicle.input.weapon].ammo;
    if (!ammunition)
        strcpy(text, "EMPTY");
    else
    {
        if (ammunition > 0)
        {
            game_format(text, sizeof(text), "%d", (uint32)ammunition);
            hud_draw_text(text, font, (uint32)frame_render.view_width - 16, (uint32)frame_render.view_height - 32, ordering_table, 24, 1u, 1u);
        }
        if (vehicle_weapon_is_active(player))
        {
            if (match_get_iteration() & 16)
            {
                strcpy(text, "DETONATE");
            }
            else
            {
                strcpy(text, " ");
            }
        }
        else
            game_format(text, sizeof(text), "%s", weapon_names[player->vehicle.input.weapon]);
    }
    hud_draw_text(text, font, (uint32)frame_render.view_width - 16, (uint32)frame_render.view_height - 24, ordering_table, 24, 1u, 1u);
    product = player->vehicle.command_energy * 99;
    percentage = player->vehicle.command_capacity ? (sint32)((sint64)product / (sint32)player->vehicle.command_capacity) : (product < 0 ? 1 : -1);
    game_format(text, sizeof(text), "%d", percentage);
    hud_draw_text(text, font, (uint32)frame_render.view_width - 16, (uint32)frame_render.view_height - 40, ordering_table, 26, 80u, 80u, 128u, 1u, 1u);
    GAME_OBJECT *target = player->vehicle.target;
    if (!vehicle_is_registered(target))
        target = 0;
    const char *target_name = "NO TARGET";
    if (target)
    {
        product = (uint32)target->vehicle.health * 99;
        percentage = target->vehicle.max_health ? (sint32)((sint64)product / target->vehicle.max_health) : (product < 0 ? 1 : -1);
        target_name = vehicle_names[target->vehicle.type];
        game_format(text, sizeof(text), "%d", percentage);
        hud_draw_text(text, font, 28, 32, ordering_table, 26, 64u, 128u, 0u, 1u, 1u);
    }
    hud_draw_text(target_name, font, 16, 24, ordering_table, 16, 1u, 1u);
    uint32 count = match_count_opponents(player_index);
    game_format(text, sizeof(text), "%d", count);
    hud_draw_text(text, font, 28, 40, ordering_table, 24, 1u, 1u);
    hud_draw_radar(player, target, hud, ordering_table);
    AddPrim(ordering_table, &hud->center);
}

void hud_draw_player(uint32 *ordering_table, uint32 player_index)
{
    FUNCTION_MARKER(0x80042BCC, "SCUS_942.49");
    char text[32];
    MATRIX rotation;
    MATRIX scale;
    sint32 saved_x, saved_y;
    GAME_OBJECT *vehicle;
    PLAYER_HUD *hud;
    uint32 red, green, blue;
    uint32 weapon;
    sint32 ammunition;
    uint32 width, height;
    uint32 product, value;
    sint32 divisor;
    uint32 index;
    GAME_OBJECT *target;
    const char *name;

    /* decimal words need twelve bytes; canonical weapon names need ten */
    if (match_settings.flow.display_mode)
        return;
    if (match_settings.flow.current_mode == 3)
    {
        if (match_settings.players[player_index].controls.compact_hud || (sint32)match_settings.local_players >= 3)
        {
            hud_draw_compact(ordering_table, player_index);
            return;
        }
    }
    hud_draw_messages(player_index, ordering_table);
    vehicle = frame_render.cameras[player_index].vehicle;
    if (!vehicle)
        return;
    hud = &frame_render.draw->players[player_index];
    game_format(text, sizeof(text), "%d", vehicle->vehicle.wheel_speed);
    if (vehicle->vehicle.input.reverse)
    {
        red = 160;
        green = 80;
        blue = 0;
    }
    else
    {
        red = 28;
        green = 112;
        blue = 128;
    }
    hud_draw_text(text, &number_font, 53, (uint32)frame_render.view_height - 36, ordering_table, 10, red, green, blue);
    ammunition = vehicle->vehicle.weapons[vehicle->vehicle.input.weapon].ammo;
    if (ammunition)
    {
        if (ammunition > 0)
        {
            game_format(text, sizeof(text), "%d", (uint32)ammunition);
            hud_draw_text(text, &compact_font, (uint32)frame_render.view_width - 61, (uint32)frame_render.view_height - 35, ordering_table, 4);
        }
        if (vehicle_weapon_is_active(vehicle))
        {
            if (match_get_iteration() & 16)
            {
                strcpy(text, "DETONATE");
            }
            else
            {
                strcpy(text, " ");
            }
        }
        else
        {
            name = weapon_names[vehicle->vehicle.input.weapon];
            game_format(text, sizeof(text), "%s", name);
        }
        PushMatrix();
        ReadGeomOffset(&saved_x, &saved_y);
        SetGeomOffset(frame_render.view_width - 35, frame_render.view_height - 39);
        matrix_yaw(frame_render.icon_angle, &rotation);
        rotation.t[0] = 0;
        rotation.t[1] = 0;
        rotation.t[2] = 0;
        scale = (MATRIX){
            {{230, 0, 0}, {0, 230, 0}, {0, 0, 230}}
        };
        CompMatrixLV(&rotation, &scale, &rotation);
        SetRotMatrix(&rotation);
        SetTransMatrix(&rotation);
        weapon = vehicle->vehicle.input.weapon;
        static const uint8 weapon_icons[16] = {1, 3, 2, 2, 6, 7, 4, 8, 9, 10, 11, 12, 13, 5, 13, 16};
        if (weapon >= sizeof(weapon_icons))
            game_fail("Invalid HUD weapon");
        index = weapon_icons[weapon];
        hud->icon_mesh = index;
        hud_draw_pickup(&terrain.pickup_meshes[index], ordering_table, hud);
        SetGeomOffset(saved_x, saved_y);
        PopMatrix();
    }
    else
    {
        strcpy(text, "EMPTY");
    }
    hud_draw_text(text, &compact_font, (uint32)frame_render.view_width - 39, (uint32)frame_render.view_height - 22, ordering_table, 4);
    AddPrim(ordering_table, &hud->panels[0]);
    AddPrim(ordering_table, &hud->modes[0]);
    product = vehicle->vehicle.command_energy;
    divisor = vehicle->vehicle.command_capacity;
    product *= 25;
    if (divisor)
        value = (sint64)(sint32)product / divisor;
    else
        value = (sint32)product < 0 ? 1 : 0xFFFFFFFF;
    width = frame_render.view_width;
    height = frame_render.view_height;
    POLY_G4 *command = &hud->command;
    command->p[0].xy.x = command->p[2].xy.x = (sint16)(width - 17);
    command->p[1].xy.x = command->p[3].xy.x = (sint16)(width - 13);
    command->p[0].xy.y = command->p[1].xy.y = (sint16)(height - 28 - value);
    command->p[2].xy.y = command->p[3].xy.y = (sint16)(height - 28);
    AddPrim(ordering_table, command);
    if (vehicle->vehicle.role == 1)
    {
        product = vehicle->vehicle.turbo_energy * 99;
        divisor = vehicle->vehicle.turbo_capacity;
        if (divisor)
            value = (sint64)(sint32)product / divisor;
        else
            value = (sint32)product < 0 ? 1 : 0xFFFFFFFF;
        game_format(text, sizeof(text), "%d", value);
        hud_draw_text(text, &compact_font, 72, (uint32)frame_render.view_height - 22, ordering_table, 4);
    }
    AddPrim(ordering_table, &hud->panels[1]);
    AddPrim(ordering_table, &hud->modes[1]);
    product = (uint32)vehicle->vehicle.health * 48;
    divisor = vehicle->vehicle.max_health;
    if (divisor)
        value = (sint64)(sint32)product / divisor;
    else
        value = (sint32)product < 0 ? 1 : 0xFFFFFFFF;
    POLY_G4 *health = &hud->health;
    height = frame_render.view_height;
    health->p[0].xy.x = health->p[2].xy.x = 13;
    health->p[1].xy.x = health->p[3].xy.x = (sint16)(value + 13);
    health->p[0].xy.y = health->p[1].xy.y = (sint16)(height - 21);
    health->p[2].xy.y = health->p[3].xy.y = (sint16)(height - 15);
    AddPrim(ordering_table, health);
    for (index = 0; index < 2; ++index)
    {
        TILE *life = &hud->lives[index];
        uint32 active = (sint32)index < (sint32)match_settings.players[player_index].lives;
        setRGB0(life, active ? 192 : 0, active ? 192 : 0, 0);
        setSemiTrans(life, !active);
        AddPrim(ordering_table, life);
    }
    target = vehicle->vehicle.target;
    if (!vehicle_is_registered(target))
        target = 0;
    hud_draw_radar(vehicle, target, hud, ordering_table);
    if (target)
        name = vehicle_names[target->vehicle.type];
    else
        name = "NO TARGET";
    hud_draw_text(name, &compact_font, 54, 16, ordering_table, 20, 1, 1);
    value = match_count_opponents(player_index);
    game_format(text, sizeof(text), "%d", value);
    hud_draw_text(text, &compact_font, 66, 39, ordering_table, 4);
    AddPrim(ordering_table, &hud->panels[2]);
    AddPrim(ordering_table, &hud->modes[2]);
    if (!target)
        return;
    product = target->vehicle.health;
    divisor = target->vehicle.max_health;
    product *= 77;
    if (divisor)
        value = (sint64)(sint32)product / divisor;
    else
        value = (sint32)product < 0 ? 1 : 0xFFFFFFFF;
    health = &hud->target_health;
    health->p[0].xy.x = health->p[2].xy.x = 14;
    health->p[1].xy.x = health->p[3].xy.x = (sint16)(value + 14);
    health->p[0].xy.y = health->p[1].xy.y = 15;
    health->p[2].xy.y = health->p[3].xy.y = 22;
    AddPrim(ordering_table, health);
}

uint32 hud_draw_score_lines(const HUD_FONT *font, const char *const *lines, sint32 count, uint32 x, uint32 y, uint32 flags)
{
    FUNCTION_MARKER(0x80045A20, "SCUS_942.49");
    uint32 red = terrain.environment.text.red;
    uint32 green = terrain.environment.text.green;
    uint32 blue = terrain.environment.text.blue;
    if (flags & 2)
    {
        red = (sint32)(frame_render.scoreboard_scale * red) >> 12;
        green = (sint32)(frame_render.scoreboard_scale * green) >> 12;
        blue = (sint32)(frame_render.scoreboard_scale * blue) >> 12;
    }
    for (sint32 index = 0; index < count; ++index)
    {
        const char *text = lines[index];
        if (text)
            hud_draw_text(text, font, x, y, frame_render.draw->ordering, flags | 0x12, red, green, blue, 2u, 2u);
        y += font->line_height + ((uint32)font->line_height >> 1);
    }
    return y;
}

/* Draw a vertically centered list of text entries */
uint32 hud_draw_centered_lines(const HUD_FONT *font, const char *const *strings, sint32 count, uint32 center_y)
{
    FUNCTION_MARKER(0x80045B84, "SCUS_942.49");
    uint32 height = font->line_height;
    uint32 step = height + (height >> 1);
    uint32 half = count / 2;
    uint32 y;
    uint32 result;
    if (count & 1)
    {
        result = half;
        y = center_y - ((height >> 1) + half * step);
    }
    else
    {
        result = step;
        y = center_y - (half * step - (height >> 2));
    }
    if (count <= 0)
        return result;
    uint32 index = 0;
    do
    {
        const char *text = strings[index];
        if (text)
        {
            hud_draw_text(text, font, 160, y, frame_render.draw->ordering, 22, (uint32)terrain.environment.text.red, (uint32)terrain.environment.text.green, (uint32)terrain.environment.text.blue, 2, 2);
        }
        height = font->line_height;
        ++index;
        y += height + (height >> 1);
    } while ((sint32)index < count);
    return 0;
}

uint32 hud_draw_status_lines(const HUD_FONT *font, const char *const *lines, sint32 count)
{
    FUNCTION_MARKER(0x80045CD0, "SCUS_942.49");
    return hud_draw_centered_lines(font, lines, count, 120);
}

void hud_notify_match_loss(uint32 index, uint32 context)
{
    FUNCTION_MARKER(0x80046ECC, "SCUS_942.49");
    if (match_settings.in_progress && (sint32)index < (sint32)match_settings.human_players)
        hud_message(context, "YOU LOST THE MATCH");
}

uint32 hud_set_proportional_glyph(SPRT *sprite, const HUD_FONT *font, uint32 character)
{
    FUNCTION_MARKER(0x80048FF0, "SCUS_942.49");
    character &= 0xFF;
    if (character == 32)
        return -font->space_width;
    character = sdk_uppercase_ascii(character) & 0xFF;
    XASSERT(character >= 32 && character < 96);
    const HUD_GLYPH *glyph = &font->glyphs[character - 32];
    setWH(sprite, glyph->right - glyph->left + 1, glyph->bottom - glyph->top + 1);
    setUV0(sprite, glyph->left + font->left, glyph->top + font->top);
    return glyph->right - glyph->left + font->spacing;
}

uint32 hud_set_grid_glyph(SPRT *sprite, const HUD_FONT *font, uint32 character)
{
    FUNCTION_MARKER(0x800490BC, "SCUS_942.49");
    uint32 quotient, remainder;
    sint32 dividend;
    setWH(sprite, font->width, font->height);
    dividend = character - font->first;
    if ((uint32)font->columns == 0)
    {
        quotient = dividend < 0 ? 1 : 0xFFFFFFFF;
        remainder = dividend;
    }
    else
    {
        quotient = dividend / font->columns;
        remainder = dividend % font->columns;
    }
    setUV0(sprite, font->left + font->step_x * remainder, font->top + font->step_y * quotient);
    return font->width;
}

uint32 hud_text_width(const HUD_FONT *font, const char *text)
{
    FUNCTION_MARKER(0x80049130, "SCUS_942.49");
    uint32 width = 0;
    for (; *text; ++text)
    {
        if (!font->glyphs)
            width += font->width;
        else if (*text == ' ')
            width += font->space_width;
        else
        {
            uint32 character = sdk_uppercase_ascii((uint8)*text) & 0xFF;
            XASSERT(character >= 32 && character < 96);
            const HUD_GLYPH *glyph = &font->glyphs[character - 32];
            width += glyph->right - glyph->left + font->spacing;
        }
    }
    return width;
}

uint32 hud_measure_centered_text(uint32 *output_x, const HUD_FONT *font, const char *text, uint32 target_width)
{
    FUNCTION_MARKER(0x80049238, "SCUS_942.49");
    uint32 width = hud_text_width(font, text);
    sint32 centered = (sint32)(target_width - width) / 2;
    *output_x = centered;
    return width;
}

uint32 hud_draw_text(const char *text, const HUD_FONT *font, uint32 input_x, uint32 input_y, uint32 *ordering_table, uint32 flags, ...)
{
    FUNCTION_MARKER(0x80049284, "SCUS_942.49");
    uint32 x = input_x;
    uint32 y = input_y;
    FRAME_PACKETS *packets = frame_render.draw;
    uint32 rgb[3], shadow_rgb[3], shadow_x, shadow_y;
    va_list arguments;

    if (packets->text_mode_count >= 96)
        return x;
    va_start(arguments, flags);
    if ((flags & 2) != 0)
    {
        rgb[0] = va_arg(arguments, uint32);
        rgb[1] = va_arg(arguments, uint32);
        rgb[2] = va_arg(arguments, uint32);
    }
    if ((flags & 8) != 0)
        x -= hud_text_width(font, text);
    else if ((flags & 4) != 0)
    {
        sint32 width = hud_text_width(font, text);
        x -= width / 2;
    }
    if ((flags & 0x40) != 0)
        y -= font->line_height >> 1;
    if ((flags & 0x10) != 0)
    {
        shadow_x = va_arg(arguments, uint32);
        shadow_y = va_arg(arguments, uint32);
    }
    if ((flags & 0x20) != 0)
    {
        shadow_rgb[0] = va_arg(arguments, uint32);
        shadow_rgb[1] = va_arg(arguments, uint32);
        shadow_rgb[2] = va_arg(arguments, uint32);
    }
    va_end(arguments);
    for (const char *character = text;; ++character)
    {
        const uint8 *character_data = (const uint8 *)character;
        if (*character_data == 0)
            break;
        uint32 advance;
        if (packets->glyph_count >= 512)
            break;
        SPRT *sprite = &packets->glyphs[packets->glyph_count];
        if (font->glyphs)
            advance = hud_set_proportional_glyph(sprite, font, *character_data);
        else
            advance = hud_set_grid_glyph(sprite, font, *character_data);
        if ((sint32)advance < 0)
        {
            x -= advance;
            continue;
        }
        setXY0(sprite, x, y);
        sprite->p[0].attr = font->clut;
        setSemiTrans(sprite, flags & 1);
        if (flags & 2)
        {
            setRGB0(sprite, rgb[0], rgb[1], rgb[2]);
            setShadeTex(sprite, 0);
        }
        else
            setShadeTex(sprite, 1);
        AddPrim(ordering_table, sprite);
        x += advance;
        ++packets->glyph_count;
    }
    DR_TPAGE *mode = &packets->text_modes[packets->text_mode_count++];
    SetDrawMode1(mode, 0, match_settings.options.dither, font->page);
    AddPrim(ordering_table, mode);
    if ((flags & 0x10) != 0)
    {
        uint32 red = 0, green = 0, blue = 0;
        if ((flags & 0x20) != 0)
        {
            red = shadow_rgb[0];
            green = shadow_rgb[1];
            blue = shadow_rgb[2];
        }
        hud_draw_text(text, font, input_x + shadow_x, input_y + shadow_y, ordering_table, (flags | 2) & 0xFFFFFFCF, red, green, blue);
    }
    return x;
}

uint32 game_format(char *output, uint32 capacity, const char *format, ...)
{
    FUNCTION_MARKER(0x800496E0, "SCUS_942.49");
    va_list arguments;
    va_start(arguments, format);
    uint32 result = game_format_args(output, capacity, format, &arguments);
    va_end(arguments);
    return result;
}

uint32 game_format_args(char *output, uint32 capacity, const char *format, va_list *arguments)
{
    FUNCTION_MARKER(0x80049710, "SCUS_942.49");
    uint32 written = 0;
    char number[64];
    if (!capacity)
        game_fail("Missing text output buffer");
    uint32 character = (uint8)*format;
    while (character != 0)
    {
        uint32 flags, width, precision, length, value;
        const char *digits;
        const char *string = NULL;
        char *data = number + sizeof(number);
        if (character != '%')
        {
            if (written >= capacity - 1)
                game_fail("Text output overflow");
            output[written] = (char)character;
            ++written;
            goto next_character;
        }
        flags = 0;
        width = 0;
        precision = 0;
        for (;;)
        {
            character = (uint8) * ++format;
            if (character == '-')
                flags |= 1;
            else if (character == '+')
                flags |= 2;
            else if (character == ' ')
                flags = flags & 0xFFFF00FF | 0x2000;
            else if (character == '#')
                flags |= 4;
            else if (character == '0')
                flags |= 8;
            else
                break;
        }
        if (character == '*')
        {
            width = va_arg(*arguments, uint32);
            if ((sint32)width < 0)
            {
                width = 0 - width;
                flags |= 1;
            }
            character = (uint8) * ++format;
        }
        else
        {
            while (character - 48 < 10)
            {
                ++format;
                width = width * 10 - 48 + character;
                character = (uint8)*format;
            }
        }
        if (character == '.')
        {
            character = (uint8) * ++format;
            if (character == '*')
            {
                precision = va_arg(*arguments, uint32);
                character = (uint8) * ++format;
            }
            else
            {
                while (character - 48 < 10)
                {
                    ++format;
                    precision = precision * 10 - 48 + character;
                    character = (uint8)*format;
                }
            }
            if ((sint32)precision >= 0)
                flags |= 0x10;
        }
        if ((flags & 1) != 0)
            flags &= 0xFFFFFFF7;
        while (character == 'h' || character == 'l' || character == 'L')
        {
            flags |= character == 'h' ? 0x20 : character == 'l' ? 0x40 : 0x80;
            character = (uint8) * ++format;
        }
        if (character != 's' && character != 'c' && character != 'n' && ((sint32)precision > (sint32)sizeof(number) - 2 || flags & 8 && (sint32)width > (sint32)sizeof(number) - 2))
            game_fail("Numeric field exceeds conversion buffer");
        switch (character)
        {
            case 'd':
            case 'i':
                value = va_arg(*arguments, uint32);
                if ((flags & 0x20) != 0)
                    value = (sint16)value;
                if ((sint32)value < 0)
                {
                    value = 0 - value;
                    flags = flags & 0xFFFF00FF | 0x2D00;
                }
                else if ((flags & 2) != 0)
                    flags = flags & 0xFFFF00FF | 0x2B00;
                goto decimal;
            case 'u':
                value = va_arg(*arguments, uint32);
                if ((flags & 0x20) != 0)
                    value &= 0xFFFF;
                flags &= 0xFFFF00FF;
            decimal:
                if ((flags & 0x10) == 0)
                {
                    if ((flags & 8) != 0)
                        precision = width - ((flags >> 8 & 0xFF) != 0);
                    if ((sint32)precision <= 0)
                        precision = 1;
                }
                length = 0;
                while (value != 0)
                {
                    uint32 quotient = value / 10;
                    uint32 digit = value - quotient * 10;
                    --data;
                    ++length;
                    value = quotient;
                    *data = (char)(digit + 48);
                }
                while ((sint32)length < (sint32)precision)
                {
                    *--data = '0';
                    ++length;
                }
                if ((flags >> 8 & 0xFF) != 0)
                {
                    *--data = (char)(flags >> 8);
                    ++length;
                }
                break;
            case 'o':
                value = va_arg(*arguments, uint32);
                if ((flags & 0x20) != 0)
                    value &= 0xFFFF;
                if ((flags & 0x10) == 0)
                {
                    if ((flags & 8) != 0)
                        precision = width;
                    if ((sint32)precision <= 0)
                        precision = 1;
                }
                length = 0;
                while (value != 0)
                {
                    *--data = (char)((value & 7) + 48);
                    value >>= 3;
                    ++length;
                }
                if ((flags & 4) != 0 && length != 0 && (uint8)*data != 48)
                {
                    *--data = '0';
                    ++length;
                }
                while ((sint32)length < (sint32)precision)
                {
                    *--data = '0';
                    ++length;
                }
                break;
            case 'p':
                precision = 8;
                flags |= 0x50;
                digits = "0123456789ABCDEF";
                goto hexadecimal;
            case 'X':
                digits = "0123456789ABCDEF";
                goto hexadecimal;
            case 'x':
                digits = "0123456789abcdef";
            hexadecimal:
                value = va_arg(*arguments, uint32);
                if ((flags & 0x20) != 0)
                    value &= 0xFFFF;
                if ((flags & 0x10) == 0)
                {
                    if ((flags & 8) != 0)
                        precision = width - ((flags & 4) != 0 ? 2 : 0);
                    if ((sint32)precision <= 0)
                        precision = 1;
                }
                length = 0;
                while (value != 0)
                {
                    uint32 digit = value & 15;
                    --data;
                    value >>= 4;
                    digit = digits[digit];
                    ++length;
                    *data = (char)digit;
                }
                while ((sint32)length < (sint32)precision)
                {
                    *--data = '0';
                    ++length;
                }
                if ((flags & 4) != 0)
                {
                    *--data = (char)character;
                    --data;
                    length += 2;
                    *data = '0';
                }
                break;
            case 'c':
                --data;
                value = va_arg(*arguments, uint32) & 255;
                length = 1;
                *data = (char)value;
                break;
            case 's':
                string = va_arg(*arguments, const char *);
                if ((flags & 4) != 0)
                {
                    length = (uint8)*string++;
                    if ((flags & 0x10) != 0 && precision < length)
                        length = precision;
                }
                else
                {
                    length = 0;
                    while (((flags & 0x10) == 0 || length < precision) && string[length])
                    {
                        ++length;
                    }
                }
                break;
            case 'n':
                if ((flags & 0x20) != 0)
                    *va_arg(*arguments, uint16 *) = (uint16)written;
                else
                    *va_arg(*arguments, uint32 *) = written;
                goto next_character;
            default:
                if (character != '%')
                    goto complete;
                if (written >= capacity - 1)
                    game_fail("Text output overflow");
                output[written] = (char)character;
                ++written;
                goto next_character;
        }
        if ((sint32)length < (sint32)width && (flags & 1) == 0)
        {
            do
            {
                if (written >= capacity - 1)
                    game_fail("Text output overflow");
                output[written] = ' ';
                --width;
                ++written;
            } while ((sint32)length < (sint32)width);
        }
        if (length >= capacity - written)
            game_fail("Text field overflow");
        memcpy(output + written, string ? string : data, length);
        written += length;
        while ((sint32)length < (sint32)width)
        {
            if (written >= capacity - 1)
                game_fail("Text output overflow");
            output[written] = ' ';
            ++length;
            ++written;
        }
    next_character:
        character = (uint8) * ++format;
    }
complete:
    output[written] = 0;
    return written;
}
