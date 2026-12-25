#ifndef GAME_MUSIC_H
#define GAME_MUSIC_H

#include "psx.h"

typedef enum
{
    MUSIC_STAGE,
    MUSIC_WITH_INTRO
} MUSIC_MODE;

typedef struct
{
    uint32 track;
    CdlLOC start;
    CdlLOC end;
} MUSIC_ENTRY;

typedef struct
{
    sint32 tracks;
    CdlLOC toc[100];
    MUSIC_ENTRY entries[2];
    uint32 count;
    uint32 selected;
    uint32 start_sector;
    uint32 end_sector;
    uint32 current_sector;
    uint32 demute_pending;
    uint32 (*apply_volume)(uint32 index);
} MUSIC_STATE;

extern MUSIC_STATE music;

sint32 music_read_toc(void);
uint32 music_track_count(void);
uint32 music_play(uint32 count, MUSIC_MODE mode, const uint32 *themes);

#endif
