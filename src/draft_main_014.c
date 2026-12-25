#include "game_draft_signatures.h"

/* original SCUS_942.49 0x8004AFA8, normalization boundary remains unresolved */
uint32 sub_8004AFA8(GAME_OBJECT *vehicle, GAME_OBJECT *effect)
{
    VECTOR delta = {0};
    uint32 force[3];
    SVECTOR direction;
    uint32 slot, distance, value, product, attenuation;
    FUNCTION_MARKER(0x8004AFA8, "SCUS_942.49");
    if (!effect_record_hit(effect, vehicle))
        return 0;
    if (r_s16(effect + 264) == 0 && r_u32(effect + 224) == vehicle)
        return 0;
    if (r_u32(effect + 248) == 1)
    {
        slot = effect + (vehicle->vehicle.actor << 2) + 160;
        if (r_u32(slot))
            return 0;
        w_u32(slot, 1);
    }
    sint32 vehicle_y = vehicle->position[1];
    sint32 vehicle_z = vehicle->position[2];
    sint32 vehicle_x = vehicle->position[0];
    sint32 effect_x = effect->position[0];
    sint32 effect_y = effect->position[1];
    sint32 effect_z = effect->position[2];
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
    vehicle_apply_damage(vehicle, attacker, attenuation, 0, 0);
    return 1;
}
