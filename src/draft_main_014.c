#include "game_draft_signatures.h"

/* original SCUS_942.49 0x8004AFA8, normalization boundary remains unresolved */
uint32 sub_8004AFA8(uint32 vehicle, uint32 effect)
{
    VECTOR delta = {0};
    uint32 force[3];
    SVECTOR direction;
    uint32 slot, distance, value, product, attenuation;
    FUNCTION_MARKER(0x8004AFA8, "SCUS_942.49");
    if (!sub_80028A88(effect + 228, vehicle))
        return 0;
    if (r_s16(effect + 264) == 0 && r_u32(effect + 224) == vehicle)
        return 0;
    if (r_u32(effect + 248) == 1)
    {
        slot = effect + (r_u32(vehicle + 3920) << 2) + 160;
        if (r_u32(slot))
            return 0;
        w_u32(slot, 1);
    }
    sint32 vehicle_y = r_s16(vehicle - 18);
    sint32 vehicle_z = r_s16(vehicle - 16);
    sint32 vehicle_x = r_s16(vehicle - 20);
    sint32 effect_x = r_s16(effect - 20);
    sint32 effect_y = r_s16(effect - 18);
    sint32 effect_z = r_s16(effect - 16);
    delta.vx = vehicle_x - effect_x;
    delta.vy = vehicle_y - effect_y;
    delta.vz = vehicle_z - effect_z;
    distance = sub_80013D64((const uint32 *)&delta.vx);
    value = r_u32(effect + 148);
    product = value * distance;
    if ((sint32)product < 0)
        product += 2047;
    attenuation = value - (uint32)((sint32)product >> 11);
    VectorNormalS(&delta, &direction);
    sub_80013F78(force, attenuation, &direction.vx);
    value = r_u32(effect + 152);
    product = value * distance;
    if ((sint32)product < 0)
        product += 2047;
    attenuation = value - (uint32)((sint32)product >> 11);
    force[1] -= attenuation << 12;
    sub_80033D4C(vehicle, force);
    value = r_u32(effect + 156);
    product = value * distance;
    if ((sint32)product < 0)
        product += 2047;
    attenuation = value - (uint32)((sint32)product >> 11);
    uint32 attacker = r_u32(effect + 224);
    sub_800239C0(vehicle, attacker, attenuation, 0, 0);
    return 1;
}
