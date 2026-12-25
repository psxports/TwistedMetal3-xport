#ifndef GAME_FILE_CATALOG_H
#define GAME_FILE_CATALOG_H

#include "psx.h"
#include "game_world.h"

enum
{
    ASSET_TITLE = 1,
    ASSET_LEGAL,
    ASSET_SOUND,
    ASSET_LIGHT_SOUND,
    ASSET_MENU,
    ASSET_CREDITS,
    ASSET_PORTRAITS = 21,
    ASSET_CARS = 36,
    ASSET_IMAGES = 52,
    ASSET_TERRAIN = 63,
    ASSET_COUNT = 74
};

typedef struct
{
    const char *path;
    uint32 bytes;
} ASSET_FILE;

typedef struct
{
    uint32 kind;
    uint8 *data;
    VEHICLE_MODEL models[3];
    VEHICLE_PROFILE profile;
    int has_profile;
} VEHICLE_RESOURCE;

typedef struct
{
    uint8 *data;
    uint32 bytes;
} TIM_VIEW;

typedef struct
{
    uint32 color;
    uint8 vertex[4];
    uint32 other_colors[3];
} MENU_FACE;

typedef struct
{
    const MENU_FACE *faces;
    const SVECTOR *vertices;
    uint32 face_count;
} MENU_MESH;

typedef struct
{
    uint8 *data;
    MENU_MESH meshes[8];
    TIM_VIEW portraits[14];
} MENU_RESOURCE;

enum { SOUND_SAMPLE_CAPACITY = 34 + 16 };

typedef struct
{
    uint32 address;
    uint16 pitch, units;
    uint8 looping;
} SOUND_SAMPLE;

typedef struct
{
    MENU_RESOURCE menu;
    uint32 preview_angle;
    MATRIX preview_color;
    VECTOR preview_lights[3];
    sint16 preview_scale[3];
    uint32 displayed_vehicle;
    sint32 read_state;
    uint32 polls;
    uint32 sound_bank;
    uint32 sample_count, base_sample_count, effects_volume;
    SOUND_SAMPLE samples[SOUND_SAMPLE_CAPACITY];
    uint32 current_bytes;
    uint32 completed_bytes;
    uint32 total_bytes;
    uint32 staging_base;
    uint32 heap_start;
    uint32 vehicle_count;
    VEHICLE_RESOURCE vehicles[16];
} ASSET_STATE;

typedef uint32 (*ASSET_PROGRESS)(uint32 fraction);

extern ASSET_STATE assets;
void tim_position(TIM_VIEW image, sint16 x, sint16 y, sint16 clut_x, sint16 clut_y);
uint32 tim_upload(TIM_VIEW image);
extern const ASSET_FILE asset_files[ASSET_COUNT];

uint32 assets_reset_read(void);
uint32 assets_ready(void);
uint32 assets_read_file(uint32 index, uint8 *output, uint32 available);
uint32 assets_poll_read(uint32 index, uint8 *output, uint32 available);
uint32 assets_load_file(uint32 index, uint8 *output, uint32 available, ASSET_PROGRESS progress);
uint32 assets_load_stage(void);
uint32 assets_staging_address(void);
uint32 assets_finish_loading(uint32 cursor);
uint32 assets_align_cursor(uint32 *cursor);

#endif
