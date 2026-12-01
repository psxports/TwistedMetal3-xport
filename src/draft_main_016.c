#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Initialize projectile ownership, label, position and velocity */
uint32 sub_80026E28(uint32 object, const uint32 *parameters)
{
    FUNCTION_MARKER(0x80026E28, "SCUS_942.49");
    uint32 owner = parameters[0];
    const SVECTOR *position;
    sint16 x;
    sint16 y;
    sint16 z;
    const sint16 *axis;
    uint32 length;
    uint32 velocity[3];
    w_u32(object + 24, owner);
    if (r_u32(owner - 48))
    {
        uint32 first = r_u32(0x800896E0);
        uint32 second = r_u32(0x800896E4);
        w_u32(object + 28, first);
        w_u32(object + 32, second);
    }
    else if (r_s8(owner + 3328) == 1)
    {
        uint32 player = r_u32(owner + 3924) + 1;
        sub_800496E0(object + 28, 0x800880C0, player);
    }
    else
    {
        uint32 kind = r_u32(owner + 3928);
        uint32 name = r_u32(0x8007FE8C + (kind << 2));
        strcpy((char *)psx_addr(object + 28, 16), (const char *)psx_addr(name, 16));
    }
    w_u32(object + 44, 0x800896E8);
    position = (const SVECTOR *)psx_addr(parameters[1], sizeof(SVECTOR));
    x = position->vx;
    y = position->vy;
    z = position->vz;
    w_u16(object + 8, x);
    w_u16(object + 10, y);
    w_u16(object + 12, z);
    x = r_s16(object + 8);
    y = r_s16(object + 10);
    w_u16(object + 4, z);
    w_u16(object, x);
    w_u16(object + 2, y);
    axis = (const sint16 *)psx_addr(parameters[2], 6);
    length = parameters[3];
    sub_80013FB4(velocity, length, axis);
    w_u16(object + 16, velocity[0]);
    w_u16(object + 18, velocity[1]);
    w_u16(object + 20, velocity[2]);
    w_u32(object + 80, 0);
    w_u32(object + 88, 0);
    w_u32(object + 84, 1);
    return 1;
}
