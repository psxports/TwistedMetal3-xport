#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Initialize projectile ownership, label, position and velocity */
uint32 sub_80026E28(GAME_OBJECT *object, const uint32 *parameters)
{
    FUNCTION_MARKER(0x80026E28, "SCUS_942.49");
    GAME_OBJECT *owner = parameters[0];
    const SVECTOR *position;
    sint16 x;
    sint16 y;
    sint16 z;
    const sint16 *axis;
    uint32 length;
    uint32 velocity[3];
    w_u32(object + 24, owner);
    if (owner->kind)
        strcpy(object->shooter_name, "UNKNOWN");
    else if (owner->vehicle.role == 1)
        game_format(object->shooter_name, sizeof(object->shooter_name), "PLAYER %d", owner->vehicle.player + 1);
    else
        strcpy(object->shooter_name, vehicle_names[owner->vehicle.type]);
    object->weapon_name = "BULLET";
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
