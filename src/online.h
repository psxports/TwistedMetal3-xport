#pragma once
#include "game.h"
#include "net.h"

#if USE_NET
void online_menu_init(void);

enum
{
    DM,
    TEAMS,
    SURVIVAL,
    CAMPAIGN,
    JUGGERNAUT,
    RANDOM_ARMS,
    RULES
};

extern NET_SESSION *room;
extern const NET_SESSION_VIEW *lobby;
extern uint32 online_match, online_slot;
extern sint32 online_menu, online_applying;
extern const char *const rules[RULES];
void online_open(void);
void online_close(void);
void online_poll(void);
void online_update(void);
const char *online_title(void);
sint32 online_preview(void);
void online_draw(void);
void online_setup(void);
void online_loaded(void);
sint32 online_begin(void);
void online_end(void);
void online_echo(uint32 token, uint32 tick, uint32 word, uint32 check);
void online_hud(void);
void online_leave(void);
void online_result(void);
void online_removed(GAME_OBJECT *car);
void online_kill(GAME_OBJECT *car, GAME_OBJECT *attacker);
uint32 online_damage(GAME_OBJECT *car, GAME_OBJECT *attacker, uint32 damage);
uint32 online_index(uint32 slot);
void online_reset(void);
void online_note(const char *text);
void online_label(const char *text, uint32 x, uint32 y, sint32 selected);
void online_line(uint32 y, sint32 selected, const char *format, ...);
void online_trace(const char *format, ...);
#else
    #define online_applying 0
    #define online_match 0
    #define online_menu 0
#endif
