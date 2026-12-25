#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Original SCUS_942.49 0x80018338, complete MIPS and pseudocode reviewed */
uint32 vehicle_update(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80018338, "SCUS_942.49");
    vehicle_update_controller(vehicle);
    uint32 reset_time = r_u32(vehicle + 4100);
    if (reset_time)
    {
        w_u32(vehicle + 4100, reset_time - 1);
        vehicle->vehicle.input.brake = 15;
        vehicle->vehicle.input.steering = 0;
        vehicle->vehicle.input.throttle = 0;
        vehicle->vehicle.input.fire_guns = 0;
        vehicle->vehicle.input.fire_weapon = 0;
        vehicle->vehicle.input.turbo = 0;
        vehicle->vehicle.input.handbrake = 0;
        vehicle->vehicle.input.command = 0xFFFFFFFF;
        vehicle->vehicle.wheels[0].phase = 0;
        vehicle->vehicle.wheels[1].phase = 0;
        vehicle->vehicle.wheels[3].phase = 0;
        vehicle->vehicle.wheels[2].phase = 0;
    }
    uint32 timer = r_u32(vehicle + 64);
    if (timer)
        w_u32(vehicle + 64, timer - 1);
    uint32 command = vehicle->vehicle.input.command;
    if (command != 0xFFFFFFFF)
    {
        uint32 player = vehicle->vehicle.player;
        hud_message(player, "%s!", vehicle_commands[command].name);
    }
    vehicle_update_motion(vehicle);
    for (uint32 i = 0; i < 8; ++i)
    {
        uint32 contact = vehicle + i * 112;
        if (r_s16(contact + 1684))
        {
            uint32 surface_id = r_u8(contact + 1687);
            if ((uint32)surface_id >= terrain.material_count)
                draft_unimplemented("Invalid surface material");
            sint32 surface_kind = terrain.materials[surface_id].kind;
            if (surface_kind == 7)
                return vehicle_apply_damage(vehicle, 0, r_u32(vehicle + 4092), 0, "FELL TO DEATH");
            if (surface_kind == 8)
            {
                vehicle_apply_damage(vehicle, 0, 3, 0, "MELTED TO DEATH");
                break;
            }
        }
    }
    switch (vehicle->vehicle.type)
    {
        case 0:
            sub_80018054(vehicle);
            break;
        case 1:
            w_u32(vehicle + 4384, vehicle->vehicle.wheels[0].steering);
            break;
        case 3:
        case 5:
            w_u32(vehicle + 4384, vehicle->vehicle.wheels[0].steering * 2);
            break;
        case 6:
        {
            uint32 time = r_u32(vehicle + 4384);
            if ((sint32)time > 0)
            {
                vehicle->vehicle.input.fire_weapon = 0;
                w_u32(vehicle + 4384, time - 1);
            }
            else
            {
                HIT_TARGET *item = vehicle->vehicle.hits;
                while (item)
                {
                    HIT_TARGET *next = item->next;
                    heap_release(item);
                    item = next;
                }
                vehicle->vehicle.hits = NULL;
            }
            break;
        }
        case 8:
        {
            uint32 time = r_u32(vehicle + 4388) - 1;
            w_u32(vehicle + 4388, time);
            if ((sint32)time <= 0)
            {
                uint32 frame = r_u32(vehicle + 4384);
                w_u32(vehicle + 4388, 3);
                frame += 1;
                w_u32(vehicle + 4384, frame);
                if ((sint32)frame >= 2)
                    w_u32(vehicle + 4384, 0);
            }
            break;
        }
        case 11:
        {
            uint32 phase = r_u32(vehicle + 4384);
            uint32 time = r_u32(vehicle + 4392) - 1;
            w_u32(vehicle + 4384, (phase + 17) & 4095);
            w_u32(vehicle + 4392, time);
            if ((sint32)time <= 0)
            {
                uint32 frame = r_u32(vehicle + 4388);
                w_u32(vehicle + 4392, 3);
                frame += 1;
                w_u32(vehicle + 4388, frame);
                if ((sint32)frame >= 2)
                    w_u32(vehicle + 4388, 0);
            }
            break;
        }
        default:
            break;
    }
    if (vehicle->vehicle.input.turbo && (sint32)vehicle->vehicle.turbo_energy > 0)
    {
        uint32 x = r_u32(vehicle + 1556);
        uint32 y = r_u32(vehicle + 1560);
        uint32 z = r_u32(vehicle + 1564);
        sint16 position[4] = {0};
        position[0] = x;
        position[2] = z;
        position[1] = y;
        sub_800276AC(draft_local_address(position, sizeof(position)), 2, 100, 0, 0, -2);
    }
    uint32 firing = vehicle->vehicle.input.fire_guns;
    w_u16(vehicle + 4118, 0);
    if (!firing)
        w_u16(vehicle + 4110, 0);
    else
    {
        sint32 cooldown = r_s16(vehicle + 4110);
        uint32 cooldown_bits = r_u16(vehicle + 4110);
        if (cooldown > 0)
            w_u16(vehicle + 4110, cooldown_bits - 1);
        else
        {
            sint32 side = r_s16(vehicle + 4108);
            w_u16(vehicle + 4118, 1);
            uint32 gun;
            if (!side)
            {
                gun = 7;
                sub_80026B88(vehicle, 0, (SVECTOR *)psx_addr(vehicle + 4112, sizeof(SVECTOR)));
                w_u16(vehicle + 4108, 1);
            }
            else
            {
                gun = 6;
                sub_80026B88(vehicle, 1, (SVECTOR *)psx_addr(vehicle + 4112, sizeof(SVECTOR)));
                w_u16(vehicle + 4108, 0);
            }
            sint16 direction[4] = {0};
            sint16 x = r_s16(vehicle + 1540);
            sint16 y = r_s16(vehicle + 1546);
            sint16 z = r_s16(vehicle + 1552);
            w_u16(vehicle + 4110, 3);
            direction[0] = x;
            direction[1] = y;
            direction[2] = z;
            uint32 direction_address = draft_local_address(direction, sizeof(direction));
            uint32 projection = sub_80013A90((const uint32 *)psx_addr(vehicle + gun * 112 + 1624, 12), (const uint16 *)direction);
            sint32 speed = ((sint32)(projection + 2048) >> 12) + 6144;
            uint32 speed_bits = speed;
            object_create(1, (const uint32[]){vehicle, vehicle + 4112, direction_address, speed_bits});
            GAME_OBJECT *sound = sound_find(vehicle, 8);
            if (sound)
                object_request_removal(sound);
            uint32 sound_x = r_s16(vehicle + 4112);
            uint32 sound_y = r_s16(vehicle + 4114);
            uint32 sound_z = r_s16(vehicle + 4116);
            object_create(22, &(const SOUND_SPAWN){.sample = 8, .flags = 15, .owner = vehicle, .position = {sound_x, sound_y, sound_z}, .pitch = 1780, .volume = 132});
            if (vehicle->vehicle.role == 1)
                pad_player_feedback(vehicle->vehicle.player, 0);
        }
    }
    uint32 slot = vehicle + (vehicle->vehicle.input.weapon << 4);
    if (r_s16(slot + 4126) > 0 && !sub_80033CFC(vehicle))
    {
        slot = vehicle + (vehicle->vehicle.input.weapon << 4);
        uint32 time = r_u16(slot + 4126);
        w_u16(slot + 4126, time - 1);
    }
    else if (vehicle->vehicle.input.fire_weapon)
    {
        slot = vehicle + (vehicle->vehicle.input.weapon << 4);
        if (r_u32(slot + 4132))
        {
            if (vehicle->vehicle.role == 1 && !r_s16(slot + 4120))
                hud_message(vehicle->vehicle.player, "EMPTY INVENTORY");
            else
                vehicle_fire_weapon(vehicle, 0);
            vehicle->vehicle.input.fire_weapon = 0;
        }
    }
    command = vehicle->vehicle.input.command;
    if (command != 0xFFFFFFFF)
    {
        if (command == COMMAND_FREEZE)
        {
            sub_80033754(vehicle, 3, 0);
            command = vehicle->vehicle.input.command;
        }
        if (command == COMMAND_REAR_ATTACK)
        {
            slot = vehicle + (vehicle->vehicle.input.weapon << 4);
            if (!r_u32(slot + 4132))
                hud_message(vehicle->vehicle.player, "WEAPON DOESN'T FIRE");
            else if (!r_s16(slot + 4120))
                hud_message(vehicle->vehicle.player, "NONE IN INVENTORY");
            else
                vehicle_fire_weapon(vehicle, 1);
        }
        if (vehicle->vehicle.input.command == 3)
            w_u32(vehicle + 64, 180);
        vehicle->vehicle.input.command = 0xFFFFFFFF;
    }
    uint32 recharge = vehicle->vehicle.command_energy;
    sint32 maximum_recharge = (sint32)vehicle->vehicle.command_capacity;
    recharge += 2;
    vehicle->vehicle.command_energy = recharge;
    if (maximum_recharge < (sint32)recharge)
        vehicle->vehicle.command_energy = maximum_recharge;
    if (r_u32(vehicle + 4056))
    {
        uint32 result = vehicle_apply_damage(vehicle, 0, 5, 0, "BURNED TO DEATH");
        if (!result)
            return result;
        uint32 sound = r_u32(vehicle + 4052);
        uint32 x = r_u32(vehicle + 1580);
        uint32 y = r_u32(vehicle + 1584);
        uint32 z = r_u32(vehicle + 1588);
        w_u16(sound - 20, x);
        w_u16(sound - 18, y);
        w_u16(sound - 16, z);
        w_u32(vehicle + 4056, 0);
    }
    else
        w_u32(vehicle + 4052, 0);
    vehicle_recharge_special(vehicle);
    while ((sint32)vehicle->vehicle.skid_count >= 33)
    {
        GAME_OBJECT *item = vehicle->vehicle.skid_head;
        GAME_OBJECT *next = item->skid.next;
        object_request_removal(item);
        --vehicle->vehicle.skid_count;
        vehicle->vehicle.skid_head = next;
    }
    VEHICLE_CONTACT **link = &vehicle->vehicle.contacts;
    while (*link)
    {
        VEHICLE_CONTACT *item = *link;
        if (item->iteration == match_get_iteration())
            link = &item->next;
        else
        {
            *link = item->next;
            heap_release(item);
        }
    }
    uint32 x = r_u32(vehicle + 1580);
    uint32 y = r_u32(vehicle + 1584);
    uint32 z = r_u32(vehicle + 1588);
    vehicle->position[0] = (sint16)x;
    vehicle->position[1] = (sint16)y;
    vehicle->position[2] = (sint16)z;
    uint32 factor = vehicle->vehicle.travel;
    sint32 pitch_coefficient = vehicle->vehicle.profile->pitch_gain;
    GAME_OBJECT *sound = vehicle->vehicle.engine_sound;
    uint32 pitch_base = vehicle->vehicle.profile->pitch_base;
    sint32 pitch_delta = (sint32)(factor * (uint32)pitch_coefficient + 2048) >> 12;
    sound_set_pitch(sound, pitch_base + pitch_delta);
    factor = vehicle->vehicle.travel;
    sint32 volume_coefficient = vehicle->vehicle.profile->volume_gain;
    sound = vehicle->vehicle.engine_sound;
    uint32 volume_base = vehicle->vehicle.profile->volume_base;
    sint32 volume_delta = (sint32)(factor * (uint32)volume_coefficient + 2048) >> 12;
    return sound_set_volume(sound, volume_base + volume_delta);
}
