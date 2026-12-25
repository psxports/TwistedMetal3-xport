#include "batch.h"

/* canonical SCUS_942.49 0x8002FE44..0x8002FFAC; full raw MIPS reviewed, no pseudocode export */
uint32 sub_8002FE44(GAME_OBJECT *object, const uint32 *payload)
{
    FUNCTION_MARKER(0x8002FE44, "SCUS_942.49");
    w_u32(object, payload[0]);
    if (payload[1] >= terrain.effect_sprites[2].count)
        draft_unimplemented("Invalid trail frame");
    object->trail_texture = terrain.effect_sprites[2].frames[payload[1]];
    uint32 matrix = payload[2];
    for (uint32 offset = 0; offset < 32; offset += 16)
    {
        uint32 first = r_u32(matrix + offset);
        uint32 second = r_u32(matrix + offset + 4);
        uint32 third = r_u32(matrix + offset + 8);
        uint32 fourth = r_u32(matrix + offset + 12);
        w_u32(object + offset + 4, first);
        w_u32(object + offset + 8, second);
        w_u32(object + offset + 12, third);
        w_u32(object + offset + 16, fourth);
    }
    uint32 position = payload[3];
    sint32 x = r_s16(position);
    sint32 y = r_s16(position + 2);
    sint32 z = r_s16(position + 4);
    w_u16(object + 44, x);
    w_u16(object + 46, y);
    w_u16(object + 48, z);
    x = r_s16(position);
    y = r_s16(position + 2);
    z = r_s16(position + 4);
    w_u16(object + 36, x);
    w_u16(object + 38, y);
    w_u16(object + 40, z);
    uint32 axis = payload[4];
    w_u16(object + 52, r_u16(axis));
    w_u16(object + 54, r_u16(axis + 2));
    w_u16(object + 56, r_u16(axis + 4));
    uint32 first = (uint16)payload[5];
    w_u16(object + 50, first);
    uint32 second = (uint16)payload[6];
    w_u16(object + 58, second);
    uint32 rate = (uint16)payload[7];
    first = r_u16(object + 50);
    uint32 difference = first - second;
    w_u16(object + 42, rate);
    uint32 maximum = first - (difference & ((sint32)difference >> 31));
    w_u16(object + 72, maximum);
    uint32 divisor = r_u16(object + 42);
    uint32 increment = divisor ? 65536 / divisor : 0xFFFFFFFF;
    divisor = r_u16(object + 42);
    uint32 shade_step = divisor ? 64 / divisor : 0xFFFFFFFF;
    maximum = r_u16(object + 72);
    w_u32(object + 68, 0);
    w_u32(object + 60, 65536);
    w_u32(object - 24, maximum);
    w_u32(object + 80, 0x00404040);
    w_u32(object + 64, increment);
    w_u32(object + 76, (shade_step << 16) | (shade_step << 8) | shade_step);
    return 1;
}

/* canonical SCUS_942.49 0x800354BC..0x800355EC; full raw MIPS reviewed, no pseudocode export */
uint32 prop_initialize(GAME_OBJECT *object, const WORLD_OBJECT *record)
{
    FUNCTION_MARKER(0x800354BC, "SCUS_942.49");
    const PROP_RECORD *prop = &record->prop;
    object->prop.record = prop;
    MATRIX *matrix = &object->prop.transform;
    *matrix = (MATRIX){0};
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        matrix->m[axis][axis] = 4096;
        matrix->t[axis] = prop->position[axis];
        object->position[axis] = prop->position[axis];
    }
    sint32 minimum = matrix->t[1] - 4096;
    object->prop.minimum_y = (sint16)(minimum < -30720 ? -30720 : minimum);
    object->prop.age = 0;
    object->prop.health = prop->health;
    if (!prop->health || prop->health == 255)
    {
        object->prop.health = 255;
        object->radius = 0;
    }
    else
        object->radius = (prop->size * 3072u + 2048) >> 12;
    if (prop->mode == 1)
        terrain.aiming_prop = object;
    return 1;
}
