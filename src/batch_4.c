#include "batch.h"

/* canonical SCUS_942.49 0x8002FE44..0x8002FFAC; full raw MIPS reviewed, no pseudocode export */
uint32 sub_8002FE44(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x8002FE44, "SCUS_942.49");
    w_u32(object, payload[0]);
    w_u32(object + 84, payload[1]);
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
uint32 sub_800354BC(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x800354BC, "SCUS_942.49");
    w_u32(object + 32, payload[0]);
    w_u32(object + 4, 0);
    w_u32(object + 12, 0);
    w_u32(object, 4096);
    w_u32(object + 8, 4096);
    w_u16(object + 16, 4096);
    uint32 x_record = r_u32(object + 32);
    uint32 yz_record = r_u32(object + 32);
    w_u32(object + 20, r_s16(x_record + 4));
    w_u32(object + 24, r_s16(yz_record + 6));
    sint32 z = r_s16(yz_record + 8);
    uint32 header_x = r_u32(object + 20);
    w_u32(object + 28, z);
    uint32 y = r_u32(object + 24);
    w_u16(object - 20, header_x);
    uint32 candidate = y - 4096;
    uint32 difference = 0xFFFF8800 - candidate;
    uint32 header_y = r_u32(object + 24);
    uint32 lower_y = 0xFFFF8800 - (difference & ((sint32)difference >> 31));
    w_u16(object + 54, lower_y);
    uint32 header_z = r_u32(object + 28);
    w_u16(object - 18, header_y);
    w_u16(object - 16, header_z);
    uint32 x = r_u32(object + 20);
    y = r_u32(object + 24);
    uint32 position_z = r_u32(object + 28);
    w_u16(object + 48, x);
    w_u16(object + 50, y);
    w_u16(object + 52, position_z);
    uint32 record = r_u32(object + 32);
    w_u32(object + 36, 0);
    uint32 lifetime = r_u16(record + 14);
    w_u16(object + 46, lifetime);
    if (lifetime == 0 || lifetime == 255)
    {
        w_u16(object + 46, 255);
        w_u32(object - 24, 0);
    }
    else
    {
        record = r_u32(object + 32);
        uint32 units = r_u16(record + 18);
        w_u32(object - 24, (units * 3072 + 2048) >> 12);
    }
    record = r_u32(object + 32);
    if (r_u8(record + 26) == 1)
        w_u32(0x80089770, object);
    return 1;
}
