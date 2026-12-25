#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Update steering, drive forces and particle contacts */
uint32 vehicle_apply_drive_forces(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001FDCC, "SCUS_942.49");
    if (!vehicle->vehicle.input.handbrake)
    {
        uint32 setting = vehicle->vehicle.input.brake;
        uint32 gain = vehicle->vehicle.profile->brake_gain;
        uint32 base = vehicle->vehicle.profile->brake_base;
        uint32 product = ((gain * setting) << 2) + 32;
        uint32 force = base + ((sint32)product >> 6);
        vehicle->vehicle.brake_force = force;
        vehicle->vehicle.wheels[3].brake = force;
        vehicle->vehicle.wheels[2].brake = force;
        vehicle->vehicle.wheels[1].brake = force;
        vehicle->vehicle.wheels[0].brake = force;
    }
    else
    {
        vehicle->vehicle.wheels[3].rotation = 0;
        vehicle->vehicle.wheels[2].rotation = 0;
        uint32 base = vehicle->vehicle.profile->brake_base;
        uint32 gain = vehicle->vehicle.profile->brake_gain;
        uint32 force = base + gain;
        vehicle->vehicle.wheels[3].brake = force;
        vehicle->vehicle.wheels[2].brake = force;
    }
    uint32 turn = vehicle->vehicle.input.steering;
    uint32 throttle = vehicle->vehicle.input.throttle;
    uint32 turn_product = turn * 10059776 + 131072;
    sint32 steering = (sint32)turn_product >> 18;
    if (turn && !throttle && (r_u16(vehicle + 1684) & 1) && (r_u16(vehicle + 1796) & 1) && (r_u16(vehicle + 1908) & 1) && (r_u16(vehicle + 2020) & 1))
    {
        VECTOR delta = {0};
        uint32 x = r_u32(vehicle + 1556);
        uint32 y = r_u32(vehicle + 1560);
        uint32 old_x = r_u32(vehicle + 1568);
        uint32 z = r_u32(vehicle + 1564);
        uint32 old_y = r_u32(vehicle + 1572);
        uint32 old_z = r_u32(vehicle + 1576);
        delta.vx = x - old_x;
        delta.vy = y - old_y;
        delta.vz = z - old_z;
        sint32 speed = sub_80013E98(&delta);
        if (speed < 65)
            throttle = 5;
    }
    vehicle->vehicle.wheels[1].steering = steering;
    vehicle->vehicle.wheels[0].steering = steering;
    sint32 sine;
    sint32 table_word;
    if (steering >= 0)
    {
        uint32 address = 0x80081E38 + 4 * steering;
        sine = r_s16(address);
        table_word = r_s32(address);
    }
    else
    {
        uint32 address = 0x80081E38 - 4 * steering;
        table_word = r_s32(address);
        sine = -r_s16(address);
    }
    SVECTOR wheel_direction = {0};
    VECTOR rotated = {0};
    wheel_direction.vx = sine;
    wheel_direction.vz = table_word >> 16;
    ApplyMatrix((MATRIX *)psx_addr(vehicle + 1536, sizeof(MATRIX)), &wheel_direction, &rotated);
    uint32 rotated_x = rotated.vx;
    uint32 rotated_y = rotated.vy;
    uint32 rotated_z = rotated.vz;
    vehicle->vehicle.wheels[0].direction[0] = rotated_x;
    vehicle->vehicle.wheels[0].direction[1] = rotated_y;
    vehicle->vehicle.wheels[0].direction[2] = rotated_z;
    sint32 wheel_x = vehicle->vehicle.wheels[0].direction[0];
    sint32 wheel_y = vehicle->vehicle.wheels[0].direction[1];
    vehicle->vehicle.wheels[1].direction[0] = wheel_x;
    vehicle->vehicle.wheels[1].direction[1] = wheel_y;
    vehicle->vehicle.wheels[1].direction[2] = rotated_z;
    uint32 drive_force = (uint32)vehicle->vehicle.profile->drive_force;
    uint32 base_force = vehicle->vehicle.profile->base_force;
    uint32 blend = (((drive_force - base_force) * throttle) << 2) + 32;
    uint32 drive_mode = vehicle->vehicle.input.command;
    vehicle->vehicle.traction = base_force + ((sint32)blend >> 6);
    if (drive_mode == COMMAND_JUMP)
    {
        uint32 first_contact = r_u16(vehicle + 1684);
        uint32 second_contact = r_u16(vehicle + 1796);
        uint32 third_contact = r_u16(vehicle + 1908);
        uint32 fourth_contact = r_u16(vehicle + 2020);
        uint32 contacts = (first_contact & 1) + (second_contact & 1) + (third_contact & 1) + (fourth_contact & 1);
        if (contacts < 3)
        {
            if (!contacts)
            {
                uint32 player = vehicle->vehicle.player;
                hud_message(player, "NO WHEELS ON THE GROUND");
            }
            else
            {
                uint32 wheels = 0;
                for (uint32 component = 0; component < 4; ++component)
                {
                    if (vehicle->vehicle.wheels[component].group)
                        ++wheels;
                }
                sint32 grounded = wheels / 2;
                uint32 player = vehicle->vehicle.player;
                if (grounded == 1)
                    hud_message(player, "ONLY 1 WHEEL ON THE GROUND");
                else
                    hud_message(player, "ONLY %d WHEELS ON THE GROUND", grounded);
            }
        }
        else
        {
            SVECTOR down = {0};
            sint32 x = r_s16(vehicle + 1538);
            sint32 y = r_s16(vehicle + 1544);
            sint32 z = r_s16(vehicle + 1550);
            down.vx = -x;
            down.vy = -y;
            down.vz = -z;
            for (uint32 point = 0; point < 8; ++point)
            {
                uint32 particle = vehicle + 1592 + 112 * point;
                uint32 mass = r_u32(particle);
                sint32 force = mass * 36800;
                sub_800148DC((uint32 *)psx_addr(particle + 44, 12), (const uint16 *)&down.vx, force, 12);
            }
            if (vehicle->vehicle.role == 1)
            {
                uint32 player = vehicle->vehicle.player;
                pad_player_feedback(player, 19);
            }
        }
    }
    if (vehicle->vehicle.input.turbo)
    {
        sint32 energy = (sint32)vehicle->vehicle.turbo_energy;
        if (energy > 0)
        {
            if (vehicle->vehicle.role == 1)
                vehicle->vehicle.turbo_energy = energy - 20;
            if ((sint32)vehicle->vehicle.turbo_energy < 0)
            {
                uint32 player = vehicle->vehicle.player;
                vehicle->vehicle.turbo_energy = 0;
                hud_message(player, "RAN OUT OF TURBO ENERGY");
            }
            else
            {
                sub_80018C38(vehicle);
                sint32 force = vehicle->vehicle.profile->drive_force;
                sint32 gain = vehicle->vehicle.profile->turbo_gain;
                uint32 turbo_force = sub_80015684(force, gain, 12);
                sint32 player_kind = vehicle->vehicle.role;
                vehicle->vehicle.traction = turbo_force;
                if (player_kind == 1)
                {
                    uint32 player = vehicle->vehicle.player;
                    pad_player_feedback(player, 20);
                }
            }
        }
    }
    sub_8001FA88(vehicle);
    for (uint32 i = 0; i < 8; ++i)
    {
        uint32 particle = vehicle + 1592 + 112 * i;
        uint32 x = r_u32(particle + 44);
        uint32 extra_x = r_u32(particle + 68);
        uint32 z = r_u32(particle + 52);
        uint32 extra_z = r_u32(particle + 76);
        uint32 gravity = r_u32(particle + 100);
        uint32 y = r_u32(particle + 48);
        uint32 extra_y = r_u32(particle + 72);
        sint32 contact = r_s16(particle + 92);
        w_u32(particle + 44, x + extra_x);
        w_u32(particle + 52, z + extra_z);
        y += gravity;
        w_u32(particle + 48, y);
        w_u32(particle + 48, y + extra_y);
        if (contact)
        {
            uint32 surface_index = r_u8(particle + 95);
            if ((uint32)surface_index >= terrain.material_count)
                draft_unimplemented("Invalid surface material");
            sint32 surface = terrain.materials[surface_index].kind;
            uint32 friction = r_u32(0x8008A3C0 + 4 * surface);
            if (friction)
            {
                sint32 scale = 0 - friction;
                sub_8001498C((uint32 *)psx_addr(particle + 44, 12), (const uint32 *)psx_addr(particle + 32, 12), scale, 12);
            }
        }
        sint32 projection = sub_80013A90((const uint32 *)psx_addr(particle + 44, 12), (const uint16 *)psx_addr(particle + 84, 6));
        sint32 reflection = projection <= 0 ? -((projection + 2048) >> 12) : 0;
        if (r_u16(particle + 92) & 2)
        {
            uint32 surface_index = r_u8(particle + 95);
            if ((uint32)surface_index >= terrain.material_count)
                draft_unimplemented("Invalid surface material");
            sint32 surface = terrain.materials[surface_index].kind;
            uint32 fifth = r_u32(0x8008A348 + 4 * surface);
            uint32 fourth = r_u32(0x8008A2F8 + 4 * surface);
            sub_800203D8(particle, particle + 84, reflection, fourth, fifth);
            reflection = 0;
            w_u16(particle + 84, 0);
            w_u16(particle + 86, 0);
            w_u16(particle + 88, 0);
        }
        if (i < 4)
        {
            uint32 surface_index = r_u8(particle + 95);
            if ((uint32)surface_index >= terrain.material_count)
                draft_unimplemented("Invalid surface material");
            sint32 surface = terrain.materials[surface_index].kind;
            vehicle_apply_wheel_friction(vehicle, &vehicle->vehicle.wheels[i], particle, reflection, particle + 84, surface);
        }
    }
    return 0;
}
