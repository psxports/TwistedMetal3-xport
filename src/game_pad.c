#include "batch.h"
#include <stddef.h>

/* link exchanges complete little-endian input packets */
_Static_assert(sizeof(PAD_INPUT) == 24 && offsetof(PAD_INPUT, previous) == 6 &&
               offsetof(PAD_INPUT, port) == 14 && offsetof(PAD_INPUT, idle_frames) == 16,
               "Link input layout");

PAD_INPUT pad_inputs[8];
uint32 menu_controller;

typedef struct
{
    uint8 motors[2];
    uint8 enabled;
    uint8 needs_alignment;
    uint32 pulse_end;
    uint32 ramp_update;
    uint32 ramp_start;
    uint32 ramp_end;
    uint32 ramp_rate;
    uint16 initial_strength;
    sint16 priority;
} PAD_FEEDBACK;

typedef struct
{
    uint8 pulse_duration;
    uint8 ramp_duration;
    uint8 initial_strength;
    uint8 target_strength;
    sint32 priority;
} PAD_EFFECT;

/* vibration presets from SCUS_942.49 at 0x8007e8a4 */
static const PAD_EFFECT effects[] = {
    {1, 0, 0, 0, 3},
    {3, 15, 96, 20, 3},
    {3, 20, 128, 20, 3},
    {3, 25, 160, 20, 3},
    {4, 30, 192, 20, 3},
    {4, 35, 224, 20, 3},
    {5, 40, 255, 20, 3},
    {2, 20, 96, 30, 3},
    {2, 25, 128, 40, 3},
    {3, 30, 160, 50, 3},
    {4, 35, 192, 60, 3},
    {1, 20, 32, 20, 3},
    {2, 25, 64, 30, 3},
    {3, 30, 96, 40, 3},
    {4, 35, 128, 50, 3},
    {2, 0, 0, 0, 3},
    {3, 0, 0, 0, 3},
    {30, 120, 255, 0, 0},
    {0, 30, 80, 30, 4},
    {0, 10, 255, 255, 1},
    {0, 5, 100, 100, 2},
    {0, 30, 100, 20, 3},
    {3, 150, 140, 80, 1},
    {3, 25, 255, 20, 1},
    {3, 0, 0, 0, 1},
    {3, 35, 120, 100, 1},
    {3, 30, 180, 20, 1},
    {3, 25, 220, 20, 1},
    {3, 45, 200, 20, 1},
    {5, 40, 255, 20, 1},
    {3, 90, 100, 100, 1},
    {3, 25, 255, 20, 1},
    {3, 20, 230, 20, 1},
    {3, 30, 255, 20, 1},
    {3, 25, 130, 100, 1},
    {3, 25, 255, 20, 1},
    {4, 30, 255, 20, 1},
    {5, 45, 255, 20, 1},
};

static uint8 raw_packets[2][34];
static PAD_FEEDBACK feedback[8];
uint8 saved_pad_ids[4];

void pad_reset_storage(void)
{
    memset(pad_inputs, 0, sizeof(pad_inputs));
    menu_controller = 0;
    memset(raw_packets, 0, sizeof(raw_packets));
    memset(feedback, 0, sizeof(feedback));
    for (uint32 i = 0; i < 4; ++i)
    {
        saved_pad_ids[i] = (uint8)i;
    }
}

static PAD_FEEDBACK *pad_feedback_for_port(uint32 id)
{
    /* a disconnected packet has id 0xff and owns no actuator */
    if (id > 0x13 || (id & 15) >= 4)
        return NULL;
    return &feedback[(id >> 4) * 4 + (id & 15)];
}

static void pad_clear_motors(PAD_FEEDBACK *motor)
{
    motor->motors[0] = 0;
    motor->motors[1] = 0;
    motor->enabled = 0;
    motor->pulse_end = 0xFFFFFFFF;
    motor->ramp_update = 0xFFFFFFFF;
    motor->ramp_start = 0xFFFFFFFF;
    motor->ramp_end = 0xFFFFFFFF;
    motor->initial_strength = 0;
    motor->ramp_rate = 0;
    motor->priority = 255;
}

static uint32 pad_reset_feedback(void)
{
    FUNCTION_MARKER(0x8003E778, "SCUS_942.49");
    uint32 i;
    for (i = 0; i < 8; ++i)
    {
        pad_clear_motors(&feedback[i]);
        feedback[i].needs_alignment = 1;
    }
    return 0;
}

uint32 pad_stop_feedback(void)
{
    FUNCTION_MARKER(0x8003E7D4, "SCUS_942.49");
    uint32 i;
    for (i = 0; i < 8; ++i)
    {
        pad_clear_motors(&feedback[i]);
    }
    return 0;
}

uint32 pad_reset_inputs(void)
{
    FUNCTION_MARKER(0x8003E6D8, "SCUS_942.49");
    uint32 i;
    for (i = 0; i < 8; ++i)
    {
        PAD_INPUT *packet = &pad_inputs[i];
        packet->buttons = 0;
        packet->previous = 0;
        packet->pressed = 0;
        packet->idle_frames = 0;
        packet->released = 0;
    }
    return pad_reset_feedback();
}

uint32 pad_initialize(void)
{
    FUNCTION_MARKER(0x8003E660, "SCUS_942.49");
    PadInitDirect(raw_packets[0], raw_packets[1]);
    PadStartCom();
    return pad_reset_inputs();
}

void pad_enable_feedback(uint32 player, uint32 state)
{
    FUNCTION_MARKER(0x8003E728, "SCUS_942.49");
    if (player >= 8)
        return;
    PAD_FEEDBACK *motor = pad_feedback_for_port(pad_inputs[player].port);
    if (motor)
        motor->enabled = (uint8)state;
}

static uint32 pad_start_pulse(PAD_FEEDBACK *motor, uint32 duration)
{
    FUNCTION_MARKER(0x8003E828, "SCUS_942.49");
    uint32 enabled = motor->enabled;
    uint32 deadline;
    if (!enabled)
        return 0;
    motor->motors[0] = 1;
    deadline = match_get_iteration() + duration;
    motor->pulse_end = deadline;
    return deadline;
}

static uint32 pad_start_ramp(PAD_FEEDBACK *motor, uint32 start, uint32 target, sint32 duration)
{
    FUNCTION_MARKER(0x8003E888, "SCUS_942.49");
    uint32 enabled = motor->enabled;
    uint32 now;
    uint32 deadline;
    if (!enabled)
        return 0;
    motor->motors[1] = (uint8)start;
    motor->initial_strength = (uint16)start;
    if (duration > 0)
    {
        uint32 numerator = (target - start) << 12;
        sint32 rate = (sint32)numerator / duration;
        motor->ramp_rate = rate;
    }
    else
        motor->ramp_rate = 0;
    now = match_get_iteration();
    motor->ramp_start = now;
    if (duration >= 2)
    {
        now = match_get_iteration();
        motor->ramp_update = now + 1;
        deadline = match_get_iteration() + duration;
        motor->ramp_end = deadline;
    }
    else
    {
        deadline = match_get_iteration() + duration;
        motor->ramp_end = deadline;
        motor->ramp_update = deadline;
    }
    return deadline;
}

static uint32 pad_play_effect(uint32 player, uint32 effect)
{
    FUNCTION_MARKER(0x8003E964, "SCUS_942.49");
    if (player >= 8 || effect >= sizeof(effects) / sizeof(effects[0]))
        return 0;
    PAD_FEEDBACK *motor = pad_feedback_for_port(pad_inputs[player].port);
    if (!motor)
        return 0;

    const PAD_EFFECT *preset = &effects[effect];
    if (preset->pulse_duration)
        pad_start_pulse(motor, preset->pulse_duration);
    if (!preset->ramp_duration)
        return 0;
    if (motor->priority < preset->priority)
        return 1;
    motor->priority = (sint16)preset->priority;
    return pad_start_ramp(motor, preset->initial_strength, preset->target_strength, preset->ramp_duration);
}

uint32 pad_player_feedback(uint32 player, uint32 value)
{
    FUNCTION_MARKER(0x80047364, "SCUS_942.49");
    if ((sint32)player < (sint32)match_settings.local_players)
        return pad_play_effect(player, value);
    return 0;
}

static uint32 pad_decode_port(uint32 port, const uint8 *raw_packet, uint32 packet_size, uint32 output_index, uint32 capacity)
{
    FUNCTION_MARKER(0x8003EA38, "SCUS_942.49");
    uint32 state;
    PAD_INPUT *output;
    uint32 previous_buttons;
    uint32 button_high;
    uint32 button_low;
    uint32 buttons;
    uint32 packet_type;
    PAD_FEEDBACK *motor = pad_feedback_for_port(port);
    if (!motor || packet_size < 8 || output_index >= 8)
        return output_index;
    if (raw_packet[1] == 128)
    {
        if (packet_size < 34)
            return output_index;
        uint32 child;
        for (child = 0; child < 4; ++child)
        {
            if ((sint32)output_index >= (sint32)capacity)
                break;
            output_index = pad_decode_port(port + child, raw_packet + 2 + child * 8, 8, output_index, capacity);
        }
        return output_index;
    }
    state = PadGetState(port);
    switch (state)
    {
        case 0:
            motor->needs_alignment = 1;
            return output_index;
        case 1:
            motor->needs_alignment = 1;
            return output_index + 1;
        case 6:
            if (PadInfoMode(port, 2, 0))
            {
                if (motor->needs_alignment)
                {
                    uint8 alignment[6] = {0, 1, 255, 255, 255, 255};
                    PadSetActAlign(port, alignment);
                    PadSetAct(port, motor->motors, 2);
                    motor->needs_alignment = 0;
                }
                if (motor->enabled)
                {
                    uint32 now = match_get_iteration();
                    uint32 deadline = motor->pulse_end;
                    if (now >= deadline)
                    {
                        motor->motors[0] = 0;
                        motor->pulse_end = 0xFFFFFFFF;
                    }
                    now = match_get_iteration();
                    deadline = motor->ramp_update;
                    if (now >= deadline)
                    {
                        now = match_get_iteration();
                        deadline = motor->ramp_end;
                        if (now >= deadline)
                        {
                            motor->ramp_update = 0xFFFFFFFF;
                            motor->motors[1] = 0;
                            motor->priority = 255;
                        }
                        else
                        {
                            uint32 start;
                            uint32 rate;
                            uint32 base;
                            uint32 product;
                            now = match_get_iteration();
                            start = motor->ramp_start;
                            rate = motor->ramp_rate;
                            product = rate * (now - start);
                            base = (uint8)motor->initial_strength;
                            motor->motors[1] = (uint8)(base + (product >> 12));
                            now = match_get_iteration();
                            motor->ramp_update = now + 1;
                        }
                    }
                }
            }
            break;
        default:
            break;
    }
    output = &pad_inputs[output_index];
    output->disconnected_frames = 0;
    output->profile = 0;
    previous_buttons = output->buttons;
    output->port = (uint8)port;
    output->type = raw_packet[1];
    output->previous = (uint16)previous_buttons;
    button_high = raw_packet[2];
    button_low = raw_packet[3];
    buttons = ~(button_low | (button_high << 8));
    packet_type = output->type;
    if (packet_type == 0x41)
    {
        memset(output->axes, 0, sizeof(output->axes));
    }
    else if (packet_type == 0x23)
    {
        memcpy(output->axes, raw_packet + 4, sizeof(output->axes));
        if (output->axes[3] >= 97)
            buttons |= 4;
        if (buttons & 0x20)
            buttons = (buttons | 0x40) & 0xFFDE;
        output->profile = 1;
    }
    else if (packet_type == 0x73)
    {
        memcpy(output->axes, raw_packet + 4, sizeof(output->axes));
        output->profile = 2;
    }
    output->buttons = (uint16)buttons;
    return output_index + 1;
}

uint32 pad_poll(sint32 capacity)
{
    FUNCTION_MARKER(0x8003EDC0, "SCUS_942.49");
    uint32 filled = 0;
    if (capacity > 8)
        draft_unimplemented("Invalid input packet capacity");
    for (uint32 port = 0; port < 2; ++port)
    {
        if ((sint32)filled >= capacity)
            break;
        filled = pad_decode_port(port * 16, raw_packets[port], sizeof(raw_packets[port]), filled, capacity);
    }
    while ((sint32)filled < capacity)
    {
        PAD_INPUT *packet = &pad_inputs[filled++];
        packet->type = 0;
        packet->profile = 0;
        packet->buttons = 0;
        packet->previous = 0;
        packet->pressed = 0;
        packet->released = 0;
        packet->port = 255;
        /* disconnect clears only the low byte of each axis pair */
        packet->axes[0] = 0;
        packet->axes[2] = 0;
        ++packet->disconnected_frames;
    }
    for (sint32 index = 0; index < capacity; ++index)
    {
        PAD_INPUT *packet = &pad_inputs[index];
        packet->pressed = (uint16)(packet->buttons & ~packet->previous);
        packet->released = (uint16)(packet->previous & ~packet->buttons);
        if (packet->buttons)
            packet->idle_frames = 0;
        else
            ++packet->idle_frames;
    }
    return ((uint32)pad_inputs[1].buttons << 16) | pad_inputs[0].buttons;
}
