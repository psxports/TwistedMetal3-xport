#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

const uint8 vehicle_face_corners[6][4] = {
    {6, 5, 2, 1}, {0, 1, 2, 3}, {7, 6, 1, 0},
    {7, 4, 3, 0}, {7, 6, 5, 4}, {4, 5, 2, 3}
};
#define dword_80089CE0 DRAFT_U32(0x80089CE0u)

/* Update vehicle pose, suspension contacts, trails and surface effects */
uint32 vehicle_update_suspension(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x800210B8, "SCUS_942.49");
    vehicle->vehicle.wheel_speed = 0;
    vehicle->vehicle.travel = 0;
    for (uint32 i = 0; i < 4; ++i)
    {
        VEHICLE_WHEEL *component = &vehicle->vehicle.wheels[i];
        sint32 acceleration = (sint32)component->torque;
        sint32 inertia = (sint32)component->inertia;
        sint32 old_rotation = (sint32)component->rotation;
        uint32 change = sub_80015684(acceleration, inertia, 18);
        uint32 current_rotation = component->rotation;
        uint32 rotation = current_rotation + change;
        component->rotation = rotation;
        sint32 old_sign = (old_rotation > 0) - (old_rotation < 0);
        sint32 reversed_sign = ((sint32)rotation < 0) - ((sint32)rotation > 0);
        if (old_sign == reversed_sign)
            component->rotation = 0;
        sint32 rotation_rate = (sint32)component->rotation;
        uint32 phase_change = sub_80015684(rotation_rate, 1391, 18);
        uint32 phase = (uint16)component->phase;
        uint32 enabled = component->driven;
        component->phase = (phase + phase_change) & 0xFFF;
        if (enabled)
        {
            sint32 force = (sint32)component->force;
            uint32 increment = sub_80015684(force, 8738, 18);
            uint32 travel = component->travel + increment;
            component->travel = travel;
            uint32 total_travel = vehicle->vehicle.travel;
            vehicle->vehicle.travel = total_travel + travel;
            sint32 radius = component->radius;
            uint32 wheel_rotation = component->rotation;
            uint32 total_rotation = vehicle->vehicle.wheel_speed;
            vehicle->vehicle.wheel_speed = total_rotation + wheel_rotation * radius;
        }
    }
    uint32 contacts = 0;
    for (uint32 i = 0; i < 8; ++i)
    {
        uint32 particle = vehicle + 1592 + 112 * i;
        sub_80020FDC(particle);
        sub_8001F668(particle);
        if (r_s16(particle + 92))
        {
            uint32 kind = i < 4 ? 1 : 2;
            w_u16(particle + 92, kind);
            if (kind & 2)
                ++contacts;
        }
    }
    uint32 cooldown = r_u8(vehicle + 3311);
    if (cooldown)
        w_u8(vehicle + 3311, cooldown - 1);
    uint32 old_contacts = r_u8(vehicle + 3310);
    VECTOR motion = {0};
    uint32 motion_address = draft_local_address(&motion, sizeof(motion));
    if ((sint32)contacts < (sint32)old_contacts)
        w_u8(vehicle + 3310, contacts);
    else if ((sint32)old_contacts < (sint32)contacts)
    {
        cooldown = r_u8(vehicle + 3311);
        w_u8(vehicle + 3310, contacts);
        if (!cooldown)
        {
            w_u8(vehicle + 3311, 30);
            uint32 x = r_u32(vehicle + 1556);
            uint32 old_x = r_u32(vehicle + 1568);
            uint32 y = r_u32(vehicle + 1560);
            uint32 old_y = r_u32(vehicle + 1572);
            uint32 z = r_u32(vehicle + 1564);
            uint32 old_z = r_u32(vehicle + 1576);
            motion.vx = x - old_x;
            motion.vy = y - old_y;
            motion.vz = z - old_z;
            uint32 squared = sub_80013E98(&motion);
            sint32 landing_speed = sub_8005B124(squared);
            match_random();
            uint32 volume = (uint32)landing_speed << 3;
            object_create(22, &(const SOUND_SPAWN){.sample = 23, .flags = 25, .owner = vehicle, .volume = volume});
            if (vehicle->vehicle.role == 1)
            {
                uint32 sound = landing_speed < 43 ? 11 : landing_speed < 85 ? 12 : landing_speed < 128 ? 13 : 14;
                uint32 player = vehicle->vehicle.player;
                pad_player_feedback(player, sound);
            }
        }
    }
    sint32 x1 = r_s16(vehicle + 2388);
    sint32 x2 = r_s16(vehicle + 2276);
    sint32 x3 = r_s16(vehicle + 2164);
    uint32 previous_x = r_u32(vehicle + 1556);
    uint32 previous_y = r_u32(vehicle + 1560);
    sint32 x4 = r_s16(vehicle + 2052);
    uint32 previous_z = r_u32(vehicle + 1564);
    w_u32(vehicle + 1568, previous_x);
    w_u32(vehicle + 1572, previous_y);
    w_u32(vehicle + 1576, previous_z);
    sint32 y1 = r_s16(vehicle + 2390);
    sint32 y2 = r_s16(vehicle + 2278);
    sint32 y3 = r_s16(vehicle + 2166);
    sint32 y4 = r_s16(vehicle + 2054);
    sint32 z1 = r_s16(vehicle + 2392);
    sint32 z2 = r_s16(vehicle + 2280);
    sint32 z3 = r_s16(vehicle + 2168);
    sint32 z4 = r_s16(vehicle + 2056);
    w_u32(vehicle + 1556, (x1 + x2 + x3 + x4) / 4);
    w_u32(vehicle + 1560, (y1 + y2 + y3 + y4) / 4);
    w_u32(vehicle + 1564, (z1 + z2 + z3 + z4) / 4);

    SVECTOR forward = {0}, right = {0}, up = {0}, offset = {0};
    uint32 offset_address = draft_local_address(&offset, sizeof(offset));
    x1 = r_s16(vehicle + 2388);
    x2 = r_s16(vehicle + 2276);
    uint32 center_x = r_u32(vehicle + 1556);
    y2 = r_s16(vehicle + 2278);
    uint32 center_y = r_u32(vehicle + 1560);
    z1 = r_s16(vehicle + 2392);
    z2 = r_s16(vehicle + 2280);
    uint32 center_z = r_u32(vehicle + 1564);
    y1 = r_s16(vehicle + 2390);
    forward.vx = x1 + x2 - 2 * center_x;
    forward.vz = z1 + z2 - 2 * center_z;
    forward.vy = y1 + y2 - 2 * center_y;
    VectorNormalSS(&forward, &forward);
    x1 = r_s16(vehicle + 2276);
    center_x = r_u32(vehicle + 1556);
    y2 = r_s16(vehicle + 2166);
    center_y = r_u32(vehicle + 1560);
    z1 = r_s16(vehicle + 2280);
    z2 = r_s16(vehicle + 2168);
    center_z = r_u32(vehicle + 1564);
    w_u16(vehicle + 1540, forward.vx);
    w_u16(vehicle + 1546, forward.vy);
    w_u16(vehicle + 1552, forward.vz);
    x2 = r_s16(vehicle + 2164);
    y1 = r_s16(vehicle + 2278);
    right.vx = x1 + x2 - 2 * center_x;
    right.vz = z1 + z2 - 2 * center_z;
    right.vy = y1 + y2 - 2 * center_y;
    VectorNormalSS(&right, &right);
    sub_80013EC8(&forward.vx, &right.vx, &up.vx);
    VectorNormalSS(&up, &up);
    w_u16(vehicle + 1538, up.vx);
    w_u16(vehicle + 1544, up.vy);
    w_u16(vehicle + 1550, up.vz);
    sub_80013EC8(&up.vx, &forward.vx, &right.vx);
    sint32 ride_height = vehicle->vehicle.suspension.extent[1];
    w_u16(vehicle + 1536, right.vx);
    w_u16(vehicle + 1542, right.vy);
    w_u16(vehicle + 1548, right.vz);
    gte_add_scaled_vector(vehicle + 1556, ride_height, &up.vx, (const uint32 *)psx_addr(vehicle + 1556, 12));
    sint32 up_y = r_s16(vehicle + 1544);
    sint32 box_height = vehicle->vehicle.bounds.extent[1];
    ride_height = vehicle->vehicle.suspension.extent[1];
    offset.vy = ((up_y - 4096) * ((box_height - ride_height) / 2) + 2048) >> 12;
    VECTOR transformed = {0};
    uint32 transformed_address = draft_local_address(&transformed, sizeof(transformed));
    sub_8005BB34(vehicle + 1536, offset_address, transformed_address);
    uint32 position_x = r_u32(vehicle + 1556);
    uint32 position_y = r_u32(vehicle + 1560);
    uint32 position_z = r_u32(vehicle + 1564);
    w_u32(vehicle + 1556, position_x - transformed.vx);
    w_u32(vehicle + 1564, position_z - transformed.vz);
    w_u32(vehicle + 1560, position_y - transformed.vy);
    box_height = vehicle->vehicle.bounds.extent[1];
    gte_add_scaled_vector(vehicle + 1580, -box_height / 2, &up.vx, (const uint32 *)psx_addr(vehicle + 1556, 12));

    SVECTOR point = {0}, displacement = {0}, tangent = {0};
    VECTOR world_point = {0};
    sint32 transform_flags;
    SVECTOR effect_points[3] = {0};
    VECTOR effect_world[3] = {0};
    uint32 effect_flags[3] = {0};
    uint32 best_contact_particle = 0;
    uint32 sharp_compressions = 0;
    for (uint32 wheel = 0; wheel < 4; ++wheel)
    {
        VEHICLE_WHEEL *component = &vehicle->vehicle.wheels[wheel];
        uint32 edge = vehicle + 2492 + 24 * wheel;
        uint32 first = r_u32(edge);
        uint32 second = r_u32(edge + 4);
        uint32 first_x = r_u32(first + 20);
        uint32 second_x = r_u32(second + 20);
        uint32 second_y = r_u32(second + 24);
        uint32 second_z = r_u32(second + 28);
        uint32 first_y = r_u32(first + 24);
        uint32 first_z = r_u32(first + 28);
        transformed.vx = second_x - first_x;
        transformed.vy = second_y - first_y;
        transformed.vz = second_z - first_z;
        uint32 projection = sub_80013A90((const uint32 *)&transformed.vx, (const uint16 *)&up.vx);
        uint32 rest_length = r_u32(edge + 8);
        sint32 compression = (sint32)(projection - rest_length + 2048) >> 12;
        sint32 old_compression = component->compression;
        if (old_compression - compression >= 24)
            ++sharp_compressions;
        sint32 limited = compression < -12 ? -12 : compression > 12 ? 12 : compression;
        const VEHICLE_GROUP *model = component->group;
        component->compression = limited;
        if (!model)
            continue;
        uint32 contact = (vehicle + 1592 + 112 * wheel);
        uint32 skidding = 0;
        if (r_s32(contact + 96) > 0x400000 && (r_u16(contact + 92) & 1))
        {
            uint32 surface_index = r_u8(contact + 95);
            if ((uint32)surface_index >= terrain.material_count)
                draft_unimplemented("Invalid surface material");
            skidding = terrain.materials[surface_index].leaves_trail;
        }
        if (skidding)
        {
            sub_8005BD24(vehicle + 1536);
            sub_8005BDB4(vehicle + 1536);
            x1 = model->center[0];
            y1 = model->center[1];
            sint32 suspension = component->radius;
            sint32 travel = component->compression;
            z1 = model->center[2];
            point.vx = x1;
            point.vy = y1 + suspension + travel;
            point.vz = z1;
            RotTrans(&point, &world_point, &transform_flags);
            world_point.vx = (sint32)xport_gte_read_data(25);
            world_point.vy = (sint32)xport_gte_read_data(26);
            world_point.vz = (sint32)xport_gte_read_data(27);
            contact = (vehicle + 1592 + 112 * wheel);
            x1 = r_s16(contact + 12);
            x2 = r_s16(contact + 4);
            y1 = r_s16(contact + 14);
            z1 = r_s16(contact + 16);
            y2 = r_s16(contact + 6);
            z2 = r_s16(contact + 8);
            displacement.vx = x1 - x2;
            displacement.vy = y1 - y2;
            displacement.vz = z1 - z2;
            contact = (vehicle + 1592 + 112 * wheel);
            sub_80013EC8(&displacement.vx, (const sint16 *)psx_addr(contact + 84, 6), &tangent.vx);
            VectorNormalSS(&tangent, &tangent);
            GAME_OBJECT *trail = component->trail;
            uint32 create_trail = !trail;
            if (trail)
            {
                x1 = trail->skid.vertices[0].vx;
                z1 = trail->skid.vertices[0].vz;
                sint32 distance = sub_80015724((uint32)world_point.vx - x1, (uint32)world_point.vz - z1);
                create_trail = distance >= 257;
            }
            if (create_trail)
            {
                GAME_OBJECT *old_trail = trail;
                contact = (vehicle + 1592 + 112 * wheel);
                uint32 width = component->width;
                uint32 surface_index = r_u8(contact + 95);
                GAME_OBJECT *next = object_create(21, &(const SKID_SPAWN){&world_point, &tangent, width, surface_index});
                component->trail = next;
                if (trail)
                {
                    if (next)
                    {
                        old_trail->skid.vertices[2] = next->skid.vertices[0];
                        old_trail->skid.vertices[3] = next->skid.vertices[1];
                        old_trail->skid.shade[1] = next->skid.shade[0];
                    }
                    vehicle_queue_skid(vehicle, old_trail);
                }
            }
            trail = component->trail;
            uint32 width = component->width;
            if (trail)
                skid_set_end(trail, &world_point, &tangent, width);
            if (!best_contact_particle)
                best_contact_particle = contact;
            else
            {
                contact = (vehicle + 1592 + 112 * wheel);
                uint32 best_contact = best_contact_particle;
                sint32 speed = r_s32(contact + 96);
                sint32 best_speed = r_s32(best_contact + 96);
                if (best_speed < speed)
                    best_contact_particle = contact;
            }
        }
        else
        {
            GAME_OBJECT *trail = component->trail;
            if (trail)
            {
                vehicle_queue_skid(vehicle, trail);
                component->trail = NULL;
            }
        }
        contact = (vehicle + 1592 + 112 * wheel);
        sub_80014C04((uint32 *)&motion.vx, (const uint32 *)psx_addr(contact + 32, 12), 1, 12);
        sint32 speed = sub_80013D64((const uint32 *)&motion.vx);
        for (uint32 effect = 0; effect < 3; ++effect)
        {
            if (speed < (effect == 1 ? 626 : 1537))
                continue;
            contact = (vehicle + 1592 + 112 * wheel);
            if (!(r_u16(contact + 92) & 1))
                continue;
            uint32 surface_index = r_u8(contact + 95);
            if ((uint32)surface_index >= terrain.material_count)
                draft_unimplemented("Invalid surface material");
            const WORLD_MATERIAL *surface = &terrain.materials[surface_index];
            if (!(effect == 0 ? surface->expanding.enabled : effect == 1 ? surface->spray.enabled : surface->falling.enabled))
                continue;
            uint32 timer = component->effect_timer[effect];
            component->effect_timer[effect] = timer + 255;
            if (timer)
                continue;
            if (!effect)
            {
                contact = (vehicle + 1592 + 112 * wheel);
                surface_index = r_u8(contact + 95);
                if (terrain.materials[surface_index].kind == 3)
                    sub_80018C38(vehicle);
            }
            sub_8005BD24(vehicle + 1536);
            sub_8005BDB4(vehicle + 1536);
            x1 = model->center[0];
            y1 = model->center[1];
            sint32 suspension = component->radius;
            sint32 travel = component->compression;
            z1 = model->center[2];
            effect_points[effect].vx = x1;
            effect_points[effect].vy = y1 + suspension + travel;
            effect_points[effect].vz = z1;
            uint32 input_address = draft_local_address(&effect_points[effect], sizeof(effect_points[effect]));
            uint32 output_address = draft_local_address(&effect_world[effect], sizeof(effect_world[effect]));
            uint32 flag_address = draft_local_address(&effect_flags[effect], sizeof(effect_flags[effect]));
            sub_8005C3C4(input_address, output_address, flag_address);
            contact = (vehicle + 1592 + 112 * wheel);
            surface_index = r_u8(contact + 95);
            uint32 payload = effect ? motion_address : (uint32)speed;
            object_create(26 + effect, (const uint32[]){output_address, payload, surface_index});
            component->effect_timer[effect] = 5;
        }
    }
    if (sharp_compressions >= 2 && r_s16(vehicle + 1544) > 0 && !sound_find(vehicle, 24))
    {
        object_create(22, &(const SOUND_SPAWN){.sample = 24, .flags = 17, .owner = vehicle});
        if (vehicle->vehicle.role == 1)
        {
            uint32 player = vehicle->vehicle.player;
            pad_player_feedback(player, 21);
        }
    }
    if (best_contact_particle)
    {
        uint32 contact = best_contact_particle;
        uint32 surface_index = r_u8(contact + 95);
        if ((uint32)surface_index >= terrain.material_count)
            draft_unimplemented("Invalid surface material");
        sint32 variants = terrain.materials[surface_index].travel_sound_count;
        if (variants > 0)
        {
            uint32 speed = r_u32(contact + 96);
            sint32 excess = speed - 0x400000;
            uint32 frequency = sub_80015684(excess, 34, 18) + 1962;
            contact = best_contact_particle;
            GAME_OBJECT *sound = vehicle->vehicle.travel_sound;
            surface_index = r_u8(contact + 95);
            if ((uint32)surface_index >= terrain.material_count)
                draft_unimplemented("Invalid surface material");
            sint32 first_sound = terrain.materials[surface_index].first_travel_sound;
            if (sound)
            {
                sint32 current = (sint32)sound->sound.sample;
                if (current < first_sound || first_sound + variants - 1 < current)
                {
                    object_request_removal(sound);
                    vehicle->vehicle.travel_sound = NULL;
                }
                else
                    sound_set_pitch(sound, frequency);
                sound = vehicle->vehicle.travel_sound;
            }
            if (!sound)
            {
                sint32 random = match_random();
                uint32 sound_id = first_sound + random % variants;
                GAME_OBJECT *created = object_create(22, &(const SOUND_SPAWN){.sample = sound_id, .flags = 5, .owner = vehicle, .pitch = frequency});
                sint32 player_kind = vehicle->vehicle.role;
                vehicle->vehicle.travel_sound = created;
                if (player_kind == 1)
                {
                    uint32 player = vehicle->vehicle.player;
                    pad_player_feedback(player, 18);
                }
            }
        }
        else
        {
            GAME_OBJECT *sound = vehicle->vehicle.travel_sound;
            if (sound)
            {
                object_request_removal(sound);
                vehicle->vehicle.travel_sound = NULL;
            }
        }
    }
    else
    {
        GAME_OBJECT *sound = vehicle->vehicle.travel_sound;
        if (sound)
        {
            sint32 volume = (sint16)sound->sound.volume;
            if (volume >= 33)
                sound_set_volume(sound, volume - 32);
            else
            {
                object_request_removal(sound);
                vehicle->vehicle.travel_sound = NULL;
            }
        }
    }
    uint32 total_travel = vehicle->vehicle.travel;
    sint32 travel_scale = (sint32)vehicle->vehicle.travel_scale;
    uint32 absolute_travel = (sint32)total_travel < 0 ? 0 - total_travel : total_travel;
    uint32 scaled_travel = sub_80015684(absolute_travel, travel_scale, 18);
    uint32 total_rotation = vehicle->vehicle.wheel_speed;
    uint32 rotation_scale = vehicle->vehicle.rotation_scale;
    uint32 absolute_rotation = (sint32)total_rotation < 0 ? 0 - total_rotation : total_rotation;
    uint32 product = absolute_rotation * rotation_scale;
    vehicle->vehicle.travel = scaled_travel;
    sint32 result = (sint32)product >> 19;
    vehicle->vehicle.wheel_speed = result;
    return result;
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
        assets.preview_color = (MATRIX){{{0xB05, 0, 0x75}, {0x1C0, 0x1000, 0x2B3}, {0, 0, 0xE7F}}};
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
        {.x = 16, .y = 16}, {.x = 304, .y = 16}, {.x = 304, .y = 224}, {.x = 16, .y = 224}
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
        line->p[1].xy = corners[(index + 1) & 3];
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

/* Vehicle masses, bounding shapes and physical constraints */
uint32 vehicle_init_chassis(GAME_OBJECT *vehicle, uint32 preserve)
{
    FUNCTION_MARKER(0x8001EC44, "SCUS_942.49");
    VEHICLE_WHEEL *wheels = vehicle->vehicle.wheels;
    const VEHICLE_MODEL *model = vehicle->vehicle.models[0];
    vehicle_measure_wheel(model, 0, &wheels[0]);
    vehicle_measure_wheel(model, 3, &wheels[2]);
    vehicle_measure_wheel(model, 1, &wheels[1]);
    vehicle_measure_wheel(model, 2, &wheels[3]);
    if (!wheels[0].radius)
        wheels[0].radius = (uint16)wheels[1].radius;
    if (!wheels[1].radius)
        wheels[1].radius = (uint16)wheels[0].radius;
    if (!wheels[3].radius)
        wheels[3].radius = (uint16)wheels[2].radius;
    if (!wheels[2].radius)
        wheels[2].radius = (uint16)wheels[3].radius;
    if (!wheels[0].radius)
    {
        sint32 radius = wheels[3].radius;
        uint16 first = (uint16)wheels[3].radius;
        uint16 second;
        if (radius)
            second = (uint16)wheels[3].radius;
        else
            first = second = (uint16)wheels[2].radius;
        wheels[0].radius = first;
        wheels[1].radius = second;
    }
    if (!wheels[3].radius)
    {
        sint32 radius = wheels[0].radius;
        uint16 first = (uint16)wheels[0].radius;
        uint16 second;
        if (radius)
            second = (uint16)wheels[0].radius;
        else
            first = second = (uint16)wheels[1].radius;
        wheels[3].radius = first;
        wheels[2].radius = second;
    }
    if (!wheels[0].radius)
    {
        wheels[0].radius = 22;
        wheels[2].radius = 22;
        wheels[1].radius = 22;
        wheels[3].radius = 22;
    }
    for (uint32 component = 0; component < 4; ++component)
    {
        static const uint8 wheel_tags[4] = {0, 1, 3, 2};
        wheels[component].group = vehicle_find_group(model, wheel_tags[component]);
        if (!preserve)
        {
            for (uint32 effect = 0; effect < 3; ++effect)
            {
                wheels[component].effect_timer[effect] = (uint8)(component + 5);
            }
        }
    }
    for (uint32 axis = 0; axis < 6; ++axis)
    {
        sint32 extent = vehicle->vehicle.profile->extent[axis];
        sint32 square = sub_80015684(extent, extent, 12);
        sint32 coefficient = vehicle->vehicle.profile->mass;
        uint32 inertia = sub_80015684(coefficient, square, 12);
        vehicle->vehicle.gear_damping[axis] = inertia;
        for (uint32 component = 0; component < 4; ++component)
        {
            sint32 span = extent;
            uint32 span_square = sub_80015684(span, span, 12);
            sint32 radius = wheels[component].radius;
            uint32 mass = r_u32(vehicle + 1592 + 112 * component);
            uint32 product = mass * radius;
            product *= radius;
            sint32 half_product = (sint32)product / 2;
            sint32 denominator = span_square + half_product;
            sint32 reciprocal = denominator ? 0x40000000 / denominator : -1;
            uint32 scaled = sub_80015684(reciprocal, 8738, 18);
            wheels[component].gear_inertia[axis] = scaled;
        }
    }
    VEHICLE_BOX *bounds = &vehicle->vehicle.bounds;
    VEHICLE_BOX *suspension = &vehicle->vehicle.suspension;
    const VEHICLE_PROFILE *profile = vehicle->vehicle.profile;
    vehicle_measure_bounds(vehicle->vehicle.models[0], bounds);
    vehicle_build_box(bounds);
    suspension->minimum[1] = (sint16)((bounds->minimum[1] * profile->scale_y + 2048) >> 12);
    suspension->maximum[1] = bounds->maximum[1];
    suspension->minimum[0] = (sint16)((bounds->minimum[0] * (profile->scale_x + 4096) / 2 + 2048) >> 12);
    suspension->maximum[0] = (sint16)((bounds->maximum[0] * (profile->scale_x + 4096) / 2 + 2048) >> 12);
    suspension->minimum[2] = (sint16)((bounds->minimum[2] * (profile->scale_z + 4096) / 2 + 2048) >> 12);
    suspension->maximum[2] = (sint16)((bounds->maximum[2] * (profile->scale_z + 4096) / 2 + 2048) >> 12);
    vehicle_build_box(suspension);

    VECTOR squared_extent = {0};
    sint32 x = bounds->extent[0];
    sint32 y = bounds->extent[1];
    sint32 z = bounds->extent[2];
    squared_extent.vx = x;
    squared_extent.vy = y;
    squared_extent.vz = z;
    Square0(&squared_extent, &squared_extent);
    uint32 square_sum = (uint32)squared_extent.vx + squared_extent.vy + squared_extent.vz;
    sint32 quarter_sum = (sint32)square_sum / 4;
    uint32 bounding_radius = sub_8005B124(quarter_sum);
    vehicle->radius = bounding_radius;
    uint32 total_mass = 0;
    uint32 weighted[3] = {0};
    for (uint32 point = 0; point < 8; ++point)
    {
        uint32 mass = r_u32(vehicle + 1592 + 112 * point);
        x = bounds->corners[point].vx;
        y = bounds->corners[point].vy;
        z = bounds->corners[point].vz;
        total_mass += mass;
        weighted[0] += mass * x;
        weighted[1] += mass * y;
        weighted[2] += mass * z;
    }
    sint32 center[3];
    sint32 divisor = total_mass;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint32 numerator = weighted[axis];
        if (!divisor)
            center[axis] = numerator < 0 ? 1 : -1;
        else if (numerator == (-2147483647 - 1) && divisor == -1)
            center[axis] = numerator;
        else
            center[axis] = numerator / divisor;
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        vehicle->vehicle.center[axis] = (sint16)center[axis];
    }
    for (uint32 face = 0; face < 6; ++face)
    {
        total_mass = 0;
        weighted[0] = weighted[1] = weighted[2] = 0;
        const uint8 *table = vehicle_face_corners[face];
        for (uint32 corner = 0; corner < 4; ++corner)
        {
            uint32 point = table[corner];
            uint32 mass = r_u32(vehicle + 1592 + 112 * point);
            x = bounds->corners[point].vx;
            y = bounds->corners[point].vy;
            z = bounds->corners[point].vz;
            total_mass += mass;
            weighted[0] += mass * x;
            weighted[1] += mass * y;
            weighted[2] += mass * z;
        }
        divisor = total_mass;
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            sint32 numerator = weighted[axis];
            if (!divisor)
                center[axis] = numerator < 0 ? 1 : -1;
            else if (numerator == (-2147483647 - 1) && divisor == -1)
                center[axis] = numerator;
            else
                center[axis] = numerator / divisor;
        }
        sint16 *destination = vehicle->vehicle.face_center[face];
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            destination[axis] = (sint16)center[axis];
        }
        uint32 axis = face % 3;
        const SVECTOR *corner = &bounds->corners[table[0]];
        destination[axis] = axis == 0 ? corner->vx : axis == 1 ? corner->vy : corner->vz;
    }
    SVECTOR direction = {0};
    x = r_s16(vehicle + 1538);
    y = r_s16(vehicle + 1544);
    z = r_s16(vehicle + 1550);
    direction.vx = x;
    direction.vy = y;
    direction.vz = z;
    sint32 height = vehicle->vehicle.bounds.extent[1];
    sint32 offset = -height / 2;
    gte_add_scaled_vector(vehicle + 1580, offset, &direction.vx, (const uint32 *)psx_addr(vehicle + 1556, 12));
    if (!preserve)
        vehicle_transform_particles(vehicle);
    for (uint32 point = 0; point < 8; ++point)
    {
        uint32 block = vehicle + 112 * point;
        if (!preserve)
        {
            x = r_s16(block + 1604);
            y = r_s16(block + 1606);
            z = r_s16(block + 1608);
            w_u16(block + 1596, x);
            w_u16(block + 1598, y);
            w_u16(block + 1600, z);
        }
        sint32 mass = r_s32(block + 1592);
        sint32 reciprocal = mass ? 0x40000000 / mass : -1;
        uint32 current_mass = r_u32(block + 1592);
        uint32 damping = r_u32(0x80089CE0);
        w_u32(block + 1692, current_mass * damping);
        w_u32(block + 1696, reciprocal);
        sint32 scaled_mass = sub_80015684(reciprocal, 8738, 18);
        sint32 inverse = scaled_mass ? 0x40000000 / scaled_mass : -1;
        w_u32(block + 1696, scaled_mass);
        w_u32(block + 1700, inverse);
    }
    VECTOR delta = {0};
    for (uint32 edge = 0; edge < 28; ++edge)
    {
        static const uint8 links[28][2] = {
            {7, 0}, {6, 1}, {5, 2}, {4, 3}, {1, 0}, {2, 1}, {2, 3}, {3, 0},
            {6, 7}, {5, 6}, {5, 4}, {4, 7}, {5, 0}, {4, 1}, {2, 7}, {3, 6},
            {5, 7}, {4, 6}, {2, 0}, {3, 1}, {6, 0}, {1, 7}, {5, 3}, {2, 4},
            {4, 0}, {3, 7}, {5, 1}, {2, 6}
        };
        uint32 block = vehicle + 24 * edge;
        uint32 first = links[edge][0], second = links[edge][1];
        w_u32(block + 2492, vehicle + 1592 + 112 * first);
        w_u32(block + 2496, vehicle + 1592 + 112 * second);
        const SVECTOR *begin = &suspension->corners[first];
        const SVECTOR *end = &suspension->corners[second];
        delta.vx = (end->vx - begin->vx) * 4096;
        delta.vy = (end->vy - begin->vy) * 4096;
        delta.vz = (end->vz - begin->vz) * 4096;
        uint32 length = sub_800146A4((const uint32 *)&delta.vx, (uint16 *)psx_addr(block + 2508, 6));
        w_u32(block + 2500, length);
        w_u8(block + 2504, edge < 4);
    }
    w_u32(vehicle + 3164, vehicle + 3164);
    for (uint32 joint = 0; joint < 4; ++joint)
    {
        uint32 block = vehicle + 16 * joint;
        static const uint8 joint_edges[4][2] = {{24, 25}, {26, 27}, {20, 21}, {22, 23}};
        uint32 first_index = joint_edges[joint][0];
        w_u32(block + 3176, vehicle + 2508 + 24 * first_index);
        uint32 second_index = joint_edges[joint][1];
        uint32 first = r_u32(block + 3176);
        uint32 second = vehicle + 2508 + 24 * second_index;
        w_u32(block + 3180, second);
        sint32 first_x = r_s16(first);
        sint32 second_x = r_s16(second);
        sint32 first_y = r_s16(first + 2);
        sint32 second_y = r_s16(second + 2);
        sint32 first_z = r_s16(first + 4);
        sint32 second_z = r_s16(second + 4);
        uint32 dot_sum = (uint32)(first_x * second_x) + first_y * second_y;
        dot_sum += first_z * second_z;
        sint32 dot = (sint32)(dot_sum + 2048) >> 12;
        uint32 left_half = ((4096 - (uint32)dot) << 11) + 2048;
        uint32 first_root = sub_80013BA0((sint32)left_half >> 12);
        uint32 right_half = (((uint32)dot + 4096) << 11) + 2048;
        w_u32(block + 3168, (0 - first_root) << 12);
        uint32 second_root = sub_80013BA0((sint32)right_half >> 12);
        uint32 half = ((second_root + 4096) << 11) + 2048;
        w_u32(block + 3172, second_root);
        uint32 third_root = sub_80013BA0((sint32)half >> 12);
        half = ((third_root + 4096) << 11) + 2048;
        w_u32(block + 3172, third_root);
        uint32 fourth_root = sub_80013BA0((sint32)half >> 12);
        w_u32(block + 3172, fourth_root << 12);
    }
    uint32 result = vehicle + 3232;
    w_u32(result, result);
    return result;
}

/* Resolve the driven component's two contact-plane friction axes */
uint32 vehicle_apply_wheel_friction(GAME_OBJECT *vehicle, VEHICLE_WHEEL *component, uint32 particle, uint32 normal_impulse, uint32 normal, sint32 surface)
{
    FUNCTION_MARKER(0x800206A8, "SCUS_942.49");
    uint32 mode = vehicle->vehicle.input.gear;
    uint32 drive_impulse = 0;
    if (component->driven)
    {
        if (mode != 1)
        {
            component->inertia = component->gear_inertia[mode];
            sint32 driving_force = (sint32)vehicle->vehicle.traction;
            sint32 scale = vehicle->vehicle.profile->extent[mode];
            uint32 driving = sub_80015684(driving_force, scale, 12);
            sint32 damping = (sint32)vehicle->vehicle.gear_damping[mode];
            sint32 rotation = (sint32)component->rotation;
            uint32 loss = sub_80015684(damping, rotation, 12);
            drive_impulse = driving - loss;
            rotation = (sint32)component->rotation;
            scale = vehicle->vehicle.profile->extent[mode];
            uint32 expected = sub_80015684(rotation, scale, 12);
            uint32 actual = component->travel;
            component->force = 12 * (expected - actual);
        }
        else
        {
            component->inertia = component->gear_inertia[1];
            sint32 rotation = (sint32)component->travel;
            sint32 mass = vehicle->vehicle.profile->mass;
            uint32 loss = sub_80015684(mass, rotation, 12);
            uint32 driving = vehicle->vehicle.traction;
            component->force = driving - loss;
        }
    }
    else
        component->inertia = component->gear_inertia[1];

    SVECTOR axis = {0};
    SVECTOR side = {0};
    SVECTOR direction = {0};
    SVECTOR velocity_direction = {0};
    VECTOR velocity = {0};
    VECTOR trial = {0};
    VECTOR force = {0};
    uint32 table_offset = (uint32)surface << 2;
    uint32 static_coefficient;
    uint32 sliding_coefficient;
    sint32 x, y, z;
    if (component->steered)
    {
        static_coefficient = r_u32(0x8008A370 + table_offset);
        sliding_coefficient = r_u32(0x8008A398 + table_offset);
        x = component->direction[0];
        y = component->direction[1];
        z = component->direction[2];
    }
    else
    {
        static_coefficient = r_u32(0x8008A2D0 + table_offset);
        sliding_coefficient = r_u32(0x8008A320 + table_offset);
        x = r_s16(vehicle + 1540);
        y = r_s16(vehicle + 1546);
        z = r_s16(vehicle + 1552);
    }
    axis.vx = x;
    axis.vy = y;
    axis.vz = z;
    sint32 material = vehicle->vehicle.profile->material;
    sliding_coefficient += material;
    static_coefficient += material;
    uint32 sliding_limit = sliding_coefficient * normal_impulse;
    uint32 static_limit = static_coefficient * normal_impulse;
    sub_8001560C((const uint16 *)&axis.vx, (const uint16 *)psx_addr(normal, 6), (uint16 *)&axis.vx);
    VectorNormalSS(&axis, &axis);
    sub_80013EC8(&axis.vx, (const sint16 *)psx_addr(normal, 6), &side.vx);
    sint32 radius = component->radius;
    uint32 rotation = component->rotation;
    sint32 wheel_speed = rotation * radius;
    sub_800155A4((const uint32 *)psx_addr(particle + 32, 12), (const uint16 *)psx_addr(normal, 6), (uint32 *)&velocity.vx);
    sub_800148DC((uint32 *)&velocity.vx, (const uint16 *)&axis.vx, wheel_speed, 12);
    uint32 speed = sub_800146A4((const uint32 *)&velocity.vx, (uint16 *)&velocity_direction.vx);
    w_u32(particle + 96, speed);
    sub_800155A4((const uint32 *)psx_addr(particle + 44, 12), (const uint16 *)psx_addr(normal, 6), (uint32 *)&force.vx);
    sint32 angular_velocity = (sint32)component->rotation;
    uint32 resistance;
    if (angular_velocity)
    {
        uint32 sign = angular_velocity > 0 ? 1 : -1;
        uint32 capacity = component->brake;
        resistance = sign * capacity;
    }
    else
    {
        sint32 friction_scale;
        if (r_s32(particle + 96) > 0)
        {
            sub_800146A4((const uint32 *)&velocity.vx, (uint16 *)&direction.vx);
            friction_scale = 0 - sliding_limit;
        }
        else
        {
            uint32 magnitude = sub_800146A4((const uint32 *)&force.vx, (uint16 *)&direction.vx);
            if ((sint32)static_limit < (sint32)magnitude)
                friction_scale = 0 - sliding_limit;
            else
                friction_scale = 0 - magnitude;
        }
        sub_80014B6C((uint32 *)&trial.vx, (const uint16 *)&direction.vx, friction_scale, 12);
        uint32 projection = sub_80013A90((const uint32 *)&trial.vx, (const uint16 *)&axis.vx);
        sint32 capacity = (sint32)component->brake;
        uint32 demand = drive_impulse + projection;
        uint32 magnitude = (sint32)demand < 0 ? 0 - demand : demand;
        if (capacity >= (sint32)magnitude)
        {
            component->torque = 0;
            return sub_800203D8(particle, normal, normal_impulse, static_coefficient, sliding_coefficient);
        }
        uint32 sign = ((sint32)demand > 0) - (demand >> 31);
        resistance = sign * capacity;
    }
    drive_impulse -= resistance;
    if (r_s32(particle + 96) <= 0)
        sliding_limit = static_limit;
    sint32 initial_scale = 0 - sliding_limit;
    sub_80014B6C((uint32 *)&trial.vx, (const uint16 *)&velocity_direction.vx, initial_scale, 12);
    uint32 trial_axis = sub_80013A90((const uint32 *)&trial.vx, (const uint16 *)&axis.vx);
    uint32 force_axis = sub_80013A90((const uint32 *)&force.vx, (const uint16 *)&axis.vx);
    uint32 velocity_axis = sub_80013A90((const uint32 *)&velocity.vx, (const uint16 *)&axis.vx);
    sint32 inverse_mass = r_s32(particle + 104);
    radius = component->radius;
    uint32 axis_fraction = sub_8002062C(trial_axis, velocity_axis, drive_impulse, force_axis, inverse_mass, radius);
    uint32 trial_side = sub_80013A90((const uint32 *)&trial.vx, (const uint16 *)&side.vx);
    uint32 force_side = sub_80013A90((const uint32 *)&force.vx, (const uint16 *)&side.vx);
    uint32 velocity_side = sub_80013A90((const uint32 *)&velocity.vx, (const uint16 *)&side.vx);
    inverse_mass = r_s32(particle + 104);
    uint32 side_fraction = sub_80020608(trial_side, velocity_side, force_side, inverse_mass);
    uint32 extra_axis = 0;
    uint32 extra_side = 0;
    uint32 reversed_axis = 0;
    uint32 reversed_side = 0;
    if ((sint32)side_fraction < (sint32)axis_fraction)
    {
        inverse_mass = r_s32(particle + 104);
        sint32 fraction = side_fraction;
        sint32 coupling = sub_80015684(inverse_mass, fraction, 18);
        radius = component->radius;
        sint32 reciprocal = radius ? 0x40000 / radius : -1;
        sint32 doubled = drive_impulse << 1;
        uint32 adjustment = sub_80015684(doubled, reciprocal, 18);
        sint32 combined = force_axis + 3 * trial_axis + adjustment;
        uint32 predicted = sub_80015684(combined, coupling, 18);
        uint32 after = velocity_axis + predicted;
        uint32 sign = (after >> 31) - ((sint32)after > 0);
        reversed_axis = sign * sliding_limit;
        axis_fraction = side_fraction;
        inverse_mass = r_s32(particle + 104);
        radius = component->radius;
        extra_axis = sub_8002062C(reversed_axis, after, drive_impulse, force_axis, inverse_mass, radius);
        if ((sint32)(side_fraction + extra_axis) > 0x3FFFF)
            axis_fraction = 0x40000;
    }
    else
    {
        inverse_mass = r_s32(particle + 104);
        sint32 fraction = axis_fraction;
        sint32 coupling = sub_80015684(inverse_mass, fraction, 18);
        sint32 combined = trial_side + force_side;
        uint32 predicted = sub_80015684(combined, coupling, 18);
        uint32 after = velocity_side + predicted;
        uint32 sign = (after >> 31) - ((sint32)after > 0);
        reversed_side = sign * sliding_limit;
        side_fraction = axis_fraction;
        inverse_mass = r_s32(particle + 104);
        extra_side = sub_80020608(reversed_side, after, force_side, inverse_mass);
        if ((sint32)(axis_fraction + extra_side) > 0x3FFFF)
            side_fraction = 0x40000;
    }
    if ((sint32)axis_fraction > 0x3FFFF || (sint32)side_fraction > 0x3FFFF)
    {
        radius = component->radius;
        component->torque = drive_impulse + trial_axis * radius;
        uint32 force_x = r_u32(particle + 44);
        uint32 force_y = r_u32(particle + 48);
        uint32 force_z = r_u32(particle + 52);
        uint32 result = trial.vz;
        w_u32(particle + 44, force_x + trial.vx);
        w_u32(particle + 48, force_y + trial.vy);
        w_u32(particle + 52, force_z + result);
        return result;
    }
    uint32 axis_force = sub_80015684(trial_axis, axis_fraction, 18);
    if (extra_axis)
    {
        axis_force += sub_80015684(reversed_axis, extra_axis, 18);
        axis_fraction += extra_axis;
    }
    sub_800148DC((uint32 *)psx_addr(particle + 44, 12), (const uint16 *)&axis.vx, axis_force, 12);
    radius = component->radius;
    component->torque = axis_force * radius;
    uint32 side_force = sub_80015684(trial_side, side_fraction, 18);
    if (extra_side)
    {
        side_force += sub_80015684(reversed_side, extra_side, 18);
        side_fraction += extra_side;
    }
    sub_800148DC((uint32 *)psx_addr(particle + 44, 12), (const uint16 *)&side.vx, side_force, 12);
    radius = component->radius;
    sint32 reciprocal = radius ? 0x40000 / radius : -1;
    uint32 drive_correction = sub_80015684(drive_impulse, reciprocal, 18);
    sint32 correction_scale = 0 - drive_correction;
    uint32 previous_axis_force = sub_80013A90((const uint32 *)&force.vx, (const uint16 *)&axis.vx);
    sub_800148DC((uint32 *)&force.vx, (const uint16 *)&axis.vx, correction_scale, 12);
    sub_800146A4((const uint32 *)&force.vx, (uint16 *)&direction.vx);
    sint32 static_scale = 0 - static_limit;
    sub_80014B6C((uint32 *)&trial.vx, (const uint16 *)&direction.vx, static_scale, 12);
    uint32 adjusted_axis = sub_80013A90((const uint32 *)&force.vx, (const uint16 *)&axis.vx);
    uint32 limit_axis = sub_80013A90((const uint32 *)&trial.vx, (const uint16 *)&axis.vx);
    uint32 adjusted_side = sub_80013A90((const uint32 *)&force.vx, (const uint16 *)&side.vx);
    uint32 limit_side = sub_80013A90((const uint32 *)&trial.vx, (const uint16 *)&side.vx);
    sint32 abs_axis = (sint32)adjusted_axis < 0 ? 0 - adjusted_axis : adjusted_axis;
    sint32 abs_limit_axis = (sint32)limit_axis < 0 ? 0 - limit_axis : limit_axis;
    sint32 abs_side = (sint32)adjusted_side < 0 ? 0 - adjusted_side : adjusted_side;
    sint32 abs_limit_side = (sint32)limit_side < 0 ? 0 - limit_side : limit_side;
    if (abs_limit_axis >= abs_axis / 3 && abs_limit_side >= abs_side)
    {
        sint32 negated = 0 - adjusted_axis;
        sint32 third = negated / 3;
        uint32 remaining_axis = 0x40000 - axis_fraction;
        sint32 combined = adjusted_axis + third - previous_axis_force;
        uint32 correction = sub_80015684(combined, remaining_axis, 18);
        sub_800148DC((uint32 *)psx_addr(particle + 44, 12), (const uint16 *)&axis.vx, correction, 12);
        radius = component->radius;
        sint32 spin = (uint32)third * radius;
        uint32 spin_correction = sub_80015684(spin, remaining_axis, 18);
        uint32 old_spin = component->torque;
        uint32 remaining_side = 0x40000 - side_fraction;
        component->torque = old_spin + spin_correction;
        uint32 side_correction = sub_80015684(adjusted_side, remaining_side, 18);
        sint32 scale = 0 - side_correction;
        return sub_800148DC((uint32 *)psx_addr(particle + 44, 12), (const uint16 *)&side.vx, scale, 12);
    }
    sub_800146A4((const uint32 *)&force.vx, (uint16 *)&direction.vx);
    sint32 sliding_scale = 0 - sliding_limit;
    sub_80014B6C((uint32 *)&trial.vx, (const uint16 *)&direction.vx, sliding_scale, 12);
    uint32 projection = sub_80013A90((const uint32 *)&trial.vx, (const uint16 *)&axis.vx);
    radius = component->radius;
    sint32 spin = projection * radius;
    uint32 difference = axis_fraction - side_fraction;
    uint32 negative_part = (sint32)difference < 0 ? difference : 0;
    uint32 remaining = 0x40000 - (axis_fraction - negative_part);
    uint32 spin_correction = sub_80015684(spin, remaining, 18);
    uint32 old_spin = component->torque;
    component->torque = old_spin + drive_impulse + spin_correction;
    return sub_8001498C((uint32 *)psx_addr(particle + 44, 12), (const uint32 *)&trial.vx, remaining, 18);
}
