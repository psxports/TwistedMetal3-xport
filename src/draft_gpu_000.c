#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_80089C94 DRAFT_U32(0x80089C94u)
#define dword_80089C00 DRAFT_U32(0x80089C00u)
#define dword_80089E58 DRAFT_U32(0x80089E58u)
#define dword_80089E60 DRAFT_U32(0x80089E60u)
#define dword_80089E90 DRAFT_U32(0x80089E90u)
#define dword_80089E74 DRAFT_U32(0x80089E74u)
#define dword_80089E68 DRAFT_U32(0x80089E68u)
#define dword_80089CBC DRAFT_U32(0x80089CBCu)
#define dword_80089E70 DRAFT_U32(0x80089E70u)
#define dword_80089CA0 DRAFT_U32(0x80089CA0u)
#define dword_80080BC4 DRAFT_U32(0x80080BC4u)
#define word_8007F27E DRAFT_U16(0x8007F27Eu)
#define word_8007F280 DRAFT_U16(0x8007F280u)
#define byte_8007F27C DRAFT_U8(0x8007F27Cu)
#define byte_8007F27D DRAFT_U8(0x8007F27Du)
#define dword_8007DF78 DRAFT_U32(0x8007DF78u)
#define dword_8007DF48 DRAFT_U32(0x8007DF48u)
#define dword_8007DF60 DRAFT_U32(0x8007DF60u)
#define dword_80089CE0 DRAFT_U32(0x80089CE0u)
#define dword_8007DF10 DRAFT_U32(0x8007DF10u)
#define dword_800896D4 DRAFT_U32(0x800896D4u)

/* Update vehicle pose, suspension contacts, trails and surface effects */
uint32 sub_800210B8(uint32 vehicle)
{
    FUNCTION_MARKER(0x800210B8, "SCUS_942.49");
    uint32 end = r_u32(vehicle + 388);
    uint32 component = vehicle + 68;
    w_u32(vehicle + 4048, 0);
    w_u32(vehicle + 4044, 0);
    if (component <= end)
    {
        do
        {
            sint32 acceleration = r_s32(component + 36);
            sint32 inertia = r_s32(component + 48);
            sint32 old_rotation = r_s32(component + 40);
            uint32 change = sub_80015684(acceleration, inertia, 18);
            uint32 current_rotation = r_u32(component + 40);
            uint32 rotation = current_rotation + change;
            w_u32(component + 40, rotation);
            sint32 old_sign = (old_rotation > 0) - (old_rotation < 0);
            sint32 reversed_sign = ((sint32)rotation < 0) - ((sint32)rotation > 0);
            if (old_sign == reversed_sign)
                w_u32(component + 40, 0);
            sint32 rotation_rate = r_s32(component + 40);
            uint32 phase_change = sub_80015684(rotation_rate, 1391, 18);
            uint32 phase = r_u16(component + 44);
            uint32 enabled = r_u8(component + 77);
            w_u16(component + 44, (phase + phase_change) & 0xFFF);
            if (enabled)
            {
                sint32 force = r_s32(component + 24);
                uint32 increment = sub_80015684(force, 8738, 18);
                uint32 travel = r_u32(component + 28) + increment;
                w_u32(component + 28, travel);
                uint32 total_travel = r_u32(vehicle + 4044);
                w_u32(vehicle + 4044, total_travel + travel);
                sint32 radius = r_s16(component + 20);
                uint32 wheel_rotation = r_u32(component + 40);
                uint32 total_rotation = r_u32(vehicle + 4048);
                w_u32(vehicle + 4048, total_rotation + wheel_rotation * radius);
            }
            end = r_u32(vehicle + 388);
            component += 80;
        } while (component <= end);
    }
    uint32 contacts = 0;
    uint32 particle = vehicle + 1592;
    end = r_u32(vehicle + 2488);
    if (particle < end)
    {
        do
        {
            sub_80020FDC(particle);
            sub_8001F668(particle);
            if (r_s16(particle + 92))
            {
                uint32 driven = r_u32(particle + 80);
                uint32 kind = driven ? 1 : 2;
                w_u16(particle + 92, kind);
                if (kind & 2)
                    ++contacts;
            }
            end = r_u32(vehicle + 2488);
            particle += 112;
        } while (particle < end);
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
            sub_80039FD4();
            uint32 volume = (uint32)landing_speed << 3;
            sub_8004A294(22, 23, 25, vehicle, volume);
            if (r_s8(vehicle + 3328) == 1)
            {
                uint32 sound = landing_speed < 43 ? 11 : landing_speed < 85 ? 12 : landing_speed < 128 ? 13 : 14;
                uint32 player = r_u32(vehicle + 3924);
                sub_80047364(player, sound);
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
    sint32 ride_height = r_s16(vehicle + 474);
    w_u16(vehicle + 1536, right.vx);
    w_u16(vehicle + 1542, right.vy);
    w_u16(vehicle + 1548, right.vz);
    sub_80014080(vehicle + 1556, ride_height, &up.vx, (const uint32 *)psx_addr(vehicle + 1556, 12));
    sint32 up_y = r_s16(vehicle + 1544);
    sint32 box_height = r_s16(vehicle + 1018);
    ride_height = r_s16(vehicle + 474);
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
    box_height = r_s16(vehicle + 1018);
    sub_80014080(vehicle + 1580, -box_height / 2, &up.vx, (const uint32 *)psx_addr(vehicle + 1556, 12));

    SVECTOR point = {0}, displacement = {0}, tangent = {0};
    VECTOR world_point = {0};
    uint32 point_address = draft_local_address(&point, sizeof(point));
    uint32 tangent_address = draft_local_address(&tangent, sizeof(tangent));
    uint32 world_address = draft_local_address(&world_point, sizeof(world_point));
    uint32 transform_flags = 0;
    uint32 flags_address = draft_local_address(&transform_flags, sizeof(transform_flags));
    SVECTOR effect_points[3] = {0};
    VECTOR effect_world[3] = {0};
    uint32 effect_flags[3] = {0};
    uint32 best_component = 0;
    uint32 sharp_compressions = 0;
    for (uint32 wheel = 0; wheel < 4; ++wheel)
    {
        component = vehicle + 68 + 80 * wheel;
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
        sint32 old_compression = r_s8(component + 19);
        if (old_compression - compression >= 24)
            ++sharp_compressions;
        sint32 limited = compression < -12 ? -12 : compression > 12 ? 12 : compression;
        uint32 model = r_u32(component + 4);
        w_u8(component + 19, limited);
        if (!model)
            continue;
        uint32 contact = r_u32(component);
        uint32 skidding = 0;
        if (r_s32(contact + 96) > 0x400000 && (r_u16(contact + 92) & 1))
        {
            uint32 surface_index = r_u8(contact + 95);
            uint32 surfaces = r_u32(0x80089C94);
            skidding = r_u8(surfaces + 32 * surface_index + 4);
        }
        if (skidding)
        {
            sub_8005BD24(vehicle + 1536);
            sub_8005BDB4(vehicle + 1536);
            x1 = r_s16(model + 16);
            y1 = r_s16(model + 18);
            sint32 suspension = r_s16(component + 20);
            sint32 travel = r_s8(component + 19);
            z1 = r_s16(model + 20);
            point.vx = x1;
            point.vy = y1 + suspension + travel;
            point.vz = z1;
            sub_8005C3C4(point_address, world_address, flags_address);
            contact = r_u32(component);
            x1 = r_s16(contact + 12);
            x2 = r_s16(contact + 4);
            y1 = r_s16(contact + 14);
            z1 = r_s16(contact + 16);
            y2 = r_s16(contact + 6);
            z2 = r_s16(contact + 8);
            displacement.vx = x1 - x2;
            displacement.vy = y1 - y2;
            displacement.vz = z1 - z2;
            contact = r_u32(component);
            sub_80013EC8(&displacement.vx, (const sint16 *)psx_addr(contact + 84, 6), &tangent.vx);
            VectorNormalSS(&tangent, &tangent);
            uint32 trail = r_u32(component + 8);
            uint32 create_trail = !trail;
            if (trail)
            {
                x1 = r_s16(trail + 4);
                z1 = r_s16(trail + 8);
                sint32 distance = sub_80015724((uint32)world_point.vx - x1, (uint32)world_point.vz - z1);
                create_trail = distance >= 257;
            }
            if (create_trail)
            {
                uint32 old_trail = trail ? r_u32(component + 8) : 0;
                contact = r_u32(component);
                uint32 width = r_s16(component + 22);
                uint32 surface_index = r_u8(contact + 95);
                uint32 next = sub_8004A294(21, world_address, tangent_address, width, surface_index);
                w_u32(component + 8, next);
                if (trail)
                {
                    x1 = r_s16(next + 4);
                    y1 = r_s16(next + 6);
                    z1 = r_s16(next + 8);
                    w_u16(old_trail + 20, x1);
                    w_u16(old_trail + 22, y1);
                    w_u16(old_trail + 24, z1);
                    next = r_u32(component + 8);
                    x1 = r_s16(next + 12);
                    y1 = r_s16(next + 14);
                    z1 = r_s16(next + 16);
                    w_u16(old_trail + 28, x1);
                    w_u16(old_trail + 30, y1);
                    w_u16(old_trail + 32, z1);
                    next = r_u32(component + 8);
                    w_u8(old_trail + 37, r_u8(next + 36));
                    sub_80018BF8(vehicle, old_trail);
                }
            }
            trail = r_u32(component + 8);
            uint32 width = r_s16(component + 22);
            sub_80038480(trail, world_address, tangent_address, width);
            if (!best_component)
                best_component = component;
            else
            {
                contact = r_u32(component);
                uint32 best_contact = r_u32(best_component);
                sint32 speed = r_s32(contact + 96);
                sint32 best_speed = r_s32(best_contact + 96);
                if (best_speed < speed)
                    best_component = component;
            }
        }
        else
        {
            uint32 trail = r_u32(component + 8);
            if (trail)
            {
                sub_80018BF8(vehicle, trail);
                w_u32(component + 8, 0);
            }
        }
        contact = r_u32(component);
        sub_80014C04((uint32 *)&motion.vx, (const uint32 *)psx_addr(contact + 32, 12), 1, 12);
        sint32 speed = sub_80013D64((const uint32 *)&motion.vx);
        for (uint32 effect = 0; effect < 3; ++effect)
        {
            if (speed < (effect == 1 ? 626 : 1537))
                continue;
            contact = r_u32(component);
            if (!(r_u16(contact + 92) & 1))
                continue;
            uint32 surface_index = r_u8(contact + 95);
            uint32 surfaces = r_u32(0x80089C94);
            uint32 field = effect == 0 ? 18 : effect == 1 ? 11 : 25;
            if (!r_u8(surfaces + 32 * surface_index + field))
                continue;
            uint32 timer_offset = effect == 0 ? 79 : effect == 1 ? 78 : 18;
            uint32 timer = r_u8(component + timer_offset);
            w_u8(component + timer_offset, timer + 255);
            if (timer)
                continue;
            if (!effect)
            {
                contact = r_u32(component);
                surface_index = r_u8(contact + 95);
                surfaces = r_u32(0x80089C94);
                if (r_s8(surfaces + 32 * surface_index) == 3)
                    sub_80018C38(vehicle);
            }
            sub_8005BD24(vehicle + 1536);
            sub_8005BDB4(vehicle + 1536);
            x1 = r_s16(model + 16);
            y1 = r_s16(model + 18);
            sint32 suspension = r_s16(component + 20);
            sint32 travel = r_s8(component + 19);
            z1 = r_s16(model + 20);
            effect_points[effect].vx = x1;
            effect_points[effect].vy = y1 + suspension + travel;
            effect_points[effect].vz = z1;
            uint32 input_address = draft_local_address(&effect_points[effect], sizeof(effect_points[effect]));
            uint32 output_address = draft_local_address(&effect_world[effect], sizeof(effect_world[effect]));
            uint32 flag_address = draft_local_address(&effect_flags[effect], sizeof(effect_flags[effect]));
            sub_8005C3C4(input_address, output_address, flag_address);
            contact = r_u32(component);
            surface_index = r_u8(contact + 95);
            uint32 payload = effect ? motion_address : (uint32)speed;
            sub_8004A294(26 + effect, output_address, payload, surface_index);
            w_u8(component + timer_offset, 5);
        }
    }
    if (sharp_compressions >= 2 && r_s16(vehicle + 1544) > 0 && !sub_80040DA8(vehicle, 24))
    {
        sub_8004A294(22, 24, 17, vehicle);
        if (r_s8(vehicle + 3328) == 1)
        {
            uint32 player = r_u32(vehicle + 3924);
            sub_80047364(player, 21);
        }
    }
    if (best_component)
    {
        uint32 contact = r_u32(best_component);
        uint32 surface_index = r_u8(contact + 95);
        uint32 surfaces = r_u32(0x80089C94);
        sint32 variants = r_s8(surfaces + 32 * surface_index + 10);
        if (variants > 0)
        {
            uint32 speed = r_u32(contact + 96);
            sint32 excess = speed - 0x400000;
            uint32 frequency = sub_80015684(excess, 34, 18) + 1962;
            contact = r_u32(best_component);
            uint32 sound = r_u32(vehicle + 3312);
            surface_index = r_u8(contact + 95);
            surfaces = r_u32(0x80089C94);
            sint32 first_sound = r_s8(surfaces + 32 * surface_index + 9);
            if (sound)
            {
                sint32 current = r_s32(sound);
                if (current < first_sound || first_sound + variants - 1 < current)
                {
                    sub_8004A570(sound);
                    w_u32(vehicle + 3312, 0);
                }
                else
                    sub_80038AFC(sound, frequency);
                sound = r_u32(vehicle + 3312);
            }
            if (!sound)
            {
                sint32 random = sub_80039FD4();
                uint32 sound_id = first_sound + random % variants;
                uint32 created = sub_8004A294(22, sound_id, 5, vehicle, frequency);
                sint32 player_kind = r_s8(vehicle + 3328);
                w_u32(vehicle + 3312, created);
                if (player_kind == 1)
                {
                    uint32 player = r_u32(vehicle + 3924);
                    sub_80047364(player, 18);
                }
            }
        }
        else
        {
            uint32 sound = r_u32(vehicle + 3312);
            if (sound)
            {
                sub_8004A570(sound);
                w_u32(vehicle + 3312, 0);
            }
        }
    }
    else
    {
        uint32 sound = r_u32(vehicle + 3312);
        if (sound)
        {
            sint32 volume = r_s16(sound + 42);
            if (volume >= 33)
                sub_80038AE8(sound, volume - 32);
            else
            {
                sub_8004A570(sound);
                w_u32(vehicle + 3312, 0);
            }
        }
    }
    uint32 total_travel = r_u32(vehicle + 4044);
    sint32 travel_scale = r_s32(vehicle + 3296);
    uint32 absolute_travel = (sint32)total_travel < 0 ? 0 - total_travel : total_travel;
    uint32 scaled_travel = sub_80015684(absolute_travel, travel_scale, 18);
    uint32 total_rotation = r_u32(vehicle + 4048);
    uint32 rotation_scale = r_u32(vehicle + 3300);
    uint32 absolute_rotation = (sint32)total_rotation < 0 ? 0 - total_rotation : total_rotation;
    uint32 product = absolute_rotation * rotation_scale;
    w_u32(vehicle + 4044, scaled_travel);
    sint32 result = (sint32)product >> 19;
    w_u32(vehicle + 4048, result);
    return result;
}

/* original SCUS_942.49 8004BAC0, full MIPS and pseudocode reviewed */
uint32 sub_8004BAC0(uint32 frame)
{
    FUNCTION_MARKER(0x8004BAC0, "SCUS_942.49");
    uint32 packets = frame + 0x20000;
    uint32 descriptor;
    sint32 width;
    sint32 height;

    if (r_u32(0x80089C04))
    {
        w_u16(0x80089E58, 1);
        w_u16(0x80089E60, 1);
        w_u16(0x80089E62, 1);
        w_u16(0x80089E90, 0xB00);
        w_u16(0x80089E94, 0x188A);
        w_u16(0x80089E84, 0xB05);
        w_u16(0x80089E88, 0x75);
        w_u16(0x80089E7C, 0x1C0);
        w_u16(0x80089E7E, 0x1000);
        w_u16(0x80089E80, 0x2B3);
        w_u32(0x80089C04, 0);
        w_u16(0x80089E5A, 0);
        w_u16(0x80089E5C, 0xFFFF);
        w_u16(0x80089E64, 0xFFFF);
        w_u16(0x80089E68, 0);
        w_u16(0x80089E6A, 0);
        w_u16(0x80089E6C, 0);
        w_u16(0x80089E92, 0);
        w_u16(0x80089E86, 0);
        w_u16(0x80089E74, 0);
        w_u16(0x80089E76, 0);
        w_u16(0x80089E78, 0xE7F);
    }
    sub_8005AEB4(packets + 0xBD0);
    sub_8005AD94(packets + 0xBD0, 1);
    w_u8(packets + 0xBD4, r_u8(r_u32(0x80089CBC)));
    w_u8(packets + 0xBD5, r_u8(r_u32(0x80089CBC) + 1));
    {
        uint32 blue = r_u8(r_u32(0x80089CBC) + 2);
        w_u16(packets + 0xBDC, 320);
        w_u16(packets + 0xBD8, 0);
        w_u16(packets + 0xBDA, 0);
        w_u16(packets + 0xBDE, 240);
        w_u8(packets + 0xBD6, blue);
    }
    {
        uint32 tag = r_u32(packets + 0xBD0);
        uint32 color = r_u32(packets + 0xBD4);
        uint32 xy = r_u32(packets + 0xBD8);
        uint32 size = r_u32(packets + 0xBDC);
        w_u32(packets + 0xBE0, tag);
        w_u32(packets + 0xBE4, color);
        w_u32(packets + 0xBE8, xy);
        w_u32(packets + 0xBEC, size);
    }
    sub_8005AEF4(packets + 0xBF0, 0, r_u32(0x800D2EF0), 0);
    sub_8005AE74(packets + 0xBF8);
    if (r_u32(0x800D2F20) == 2)
        descriptor = r_u32(0x80089E70) + 8;
    else
        descriptor = r_u32(0x80089CA0);
    w_u16(packets + 0xC06, r_u16(descriptor + 2));
    w_u16(packets + 0xC12, r_u16(descriptor + 6));
    {
        sint32 left = r_u8(descriptor);
        sint32 right = r_u8(descriptor + 4);
        sint32 bottom = r_u8(descriptor + 5);
        sint32 top = r_u8(descriptor + 1);
        w_u8(packets + 0xC04, left);
        w_u8(packets + 0xC05, r_u8(descriptor + 1));
        width = right - left + 1;
        w_u8(packets + 0xC10, r_u8(descriptor) + width);
        w_u8(packets + 0xC11, r_u8(descriptor + 1));
        w_u8(packets + 0xC1C, r_u8(descriptor));
        height = bottom - top + 1;
        w_u8(packets + 0xC1D, r_u8(descriptor + 1) + height);
        w_u8(packets + 0xC28, r_u8(descriptor) + width);
        w_u8(packets + 0xC29, r_u8(descriptor + 1) + height);
    }
    if (r_u32(0x800D2F20) != 2 && sub_80048078(6))
    {
        width *= 3;
        height *= 2;
    }
    {
        sint32 half_width = width / 2;
        sint32 half_height = height / 2;
        sint32 left = 160 - half_width;
        sint32 top = 60 - half_height;
        sint32 right = width + 161 - half_width;
        sint32 bottom = height + 61 - half_height;
        w_u16(packets + 0xC02, top);
        w_u16(packets + 0xC0E, top);
        w_u16(packets + 0xC0C, right);
        w_u16(packets + 0xC24, right);
        w_u16(packets + 0xC1A, bottom);
        w_u16(packets + 0xC26, bottom);
        w_u16(packets + 0xC00, left);
        w_u16(packets + 0xC18, left);
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 color = 0x800D3920 + index * 20;
        w_u8(color + 3, 0);
        w_u8(color, 0);
        w_u8(color + 4, 0);
        w_u8(color + 1, 0);
        w_u8(color + 5, 0);
        w_u8(color + 2, 0);
    }
    sub_8005AE34(packets + 0xC2C);
    sub_8005AD94(packets + 0xC2C, 1);
    w_u8(packets + 0xC30, 0);
    w_u8(packets + 0xC31, 0);
    w_u8(packets + 0xC32, 0);
    w_u16(packets + 0xC3A, r_u16(descriptor + 2));
    w_u16(packets + 0xC42, r_u16(descriptor + 6));
    w_u8(packets + 0xC38, r_u8(descriptor));
    w_u8(packets + 0xC39, r_u8(descriptor + 1));
    w_u8(packets + 0xC40, r_u8(descriptor) + width);
    w_u8(packets + 0xC41, r_u8(descriptor + 1));
    w_u8(packets + 0xC48, r_u8(descriptor));
    w_u8(packets + 0xC49, r_u8(descriptor + 1) + height);
    {
        uint32 texture_u = r_u8(descriptor);
        uint32 right = r_u16(packets + 0xC0C);
        w_u8(packets + 0xC50, texture_u + width);
        uint32 left = r_u16(packets + 0xC00);
        uint32 texture_v = r_u8(descriptor + 1);
        w_u16(packets + 0xC3C, right + 4);
        w_u16(packets + 0xC34, left + 4);
        uint32 top = r_u16(packets + 0xC02);
        uint32 lower_left = r_u16(packets + 0xC18);
        w_u16(packets + 0xC36, top + 3);
        uint32 upper_right_y = r_u16(packets + 0xC0E);
        w_u16(packets + 0xC3E, upper_right_y + 3);
        uint32 bottom = r_u16(packets + 0xC1A);
        w_u16(packets + 0xC44, lower_left + 4);
        w_u8(packets + 0xC51, texture_v + height);
        w_u16(packets + 0xC46, bottom + 3);
        uint32 lower_right = r_u16(packets + 0xC24);
        uint32 lower_right_y = r_u16(packets + 0xC26);
        w_u16(packets + 0xC4C, lower_right + 4);
        w_u16(packets + 0xC4E, lower_right_y + 3);
    }
    sub_8005AE54(packets + 0xC54);
    sub_8005AD94(packets + 0xC54, 1);
    w_u8(packets + 0xC58, r_u8(r_u32(0x80089CBC) + 9));
    w_u8(packets + 0xC59, r_u8(r_u32(0x80089CBC) + 10));
    w_u8(packets + 0xC5A, r_u8(r_u32(0x80089CBC) + 11));
    w_u8(packets + 0xC60, r_u8(r_u32(0x80089CBC) + 9));
    w_u8(packets + 0xC61, r_u8(r_u32(0x80089CBC) + 10));
    w_u8(packets + 0xC62, r_u8(r_u32(0x80089CBC) + 11));
    w_u8(packets + 0xC68, r_u8(r_u32(0x80089CBC) + 12));
    w_u8(packets + 0xC69, r_u8(r_u32(0x80089CBC) + 13));
    w_u8(packets + 0xC6A, r_u8(r_u32(0x80089CBC) + 14));
    w_u8(packets + 0xC70, r_u8(r_u32(0x80089CBC) + 12));
    w_u8(packets + 0xC71, r_u8(r_u32(0x80089CBC) + 13));
    w_u8(packets + 0xC72, r_u8(r_u32(0x80089CBC) + 14));
    sub_8005AE54(packets + 0xC78);
    sub_8005AD94(packets + 0xC78, 1);
    w_u8(packets + 0xC7C, r_u8(r_u32(0x80089CBC) + 15));
    w_u8(packets + 0xC7D, r_u8(r_u32(0x80089CBC) + 16));
    w_u8(packets + 0xC7E, r_u8(r_u32(0x80089CBC) + 17));
    w_u8(packets + 0xC84, r_u8(r_u32(0x80089CBC) + 15));
    w_u8(packets + 0xC85, r_u8(r_u32(0x80089CBC) + 16));
    w_u8(packets + 0xC86, r_u8(r_u32(0x80089CBC) + 17));
    w_u8(packets + 0xC8C, r_u8(r_u32(0x80089CBC) + 18));
    w_u8(packets + 0xC8D, r_u8(r_u32(0x80089CBC) + 19));
    w_u8(packets + 0xC8E, r_u8(r_u32(0x80089CBC) + 20));
    w_u8(packets + 0xC94, r_u8(r_u32(0x80089CBC) + 18));
    w_u8(packets + 0xC95, r_u8(r_u32(0x80089CBC) + 19));
    w_u8(packets + 0xC96, r_u8(r_u32(0x80089CBC) + 20));
    {
        uint32 page = sub_8005AD34(0, 0, 0, 0);
        sub_8005AEF4(packets + 0xC9C, 0, r_u32(0x800D2EF0), (uint16)page);
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 tile = packets + 0xCA4 + index * 16;
        sub_8005AEB4(tile);
        sub_8005AD94(tile, 0);
        w_u8(tile + 4, r_u8(r_u32(0x80089CBC) + 12));
        w_u8(tile + 5, r_u8(r_u32(0x80089CBC) + 13));
        w_u8(tile + 6, r_u8(r_u32(0x80089CBC) + 14));
    }
    sub_8005AEB4(packets + 0xD24);
    sub_8005AD94(packets + 0xD24, 0);
    w_u8(packets + 0xD28, 0);
    w_u8(packets + 0xD29, 0);
    w_u8(packets + 0xD2A, 0);
    sub_8005AEB4(packets + 0xD34);
    sub_8005AD94(packets + 0xD34, 1);
    w_u8(packets + 0xD38, 0);
    w_u8(packets + 0xD39, 0);
    w_u8(packets + 0xD3A, 0);
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 tile = packets + 0xCE4 + index * 16;
        sub_8005AEB4(tile);
        sub_8005AD94(tile, 0);
        w_u8(tile + 4, 255);
        w_u8(tile + 5, 255);
        w_u8(tile + 6, 255);
    }
    w_u16(packets + 0xD12, 2);
    w_u16(packets + 0xCF2, 2);
    w_u16(packets + 0xD20, 2);
    w_u16(packets + 0xD00, 2);
    for (uint32 index = 0; index < 2; ++index)
    {
        uint32 quad = packets + 0xD44 + index * 36;
        sub_8005AE54(quad);
        w_u8(quad + 13, 64);
        w_u8(quad + 29, 16);
        w_u8(quad + 4, 220);
        w_u8(quad + 5, 0);
        w_u8(quad + 6, 0);
        w_u8(quad + 12, 220);
        w_u8(quad + 14, 0);
        w_u8(quad + 20, 55);
        w_u8(quad + 21, 0);
        w_u8(quad + 22, 0);
        w_u8(quad + 28, 55);
        w_u8(quad + 30, 0);
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 line = packets + 0xDBC + index * 20;
        uint32 source = 0x80080BC4 + index * 16;
        sub_8005AED4(line);
        w_u8(line + 4, r_u8(source + 4));
        w_u8(line + 5, r_u8(source + 5));
        w_u8(line + 6, r_u8(source + 6));
        w_u8(line + 12, r_u8(source + 12));
        w_u8(line + 13, r_u8(source + 13));
        w_u8(line + 14, r_u8(source + 14));
        w_u16(line + 8, r_u16(source));
        w_u16(line + 10, r_u16(source + 2));
        w_u16(line + 16, r_u16(source + 8));
        w_u16(line + 18, r_u16(source + 10));
    }
    {
        uint32 source = r_u32(0x80089CA0);
        w_u16(0x8007F27E, r_u16(source + 198));
        w_u16(0x8007F280, r_u16(source + 194));
        w_u8(0x8007F27C, r_u8(source + 192));
        w_u8(0x8007F27D, r_u8(source + 193));
    }
    if (r_u32(0x800D2F20) != 2)
        return 2;
    sub_8005AE94(packets + 0xE0C);
    sub_8005ADC4(packets + 0xE0C, 1);
    {
        uint32 source = r_u32(0x80089E70);
        sint32 right = r_u8(source + 4);
        sint32 left = r_u8(source);
        w_u16(packets + 0xE1C, right - left + 1);
        sint32 bottom = r_u8(source + 5);
        sint32 top = r_u8(source + 1);
        w_u16(packets + 0xE1E, bottom - top + 1);
        w_u8(packets + 0xE18, r_u8(source));
        w_u8(packets + 0xE19, r_u8(r_u32(0x80089E70) + 1));
        source = r_u32(0x80089E70);
        w_u16(packets + 0xE1A, r_u16(source + 2));
        uint32 dither = r_u32(0x800D2EF0);
        uint32 page = r_u16(source + 6);
        sub_8005AEF4(packets + 0xE20, 0, dither, page);
    }
    w_u16(packets + 0xE14, 0);
    w_u16(packets + 0xE16, 0);
    sub_8005AE54(packets + 0xE28);
    sub_8005AD94(packets + 0xE28, 1);
    w_u16(packets + 0xE30, 152);
    w_u16(packets + 0xE40, 152);
    w_u16(packets + 0xE32, 0);
    w_u16(packets + 0xE38, 160);
    w_u16(packets + 0xE3A, 0);
    w_u16(packets + 0xE42, 240);
    w_u16(packets + 0xE48, 160);
    w_u16(packets + 0xE4A, 240);
    w_u8(packets + 0xE2C, 0);
    w_u8(packets + 0xE2D, 0);
    w_u8(packets + 0xE2E, 0);
    w_u8(packets + 0xE34, 128);
    w_u8(packets + 0xE35, 128);
    w_u8(packets + 0xE36, 128);
    w_u8(packets + 0xE3C, 0);
    w_u8(packets + 0xE3D, 0);
    w_u8(packets + 0xE3E, 0);
    w_u8(packets + 0xE44, 128);
    w_u8(packets + 0xE45, 128);
    w_u8(packets + 0xE46, 128);
    sub_8005AE54(packets + 0xE4C);
    sub_8005AD94(packets + 0xE4C, 1);
    w_u16(packets + 0xE5C, 168);
    w_u16(packets + 0xE6C, 168);
    w_u16(packets + 0xE54, 160);
    w_u16(packets + 0xE56, 0);
    w_u16(packets + 0xE5E, 0);
    w_u16(packets + 0xE64, 160);
    w_u16(packets + 0xE66, 240);
    w_u16(packets + 0xE6E, 240);
    w_u8(packets + 0xE50, 32);
    w_u8(packets + 0xE51, 32);
    w_u8(packets + 0xE52, 32);
    w_u8(packets + 0xE58, 0);
    w_u8(packets + 0xE59, 0);
    w_u8(packets + 0xE5A, 0);
    w_u8(packets + 0xE60, 32);
    w_u8(packets + 0xE61, 32);
    w_u8(packets + 0xE62, 32);
    w_u8(packets + 0xE68, 0);
    w_u8(packets + 0xE69, 0);
    w_u8(packets + 0xE6A, 0);
    {
        uint32 page = sub_8005AD34(0, 2, 0, 0);
        return sub_8005AEF4(packets + 0xE70, 0, r_u32(0x800D2EF0), (uint16)page);
    }
}

/* Vehicle masses, bounding shapes and physical constraints */
uint32 sub_8001EC44(uint32 vehicle, uint32 preserve)
{
    FUNCTION_MARKER(0x8001EC44, "SCUS_942.49");
    sub_80026008(vehicle, 0, vehicle + 88, vehicle + 90);
    sub_80026008(vehicle, 3, vehicle + 248, vehicle + 250);
    sub_80026008(vehicle, 1, vehicle + 168, vehicle + 170);
    sub_80026008(vehicle, 2, vehicle + 328, vehicle + 330);
    if (!r_s16(vehicle + 88))
        w_u16(vehicle + 88, r_u16(vehicle + 168));
    if (!r_s16(vehicle + 168))
        w_u16(vehicle + 168, r_u16(vehicle + 88));
    if (!r_s16(vehicle + 328))
        w_u16(vehicle + 328, r_u16(vehicle + 248));
    if (!r_s16(vehicle + 248))
        w_u16(vehicle + 248, r_u16(vehicle + 328));
    if (!r_s16(vehicle + 88))
    {
        sint32 radius = r_s16(vehicle + 328);
        uint16 first = r_u16(vehicle + 328);
        uint16 second;
        if (radius)
            second = r_u16(vehicle + 328);
        else
            first = second = r_u16(vehicle + 248);
        w_u16(vehicle + 88, first);
        w_u16(vehicle + 168, second);
    }
    if (!r_s16(vehicle + 328))
    {
        sint32 radius = r_s16(vehicle + 88);
        uint16 first = r_u16(vehicle + 88);
        uint16 second;
        if (radius)
            second = r_u16(vehicle + 88);
        else
            first = second = r_u16(vehicle + 168);
        w_u16(vehicle + 328, first);
        w_u16(vehicle + 248, second);
    }
    if (!r_s16(vehicle + 88))
    {
        w_u16(vehicle + 88, 22);
        w_u16(vehicle + 248, 22);
        w_u16(vehicle + 168, 22);
        w_u16(vehicle + 328, 22);
    }
    for (uint32 component = 0; component < 4; ++component)
    {
        uint32 block = vehicle + 80 * component;
        uint32 kind = r_u32(0x8007DF78 + 4 * component);
        uint32 model = sub_80025F98(vehicle, 0, kind);
        w_u32(block + 72, model);
        if (!preserve)
        {
            w_u8(block + 147, component + 5);
            w_u8(block + 146, component + 5);
            w_u8(block + 86, component + 5);
        }
    }
    for (uint32 axis = 0; axis < 6; ++axis)
    {
        uint32 block = vehicle + 8 * axis;
        uint32 resource = r_u32(vehicle + 4040);
        sint32 extent = r_s16(resource + 8 + 2 * axis);
        w_u32(block + 3236, extent);
        sint32 square = sub_80015684(extent, extent, 12);
        resource = r_u32(vehicle + 4040);
        sint32 coefficient = r_s32(resource + 28);
        uint32 inertia = sub_80015684(coefficient, square, 12);
        w_u32(block + 3240, inertia);
        for (uint32 component = 0; component < 4; ++component)
        {
            sint32 span = r_s32(block + 3236);
            uint32 span_square = sub_80015684(span, span, 12);
            uint32 part = vehicle + 80 * component;
            uint32 mass_address = r_u32(part + 68);
            sint32 radius = r_s16(part + 88);
            uint32 mass = r_u32(mass_address);
            uint32 product = mass * radius;
            product *= radius;
            sint32 half_product = (sint32)product / 2;
            sint32 denominator = span_square + half_product;
            sint32 reciprocal = denominator ? 0x40000000 / denominator : -1;
            uint32 destination = part + 120 + 4 * axis;
            w_u32(destination, reciprocal);
            uint32 scaled = sub_80015684(reciprocal, 8738, 18);
            w_u32(destination, scaled);
        }
    }
    sub_800262D0(vehicle, vehicle + 936, vehicle + 944);
    sub_8001E8FC(vehicle + 936);
    sint32 x = r_s16(vehicle + 936);
    sint32 y = r_s16(vehicle + 938);
    sint32 z = r_s16(vehicle + 940);
    w_u16(vehicle + 392, x);
    w_u16(vehicle + 394, y);
    w_u16(vehicle + 396, z);
    x = r_s16(vehicle + 944);
    y = r_s16(vehicle + 946);
    z = r_s16(vehicle + 948);
    w_u16(vehicle + 400, x);
    w_u16(vehicle + 402, y);
    w_u16(vehicle + 404, z);
    uint32 resource = r_u32(vehicle + 4040);
    sint32 coordinate = r_s16(vehicle + 394);
    sint32 coefficient = r_s16(resource + 44);
    sint32 scaled = (coordinate * coefficient + 2048) >> 12;
    resource = r_u32(vehicle + 4040);
    w_u16(vehicle + 394, scaled);
    coefficient = r_s16(resource + 46);
    coordinate = r_s16(vehicle + 392);
    scaled = (coordinate * (coefficient + 4096) / 2 + 2048) >> 12;
    resource = r_u32(vehicle + 4040);
    w_u16(vehicle + 392, scaled);
    coefficient = r_s16(resource + 46);
    coordinate = r_s16(vehicle + 400);
    scaled = (coordinate * (coefficient + 4096) / 2 + 2048) >> 12;
    resource = r_u32(vehicle + 4040);
    w_u16(vehicle + 400, scaled);
    coefficient = r_s16(resource + 48);
    coordinate = r_s16(vehicle + 396);
    scaled = (coordinate * (coefficient + 4096) / 2 + 2048) >> 12;
    resource = r_u32(vehicle + 4040);
    w_u16(vehicle + 396, scaled);
    coefficient = r_s16(resource + 48);
    coordinate = r_s16(vehicle + 404);
    scaled = (coordinate * (coefficient + 4096) / 2 + 2048) >> 12;
    w_u16(vehicle + 404, scaled);
    sub_8001E8FC(vehicle + 392);

    VECTOR squared_extent = {0};
    x = r_s16(vehicle + 1016);
    y = r_s16(vehicle + 1018);
    z = r_s16(vehicle + 1020);
    squared_extent.vx = x;
    squared_extent.vy = y;
    squared_extent.vz = z;
    Square0(&squared_extent, &squared_extent);
    uint32 square_sum = (uint32)squared_extent.vx + squared_extent.vy + squared_extent.vz;
    sint32 quarter_sum = (sint32)square_sum / 4;
    uint32 bounding_radius = sub_8005B124(quarter_sum);
    w_u32(vehicle - 24, bounding_radius);
    uint32 total_mass = 0;
    uint32 weighted[3] = {0};
    for (uint32 point = 0; point < 8; ++point)
    {
        uint32 mass = r_u32(vehicle + 1592 + 112 * point);
        x = r_s16(vehicle + 952 + 8 * point);
        y = r_s16(vehicle + 954 + 8 * point);
        z = r_s16(vehicle + 956 + 8 * point);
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
    w_u16(vehicle + 1480, center[0]);
    w_u16(vehicle + 1482, center[1]);
    w_u16(vehicle + 1484, center[2]);
    for (uint32 face = 0; face < 6; ++face)
    {
        total_mass = 0;
        weighted[0] = weighted[1] = weighted[2] = 0;
        uint32 table = 0x8007DF48 + 4 * face;
        for (uint32 corner = 0; corner < 4; ++corner)
        {
            uint32 point = r_u8(table + corner);
            uint32 mass = r_u32(vehicle + 1592 + 112 * point);
            x = r_s16(vehicle + 952 + 8 * point);
            y = r_s16(vehicle + 954 + 8 * point);
            z = r_s16(vehicle + 956 + 8 * point);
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
        uint32 destination = vehicle + 1488 + 8 * face;
        w_u16(destination, center[0]);
        w_u16(destination + 2, center[1]);
        w_u16(destination + 4, center[2]);
        /* Canonical jump table selects X, Y, Z, X, Y, Z */
        r_u32(0x8008806C + 4 * face);
        uint32 axis = face % 3;
        uint32 point = r_u8(table);
        uint16 face_coordinate = r_u16(vehicle + 952 + 8 * point + 2 * axis);
        w_u16(destination + 2 * axis, face_coordinate);
    }
    SVECTOR direction = {0};
    x = r_s16(vehicle + 1538);
    y = r_s16(vehicle + 1544);
    z = r_s16(vehicle + 1550);
    direction.vx = x;
    direction.vy = y;
    direction.vz = z;
    sint32 height = r_s16(vehicle + 1018);
    sint32 offset = -height / 2;
    sub_80014080(vehicle + 1580, offset, &direction.vx, (const uint32 *)psx_addr(vehicle + 1556, 12));
    if (!preserve)
        sub_80023B38(vehicle);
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
        w_u32(block + 1672, point < 4 ? vehicle + 68 + 80 * point : 0);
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
    w_u32(vehicle + 2488, vehicle + 2488);
    VECTOR delta = {0};
    for (uint32 edge = 0; edge < 28; ++edge)
    {
        uint32 table = 0x8007DF10 + 2 * edge;
        uint32 block = vehicle + 24 * edge;
        uint32 first = r_u8(table);
        w_u32(block + 2492, vehicle + 1592 + 112 * first);
        uint32 second = r_u8(table + 1);
        w_u32(block + 2496, vehicle + 1592 + 112 * second);
        second = r_u8(table + 1);
        first = r_u8(table);
        uint32 begin = vehicle + 408 + 8 * first;
        uint32 end = vehicle + 408 + 8 * second;
        sint32 end_x = r_s16(end);
        sint32 begin_x = r_s16(begin);
        sint32 begin_y = r_s16(begin + 2);
        sint32 begin_z = r_s16(begin + 4);
        sint32 end_y = r_s16(end + 2);
        sint32 end_z = r_s16(end + 4);
        delta.vx = (end_x - begin_x) * 4096;
        delta.vy = (end_y - begin_y) * 4096;
        delta.vz = (end_z - begin_z) * 4096;
        uint32 length = sub_800146A4((const uint32 *)&delta.vx, (uint16 *)psx_addr(block + 2508, 6));
        w_u32(block + 2500, length);
        w_u8(block + 2504, edge < 4);
    }
    w_u32(vehicle + 3164, vehicle + 3164);
    for (uint32 joint = 0; joint < 4; ++joint)
    {
        uint32 block = vehicle + 16 * joint;
        uint32 first_index = r_u8(0x800896D4 + 2 * joint);
        w_u32(block + 3176, vehicle + 2508 + 24 * first_index);
        uint32 second_index = r_u8(0x800896D5 + 2 * joint);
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
uint32 sub_800206A8(uint32 vehicle, uint32 particle, uint32 normal_impulse, uint32 normal, sint32 surface)
{
    FUNCTION_MARKER(0x800206A8, "SCUS_942.49");
    uint32 mode = r_u32(vehicle + 3948);
    uint32 component = r_u32(particle + 80);
    uint32 inertia = vehicle + 3236 + 8 * mode;
    uint32 drive_impulse = 0;
    if (r_u8(component + 77))
    {
        if (mode != 1)
        {
            w_u32(component + 48, r_u32(component + 52 + 4 * mode));
            sint32 driving_force = r_s32(vehicle + 3288);
            sint32 scale = r_s32(inertia);
            uint32 driving = sub_80015684(driving_force, scale, 12);
            sint32 damping = r_s32(inertia + 4);
            sint32 rotation = r_s32(component + 40);
            uint32 loss = sub_80015684(damping, rotation, 12);
            drive_impulse = driving - loss;
            rotation = r_s32(component + 40);
            scale = r_s32(inertia);
            uint32 expected = sub_80015684(rotation, scale, 12);
            uint32 actual = r_u32(component + 28);
            w_u32(component + 24, 12 * (expected - actual));
        }
        else
        {
            w_u32(component + 48, r_u32(component + 56));
            uint32 resource = r_u32(vehicle + 4040);
            sint32 rotation = r_s32(component + 28);
            sint32 mass = r_s32(resource + 28);
            uint32 loss = sub_80015684(mass, rotation, 12);
            uint32 driving = r_u32(vehicle + 3288);
            w_u32(component + 24, driving - loss);
        }
    }
    else
        w_u32(component + 48, r_u32(component + 56));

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
    if (r_u8(component + 76))
    {
        static_coefficient = r_u32(0x8008A370 + table_offset);
        sliding_coefficient = r_u32(0x8008A398 + table_offset);
        x = r_s16(component + 12);
        y = r_s16(component + 14);
        z = r_s16(component + 16);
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
    uint32 resource = r_u32(vehicle + 4040);
    sint32 material = r_s16(resource + 64);
    sliding_coefficient += material;
    static_coefficient += material;
    uint32 sliding_limit = sliding_coefficient * normal_impulse;
    uint32 static_limit = static_coefficient * normal_impulse;
    sub_8001560C((const uint16 *)&axis.vx, (const uint16 *)psx_addr(normal, 6), (uint16 *)&axis.vx);
    VectorNormalSS(&axis, &axis);
    sub_80013EC8(&axis.vx, (const sint16 *)psx_addr(normal, 6), &side.vx);
    sint32 radius = r_s16(component + 20);
    uint32 rotation = r_u32(component + 40);
    sint32 wheel_speed = rotation * radius;
    sub_800155A4((const uint32 *)psx_addr(particle + 32, 12), (const uint16 *)psx_addr(normal, 6), (uint32 *)&velocity.vx);
    sub_800148DC((uint32 *)&velocity.vx, (const uint16 *)&axis.vx, wheel_speed, 12);
    uint32 speed = sub_800146A4((const uint32 *)&velocity.vx, (uint16 *)&velocity_direction.vx);
    w_u32(particle + 96, speed);
    sub_800155A4((const uint32 *)psx_addr(particle + 44, 12), (const uint16 *)psx_addr(normal, 6), (uint32 *)&force.vx);
    sint32 angular_velocity = r_s32(component + 40);
    uint32 resistance;
    if (angular_velocity)
    {
        uint32 sign = angular_velocity > 0 ? 1 : -1;
        uint32 capacity = r_u32(component + 32);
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
        sint32 capacity = r_s32(component + 32);
        uint32 demand = drive_impulse + projection;
        uint32 magnitude = (sint32)demand < 0 ? 0 - demand : demand;
        if (capacity >= (sint32)magnitude)
        {
            w_u32(component + 36, 0);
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
    radius = r_s16(component + 20);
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
        radius = r_s16(component + 20);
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
        radius = r_s16(component + 20);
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
        radius = r_s16(component + 20);
        w_u32(component + 36, drive_impulse + trial_axis * radius);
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
    radius = r_s16(component + 20);
    w_u32(component + 36, axis_force * radius);
    uint32 side_force = sub_80015684(trial_side, side_fraction, 18);
    if (extra_side)
    {
        side_force += sub_80015684(reversed_side, extra_side, 18);
        side_fraction += extra_side;
    }
    sub_800148DC((uint32 *)psx_addr(particle + 44, 12), (const uint16 *)&side.vx, side_force, 12);
    radius = r_s16(component + 20);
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
        radius = r_s16(component + 20);
        sint32 spin = (uint32)third * radius;
        uint32 spin_correction = sub_80015684(spin, remaining_axis, 18);
        uint32 old_spin = r_u32(component + 36);
        uint32 remaining_side = 0x40000 - side_fraction;
        w_u32(component + 36, old_spin + spin_correction);
        uint32 side_correction = sub_80015684(adjusted_side, remaining_side, 18);
        sint32 scale = 0 - side_correction;
        return sub_800148DC((uint32 *)psx_addr(particle + 44, 12), (const uint16 *)&side.vx, scale, 12);
    }
    sub_800146A4((const uint32 *)&force.vx, (uint16 *)&direction.vx);
    sint32 sliding_scale = 0 - sliding_limit;
    sub_80014B6C((uint32 *)&trial.vx, (const uint16 *)&direction.vx, sliding_scale, 12);
    uint32 projection = sub_80013A90((const uint32 *)&trial.vx, (const uint16 *)&axis.vx);
    radius = r_s16(component + 20);
    sint32 spin = projection * radius;
    uint32 difference = axis_fraction - side_fraction;
    uint32 negative_part = (sint32)difference < 0 ? difference : 0;
    uint32 remaining = 0x40000 - (axis_fraction - negative_part);
    uint32 spin_correction = sub_80015684(spin, remaining, 18);
    uint32 old_spin = r_u32(component + 36);
    w_u32(component + 36, old_spin + drive_impulse + spin_correction);
    return sub_8001498C((uint32 *)psx_addr(particle + 44, 12), (const uint32 *)&trial.vx, remaining, 18);
}
