#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Original SCUS_942.49 0x80018D60, complete MIPS and pseudocode reviewed */
uint32 sub_80018D60(uint32 vehicle)
{
    FUNCTION_MARKER(0x80018D60, "SCUS_942.49");
    uint32 player = r_u32(vehicle + 3924);
    uint32 input = 0x800D1D00 + player * 24;
    uint32 profile = r_u8(input + 13);
    uint32 settings = 0x800D2F8C + player * 144 + profile * 38;
    uint32 kind = r_u8(input + 12);
    uint32 control = vehicle + 3932;
    if (kind == 35)
    {
        sint32 center = r_u8(settings + 26);
        sint32 axis = r_u8(input + 2);
        sint32 deadzone = r_u8(settings + 27);
        sint32 offset = axis - center;
        sint32 magnitude = offset < 0 ? -offset : offset;
        offset = magnitude <= deadzone ? 0 : offset - (offset > 0 ? deadzone : -deadzone);
        sint32 coefficient = r_s16(control + 46);
        sint32 steering = (offset * coefficient + 2048) >> 12;
        w_u32(control, steering);
        steering = steering < -16 ? -16 : steering > 16 ? 16 : steering;
        w_u32(control, steering);
        uint32 brake_axis;
        uint32 acceleration_axis;
        if (r_s16(settings) == 1)
        {
            brake_axis = r_u8(input + 4);
            acceleration_axis = r_u8(input + 3);
        }
        else
        {
            brake_axis = r_u8(input + 3);
            acceleration_axis = r_u8(input + 4);
        }
        if (!(r_u8(control + 45) & 4))
        {
            coefficient = r_s16(control + 50);
            sint32 brake = ((sint32)brake_axis * coefficient + 2048) >> 12;
            w_u32(control + 4, brake);
            if (brake >= 16)
                w_u32(control + 4, 15);
            uint32 flags = r_u8(control + 45) & 243;
            uint32 value = r_u32(control + 4);
            w_u8(control + 45, flags);
            if (value)
                w_u8(control + 45, flags | 8);
        }
        coefficient = r_s16(control + 56);
        sint32 acceleration = ((sint32)acceleration_axis * coefficient + 2048) >> 12;
        w_u32(control + 8, acceleration);
        if (acceleration >= 16)
            w_u32(control + 8, 15);
    }
    else if (kind == 115)
    {
        if (!(r_u8(control + 45) & 1))
        {
            sint32 center = r_u8(settings + 32);
            sint32 axis = r_u8(input + 4);
            sint32 deadzone = r_u8(settings + 33);
            sint32 offset = axis - center;
            sint32 magnitude = offset < 0 ? -offset : offset;
            offset = magnitude <= deadzone ? 0 : offset - (offset > 0 ? deadzone : -deadzone);
            sint32 coefficient = r_s16(control + 48);
            sint32 steering = (offset * coefficient + 2048) >> 12;
            w_u32(control, steering);
            steering = steering < -16 ? -16 : steering > 16 ? 16 : steering;
            uint32 flags = r_u8(control + 45);
            w_u32(control, steering);
            flags &= 252;
            w_u8(control + 45, flags);
            if (steering)
                w_u8(control + 45, flags | 2);
        }
        if (!(r_u8(control + 45) & 4))
        {
            sint32 center_x = r_u8(settings + 26);
            sint32 axis_x = r_u8(input + 2);
            sint32 zone_x = r_u8(settings + 27);
            sint32 x = center_x - axis_x - zone_x;
            sint32 center_y = r_u8(settings + 29);
            sint32 axis_y = r_u8(input + 3);
            sint32 zone_y = r_u8(settings + 30);
            sint32 y = center_y - axis_y - zone_y;
            sint32 coefficient;
            sint32 value;
            if (x < y)
            {
                coefficient = r_s16(control + 54);
                value = y;
            }
            else
            {
                coefficient = r_s16(control + 52);
                value = x;
            }
            w_u32(control + 4, (value * coefficient + 2048) >> 12);
            sint32 brake = r_s32(control + 4);
            brake = brake < 0 ? 0 : brake >= 16 ? 15 : brake;
            uint32 flags = r_u8(control + 45);
            w_u32(control + 4, brake);
            flags &= 243;
            w_u8(control + 45, flags);
            if (brake)
                w_u8(control + 45, flags | 8);
        }
        if (!(r_u8(control + 45) & 16))
        {
            sint32 center_x = r_u8(settings + 26);
            sint32 axis_x = r_u8(input + 2);
            sint32 zone_x = r_u8(settings + 27);
            sint32 x = axis_x - center_x - zone_x;
            sint32 center_y = r_u8(settings + 29);
            sint32 axis_y = r_u8(input + 3);
            sint32 zone_y = r_u8(settings + 30);
            sint32 y = axis_y - center_y - zone_y;
            sint32 coefficient;
            sint32 value;
            if (x < y)
            {
                coefficient = r_s16(control + 60);
                value = y;
            }
            else
            {
                coefficient = r_s16(control + 58);
                value = x;
            }
            w_u32(control + 8, (value * coefficient + 2048) >> 12);
            sint32 acceleration = r_s32(control + 8);
            acceleration = acceleration < 0 ? 0 : acceleration >= 16 ? 15 : acceleration;
            uint32 flags = r_u8(control + 45);
            w_u32(control + 8, acceleration);
            flags &= 207;
            w_u8(control + 45, flags);
            if (acceleration)
                w_u8(control + 45, flags | 32);
        }
    }
    profile = r_u8(input + 13);
    settings = 0x800D2F8C + player * 144 + profile * 38;
    uint32 held = r_u16(input);
    uint32 mask = r_u16(settings + 12);
    uint32 handbrake = (held & mask) != 0;
    w_u32(control + 12, handbrake);
    kind = r_u8(input + 12);
    if (kind == 35)
    {
        if (!(r_u8(control + 45) & 8))
        {
            w_u32(control + 4, handbrake ? 15 : 0);
            uint32 flags = r_u8(control + 45) & 243;
            uint32 value = r_u32(control + 4);
            w_u8(control + 45, flags);
            if (value)
                w_u8(control + 45, flags | 4);
        }
    }
    else
    {
        if (kind == 65 || (kind == 115 && !(r_u8(control + 45) & 2)))
        {
            uint32 steering;
            uint32 difference;
            uint32 rate;
            sint32 direction;
            held = r_u16(input);
            mask = r_u16(settings + 2);
            if ((held & mask) && (sint32)(steering = r_u32(control)) <= 0)
            {
                difference = 0xFFFFFFF0 - steering;
                if ((sint32)steering > -16)
                {
                    rate = 1;
                    direction = -1;
                }
                else
                {
                    rate = 2;
                    direction = 1;
                }
            }
            else
            {
                held = r_u16(input);
                mask = r_u16(settings + 4);
                if ((held & mask) && (sint32)(steering = r_u32(control)) >= 0)
                {
                    difference = 16 - steering;
                    if ((sint32)steering < 16)
                    {
                        rate = 1;
                        direction = 1;
                    }
                    else
                    {
                        rate = 2;
                        direction = -1;
                    }
                }
                else
                {
                    steering = r_u32(control);
                    difference = 0 - steering;
                    direction = ((sint32)difference > 0) - ((sint32)difference < 0);
                    rate = 2;
                }
            }
            /* Preserve the original word masks even at INT_MIN */
            uint32 sign_mask = (sint32)difference >> 31;
            uint32 magnitude = (difference ^ sign_mask) - sign_mask;
            uint32 gap = rate - magnitude;
            uint32 gap_mask = (sint32)gap >> 31;
            uint32 amount = (gap & gap_mask) + magnitude;
            w_u32(control, steering + (uint32)direction * amount);
            uint32 flags = r_u8(control + 45) & 252;
            uint32 value = r_u32(control);
            w_u8(control + 45, flags);
            if (value)
                w_u8(control + 45, flags | 1);
            kind = r_u8(input + 12);
        }
        if (kind == 65 || (kind == 115 && !(r_u8(control + 45) & 8)))
        {
            held = r_u16(input);
            mask = r_u16(settings + 10);
            uint32 brake = 15;
            if (!(held & mask) && !r_u32(control + 12))
                brake = 0;
            w_u32(control + 4, brake);
            uint32 flags = r_u8(control + 45) & 243;
            uint32 value = r_u32(control + 4);
            w_u8(control + 45, flags);
            if (value)
                w_u8(control + 45, flags | 4);
        }
        kind = r_u8(input + 12);
        if (kind == 65 || (kind == 115 && !(r_u8(control + 45) & 32)))
        {
            held = r_u16(input);
            mask = r_u16(settings + 6);
            if (held & mask)
            {
                uint32 acceleration = r_u32(control + 8) + 1;
                w_u32(control + 8, acceleration);
                if ((sint32)acceleration >= 16)
                    w_u32(control + 8, 15);
            }
            else
                w_u32(control + 8, 0);
            uint32 flags = r_u8(control + 45) & 207;
            uint32 value = r_u32(control + 8);
            w_u8(control + 45, flags);
            if (value)
                w_u8(control + 45, flags | 16);
        }
    }
    uint32 pressed = r_u16(input + 8);
    mask = r_u16(settings + 12);
    if (pressed & mask)
        w_u32(control + 16, 0);
    if (r_u32(control + 12))
        w_u32(control + 16, 0);
    else if (!r_u32(control + 16))
        w_u32(control + 16, 2);
    held = r_u16(input);
    mask = r_u16(settings + 18);
    w_u32(control + 24, (held & mask) != 0);
    pressed = r_u16(input + 8);
    mask = r_u16(settings + 20);
    w_u32(control + 20, (pressed & mask) != 0);
    held = r_u16(input);
    mask = r_u16(settings + 22);
    if ((held & mask) && r_s32(vehicle + 4076) > 0)
        w_u32(control + 28, 1);
    else
    {
        if (held & mask)
        {
            pressed = r_u16(input + 8);
            if (pressed & mask)
                sub_8004179C(r_u32(vehicle + 3924), 0x80087EF0);
        }
        w_u32(control + 28, 0);
    }
    held = r_u16(input);
    mask = r_u16(settings + 8);
    w_u32(control + 32, (held & mask) != 0);
    pressed = r_u16(input + 8);
    mask = r_u16(settings + 14);
    if (pressed & mask)
        sub_80033A80(vehicle, 1);
    pressed = r_u16(input + 8);
    mask = r_u16(settings + 16);
    if (pressed & mask)
        sub_80033A80(vehicle, -1);
    w_u32(control + 64, 0xFFFFFFFF);
    if (r_u16(input + 8) && !r_u32(vehicle + 4100))
    {
        for (uint32 i = 0; i < 4; ++i)
        {
            uint32 old = control + i * 8;
            uint32 next = old + 8;
            uint32 buttons = r_u32(next + 68);
            uint32 tick = r_u32(next + 72);
            w_u32(old + 68, buttons);
            w_u32(old + 72, tick);
        }
        w_u16(control + 100, r_u16(input + 8));
        uint32 tick = sub_80039FC8();
        w_u32(control + 104, tick);
        uint32 pattern = 0;
        for (; pattern < 4; ++pattern)
        {
            uint32 descriptor = 0x8007DEA0 + pattern * 28;
            uint32 matched = 0;
            uint32 first = 0;
            uint32 index = 0;
            while (index < 5)
            {
                uint32 event = control + index * 8;
                uint32 buttons = r_u16(event + 68);
                uint32 expected = r_u16(descriptor + 16 + matched * 2);
                ++matched;
                if (buttons == expected)
                {
                    sint32 length = r_s32(descriptor + 12);
                    ++index;
                    if ((sint32)matched < length)
                        continue;
                    uint32 last_tick = r_u32(event + 72);
                    uint32 first_tick = r_u32(control + first * 8 + 72);
                    uint32 limit = r_u32(descriptor + 8);
                    if (limit >= last_tick - first_tick)
                    {
                        w_u32(control + 64, pattern);
                        goto command_found;
                    }
                }
                matched = 0;
                index = ++first;
            }
        }
    command_found:
        if (r_u32(control + 64) != 0xFFFFFFFF)
        {
            for (sint32 i = 4; i >= 0; --i)
                w_u16(control + 68 + i * 8, 0);
            uint32 descriptor = 0x8007DEA0 + pattern * 28;
            sint32 cost = r_s32(descriptor + 4);
            uint32 energy = r_u32(vehicle + 4084);
            if ((sint32)energy < cost)
            {
                w_u32(control + 64, 0xFFFFFFFF);
                uint32 message_player = r_u32(vehicle + 3924);
                uint32 name = r_u32(descriptor);
                sub_8004179C(message_player, 0x80087F08, name);
            }
            else
            {
                uint32 command = r_u32(control + 64);
                uint32 charge = r_u32(0x8007DEA0 + command * 28 + 4);
                w_u32(vehicle + 4084, energy - charge);
            }
        }
    }
    uint32 result = sub_8002D3B4(vehicle, (const MATRIX *)psx_addr(vehicle + 1536, sizeof(MATRIX)));
    w_u32(vehicle + 3684, result);
    return result;
}
