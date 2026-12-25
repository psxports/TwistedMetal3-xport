#ifndef GAME_MATCH_H
#define GAME_MATCH_H

#include "psx.h"
#include "game_object.h"

typedef enum
{
    MATCH_REGENERATION_NOTICE,
    MATCH_CAN_CONTINUE
} MATCH_TIMED_FLAG;

extern uint32 match_iteration;

void match_set_timed_flag(MATCH_TIMED_FLAG flag, uint32 value);
void match_update_outcome(void);
void match_handle_link_error(uint32 value);
uint32 match_draw_status(void);
uint32 match_draw_battle_results(void);
uint32 match_draw_tournament_status(void);

void match_reset_timing_and_rng(void);
uint32 match_get_iteration(void);
uint32 match_random(void);
void match_seed_random(uint32 seed);
uint32 match_random_state(void);

uint32 match_request_mode(uint32 value);
uint32 match_needs_reset(void);
sint32 match_choose_random_opponent(void);
void match_prepare_tournament(void);
void match_prepare_battle(void);
void vehicle_register(GAME_OBJECT *vehicle);
void vehicle_unregister(GAME_OBJECT *vehicle);
uint32 match_spawn_initial_wave(void);
uint32 match_spawn_all(void);
uint32 match_spawn_vehicle(uint32 id, uint32 explicit_spawn, uint32 x, uint32 y, uint32 z, uint32 axis_x, uint32 axis_y, uint32 axis_z);
void match_schedule_respawn(uint32 id, uint32 player);

#endif
