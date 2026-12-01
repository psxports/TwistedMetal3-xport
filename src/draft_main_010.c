#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Original SCUS_942.49 0x80018338, complete MIPS and pseudocode reviewed */
uint32 sub_80018338(uint32 vehicle)
{
    FUNCTION_MARKER(0x80018338, "SCUS_942.49");
    sub_8001A390(vehicle);
    uint32 reset_time = r_u32(vehicle + 4100);
    if (reset_time)
    {
        w_u32(vehicle + 4100, reset_time - 1);
        w_u32(vehicle + 3940, 15);
        w_u32(vehicle + 3932, 0);
        w_u32(vehicle + 3936, 0);
        w_u32(vehicle + 3956, 0);
        w_u32(vehicle + 3952, 0);
        w_u32(vehicle + 3960, 0);
        w_u32(vehicle + 3964, 0);
        w_u32(vehicle + 3996, 0xFFFFFFFF);
        w_u16(vehicle + 112, 0);
        w_u16(vehicle + 192, 0);
        w_u16(vehicle + 352, 0);
        w_u16(vehicle + 272, 0);
    }
    uint32 timer = r_u32(vehicle + 64);
    if (timer)
        w_u32(vehicle + 64, timer - 1);
    uint32 command = r_u32(vehicle + 3996);
    if (command != 0xFFFFFFFF)
    {
        uint32 player = r_u32(vehicle + 3924);
        uint32 name = r_u32(0x8007DEA0 + command * 28);
        sub_8004179C(player, 0x800896D0, name);
    }
    sub_8001F82C(vehicle);
    uint32 surfaces = r_u32(0x80089C94);
    for (uint32 i = 0; i < 8; ++i)
    {
        uint32 contact = vehicle + i * 112;
        if (r_s16(contact + 1684))
        {
            uint32 surface_id = r_u8(contact + 1687);
            sint32 surface_kind = r_s8(surfaces + (surface_id << 5));
            if (surface_kind == 7)
                return sub_800239C0(vehicle, 0, r_u32(vehicle + 4092), 0, 0x80087E88);
            if (surface_kind == 8)
            {
                sub_800239C0(vehicle, 0, 3, 0, 0x80087E98);
                break;
            }
        }
    }
    switch (r_u32(vehicle + 3928))
    {
        case 0:
            sub_80018054(vehicle);
            break;
        case 1:
            w_u32(vehicle + 4384, r_s16(vehicle + 114));
            break;
        case 3:
        case 5:
            w_u32(vehicle + 4384, r_s16(vehicle + 114) * 2);
            break;
        case 6:
        {
            uint32 time = r_u32(vehicle + 4384);
            if ((sint32)time > 0)
            {
                w_u32(vehicle + 3952, 0);
                w_u32(vehicle + 4384, time - 1);
            }
            else
            {
                uint32 item = r_u32(vehicle + 4392);
                if (item)
                {
                    do
                    {
                        uint32 next = r_u32(item + 4);
                        sub_8004A0F8(item);
                        item = next;
                    } while (item);
                    w_u32(vehicle + 4392, 0);
                }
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
    if (r_u32(vehicle + 3960) && r_s32(vehicle + 4076) > 0)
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
    uint32 firing = r_u32(vehicle + 3956);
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
            sub_8004A294(1, vehicle, vehicle + 4112, direction_address, speed_bits);
            uint32 sound = sub_80040DA8(vehicle, 8);
            if (sound)
                sub_8004A570(sound);
            uint32 sound_x = r_s16(vehicle + 4112);
            uint32 sound_y = r_s16(vehicle + 4114);
            uint32 sound_z = r_s16(vehicle + 4116);
            sub_8004A294(22, 8, 15, vehicle, sound_x, sound_y, sound_z, 1780, 132);
            if (r_s8(vehicle + 3328) == 1)
                sub_80047364(r_u32(vehicle + 3924), 0);
        }
    }
    uint32 slot = vehicle + (r_u32(vehicle + 3968) << 4);
    if (r_s16(slot + 4126) > 0 && !sub_80033CFC(vehicle))
    {
        slot = vehicle + (r_u32(vehicle + 3968) << 4);
        uint32 time = r_u16(slot + 4126);
        w_u16(slot + 4126, time - 1);
    }
    else if (r_u32(vehicle + 3952))
    {
        slot = vehicle + (r_u32(vehicle + 3968) << 4);
        if (r_u32(slot + 4132))
        {
            if (r_s8(vehicle + 3328) == 1 && !r_s16(slot + 4120))
                sub_8004179C(r_u32(vehicle + 3924), 0x80087EA8);
            else
                sub_80033BCC(vehicle, 0);
            w_u32(vehicle + 3952, 0);
        }
    }
    command = r_u32(vehicle + 3996);
    if (command != 0xFFFFFFFF)
    {
        if (command == 1)
        {
            sub_80033754(vehicle, 3, 0);
            command = r_u32(vehicle + 3996);
        }
        if (command == 2)
        {
            slot = vehicle + (r_u32(vehicle + 3968) << 4);
            if (!r_u32(slot + 4132))
                sub_8004179C(r_u32(vehicle + 3924), 0x80087EB8);
            else if (!r_s16(slot + 4120))
                sub_8004179C(r_u32(vehicle + 3924), 0x80087ECC);
            else
                sub_80033BCC(vehicle, 1);
        }
        if (r_u32(vehicle + 3996) == 3)
            w_u32(vehicle + 64, 180);
        w_u32(vehicle + 3996, 0xFFFFFFFF);
    }
    uint32 recharge = r_u32(vehicle + 4084);
    sint32 maximum_recharge = r_s32(vehicle + 4088);
    recharge += 2;
    w_u32(vehicle + 4084, recharge);
    if (maximum_recharge < (sint32)recharge)
        w_u32(vehicle + 4084, maximum_recharge);
    if (r_u32(vehicle + 4056))
    {
        uint32 result = sub_800239C0(vehicle, 0, 5, 0, 0x80087EE0);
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
    sub_80033B38(vehicle);
    if (r_s32(vehicle + 4068) >= 33)
    {
        uint32 remaining;
        do
        {
            uint32 item = r_u32(vehicle + 4060);
            uint32 next = r_u32(item);
            sub_8004A570(item);
            remaining = r_u32(vehicle + 4068) - 1;
            w_u32(vehicle + 4068, remaining);
            w_u32(vehicle + 4060, next);
        } while ((sint32)remaining >= 33);
    }
    uint32 link = vehicle + 4380;
    if (r_u32(link))
    {
        do
        {
            uint32 item = r_u32(link);
            uint32 tick = sub_80039FC8();
            if (r_u32(item + 4) == tick)
                link = r_u32(link) + 8;
            else
            {
                item = r_u32(link);
                uint32 next = r_u32(item + 8);
                w_u32(link, next);
                sub_8004A0F8(item);
            }
        } while (r_u32(link));
    }
    uint32 x = r_u32(vehicle + 1580);
    uint32 y = r_u32(vehicle + 1584);
    uint32 z = r_u32(vehicle + 1588);
    w_u16(vehicle - 20, x);
    w_u16(vehicle - 18, y);
    w_u16(vehicle - 16, z);
    uint32 resource = r_u32(vehicle + 4040);
    uint32 factor = r_u32(vehicle + 4044);
    sint32 pitch_coefficient = r_s16(resource + 52);
    uint32 sound = r_u32(vehicle + 4376);
    uint32 pitch_base = r_u16(resource + 50);
    sint32 pitch_delta = (sint32)(factor * (uint32)pitch_coefficient + 2048) >> 12;
    sub_80038AFC(sound, pitch_base + pitch_delta);
    resource = r_u32(vehicle + 4040);
    factor = r_u32(vehicle + 4044);
    sint32 volume_coefficient = r_s16(resource + 58);
    sound = r_u32(vehicle + 4376);
    uint32 volume_base = r_u16(resource + 56);
    sint32 volume_delta = (sint32)(factor * (uint32)volume_coefficient + 2048) >> 12;
    return sub_80038AE8(sound, volume_base + volume_delta);
}
