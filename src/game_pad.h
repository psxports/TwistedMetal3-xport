#ifndef GAME_PAD_H
#define GAME_PAD_H

#include "psx.h"

typedef struct
{
    uint16 buttons;
    uint8 axes[4];
    uint16 previous;
    uint16 pressed;
    uint16 released;
    uint8 type;
    uint8 profile;
    uint8 port;
    uint8 reserved;
    uint32 idle_frames;
    uint32 disconnected_frames;
} PAD_INPUT;

extern PAD_INPUT pad_inputs[8];
extern uint32 menu_controller;
extern uint8 saved_pad_ids[4];

void pad_reset_storage(void);
uint32 pad_initialize(void);
uint32 pad_reset_inputs(void);
void pad_enable_feedback(uint32 player, uint32 state);
uint32 pad_stop_feedback(void);
uint32 pad_player_feedback(uint32 player, uint32 effect);
uint32 pad_poll(sint32 capacity);

#endif
