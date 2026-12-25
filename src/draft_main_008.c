#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* command records from SCUS_942.49 at 0x8007dea0 */
const VEHICLE_COMMAND vehicle_commands[COMMAND_COUNT] = {
    [COMMAND_JUMP] = {"JUMP", 400, 23, 3, {4096, 4096, 32768}},
    [COMMAND_FREEZE] = {"FREEZE", 1600, 23, 3, {32768, 8192, 4096}},
    [COMMAND_REAR_ATTACK] = {"REAR ATTACK", 200, 23, 3, {32768, 8192, 16384}},
    [COMMAND_INVISIBILITY] = {"INVISIBILITY", 1638, 23, 4, {4096, 16384, 32768, 8192}}
};

/* Original SCUS_942.49 0x80018D60, complete MIPS and pseudocode reviewed */
GAME_OBJECT *vehicle_read_controls(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80018D60, "SCUS_942.49");
    uint32 player = vehicle->vehicle.player;
    XASSERT(player < 8);
    const PAD_INPUT *input = &pad_inputs[player];
    uint32 profile = input->profile;
    XASSERT(profile < 3);
    const CONTROL_PROFILE *settings = &match_settings.players[player].controls.profiles[profile];
    uint32 kind = input->type;
    VEHICLE_INPUT *control = &vehicle->vehicle.input;
    if (kind == 35)
    {
        sint32 center = settings->axes[0].center;
        sint32 axis = input->axes[0];
        sint32 deadzone = settings->axes[0].deadzone;
        sint32 offset = axis - center;
        sint32 magnitude = offset < 0 ? -offset : offset;
        offset = magnitude <= deadzone ? 0 : offset - (offset > 0 ? deadzone : -deadzone);
        sint32 coefficient = control->twist_steering;
        sint32 steering = (offset * coefficient + 2048) >> 12;
        control->steering = steering;
        steering = steering < -16 ? -16 : steering > 16 ? 16 : steering;
        control->steering = steering;
        uint32 throttle_axis;
        uint32 brake_axis;
        if (settings->swap_pedals == 1)
        {
            throttle_axis = input->axes[2];
            brake_axis = input->axes[1];
        }
        else
        {
            throttle_axis = input->axes[1];
            brake_axis = input->axes[2];
        }
        if (!(control->axis_flags & 4))
        {
            coefficient = control->twist_throttle;
            sint32 throttle = ((sint32)throttle_axis * coefficient + 2048) >> 12;
            control->throttle = throttle;
            if (throttle >= 16)
                control->throttle = 15;
            uint32 flags = control->axis_flags & 243;
            uint32 value = control->throttle;
            control->axis_flags = (uint8)(flags);
            if (value)
                control->axis_flags = (uint8)(flags | 8);
        }
        coefficient = control->twist_brake;
        sint32 brake = ((sint32)brake_axis * coefficient + 2048) >> 12;
        control->brake = brake;
        if (brake >= 16)
            control->brake = 15;
    }
    else if (kind == 115)
    {
        if (!(control->axis_flags & 1))
        {
            sint32 center = settings->axes[2].center;
            sint32 axis = input->axes[2];
            sint32 deadzone = settings->axes[2].deadzone;
            sint32 offset = axis - center;
            sint32 magnitude = offset < 0 ? -offset : offset;
            offset = magnitude <= deadzone ? 0 : offset - (offset > 0 ? deadzone : -deadzone);
            sint32 coefficient = control->stick_steering;
            sint32 steering = (offset * coefficient + 2048) >> 12;
            control->steering = steering;
            steering = steering < -16 ? -16 : steering > 16 ? 16 : steering;
            uint32 flags = control->axis_flags;
            control->steering = steering;
            flags &= 252;
            control->axis_flags = (uint8)(flags);
            if (steering)
                control->axis_flags = (uint8)(flags | 2);
        }
        if (!(control->axis_flags & 4))
        {
            sint32 center_x = settings->axes[0].center;
            sint32 axis_x = input->axes[0];
            sint32 zone_x = settings->axes[0].deadzone;
            sint32 x = center_x - axis_x - zone_x;
            sint32 center_y = settings->axes[1].center;
            sint32 axis_y = input->axes[1];
            sint32 zone_y = settings->axes[1].deadzone;
            sint32 y = center_y - axis_y - zone_y;
            sint32 coefficient;
            sint32 value;
            if (x < y)
            {
                coefficient = control->stick_throttle_y;
                value = y;
            }
            else
            {
                coefficient = control->stick_throttle_x;
                value = x;
            }
            control->throttle = (value * coefficient + 2048) >> 12;
            sint32 throttle = (sint32)control->throttle;
            throttle = throttle < 0 ? 0 : throttle >= 16 ? 15 : throttle;
            uint32 flags = control->axis_flags;
            control->throttle = throttle;
            flags &= 243;
            control->axis_flags = (uint8)(flags);
            if (throttle)
                control->axis_flags = (uint8)(flags | 8);
        }
        if (!(control->axis_flags & 16))
        {
            sint32 center_x = settings->axes[0].center;
            sint32 axis_x = input->axes[0];
            sint32 zone_x = settings->axes[0].deadzone;
            sint32 x = axis_x - center_x - zone_x;
            sint32 center_y = settings->axes[1].center;
            sint32 axis_y = input->axes[1];
            sint32 zone_y = settings->axes[1].deadzone;
            sint32 y = axis_y - center_y - zone_y;
            sint32 coefficient;
            sint32 value;
            if (x < y)
            {
                coefficient = control->stick_brake_y;
                value = y;
            }
            else
            {
                coefficient = control->stick_brake_x;
                value = x;
            }
            control->brake = (value * coefficient + 2048) >> 12;
            sint32 brake = (sint32)control->brake;
            brake = brake < 0 ? 0 : brake >= 16 ? 15 : brake;
            uint32 flags = control->axis_flags;
            control->brake = brake;
            flags &= 207;
            control->axis_flags = (uint8)(flags);
            if (brake)
                control->axis_flags = (uint8)(flags | 32);
        }
    }
    profile = input->profile;
    settings = &match_settings.players[player].controls.profiles[profile];
    uint32 held = input->buttons;
    uint32 mask = settings->buttons[5];
    uint32 reverse = (held & mask) != 0;
    control->reverse = reverse;
    kind = input->type;
    if (kind == 35)
    {
        if (!(control->axis_flags & 8))
        {
            control->throttle = reverse ? 15 : 0;
            uint32 flags = control->axis_flags & 243;
            uint32 value = control->throttle;
            control->axis_flags = (uint8)(flags);
            if (value)
                control->axis_flags = (uint8)(flags | 4);
        }
    }
    else
    {
        if (kind == 65 || (kind == 115 && !(control->axis_flags & 2)))
        {
            uint32 steering;
            uint32 difference;
            uint32 rate;
            sint32 direction;
            held = input->buttons;
            mask = settings->buttons[0];
            if ((held & mask) && (sint32)(steering = control->steering) <= 0)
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
                held = input->buttons;
                mask = settings->buttons[1];
                if ((held & mask) && (sint32)(steering = control->steering) >= 0)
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
                    steering = control->steering;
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
            control->steering = steering + (uint32)direction * amount;
            uint32 flags = control->axis_flags & 252;
            uint32 value = control->steering;
            control->axis_flags = (uint8)(flags);
            if (value)
                control->axis_flags = (uint8)(flags | 1);
            kind = input->type;
        }
        if (kind == 65 || (kind == 115 && !(control->axis_flags & 8)))
        {
            held = input->buttons;
            mask = settings->buttons[4];
            uint32 throttle = 15;
            if (!(held & mask) && !control->reverse)
                throttle = 0;
            control->throttle = throttle;
            uint32 flags = control->axis_flags & 243;
            uint32 value = control->throttle;
            control->axis_flags = (uint8)(flags);
            if (value)
                control->axis_flags = (uint8)(flags | 4);
        }
        kind = input->type;
        if (kind == 65 || (kind == 115 && !(control->axis_flags & 32)))
        {
            held = input->buttons;
            mask = settings->buttons[2];
            if (held & mask)
            {
                uint32 brake = control->brake + 1;
                control->brake = brake;
                if ((sint32)brake >= 16)
                    control->brake = 15;
            }
            else
                control->brake = 0;
            uint32 flags = control->axis_flags & 207;
            uint32 value = control->brake;
            control->axis_flags = (uint8)(flags);
            if (value)
                control->axis_flags = (uint8)(flags | 16);
        }
    }
    uint32 pressed = input->pressed;
    mask = settings->buttons[5];
    if (pressed & mask)
        control->gear = 0;
    if (control->reverse)
        control->gear = 0;
    else if (!control->gear)
        control->gear = 2;
    held = input->buttons;
    mask = settings->buttons[8];
    control->fire_guns = (held & mask) != 0;
    pressed = input->pressed;
    mask = settings->buttons[9];
    control->fire_weapon = (pressed & mask) != 0;
    held = input->buttons;
    mask = settings->buttons[10];
    if ((held & mask) && (sint32)vehicle->vehicle.turbo_energy > 0)
        control->turbo = 1;
    else
    {
        if (held & mask)
        {
            pressed = input->pressed;
            if (pressed & mask)
                hud_message(vehicle->vehicle.player, "NO TURBO ENERGY LEFT");
        }
        control->turbo = 0;
    }
    held = input->buttons;
    mask = settings->buttons[3];
    control->handbrake = (held & mask) != 0;
    pressed = input->pressed;
    mask = settings->buttons[6];
    if (pressed & mask)
        vehicle_cycle_weapon(vehicle, 1);
    pressed = input->pressed;
    mask = settings->buttons[7];
    if (pressed & mask)
        vehicle_cycle_weapon(vehicle, -1);
    control->command = 0xFFFFFFFF;
    if (input->pressed && !r_u32(vehicle + 4100))
    {
        for (uint32 i = 0; i < 4; ++i)
        {
            control->history[i] = control->history[i + 1];
        }
        control->history[4].buttons = input->pressed;
        control->history[4].tick = match_get_iteration();
        for (uint32 pattern = 0; pattern < COMMAND_COUNT; ++pattern)
        {
            const VEHICLE_COMMAND *command = &vehicle_commands[pattern];
            for (uint32 first = 0; first + command->length <= 5; ++first)
            {
                uint32 matched = 0;
                while (matched < command->length && control->history[first + matched].buttons == command->buttons[matched])
                {
                    ++matched;
                }
                if (matched != command->length)
                    continue;
                uint32 elapsed = control->history[first + matched - 1].tick - control->history[first].tick;
                if (elapsed <= command->window)
                {
                    control->command = pattern;
                    break;
                }
            }
            if (control->command != 0xFFFFFFFF)
                break;
        }
        if (control->command != 0xFFFFFFFF)
        {
            for (sint32 i = 4; i >= 0; --i)
            {
                control->history[i].buttons = 0;
            }
            const VEHICLE_COMMAND *command = &vehicle_commands[control->command];
            uint32 energy = vehicle->vehicle.command_energy;
            if ((sint32)energy < command->cost)
            {
                control->command = 0xFFFFFFFF;
                hud_message(player, "NOT ENOUGH ENERGY FOR %s", command->name);
            }
            else
                vehicle->vehicle.command_energy = energy - (uint32)command->cost;
        }
    }
    GAME_OBJECT *result = vehicle_choose_target(vehicle, (const MATRIX *)psx_addr(vehicle + 1536, sizeof(MATRIX)));
    vehicle->vehicle.target = result;
    return result;
}
