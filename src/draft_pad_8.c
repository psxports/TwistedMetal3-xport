#include "game_draft_support.h"
#include "game_draft_signatures.h"
#include "game_movie.h"
#include "psx_spu.h"

/* Original SCUS_942.49 0x8001C23C, complete MIPS and pseudocode reviewed */
uint32 vehicle_choose_route(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001C23C, "SCUS_942.49");
    if (vehicle->vehicle.role == 2)
    {
        GAME_OBJECT *target = vehicle_choose_opponent();
        if (target)
        {
            sint32 target_node = target->vehicle.nearest_point;
            if (!vehicle_route_to_point(vehicle, target_node))
                return 0;
            vehicle_set_target(vehicle, target, 0);
            vehicle->vehicle.objective = 3;
            return 1;
        }
    }
    if (!vehicle_route_randomly(vehicle, 15))
        return 0;
    vehicle_set_target(vehicle, 0, 0);
    vehicle->vehicle.objective = 4;
    return 1;
}

/* Original SCUS_942.49 0x80014CC4, complete MIPS and pseudocode reviewed */
uint32 sub_80014CC4(const sint16 *axis, uint32 angle, uint32 *quaternion)
{
    FUNCTION_MARKER(0x80014CC4, "SCUS_942.49");
    sint32 half_angle = (sint32)(angle + (angle >> 31)) >> 1;
    sint32 sine = sub_8005AF24(half_angle);
    sint32 axis_x = axis[0];
    uint32 product_x = (sint64)axis_x * sine;
    sint32 axis_y = axis[1];
    uint32 product_y = (sint64)axis_y * sine;
    sint32 axis_z = axis[2];
    uint32 product_z = (sint64)axis_z * sine;
    quaternion[0] = (sint32)(product_x + 2048) >> 12;
    quaternion[1] = (sint32)(product_y + 2048) >> 12;
    quaternion[2] = (sint32)(product_z + 2048) >> 12;
    uint32 cosine = sub_8005AFF4(half_angle);
    quaternion[3] = cosine;
    return cosine;
}

/* authorized fullscreen movie replacement through the shared player */
uint32 sub_800562C0(uint32 movie, uint32 skippable)
{
    FUNCTION_MARKER(0x800562C0, "SCUS_942.49");
    return movie_play(movie, skippable);
}

/* Original SCUS_942.49 0x80014A3C, complete MIPS and pseudocode reviewed */
uint32 sub_80014A3C(uint16 *output, const uint16 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x80014A3C, "SCUS_942.49");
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
        uint32 rounded = ((low >> 1) | high) + (low & 1);
        output[(index * 2) / 2] = rounded;
    }
    return high_shift;
}

/* Update the damage appearance and intensity from current health */
uint32 sub_80025F14(uint32 vehicle)
{
    FUNCTION_MARKER(0x80025F14, "SCUS_942.49");
    uint32 health = r_u32(vehicle + 4092);
    sint32 maximum = r_s32(vehicle + 4096);
    sint32 numerator = health << 12;
    sint32 quotient;
    uint32 fraction;
    uint32 delta;
    uint32 mask;
    uint32 intensity;
    if (maximum == 0)
        quotient = numerator < 0 ? 1 : -1;
    else if (numerator == (sint32)0x80000000 && maximum == -1)
        quotient = numerator;
    else
        quotient = numerator / maximum;
    sub_80025F0C(vehicle, quotient < 2048);
    fraction = quotient;
    delta = fraction - 1024;
    mask = (sint32)delta >> 31;
    fraction -= delta & mask;
    delta = fraction - 3072;
    mask = (sint32)delta >> 31;
    intensity = ((delta & mask) + 2048) << 1;
    w_u32(vehicle + 60, intensity);
    return intensity;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800266D8(uint32 object, uint32 variant, uint32 descriptor)
{
    FUNCTION_MARKER(0x800266D8, "SCUS_942.49");
    if (variant != r_u32(object + 4388) + 4u)
        return 0;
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

/* Original SCUS_942.49 0x80026B88, complete MIPS and pseudocode reviewed */
uint32 sub_80026B88(uint32 vehicle, uint32 muzzle_index, SVECTOR *position)
{
    FUNCTION_MARKER(0x80026B88, "SCUS_942.49");
    uint32 model = r_u32(vehicle);
    ApplyMatrixSV((MATRIX *)psx_addr(vehicle + 1536, sizeof(MATRIX)), (SVECTOR *)psx_addr(model + (muzzle_index << 3) + 12, sizeof(SVECTOR)), position);
    uint32 x = (uint16)position->vx;
    uint32 vehicle_x = r_u16(vehicle + 1556);
    position->vx = x + vehicle_x;
    uint32 y = (uint16)position->vy;
    uint32 vehicle_y = r_u16(vehicle + 1560);
    position->vy = y + vehicle_y;
    uint32 z = (uint16)position->vz;
    uint32 vehicle_z = r_u16(vehicle + 1564);
    uint32 result = z + vehicle_z;
    position->vz = result;
    return result;
}

/* Original SCUS_942.49 0x80018C38, complete MIPS and pseudocode reviewed */
uint32 sub_80018C38(uint32 vehicle)
{
    FUNCTION_MARKER(0x80018C38, "SCUS_942.49");
    uint32 sound = r_u32(vehicle + 4052);
    if (!sound)
        return 0;
    w_u32(vehicle + 4056, 0);
    object_request_removal(sound);
    uint32 x = r_u32(vehicle + 1556);
    uint32 y = r_u32(vehicle + 1560);
    uint32 z = r_u32(vehicle + 1564);
    sint16 position[4] = {0};
    position[0] = x;
    position[2] = z;
    position[1] = y;
    return sub_800276AC(DRAFT_LOCAL_ADDRESS(position, sizeof(position)), 2, 200, 0, 0, -2);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80023E54(uint32 vehicle)
{
    FUNCTION_MARKER(0x80023E54, "SCUS_942.49");
    sint16 x = r_s16(vehicle + 1540);
    sint16 y = r_s16(vehicle + 1546);
    sint16 z = r_s16(vehicle + 1552);
    sint16 axis[3] = {x, y, z};
    MATRIX correction = {0};
    uint32 correction_address = DRAFT_LOCAL_ADDRESS(&correction, sizeof(correction));
    sub_80014EDC((const uint32 *)psx_addr(vehicle + 1580, 12), axis, 2048, &correction);
    sub_8005B614(correction_address, vehicle + 1536, vehicle + 1536);
    vehicle_transform_particles(vehicle);
    return sub_80023BFC(vehicle);
}

/* Unverified draft; TODO items require later review */
uint32 menu_draw_allies(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x80052908, "SCUS_942.49");
    uint32 enabled = sub_80052874();
    uint32 selected = menu_settings.tournament.allies;
    return menu_draw_option(y, &detail_allies, 2, menu_yes_no_labels, selected, 3, enabled == 0);
}

/* Original SCUS_942.49 0x800272E8, complete MIPS and pseudocode reviewed */
uint32 sub_800272E8(GAME_OBJECT *projectile)
{
    FUNCTION_MARKER(0x800272E8, "SCUS_942.49");
    uint32 result = sub_80026F98(projectile, projectile, 20, 10);
    if (!result)
    {
        uint32 surface = projectile->projectile_hit.material;
        if ((uint32)surface >= terrain.material_count)
            draft_unimplemented("Invalid surface material");
        sint32 material = terrain.materials[surface].kind;
        sub_800276AC(projectile + 8, 2, 60, material, 0, 0xFFFFFFFF);
        return object_request_removal(projectile);
    }
    return result;
}

/* Original SCUS_942.49 0x800336B4, complete MIPS and pseudocode reviewed */
uint32 sub_800336B4(uint32 object)
{
    FUNCTION_MARKER(0x800336B4, "SCUS_942.49");
    sub_8002EAE0(object);
    uint32 kind = r_u8(object + 326);
    uint32 table = 0x8008A980 + kind * 2;
    uint32 age = r_u32(object + 148);
    sint32 radius = r_s16(table);
    uint32 product = radius * (age << 12);
    uint32 lifetime = r_u32(object + 152);
    uint32 quotient = lifetime ? product / lifetime : 0xFFFFFFFF;
    uint32 base = r_u16(table);
    uint32 increment = (quotient + 2048) >> 12;
    w_u16(object + 104, base + increment);
    return increment;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8003431C(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x8003431C, "SCUS_942.49");
    w_u32(object + 64, payload[0]);
    uint32 target = payload[1];
    uint32 source = r_u32(object + 64);
    w_u32(object + 68, target);
    sint16 x = r_s16(source - 20);
    sint16 y = r_s16(source - 18);
    sint16 z = r_s16(source - 16);
    w_u16(object + 72, x);
    w_u16(object + 74, y);
    w_u16(object + 76, z);
    w_u32(object + 92, 0);
    uint16 mode = (uint16)payload[2];
    w_u32(object - 24, 128);
    w_u16(object + 90, mode);
    sub_80033F18(object);
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 hud_set_grid_glyph(SPRT *sprite, const HUD_FONT *font, uint32 character)
{
    FUNCTION_MARKER(0x800490BC, "SCUS_942.49");
    uint32 first, divisor, quotient, remainder;
    sint32 dividend;
    setWH(sprite, font->width, font->height);
    first = font->first;
    divisor = font->columns;
    dividend = (sint32)(character - first);
    if (divisor == 0)
    {
        quotient = dividend < 0 ? 1 : 0xFFFFFFFF;
        remainder = dividend;
    }
    else
    {
        quotient = dividend / (sint32)divisor;
        remainder = dividend % (sint32)divisor;
    }
    setUV0(sprite, font->left + font->step_x * remainder, font->top + font->step_y * quotient);
    return font->width;
}

/* Original SCUS_942.49 0x8001A580, complete MIPS and pseudocode reviewed */
uint32 vehicle_reassign_phases(GAME_OBJECT *excluded_vehicle)
{
    FUNCTION_MARKER(0x8001A580, "SCUS_942.49");
    uint32 count = match_settings.registry.count;
    uint32 index = count - 1;
    if ((sint32)index < 0)
        return count;
    uint32 result = index << 2;
    uint32 phase = 0;
    do
    {
        GAME_OBJECT *vehicle = match_settings.registry.vehicles[index];
        if (vehicle != excluded_vehicle)
        {
            result = (sint32)phase % 4;
            vehicle->vehicle.assigned_phase = (sint16)(result);
            phase += 1;
        }
        index -= 1;
    } while ((sint32)index >= 0);
    return result;
}

/* Original SCUS_942.49 0x8001A390, complete MIPS and pseudocode reviewed */
uint32 vehicle_update_controller(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001A390, "SCUS_942.49");
    uint32 tick = match_get_iteration();
    uint32 enabled = terrain.ai_enabled;
    uint32 phase = tick & 3;
    vehicle->vehicle.current_phase = (sint16)(phase);
    if (enabled && phase == vehicle->vehicle.assigned_phase)
        vehicle_update_navigation(vehicle);
    switch (vehicle->vehicle.controller)
    {
        case CONTROL_PLAYER:
            return vehicle_read_controls(vehicle) != NULL;
        case CONTROL_AI:
            return vehicle_drive_ai(vehicle);
        case CONTROL_COAST:
            return vehicle_drive_without_ai(vehicle);
        default:
            return 0;
    }
}

/* Unverified draft; TODO items require later review */
uint32 sub_800265C0(uint32 object, uint32 unused, uint32 descriptor)
{
    FUNCTION_MARKER(0x800265C0, "SCUS_942.49");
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

/* Unverified draft; TODO items require later review */
uint32 assets_load_images(uint8 *images, uint32 bytes)
{
    FUNCTION_MARKER(0x80048530, "SCUS_942.49");
    uint32 offsets[3];
    if (bytes < sizeof(offsets))
        draft_unimplemented("Truncated IMG directory");
    memcpy(offsets, images, sizeof(offsets));
    if (offsets[0] < sizeof(offsets) || offsets[0] >= offsets[1] ||
        offsets[1] > offsets[2] || offsets[2] >= bytes)
        draft_unimplemented("Invalid IMG sections");
    assets_upload_rectangle(images + offsets[0], offsets[1] - offsets[0]);
    if (offsets[1] != offsets[2])
        assets_upload_rectangle(images + offsets[1], offsets[2] - offsets[1]);
    assets_upload_rectangle(images + offsets[2], bytes - offsets[2]);
    return 0;
}

/* Unverified draft; TODO items require later review */

/* Original SCUS_942.49 0x8001434C, complete MIPS and pseudocode reviewed */
MATRIX *sub_8001434C(uint32 angle, MATRIX *matrix)
{
    FUNCTION_MARKER(0x8001434C, "SCUS_942.49");
    sint32 signed_angle = angle;
    sint32 sign = signed_angle >> 31;
    if (signed_angle == (-2147483647 - 1))
        xport_mips_overflow_exception(0x80014358);
    uint32 index = ((signed_angle + sign) ^ sign) & 0xFFF;
    uint32 packed = r_u32(0x80081E38 + index * 4);
    uint32 cosine = packed >> 16;
    sint32 sine = (sint16)packed;
    sine = (sine + sign) ^ sign;
    uint32 word = cosine;
    memcpy(matrix, &word, 4);
    word = (uint16)sine;
    memcpy((uint8 *)matrix + 4, &word, 4);
    word = 4096;
    memcpy((uint8 *)matrix + 8, &word, 4);
    word = (uint16)(-sine);
    memcpy((uint8 *)matrix + 12, &word, 4);
    uint16 halfword = cosine;
    memcpy((uint8 *)matrix + 16, &halfword, 2);
    return matrix;
}

/* Original SCUS_942.49 0x800140C8, complete MIPS and pseudocode reviewed */
sint16 *sub_800140C8(sint16 *output, uint32 scale, const sint16 *vector, const sint16 *base)
{
    FUNCTION_MARKER(0x800140C8, "SCUS_942.49");
    xport_gte_write_data(8, scale);
    sint32 vx = vector[0];
    sint32 vy = vector[1];
    sint32 vz = vector[2];
    sint32 bx = base[0];
    sint32 by = base[1];
    sint32 bz = base[2];
    xport_gte_write_data(9, vx);
    xport_gte_write_data(10, vy);
    xport_gte_write_data(11, vz);
    xport_gte_write_data(25, bx);
    xport_gte_write_data(26, by);
    xport_gte_write_data(27, bz);
    xport_gte_execute(0x1A8003E);
    uint32 x = xport_gte_read_data(25);
    uint32 y = xport_gte_read_data(26);
    uint32 z = xport_gte_read_data(27);
    output[0] = x;
    output[1] = y;
    output[2] = z;
    return output;
}

/* Unverified draft; TODO items require later review */
uint32 assets_upload_rectangle(uint8 *image, uint32 bytes)
{
    FUNCTION_MARKER(0x80048304, "SCUS_942.49");
    PSX_RECT rectangle;
    if (bytes < sizeof(rectangle) || ((uintptr)image & 3))
        draft_unimplemented("Invalid image rectangle");
    memcpy(&rectangle, image, sizeof(rectangle));
    if (rectangle.w <= 0 || rectangle.h <= 0)
        draft_unimplemented("Invalid image dimensions");
    uint32 words = ((uint32)rectangle.w * rectangle.h + 1) / 2;
    if (words > (bytes - sizeof(rectangle)) / 4)
        draft_unimplemented("Truncated image pixels");
    if (LoadImagePSX(&rectangle, (uint32 *)(image + sizeof(rectangle))) >= 0)
        sdk_gpu_submission_complete();
    return (uint32)DrawSync(0);
}

/* Original SCUS_942.49 0x800326CC, complete MIPS and pseudocode reviewed */
uint32 sub_800326CC(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x800326CC, "SCUS_942.49");
    object_create(30, (const uint32[]){vehicle, 15, 15});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    return object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
}

/* Unverified draft; TODO items require later review */
uint32 sub_80046840(void)
{
    FUNCTION_MARKER(0x80046840, "SCUS_942.49");
    sint32 total = (sint32)match_settings.registry.count;
    uint32 count = 0;
    if (total > 0)
    {
        uint32 index = 0;
        do
        {
            GAME_OBJECT *vehicle = match_settings.registry.vehicles[index];
            if (vehicle->vehicle.role == 2)
                ++count;
            ++index;
        } while ((sint32)index < total);
    }
    return count;
}

/* Unverified draft; TODO items require later review */
uint32 menu_draw_difficulty(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800524F4, "SCUS_942.49");
    uint32 selected = menu_settings.difficulty;
    return menu_draw_option(y, &detail_difficulty, 3, menu_difficulty_labels, selected, 0, 0);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80049238(uint32 *output_x, const HUD_FONT *font, const char *text, uint32 target_width)
{
    FUNCTION_MARKER(0x80049238, "SCUS_942.49");
    uint32 width = hud_text_width(font, text);
    uint32 difference = target_width - width;
    sint32 centered = (sint32)difference / 2;
    *output_x = centered;
    return width;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800468F4(uint32 player)
{
    FUNCTION_MARKER(0x800468F4, "SCUS_942.49");
    uint32 selection = match_settings.game_type;
    if (!selection)
        return sub_80046840();
    if (selection == 1)
        return sub_8004689C(player);
    return 0xFFFFFFFF;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80039F84(uint32 x, uint32 y, uint32 width, uint32 height, uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x80039F84, "SCUS_942.49");
    PSX_RECT rectangle = {x, y, width, height};
    ClearImage(&rectangle, red, green, blue);
    return DrawSync(0);
}

/* Original SCUS_942.49 0x800276AC, complete MIPS and pseudocode reviewed */
uint32 sub_800276AC(uint32 position, uint32 kind, uint32 size, uint32 material, uint32 axis, uint32 sound)
{
    FUNCTION_MARKER(0x800276AC, "SCUS_942.49");
    return object_create(4, (const uint32[]){kind, position, axis, size, material, sound, 12});
}

/* Original SCUS_942.49 0x80032C20, complete MIPS and pseudocode reviewed */
uint32 sub_80032C20(uint32 vehicle)
{
    FUNCTION_MARKER(0x80032C20, "SCUS_942.49");
    uint32 x = r_u32(vehicle + 1580);
    uint32 y = r_u32(vehicle + 1584);
    uint32 z = r_u32(vehicle + 1588);
    SVECTOR position = {0};
    position.vx = x;
    position.vy = y;
    position.vz = z;
    uint32 position_address = draft_local_address(&position, sizeof(position));
    return object_create(15, (const uint32[]){vehicle, position_address});
}

/* Original SCUS_942.49 0x8001A7AC, complete MIPS and pseudocode reviewed */
uint32 vehicle_schedule_turbo(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001A7AC, "SCUS_942.49");
    sint32 random = match_random();
    sint32 divisor = vehicle->vehicle.turbo_delay_range;
    sint32 remainder = divisor ? random % divisor : random;
    vehicle->vehicle.turbo_delay = (sint16)(remainder + 4);
    return random;
}

/* Unverified draft; TODO items require later review */
uint32 menu_is_selected_detail(const MENU_DETAIL *callback)
{
    FUNCTION_MARKER(0x8004E478, "SCUS_942.49");
    MENU_PAGE *menu = menu_state.page;
    sint32 selected = menu->selected;
    if (selected < 0)
        return 0;
    return menu->items[selected].detail == callback;
}

/* Original SCUS_942.49 0x80018BF8, complete MIPS and pseudocode reviewed */
uint32 vehicle_queue_skid(GAME_OBJECT *vehicle, GAME_OBJECT *item)
{
    FUNCTION_MARKER(0x80018BF8, "SCUS_942.49");
    VEHICLE_STATE *state = &vehicle->vehicle;
    if (!state->skid_head)
        state->skid_head = item;
    else
        state->skid_tail->skid.next = item;
    state->skid_tail = item;
    item->skid.next = NULL;
    return ++state->skid_count;
}

/* Unverified draft; TODO items require later review */

/* Unverified draft; TODO items require later review */
uint32 sub_80052280(void)
{
    FUNCTION_MARKER(0x80052280, "SCUS_942.49");
    uint32 result = menu_adjust_value(menu_settings.game_type, 0, 1, 1);
    menu_settings.game_type = result;
    return result;
}


/* Unverified draft; TODO items require later review */

/* Original SCUS_942.49 0x80013E20, complete MIPS and pseudocode reviewed */
uint32 sub_80013E20(const SVECTOR *vector, const SVECTOR *coefficients)
{
    FUNCTION_MARKER(0x80013E20, "SCUS_942.49");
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
    xport_gte_execute(0x406012);
    return xport_gte_read_data(25);
}

/* Original SCUS_942.49 0x80033A4C, complete MIPS and pseudocode reviewed */
uint32 vehicle_step_weapon(GAME_OBJECT *vehicle, uint32 step)
{
    FUNCTION_MARKER(0x80033A4C, "SCUS_942.49");
    uint32 selected = vehicle->vehicle.input.weapon + step;
    vehicle->vehicle.input.weapon = selected;
    if ((sint32)selected >= 16)
    {
        vehicle->vehicle.input.weapon = 0;
        return 0;
    }
    if ((sint32)selected < 0)
        vehicle->vehicle.input.weapon = 15;
    return 15;
}

/* descriptor render callback; the world renderer discards its result */
void sub_8002E698(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *matrix)
{
    FUNCTION_MARKER(0x8002E698, "SCUS_942.49");
    uint32 descriptor = r_u32(object + 156);
    uint32 callback = r_u32(descriptor + 12);
    draft_indirect(callback, 5, object, ordering_table, cursor, end, matrix);
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004B730(uint32 vehicle, uint32 effect)
{
    FUNCTION_MARKER(0x8004B730, "SCUS_942.49");
    uint32 damage = r_u16(effect + 90);
    uint32 attacker = r_u32(effect + 64);
    vehicle_apply_damage(vehicle, attacker, damage, 0, 0);
    return 1;
}

/* Original SCUS_942.49 0x8003372C, complete MIPS and pseudocode reviewed */
uint32 sub_8003372C(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x8003372C, "SCUS_942.49");
    uint32 weapon = vehicle->vehicle.input.weapon;
    return sub_80033754(vehicle, weapon, mode);
}

/* Original SCUS_942.49 0x80013DC4, complete MIPS and pseudocode reviewed */
sint32 *sub_80013DC4(const SVECTOR *vector, sint32 *output)
{
    FUNCTION_MARKER(0x80013DC4, "SCUS_942.49");
    uint32 packed;
    memcpy(&packed, vector, sizeof(packed));
    xport_gte_write_data(0, packed);
    memcpy(&packed, (const uint8 *)vector + 4, sizeof(packed));
    xport_gte_write_data(1, packed);
    xport_gte_execute(0x486012);
    output[0] = xport_gte_read_data(25);
    output[1] = xport_gte_read_data(26);
    output[2] = xport_gte_read_data(27);
    return output;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004EE48(void)
{
    FUNCTION_MARKER(0x8004EE48, "SCUS_942.49");
    return serial_get_role() != 1;
}

/* Original SCUS_942.49 0x800320F8, complete MIPS and pseudocode reviewed */
uint32 sub_800320F8(uint32 object)
{
    FUNCTION_MARKER(0x800320F8, "SCUS_942.49");
    return sub_80031FE8(object, 0);
}

/* Unverified draft; TODO items require later review */
uint32 sub_8002C180(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C180, "SCUS_942.49");
    return sub_8002C050(vehicle, pickup, 4);
}

/* Unverified draft; TODO items require later review */
uint32 sub_800438B4(void)
{
    FUNCTION_MARKER(0x800438B4, "SCUS_942.49");
    return sub_80043858(3);
}

/* Unverified draft; TODO items require later review */
uint32 sub_80053E94(uint32 a2, uint32 a3, uint32 a4)
{
    return menu_draw_vehicle(a2, a3, a4);
}

/* Unverified draft; TODO items require later review */
void sub_80014128(MATRIX *matrix)
{
    FUNCTION_MARKER(0x80014128u, "SCUS_942.49");
    uint32 word = 4096;
    memcpy(matrix, &word, 4);
    word = 0;
    memcpy((uint8 *)matrix + 4, &word, 4);
    word = 4096;
    memcpy((uint8 *)matrix + 8, &word, 4);
    word = 0;
    memcpy((uint8 *)matrix + 12, &word, 4);
    uint16 halfword = 4096;
    memcpy((uint8 *)matrix + 16, &halfword, 2);
}

/* Unverified draft; TODO items require later review */
uint32 sub_8005AEB4(uint32 a1)
{
    FUNCTION_MARKER(0x8005AEB4u, "SCUS_942.49");
    int result;

    DRAFT_U8(a1 + 3) = 3;
    result = 96;
    DRAFT_U8(a1 + 7) = 96;
    return result;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8005AE34(uint32 a1)
{
    FUNCTION_MARKER(0x8005AE34u, "SCUS_942.49");
    int result;

    DRAFT_U8(a1 + 3) = 9;
    result = 44;
    DRAFT_U8(a1 + 7) = 44;
    return result;
}

/* reviewed SDK boundary: ExitCriticalSection */
void sub_80056A24(void)
{
    FUNCTION_MARKER(0x80056A24, "SCUS_942.49");
    ExitCriticalSection();
}

/* reviewed SDK boundary: EnterCriticalSection */
uint32 sub_80056A14(void)
{
    FUNCTION_MARKER(0x80056A14, "SCUS_942.49");
    return EnterCriticalSectionPSX();
}

/* Unverified draft; TODO items require later review */
uint32 sub_80056EB4(uint32 mode)
{
    FUNCTION_MARKER(0x80056EB4u, "SCUS_942.49");
    /* User-authorized unimplemented BIOS boundary */
    abort();
}

/* Original SCUS_942.49 0x80030558, reviewed empty return body */
void sub_80030558(void)
{
    FUNCTION_MARKER(0x80030558, "SCUS_942.49");
}

uint32 sub_80052388(void)
{
    FUNCTION_MARKER(0x80052388, "SCUS_942.49");
    uint32 maximum = menu_player_capacity();
    uint32 result = menu_adjust_value(menu_settings.local_players, 1, maximum, 1);
    menu_settings.local_players = result;
    return result;
}

uint32 sub_800524B8(void)
{
    FUNCTION_MARKER(0x800524B8, "SCUS_942.49");
    uint32 result = menu_adjust_value(menu_settings.difficulty, 0, 2, 1);
    menu_settings.difficulty = result;
    return result;
}
