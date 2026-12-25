#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* canonical SCUS_942.49 0x80042BCC; complete MIPS and pseudocode reviewed */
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
    height = frame_render.view_height;
    hud_draw_text(text, &number_font, 53, height - 36, ordering_table, 10, red, green, blue);
    weapon = vehicle->vehicle.input.weapon;
    ammunition = r_s16(vehicle + (weapon << 4) + 4120);
    if (ammunition)
    {
        if (ammunition > 0)
        {
            game_format(text, sizeof(text), "%d", (uint32)ammunition);
            width = frame_render.view_width;
            height = frame_render.view_height;
            hud_draw_text(text, &compact_font, width - 61, height - 35, ordering_table, 4);
        }
        if (sub_80033CFC(vehicle))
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
            weapon = vehicle->vehicle.input.weapon;
            name = weapon_names[weapon];
            game_format(text, sizeof(text), "%s", name);
        }
        PushMatrix();
        ReadGeomOffset(&saved_x, &saved_y);
        width = frame_render.view_width;
        height = frame_render.view_height;
        SetGeomOffset(width - 35, height - 39);
        sub_8001434C(frame_render.icon_angle, &rotation);
        rotation.t[0] = 0;
        rotation.t[1] = 0;
        rotation.t[2] = 0;
        scale = (MATRIX){{{230, 0, 0}, {0, 230, 0}, {0, 0, 230}}};
        CompMatrixLV(&rotation, &scale, &rotation);
        SetRotMatrix(&rotation);
        SetTransMatrix(&rotation);
        weapon = vehicle->vehicle.input.weapon;
        static const uint8 weapon_icons[16] = {1, 3, 2, 2, 6, 7, 4, 8, 9, 10, 11, 12, 13, 5, 13, 16};
        if (weapon >= sizeof(weapon_icons))
            draft_unimplemented("Invalid HUD weapon");
        index = weapon_icons[weapon];
        hud_draw_pickup(&terrain.pickup_meshes[index], ordering_table, hud);
        SetGeomOffset(saved_x, saved_y);
        PopMatrix();
    }
    else
    {
        strcpy(text, "EMPTY");
    }
    width = frame_render.view_width;
    height = frame_render.view_height;
    hud_draw_text(text, &compact_font, width - 39, height - 22, ordering_table, 4);
    AddPrim(ordering_table, &hud->panels[0]);
    AddPrim(ordering_table, &hud->modes[0]);
    product = vehicle->vehicle.command_energy;
    divisor = (sint32)vehicle->vehicle.command_capacity;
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
        divisor = (sint32)vehicle->vehicle.turbo_capacity;
        if (divisor)
            value = (sint64)(sint32)product / divisor;
        else
            value = (sint32)product < 0 ? 1 : 0xFFFFFFFF;
        game_format(text, sizeof(text), "%d", value);
        height = frame_render.view_height;
        hud_draw_text(text, &compact_font, 72, height - 22, ordering_table, 4);
    }
    AddPrim(ordering_table, &hud->panels[1]);
    AddPrim(ordering_table, &hud->modes[1]);
    product = r_u32(vehicle + 4092) * 48;
    divisor = r_s32(vehicle + 4096);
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
    value = sub_800468F4(player_index);
    game_format(text, sizeof(text), "%d", value);
    hud_draw_text(text, &compact_font, 66, 39, ordering_table, 4);
    AddPrim(ordering_table, &hud->panels[2]);
    AddPrim(ordering_table, &hud->modes[2]);
    if (!target)
        return;
    product = r_u32(target + 4092);
    divisor = r_s32(target + 4096);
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
