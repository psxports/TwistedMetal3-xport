#include "game_draft_signatures.h"
#include "psx_spu.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_80087DB4 DRAFT_U32(0x80087DB4u)
#define dword_80081E38 DRAFT_U32(0x80081E38u)
#define dword_80089D24 DRAFT_U32(0x80089D24u)
#define dword_80089EA0 DRAFT_U32(0x80089EA0u)
#define dword_80089DAC DRAFT_U32(0x80089DACu)
#define dword_80089EC0 DRAFT_U32(0x80089EC0u)
#define dword_80087BB8 DRAFT_U32(0x80087BB8u)

/* Original SCUS_942.49 0x80031B90, complete MIPS and pseudocode reviewed */
uint32 sub_80031B90(uint32 vector, uint32 angle)
{
    FUNCTION_MARKER(0x80031B90, "SCUS_942.49");
    uint32 cosine = sub_8005AFF4(angle);
    uint32 sine = sub_8005AF24(angle);
    sint32 x = r_s16(vector);
    sint32 z = r_s16(vector + 4);
    uint32 rotated_x = x * cosine - z * sine + 2048;
    uint32 rotated_z = x * sine + z * cosine + 2048;
    w_u16(vector, (sint32)rotated_x >> 12);
    sint32 result = (sint32)rotated_z >> 12;
    w_u16(vector + 4, result);
    return result;
}

/* Original SCUS_942.49 0x80033B38, complete MIPS and pseudocode reviewed */
uint32 vehicle_recharge_special(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80033B38, "SCUS_942.49");
    if (vehicle->vehicle.role != 1)
        return 0x80090000;
    uint32 type = vehicle->vehicle.type;
    sint32 ammo = r_s16(vehicle + 4360);
    uint32 capacity = r_u32(0x8008AA28 + (type << 2));
    if ((uint32)ammo >= capacity)
        return 0;
    sint32 timer = r_s16(vehicle + 4104);
    sint32 interval = r_s16(vehicle + 4106);
    uint32 increment = r_u16(vehicle + 4104) + 1;
    if (timer < interval)
    {
        w_u16(vehicle + 4104, increment);
        return increment;
    }
    vehicle_select_if_empty(vehicle, 15);
    uint32 current_ammo = r_u16(vehicle + 4360);
    w_u16(vehicle + 4104, 0);
    increment = current_ammo + 1;
    w_u16(vehicle + 4360, increment);
    return increment;
}

/* Original SCUS_942.49 0x80014AD4, complete MIPS and pseudocode reviewed */
uint32 sub_80014AD4(uint16 *output, const uint32 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x80014AD4, "SCUS_942.49");
    sint32 components[3];
    components[0] = (sint32)input[0];
    components[1] = (sint32)input[1];
    components[2] = (sint32)input[2];
    uint32 high_shift = 32 - shift;
    uint32 low_shift = (shift - 1) & 31;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> low_shift;
        uint32 high = (uint32)(product >> 32) << (high_shift & 31);
        output[(index * 2) / 2] = ((low >> 1) | high) + (low & 1);
    }
    return high_shift;
}

/* Original SCUS_942.49 0x80014B6C, complete MIPS and pseudocode reviewed */
uint32 sub_80014B6C(uint32 *output, const uint16 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x80014B6C, "SCUS_942.49");
    sint32 components[3];
    components[0] = (sint16)input[0];
    components[1] = (sint16)input[1];
    components[2] = (sint16)input[2];
    uint32 high_shift = 32 - shift;
    uint32 low_shift = (shift - 1) & 31;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> low_shift;
        uint32 high = (uint32)(product >> 32) << (high_shift & 31);
        output[(index * 4) / 4] = ((low >> 1) | high) + (low & 1);
    }
    return high_shift;
}

/* Original SCUS_942.49 0x80029428, complete MIPS and pseudocode reviewed */
uint32 sub_80029428(uint32 effect)
{
    FUNCTION_MARKER(0x80029428, "SCUS_942.49");
    if (!sub_800294B8(effect))
        object_request_removal(effect);
    uint32 owner = r_u32(effect + 24);
    object_create(18, (const uint32[]){0, owner, effect + 8, effect + 16, 80, 80, 15});
    uint32 age = r_u32(effect + 36);
    uint32 limit = r_u32(effect + 28);
    uint32 result = age + 1;
    w_u32(effect + 36, result);
    if ((sint32)limit < (sint32)age)
        return object_request_removal(effect);
    return result;
}

/* Original SCUS_942.49 0x8001A728, complete MIPS and pseudocode reviewed */
uint32 vehicle_refresh_portal_route(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001A728, "SCUS_942.49");
    if (vehicle->vehicle.ai_state != AI_FOLLOW_ROUTE)
        return 0x8001CA04;
    uint32 x = r_u16(vehicle + 1556);
    uint32 z = r_u16(vehicle + 1564);
    vehicle->vehicle.location[0] = (sint16)(x);
    vehicle->vehicle.location[1] = (sint16)(z);
    vehicle_update_navigation(vehicle);
    uint32 flags = vehicle->vehicle.route_index;
    uint32 count = vehicle->vehicle.route_count;
    if (flags + 1 < count)
    {
        uint32 target = vehicle->vehicle.route[count - 1];
        return vehicle_route_to_point(vehicle, target);
    }
    return vehicle_choose_route(vehicle);
}

/* Unverified decompiler-derived draft */

uint32 sub_8002062C(uint32 position, uint32 offset, uint32 drift, uint32 base, sint32 factor, sint32 duration)
{
    FUNCTION_MARKER(0x8002062C, "SCUS_942.49");
    sint32 reciprocal = duration ? 0x40000 / duration : -1;
    sint32 doubled_drift = drift << 1;
    uint32 adjustment = sub_80015684(doubled_drift, reciprocal, 18);
    uint32 combined = base + 3 * position + adjustment;
    return sub_800205A4(combined, offset, factor);
}

/* Unverified decompiler-derived draft */
uint32 vehicle_consume_ammo(GAME_OBJECT *vehicle, uint32 weapon)
{
    FUNCTION_MARKER(0x80033E94, "SCUS_942.49");
    if (vehicle->vehicle.role != 1)
        return 1;
    uint32 unlimited_ammo = cheat_enabled(7);
    uint32 slot_offset = weapon << 4;
    if (unlimited_ammo)
        return slot_offset;
    uint32 slot = vehicle + slot_offset;
    uint32 remaining = r_u16(slot + 4120) - 1;
    w_u16(slot + 4120, remaining);
    uint32 selected = vehicle->vehicle.input.weapon;
    uint32 result = remaining << 16;
    if (selected == weapon && !result)
        return vehicle_cycle_weapon(vehicle, 1);
    return result;
}

/* Unverified decompiler-derived draft */
MENU_PAGE *menu_route_new_game(void)
{
    FUNCTION_MARKER(0x800517F8, "SCUS_942.49");
    MENU_PAGE *target = serial_is_ready() ? &menu_pages[PAGE_LINK] : &menu_pages[PAGE_NEW_GAME];
    MENU_PAGE *menu = menu_state.page;
    menu->items[menu->selected].target = target;
    return target;
}

/* reviewed SDK boundary: CdPosToInt */
uint32 sub_8005DA34(uint32 position_address)
{
    FUNCTION_MARKER(0x8005DA34, "SCUS_942.49");
    CdlLOC position;
    position.minute = r_u8(position_address);
    position.second = r_u8(position_address + 1);
    position.sector = r_u8(position_address + 2);
    return CdPosToInt(&position);
}

/* Unverified decompiler-derived draft */
uint32 menu_player_capacity(void)
{
    FUNCTION_MARKER(0x8005230C, "SCUS_942.49");
    uint32 limit;
    sint32 available = 0;
    const PAD_INPUT *controller = pad_inputs;

    if (menu_settings.game_type == 1)
        limit = 4;
    else
        limit = 2 - menu_settings.remote_players;
    while (available < 4)
    {
        if (controller->disconnected_frames)
            break;
        ++available;
        ++controller;
    }
    if ((sint32)limit < available + 1)
        return limit;
    return available > 0 ? available : 1;
}

/* original SCUS_942.49 8004C6C0, full MIPS and pseudocode reviewed */
uint32 menu_vehicle_category(const MENU_PAGE *address)
{
    FUNCTION_MARKER(0x8004C6C0, "SCUS_942.49");
    for (uint32 index = 0; index < 4; ++index)
    {
        if (address == &menu_pages[PAGE_PLAYER_1 + index])
            return 1;
    }
    for (uint32 index = 0; index < 7; ++index)
    {
        if (address == &menu_pages[PAGE_OPPONENT_1 + index])
            return 2;
    }
    return address == &menu_pages[PAGE_ALLY] ? 3 : 0;
}

/* original 0x80012E48, complete MIPS and object-record ABI reviewed */
uint32 world_spawn_objects(void)
{
    FUNCTION_MARKER(0x80012E48, "SCUS_942.49");
    world_reset_sectors();
    for (uint32 index = 0; index < terrain.object_count; ++index)
    {
        const WORLD_OBJECT *record = &terrain.objects[index];
        if (record->kind == 2)
            object_create(record->kind, &record->pickup);
        else
            object_create(record->kind, record);
    }
    return 0;
}

/* Original SCUS_942.49 0x800146A4, complete MIPS and pseudocode reviewed */
uint32 sub_800146A4(const uint32 *input, uint16 *output)
{
    FUNCTION_MARKER(0x800146A4, "SCUS_942.49");
    sint32 length = sub_80013D08(input);
    sint32 scale = length ? 0x40000000 / length : 0;
    sub_80014AD4(output, input, scale, 18);
    return length;
}

/* original 0x8002DE34, complete MIPS and cleanup callback ABI reviewed */
uint32 sub_8002DE34(uint32 object)
{
    FUNCTION_MARKER(0x8002DE34, "SCUS_942.49");
    uint32 owner = r_u32(object + 160);
    if (vehicle_is_registered(owner))
    {
        uint32 weapon = r_u8(object + 327);
        w_u32(owner + 16 * weapon + 4128, 0);
    }
    uint32 descriptor = r_u32(object + 156);
    uint32 callback = r_u32(descriptor + 16);
    if (callback)
        return draft_indirect(callback, 1, object);
    return 0;
}

/* Original SCUS_942.49 0x800293BC, complete MIPS and pseudocode reviewed */
uint32 sub_800293BC(uint32 effect, const uint32 *parameters)
{
    FUNCTION_MARKER(0x800293BC, "SCUS_942.49");
    w_u32(effect + 24, parameters[0]);
    w_u32(effect + 28, parameters[1]);
    uint32 duration = parameters[2];
    w_u32(effect + 36, 0);
    uint32 delta = 1 - duration;
    uint32 mask = (sint32)delta >> 31;
    duration = 1 - (delta & mask);
    delta = 30 - duration;
    mask = (sint32)delta >> 31;
    w_u32(effect + 32, duration + (delta & mask));
    return sub_800294B8(effect);
}

/* Original SCUS_942.49 0x80013420, complete MIPS and pseudocode reviewed */
uint32 sub_80013420(uint32 x, uint32 y, uint32 z)
{
    FUNCTION_MARKER(0x80013420u, "SCUS_942.49");
    uint16 start[4] = {(uint16)x, (uint16)y, (uint16)z, 0};
    uint16 end[4] = {(uint16)x, 0x4000u, (uint16)z, 0};
    WORLD_HIT collision;
    if (world_trace_segment((const sint16 *)start, (const sint16 *)end, 0u, &collision))
        return (uint32)((sint32)collision.position[1] >> 12);
    return 0x4000u;
}

/* Original SCUS_942.49 0x800143B0, complete MIPS and pseudocode reviewed */
uint32 sub_800143B0(uint32 angle, uint32 matrix)
{
    FUNCTION_MARKER(0x800143B0, "SCUS_942.49");
    sint32 signed_angle = angle;
    sint32 sign = signed_angle >> 31;
    if (signed_angle == (-2147483647 - 1))
        xport_mips_overflow_exception(0x800143BC);
    uint32 index = ((signed_angle + sign) ^ sign) & 0xFFF;
    uint32 packed = r_u32(0x80081E38 + index * 4);
    uint32 cosine = packed >> 16;
    sint32 sine = (sint16)packed;
    sine = (sine + sign) ^ sign;
    uint32 negative_sine = -sine;
    uint32 sine_bits = sine;
    w_u32(matrix, (negative_sine << 16) | cosine);
    w_u32(matrix + 4, sine_bits << 16);
    w_u32(matrix + 8, cosine);
    w_u32(matrix + 12, 0);
    w_u16(matrix + 16, 4096);
    return matrix;
}

/* Unverified decompiler-derived draft */
uint32 sub_800264E8(uint32 object, uint32 unused, uint32 descriptor)
{
    FUNCTION_MARKER(0x800264E8, "SCUS_942.49");
    sint32 x = r_s16(descriptor + 16);
    sint32 y = r_s16(descriptor + 18);
    sint32 z = r_s16(descriptor + 20);
    w_u32(0x1F8000B4, x);
    w_u32(0x1F8000B8, y);
    w_u32(0x1F8000BC, z);
    sub_8001434C(r_u32(object + 4384), (MATRIX *)psx_addr(0x1F8000A0, 32));
    sub_8005B614(0x1F800080, 0x1F8000A0, 0x1F8000A0);
    return 0x1F8000A0;
}

/* Original SCUS_942.49 0x800142E4, complete MIPS and pseudocode reviewed */
uint32 sub_800142E4(uint32 angle, uint32 matrix)
{
    FUNCTION_MARKER(0x800142E4, "SCUS_942.49");
    sint32 signed_angle = angle;
    sint32 sign = signed_angle >> 31;
    if (signed_angle == (-2147483647 - 1))
        xport_mips_overflow_exception(0x800142F0);
    uint32 index = ((signed_angle + sign) ^ sign) & 0xFFF;
    uint32 packed = r_u32(0x80081E38 + index * 4);
    uint32 cosine = packed >> 16;
    sint32 sine = (sint16)packed;
    sine = (sine + sign) ^ sign;
    uint32 negative_sine = -sine;
    uint32 sine_bits = sine;
    w_u32(matrix, 4096);
    w_u32(matrix + 4, 0);
    w_u32(matrix + 8, (negative_sine << 16) | cosine);
    w_u32(matrix + 12, sine_bits << 16);
    w_u16(matrix + 16, cosine);
    return matrix;
}

/* Original SCUS_942.49 0x80018AB4, complete MIPS and pseudocode reviewed */
uint32 sub_80018AB4(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80018AB4, "SCUS_942.49");
    GAME_OBJECT *sound = vehicle->vehicle.special_sound;
    w_u32(vehicle + 4392, 60);
    vehicle->vehicle.drill_target = NULL;
    if (sound)
        return 60;
    uint32 sound_id = vehicle->vehicle.profile->special_sample;
    sound = object_create(22, &(const SOUND_SPAWN){.sample = sound_id, .flags = 5, .owner = vehicle, .pitch = 1536});
    vehicle->vehicle.special_sound = sound;
    return sound != NULL;
}

/* Original SCUS_942.49 0x800330F8, complete MIPS and pseudocode reviewed */
uint32 sub_800330F8(uint32 vehicle)
{
    FUNCTION_MARKER(0x800330F8, "SCUS_942.49");
    uint32 first_parameter = r_u32(0x80089D8C);
    uint32 period = r_u32(0x80089D44);
    uint32 second_parameter = r_u32(0x80089D40);
    uint32 third_parameter = r_u32(0x80089D60);
    uint32 duration = (period * 30 + 2048) >> 12;
    return object_create(25, (const uint32[]){vehicle, duration, 0, first_parameter, second_parameter, third_parameter});
}

/* Unverified decompiler-derived draft */
uint32 sub_80052874(void)
{
    FUNCTION_MARKER(0x80052874, "SCUS_942.49");
    uint32 players = menu_settings.local_players;
    uint32 others = menu_settings.remote_players;
    uint32 total = players + others;
    if ((sint32)total < 2)
        return 1;
    return cheat_enabled(5) != 0;
}

/* Original SCUS_942.49 0x80013EC8, complete MIPS and pseudocode reviewed */
void sub_80013EC8(const sint16 *left, const sint16 *right, sint16 *output)
{
    FUNCTION_MARKER(0x80013EC8, "SCUS_942.49");
    sint32 lx = left[0];
    sint32 ly = left[1];
    sint32 lz = left[2];
    sint32 rx = right[0];
    sint32 ry = right[1];
    sint32 rz = right[2];
    xport_gte_write_control(0, lx);
    xport_gte_write_control(2, ly);
    xport_gte_write_control(4, lz);
    xport_gte_write_data(9, rx);
    xport_gte_write_data(10, ry);
    xport_gte_write_data(11, rz);
    xport_gte_execute(0x178000C);
    uint32 x = xport_gte_read_data(25);
    uint32 y = xport_gte_read_data(26);
    uint32 z = xport_gte_read_data(27);
    output[0] = x;
    output[1] = y;
    output[2] = z;
}

/* Unverified decompiler-derived draft */

/* Unverified decompiler-derived draft */
uint32 hud_reset_messages(void)
{
    FUNCTION_MARKER(0x80041B8C, "SCUS_942.49");
    sint32 player;
    sint32 player_count;
    uint32 capacity = 1;
    for (player = 3; player >= 0; --player)
    {
        frame_render.messages[player].count = 0;
    }
    player_count = (sint32)match_settings.local_players;
    if (player_count >= 0 && player_count < 2)
        capacity = 3;
    frame_render.message_capacity = capacity;
    frame_render.icon_angle = 0;
    return capacity;
}

/* Original SCUS_942.49 0x800154EC, complete MIPS and pseudocode reviewed */
uint32 sub_800154EC(const uint32 *vector, const uint16 *normal, uint32 *output)
{
    FUNCTION_MARKER(0x800154EC, "SCUS_942.49");
    sint32 projection = sub_80013A90(vector, normal);
    sub_80014B6C(output, normal, projection, 12);
    return projection;
}

/* Unverified decompiler-derived draft */
uint32 sub_80033CFC(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80033CFC, "SCUS_942.49");
    uint32 weapon = vehicle->vehicle.input.weapon;
    if (!r_u32(vehicle + (weapon << 4) + 4128))
        return 0;
    return sub_80033CB4(vehicle) != 0;
}

/* Unverified decompiler-derived draft */
uint32 sub_80034844(uint32 object, uint32 target, uint32 index_output)
{
    FUNCTION_MARKER(0x80034844, "SCUS_942.49");
    for (uint32 index = 0; index < 16; ++index)
    {
        uint32 slot = object + 40 + (index << 2);
        uint32 child = r_u32(slot);
        if (child && r_u32(child + 68) == target)
        {
            w_u32(index_output, index);
            return r_u32(slot);
        }
    }
    return 0;
}

/* Original SCUS_942.49 0x80014080, complete MIPS and pseudocode reviewed */
void gte_add_scaled_vector(uint32 *output, uint32 scale, const sint16 *vector, const uint32 *base)
{
    FUNCTION_MARKER(0x80014080, "SCUS_942.49");
    xport_gte_write_data(8, scale);
    sint32 x = vector[0];
    sint32 y = vector[1];
    sint32 z = vector[2];
    xport_gte_write_data(25, base[0]);
    xport_gte_write_data(26, base[1]);
    xport_gte_write_data(27, base[2]);
    xport_gte_write_data(9, x);
    xport_gte_write_data(10, y);
    xport_gte_write_data(11, z);
    xport_gte_execute(0x1A8003E);
    output[0] = xport_gte_read_data(25);
    output[1] = xport_gte_read_data(26);
    output[2] = xport_gte_read_data(27);
}

/* Unverified decompiler-derived draft */
uint32 sub_800481A8(void)
{
    FUNCTION_MARKER(0x800481A8, "SCUS_942.49");
    PSX_RECT rectangle = {320, 0, 320, 240};
    uint32 rectangle_address = draft_local_address(&rectangle, sizeof(rectangle));
    return sub_80057ABC(rectangle_address, 0, 0);
}

/* Unverified decompiler-derived draft */
uint32 sub_8004B16C(uint32 vehicle, uint32 effect)
{
    FUNCTION_MARKER(0x8004B16C, "SCUS_942.49");
    if (r_u32(effect + 36) != vehicle && r_u16(effect + 32) == 0)
        object_request_removal(effect);
    return 1;
}

/* Original SCUS_942.49 0x80033A10, complete MIPS and pseudocode reviewed */
uint32 vehicle_select_if_empty(GAME_OBJECT *vehicle, uint32 weapon)
{
    FUNCTION_MARKER(0x80033A10, "SCUS_942.49");
    for (uint32 index = 0; index < 16; ++index)
    {
        sint32 ammo = r_s16(vehicle + index * 16 + 4120);
        if (ammo)
            return ammo;
    }
    uint32 slot = vehicle + (weapon << 4);
    vehicle->vehicle.input.weapon = weapon;
    w_u16(slot + 4126, 0);
    return slot;
}

/* Unverified decompiler-derived draft */
uint32 sub_800528CC(void)
{
    FUNCTION_MARKER(0x800528CC, "SCUS_942.49");
    uint32 result = menu_adjust_value(menu_settings.tournament.allies, 0, 1, 1);
    menu_settings.tournament.allies = result;
    return result;
}

/* Original SCUS_942.49 0x80013FB4, complete MIPS and pseudocode reviewed */
uint32 *sub_80013FB4(uint32 *output, uint32 scale, const sint16 *vector)
{
    FUNCTION_MARKER(0x80013FB4, "SCUS_942.49");
    sint32 x = vector[0];
    sint32 y = vector[1];
    sint32 z = vector[2];
    xport_gte_write_data(8, scale);
    xport_gte_write_data(9, x);
    xport_gte_write_data(10, y);
    xport_gte_write_data(11, z);
    xport_gte_execute(0x198003D);
    output[0] = xport_gte_read_data(25);
    output[1] = xport_gte_read_data(26);
    output[2] = xport_gte_read_data(27);
    return output;
}

/* Unverified decompiler-derived draft */
uint32 sub_800408A4(uint32 level)
{
    FUNCTION_MARKER(0x800408A4, "SCUS_942.49");
    uint32 product = (level << 14) - level;
    sint16 volume = (sint32)product / 16;
    SpuCommonAttr attr = {0};
    uint32 sdk_base = r_u32(0x80087C48);
    attr.mask = SPU_COMMON_CDVOLL | SPU_COMMON_CDVOLR;
    attr.cd.volume.left = volume;
    attr.cd.volume.right = volume;
    SpuSetCommonAttr(&attr);
    return sdk_base;
}

/* Original SCUS_942.49 0x80013E5C, complete MIPS and pseudocode reviewed */
uint32 sub_80013E5C(const SVECTOR *vector, const SVECTOR *coefficients)
{
    FUNCTION_MARKER(0x80013E5C, "SCUS_942.49");
    uint32 first, second, packed;
    memcpy(&first, coefficients, sizeof(first));
    memcpy(&second, (const uint8 *)coefficients + 4, sizeof(second));
    memcpy(&packed, vector, sizeof(packed));
    xport_gte_write_data(0, packed);
    memcpy(&packed, (const uint8 *)vector + 4, sizeof(packed));
    xport_gte_write_data(1, packed);
    xport_gte_write_control(2, 0);
    xport_gte_write_control(3, 0);
    xport_gte_write_control(4, 0);
    xport_gte_write_control(0, first);
    xport_gte_write_control(1, second);
    xport_gte_execute(0x486012);
    return xport_gte_read_data(25);
}

/* Unverified decompiler-derived draft */
uint32 sub_80034388(uint32 object)
{
    FUNCTION_MARKER(0x80034388, "SCUS_942.49");
    sub_80033F18(object);
    uint32 frame = r_u32(object + 92) + 1;
    w_u32(object + 92, frame);
    return frame;
}

/* Unverified decompiler-derived draft */
uint32 hud_message(uint32 player, const char *format, ...)
{
    FUNCTION_MARKER(0x8004179C, "SCUS_942.49");
    va_list arguments;
    uint32 result;
    va_start(arguments, format);
    result = hud_message_args(player, format, &arguments);
    va_end(arguments);
    return result;
}

/* Original SCUS_942.49 0x8001B970, complete MIPS and pseudocode reviewed */
uint32 vehicle_tick_turbo_delay(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001B970, "SCUS_942.49");
    sint32 timer = vehicle->vehicle.turbo_delay;
    if (timer < 0)
        return timer;
    if (!timer)
        vehicle->vehicle.turbo_time = 4;
    uint32 remaining = (uint16)vehicle->vehicle.turbo_delay - 1;
    vehicle->vehicle.turbo_delay = (sint16)remaining;
    return remaining;
}

/* Unverified decompiler-derived draft */
uint32 sub_80056844(uint32 string)
{
    FUNCTION_MARKER(0x80056844, "SCUS_942.49");
    uint32 length = 0;
    if (!string)
        return 0;
    for (;;)
    {
        sint32 character = r_s8(string);
        ++string;
        if (!character)
            return length;
        ++length;
    }
}

/* Original SCUS_942.49 0x80013D64, complete MIPS and pseudocode reviewed */
uint32 sub_80013D64(const uint32 *vector)
{
    FUNCTION_MARKER(0x80013D64, "SCUS_942.49");
    xport_gte_write_data(9, vector[0]);
    xport_gte_write_data(10, vector[1]);
    xport_gte_write_data(11, vector[2]);
    xport_gte_execute(0xA00428);
    uint32 x_squared = xport_gte_read_data(25);
    uint32 y_squared = xport_gte_read_data(26);
    uint32 z_squared = xport_gte_read_data(27);
    uint32 sum = x_squared + y_squared + z_squared;
    return sub_8005B124(sum);
}

/* Original SCUS_942.49 0x80013E98, complete MIPS and pseudocode reviewed */
uint32 sub_80013E98(const VECTOR *vector)
{
    FUNCTION_MARKER(0x80013E98, "SCUS_942.49");
    xport_gte_write_data(9, vector->vx);
    xport_gte_write_data(10, vector->vy);
    xport_gte_write_data(11, vector->vz);
    xport_gte_execute(0xA00428);
    uint32 x_squared = xport_gte_read_data(25);
    uint32 y_squared = xport_gte_read_data(26);
    uint32 z_squared = xport_gte_read_data(27);
    uint32 sum = x_squared + y_squared + z_squared;
    return sum;
}

/* Original SCUS_942.49 0x800321CC, complete MIPS and pseudocode reviewed */
uint32 sub_800321CC(uint32 object)
{
    FUNCTION_MARKER(0x800321CC, "SCUS_942.49");
    uint32 result = sub_8002EAE0(object);
    w_u32(object + 80, 0);
    return result;
}

/* Original SCUS_942.49 0x800133FC, complete MIPS and pseudocode reviewed */
uint32 sub_800133FC(uint32 x, uint32 z)
{
    FUNCTION_MARKER(0x800133FCu, "SCUS_942.49");
    return sub_80013420(x, 0xFFFFC000u, z);
}

/* Original SCUS_942.49 0x80015298, complete MIPS and pseudocode reviewed */
uint32 sub_80015298(MATRIX *matrix)
{
    FUNCTION_MARKER(0x80015298, "SCUS_942.49");
    return sub_800150FC(matrix, 2, 0);
}

/* Unverified decompiler-derived draft */
MENU_PAGE *sub_80054314(void)
{
    FUNCTION_MARKER(0x80054314, "SCUS_942.49");
    return menu_configure_player(0);
}

/* Original SCUS_942.49 0x800311F0, complete MIPS and pseudocode reviewed */
uint32 sub_800311F0(uint32 object)
{
    FUNCTION_MARKER(0x800311F0, "SCUS_942.49");
    return sub_80031210(object, 0);
}

/* reviewed SDK boundary: CdGetSector */
uint32 sub_8005D8AC(uint32 destination, uint32 words)
{
    FUNCTION_MARKER(0x8005D8AC, "SCUS_942.49");
    if (words > 585)
        return 0;
    return CdGetSector(psx_addr(destination, words * 4), words);
}

/* Unverified decompiler-derived draft */
uint32 sub_800438D4(void)
{
    FUNCTION_MARKER(0x800438D4, "SCUS_942.49");
    return sub_80043858(9);
}

/* Original SCUS_942.49 0x80030E80, complete MIPS and IDA pseudocode reviewed */
uint32 sub_80030E80(uint32 object, uint32 mode)
{
    FUNCTION_MARKER(0x80030E80, "SCUS_942.49");
    return sub_80030CD8(object, mode);
}

void sub_80056424(void)
{
    /* Gate native interrupts like the original SR IE/IP2 clear */
    (void)xport_bios_enter_critical();
}

/* Unverified decompiler-derived draft */
uint32 cheat_enabled(uint32 index)
{
    FUNCTION_MARKER(0x80048078, "SCUS_942.49");
    return cheat_flags[index];
}

/* Unverified decompiler-derived draft */
void sub_8005BE14(uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x8005BE14, "SCUS_942.49");
    SetGeomOffset((sint32)x, (sint32)y);
}

/* Unverified decompiler-derived draft */
uint32 sub_8005AE94(uint32 a1)
{
    int result;

    DRAFT_U8(a1 + 3) = 4;
    result = 100;
    DRAFT_U8(a1 + 7) = 100;
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_8005AED4(uint32 a1)
{
    int result;

    DRAFT_U8(a1 + 3) = 4;
    result = 80;
    DRAFT_U8(a1 + 7) = 80;
    return result;
}

/* Original SCUS_942.49 0x8001C9EC, complete MIPS and pseudocode reviewed */
void vehicle_select_reverse(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001C9EC, "SCUS_942.49");
    vehicle->vehicle.input.gear = 0;
    vehicle->vehicle.reverse_timer = (sint16)(0);
}

/* Original SCUS_942.49 0x8001C9F8, complete MIPS and pseudocode reviewed */
uint32 vehicle_select_forward(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001C9F8, "SCUS_942.49");
    vehicle->vehicle.input.gear = 2;
    return 2;
}

/* Unverified decompiler-derived draft */

/* Unverified decompiler-derived draft */
uint32 sub_800607A8(void)
{
    return dword_80087BB8;
}

/* Unverified decompiler-derived draft */
void sub_8005BE34(uint32 distance)
{
    FUNCTION_MARKER(0x8005BE34, "SCUS_942.49");
    SetGeomScreen((sint32)distance);
}

/* Original SCUS_942.49 0x800294B0, reviewed empty return body */
void sub_800294B0(void)
{
    FUNCTION_MARKER(0x800294B0, "SCUS_942.49");
}

/* Original SCUS_942.49 0x800267E8, reviewed empty return body */
void sub_800267E8(void)
{
    FUNCTION_MARKER(0x800267E8, "SCUS_942.49");
}

uint32 sub_800529A0(void)
{
    FUNCTION_MARKER(0x800529A0, "SCUS_942.49");
    uint32 result = menu_adjust_value(menu_settings.tournament.shared_lives, 0, 1, 1);
    menu_settings.tournament.shared_lives = result;
    return result;
}

/* original SCUS_942.49 0x80037BBC, static boundary acceptance pending */
uint32 sub_80037BBC(void)
{
    FUNCTION_MARKER(0x80037BBC, "SCUS_942.49");
    frame_render.flash_red = (uint8)(terrain.environment.flash.red);
    frame_render.flash_green = (uint8)(terrain.environment.flash.green);
    uint32 blue = terrain.environment.flash.blue;
    frame_render.flash_enabled = 0;
    frame_render.flash_blue = (uint8)(blue);
    return blue;
}
