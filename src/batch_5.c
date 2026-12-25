#include "batch.h"

/* canonical SCUS_942.49 0x80028F40..0x80029088; full raw MIPS reviewed, no pseudocode export */
uint32 sub_80028F40(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x80028F40, "SCUS_942.49");
    w_u16(object + 44, (uint16)payload[0]);
    w_u32(object, payload[1]);
    uint32 position = payload[2];
    sint32 x = r_s16(position);
    sint32 y = r_s16(position + 2);
    sint32 z = r_s16(position + 4);
    w_u16(object + 12, x);
    w_u16(object + 14, y);
    w_u16(object + 16, z);
    x = r_s16(position);
    y = r_s16(position + 2);
    z = r_s16(position + 4);
    w_u16(object + 4, x);
    w_u16(object + 6, y);
    w_u16(object + 8, z);
    uint32 axis = payload[3];
    if (axis)
    {
        uint32 upper = r_u32((axis + 3) & 0xFFFFFFFC);
        uint32 lower = r_u32(axis & 0xFFFFFFFC);
        uint32 offset = axis & 3;
        uint32 words[2];
        words[0] = offset ? (upper << ((4 - offset) * 8)) | (lower >> (offset * 8)) : lower;
        upper = r_u32((axis + 7) & 0xFFFFFFFC);
        lower = r_u32((axis + 4) & 0xFFFFFFFC);
        words[1] = offset ? (upper << ((4 - offset) * 8)) | (lower >> (offset * 8)) : lower;
        for (uint32 index = 0; index < 2; ++index)
        {
            uint32 destination = object + 20 + index * 4;
            uint32 last = destination + 3;
            uint32 aligned = last & 0xFFFFFFFC;
            uint32 byte = last & 3;
            if (byte == 3)
                w_u32(aligned, words[index]);
            else
            {
                uint32 old = r_u32(aligned);
                uint32 mask = 0xFFFFFF00 << (byte * 8);
                w_u32(aligned, (old & mask) | (words[index] >> ((3 - byte) * 8)));
            }
            aligned = destination & 0xFFFFFFFC;
            byte = destination & 3;
            if (!byte)
                w_u32(aligned, words[index]);
            else
            {
                uint32 old = r_u32(aligned);
                uint32 mask = 0x00FFFFFF >> ((3 - byte) * 8);
                w_u32(aligned, (old & mask) | (words[index] << (byte * 8)));
            }
        }
    }
    else
    {
        w_u16(object + 20, 0);
        w_u16(object + 22, 0);
        w_u16(object + 24, 0);
    }
    w_u16(object + 40, (uint16)payload[4]);
    uint32 second = (uint16)payload[5];
    uint32 first = r_u16(object + 40);
    w_u16(object + 42, second);
    uint32 difference = first - second;
    uint32 parameter = (uint16)payload[6];
    uint32 maximum = first - (difference & ((sint32)difference >> 31));
    w_u16(object + 46, maximum);
    const EFFECT_ANIMATION *animation = &terrain.effect_animations[0];
    w_u32(object + 28, 0);
    w_u16(object + 18, 4);
    w_u32(object - 24, maximum);
    w_u16(object + 10, parameter);
    uint32 frames = animation->count;
    w_u16(object + 34, 0);
    w_u16(object + 32, frames - 1);
    sint32 signed_frames = animation->count;
    uint32 divisor = signed_frames < 1 ? 1 : signed_frames;
    w_u16(object + 36, parameter / divisor);
    return 1;
}

/* canonical SCUS_942.49 0x80034CF4..0x80034EC0; full raw MIPS reviewed, no pseudocode export */
uint32 sector_motion_initialize(GAME_OBJECT *object, const uint32 *payload)
{
    FUNCTION_MARKER(0x80034CF4, "SCUS_942.49");
    if (payload[0] >= terrain.sector_count)
        draft_unimplemented("Invalid sector motion");
    WORLD_SECTOR *sector = &terrain.sectors[payload[0]];
    const SECTOR_STAGE *stage = &sector->stages[sector->current];
    SECTOR_MOTION *motion = &object->motion;
    *motion = (SECTOR_MOTION){
        .sector = sector,
        .stage = stage,
        .transform = psx_identity_matrix,
        .period = stage->frequency < 29 ? 30 - stage->frequency : 2,
        .rotating = stage->motion & 1,
        .translating = stage->motion & 2
    };
    object->position[0] = stage->origin.vx;
    object->position[1] = stage->origin.vy;
    object->position[2] = stage->origin.vz;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        motion->transform.t[axis] = object->position[axis];
    }
    return 1;
}
