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
    uint32 resource = r_u32(0x80089CF0);
    w_u32(object + 28, 0);
    w_u16(object + 18, 4);
    w_u32(object - 24, maximum);
    w_u32(object + 48, resource);
    w_u16(object + 10, parameter);
    uint32 frames = r_u16(resource);
    w_u16(object + 34, 0);
    w_u16(object + 32, frames - 1);
    sint32 signed_frames = r_s16(resource);
    uint32 divisor = signed_frames < 1 ? 1 : signed_frames;
    w_u16(object + 36, parameter / divisor);
    return 1;
}

/* canonical SCUS_942.49 0x80034CF4..0x80034EC0; full raw MIPS reviewed, no pseudocode export */
uint32 sub_80034CF4(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x80034CF4, "SCUS_942.49");
    uint32 group = payload[0];
    w_u32(object, group);
    w_u16(object + 4, r_u8(group + 1));
    uint32 selected = r_u8(group + 1);
    uint32 row = group + selected * 72 + 8;
    uint32 axis = row + 24;
    w_u32(object + 12, 0);
    w_u32(object + 20, 0);
    w_u32(object + 8, 4096);
    w_u32(object + 16, 4096);
    w_u16(object + 24, 4096);
    w_u32(object + 28, r_s16(row + 16));
    w_u32(object + 32, r_s16(row + 18));
    w_u32(object + 36, r_s16(row + 20));
    uint32 value = r_u16(row + 24);
    uint32 x = r_u32(object + 28);
    uint32 z = r_u32(object + 36);
    w_u16(object + 40, value);
    w_u16(object + 46, r_u16(axis + 6));
    w_u16(object + 52, r_u16(axis + 12));
    w_u16(object + 42, r_u16(axis + 2));
    w_u16(object + 48, r_u16(axis + 8));
    w_u16(object + 54, r_u16(axis + 14));
    w_u16(object + 44, r_u16(axis + 4));
    w_u16(object + 50, r_u16(axis + 10));
    w_u16(object + 56, r_u16(axis + 16));
    w_u32(object + 60, r_u32(axis + 20));
    w_u32(object + 64, r_u32(axis + 24));
    value = r_u32(axis + 28);
    uint32 y = r_u32(object + 32);
    w_u32(object + 68, value);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    selected = r_u8(group + 1);
    row = group + selected * 72;
    uint32 age = r_u8(row + 19);
    uint32 lifetime = 2;
    if (age < 29)
        lifetime = 30 - r_u8(row + 19);
    w_u16(object + 6, lifetime);
    w_u16(object + 88, 0);
    w_u32(object + 72, 0);
    w_u16(object + 76, 0);
    selected = r_u8(group + 1);
    row = group + selected * 72;
    w_u8(object + 78, r_u8(row + 16) & 1);
    selected = r_u8(group + 1);
    row = group + selected * 72;
    uint32 flags = r_u8(row + 16);
    w_u32(object + 80, 0);
    w_u32(object + 84, 0);
    w_u8(object + 79, flags & 2);
    return 1;
}
