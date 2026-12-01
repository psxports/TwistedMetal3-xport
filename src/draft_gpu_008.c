#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Update steering, drive forces and particle contacts */
uint32 sub_8001FDCC(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001FDCC, "SCUS_942.49");
    if (!r_u32(vehicle + 3964))
    {
        uint32 resource = r_u32(vehicle + 4040);
        uint32 setting = r_u32(vehicle + 3940);
        uint32 gain = r_u32(resource + 40);
        uint32 base = r_u32(resource + 32);
        uint32 product = ((gain * setting) << 2) + 32;
        uint32 force = base + ((sint32)product >> 6);
        w_u32(vehicle + 3292, force);
        w_u32(vehicle + 340, force);
        w_u32(vehicle + 260, force);
        w_u32(vehicle + 180, force);
        w_u32(vehicle + 100, force);
    }
    else
    {
        uint32 resource = r_u32(vehicle + 4040);
        w_u32(vehicle + 348, 0);
        w_u32(vehicle + 268, 0);
        uint32 base = r_u32(resource + 32);
        uint32 gain = r_u32(resource + 40);
        uint32 force = base + gain;
        w_u32(vehicle + 340, force);
        w_u32(vehicle + 260, force);
    }
    uint32 turn = r_u32(vehicle + 3932);
    uint32 brake = r_u32(vehicle + 3936);
    uint32 turn_product = turn * 10059776 + 131072;
    sint32 steering = (sint32)turn_product >> 18;
    if (turn && !brake && (r_u16(vehicle + 1684) & 1) && (r_u16(vehicle + 1796) & 1) && (r_u16(vehicle + 1908) & 1) && (r_u16(vehicle + 2020) & 1))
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
            brake = 5;
    }
    w_u16(vehicle + 194, steering);
    w_u16(vehicle + 114, steering);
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
    w_u16(vehicle + 80, rotated_x);
    w_u16(vehicle + 82, rotated_y);
    w_u16(vehicle + 84, rotated_z);
    sint32 wheel_x = r_s16(vehicle + 80);
    sint32 wheel_y = r_s16(vehicle + 82);
    w_u16(vehicle + 160, wheel_x);
    w_u16(vehicle + 162, wheel_y);
    w_u16(vehicle + 164, rotated_z);
    uint32 resource = r_u32(vehicle + 4040);
    uint32 drive_force = r_u32(vehicle + 3284);
    uint32 base_force = r_u32(resource + 20);
    uint32 blend = (((drive_force - base_force) * brake) << 2) + 32;
    uint32 drive_mode = r_u32(vehicle + 3996);
    w_u32(vehicle + 3288, base_force + ((sint32)blend >> 6));
    if (!drive_mode)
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
                uint32 player = r_u32(vehicle + 3924);
                sub_8004179C(player, 0x80087FB4, 0);
            }
            else
            {
                uint32 wheels = 0;
                for (uint32 component = 0; component < 4; ++component)
                    if (r_u32(vehicle + 72 + 80 * component))
                        ++wheels;
                sint32 grounded = wheels / 2;
                uint32 player = r_u32(vehicle + 3924);
                if (grounded == 1)
                    sub_8004179C(player, 0x80087FCC);
                else
                    sub_8004179C(player, 0x80087FE8, grounded);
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
            if (r_s8(vehicle + 3328) == 1)
            {
                uint32 player = r_u32(vehicle + 3924);
                sub_80047364(player, 19);
            }
        }
    }
    if (r_u32(vehicle + 3960))
    {
        sint32 energy = r_s32(vehicle + 4076);
        if (energy > 0)
        {
            if (r_s8(vehicle + 3328) == 1)
                w_u32(vehicle + 4076, energy - 20);
            if (r_s32(vehicle + 4076) < 0)
            {
                uint32 player = r_u32(vehicle + 3924);
                w_u32(vehicle + 4076, 0);
                sub_8004179C(player, 0x80088008);
            }
            else
            {
                sub_80018C38(vehicle);
                resource = r_u32(vehicle + 4040);
                sint32 force = r_s32(vehicle + 3284);
                sint32 gain = r_s16(resource + 422);
                uint32 turbo_force = sub_80015684(force, gain, 12);
                sint32 player_kind = r_s8(vehicle + 3328);
                w_u32(vehicle + 3288, turbo_force);
                if (player_kind == 1)
                {
                    uint32 player = r_u32(vehicle + 3924);
                    sub_80047364(player, 20);
                }
            }
        }
    }
    sub_8001FA88(vehicle);
    uint32 end = r_u32(vehicle + 2488);
    uint32 particle = vehicle + 1592;
    if (particle >= end)
        return 0x80090000;
    do
    {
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
            uint32 surfaces = r_u32(0x80089C94);
            sint32 surface = r_s8(surfaces + 32 * surface_index);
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
            uint32 surfaces = r_u32(0x80089C94);
            sint32 surface = r_s8(surfaces + 32 * surface_index);
            uint32 fifth = r_u32(0x8008A348 + 4 * surface);
            uint32 fourth = r_u32(0x8008A2F8 + 4 * surface);
            sub_800203D8(particle, particle + 84, reflection, fourth, fifth);
            reflection = 0;
            w_u16(particle + 84, 0);
            w_u16(particle + 86, 0);
            w_u16(particle + 88, 0);
        }
        if (r_u32(particle + 80))
        {
            uint32 surface_index = r_u8(particle + 95);
            uint32 surfaces = r_u32(0x80089C94);
            sint32 surface = r_s8(surfaces + 32 * surface_index);
            sub_800206A8(vehicle, particle, reflection, particle + 84, surface);
        }
        end = r_u32(vehicle + 2488);
        particle += 112;
    } while (particle < end);
    return 0;
}
