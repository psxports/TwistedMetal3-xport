#include "game_draft_signatures.h"

/* Unverified drafts, pending guest buffers and original ABI integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);


/* Unverified decompiler-derived draft */
MENU_PAGE *menu_configure_player(uint32 player)
{
    FUNCTION_MARKER(0x80054284, "SCUS_942.49");
    MENU_PAGE *menu = menu_state.page;
    menu_controller = player;
    for (uint32 index = 0; index < menu->count; ++index)
    {
        MENU_PAGE *child = menu->items[index].target;
        if (child && child != &menu_pages[PAGE_START])
            child->parent = &menu_pages[PAGE_PLAYER_1 + player];
    }
    selected_binding = 0;
    MENU_PAGE *settings = &menu_pages[PAGE_PLAYER_SETTINGS];
    settings->items[0].target = settings->parent;
    return settings;
}

/* Original SCUS_942.49 0x80014C04, complete MIPS and pseudocode reviewed */
uint32 sub_80014C04(uint32 *output, const uint32 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x80014C04, "SCUS_942.49");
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
        uint32 rounded = ((low >> 1) | high) + (low & 1);
        output[(index * 4) / 4] = rounded;
    }
    return high_shift;
}

/* Original SCUS_942.49 0x80030A74, complete MIPS and IDA pseudocode reviewed */
uint32 sub_80030A74(uint32 object)
{
    FUNCTION_MARKER(0x80030A74, "SCUS_942.49");
    sub_8002EE68(object);
    sint32 radius = terrain.effect_sprites[0].width;
    sub_80028B60(object + 8, radius);
    if (r_u8(object + 328) >= 2)
    {
        uint32 frame = r_u8(object + 329);
        uint8 next_frame = frame + 1;
        w_u8(object + 329, next_frame);
        sint32 frame_count = terrain.effect_animations[3].count;
        if (next_frame >= frame_count)
            w_u8(object + 329, 0);
        w_u8(object + 328, 0);
    }
    uint32 age = r_u8(object + 328) + 1;
    w_u8(object + 328, age);
    return age;
}

/* Original SCUS_942.49 0x8001560C, complete MIPS and pseudocode reviewed */
uint32 sub_8001560C(const uint16 *vector, const uint16 *normal, uint16 *output)
{
    FUNCTION_MARKER(0x8001560C, "SCUS_942.49");
    sint16 projected[3];
    sub_80015538(vector, normal, (uint16 *)projected);
    sint32 x = (sint16)vector[0];
    sint32 y = (sint16)vector[1];
    sint32 z = (sint16)vector[2];
    sint32 projected_x = projected[0];
    sint32 projected_y = projected[1];
    sint32 projected_z = projected[2];
    output[0] = x - projected_x;
    output[1] = y - projected_y;
    output[2] = z - projected_z;
    return projected_z;
}

/* Original SCUS_942.49 0x800302CC, complete MIPS and pseudocode reviewed */
uint32 sub_800302CC(uint32 object, const uint32 *parameters)
{
    FUNCTION_MARKER(0x800302CC, "SCUS_942.49");
    w_u32(object + 56, parameters[0]);
    w_u32(object + 60, parameters[1]);
    uint32 count = parameters[2];
    w_u32(object + 68, 0);
    w_u32(object + 72, 0);
    uint32 delta = 1 - count;
    uint32 mask = (sint32)delta >> 31;
    count = 1 - (delta & mask);
    delta = 30 - count;
    mask = (sint32)delta >> 31;
    w_u32(object + 64, count + (delta & mask));
    return sub_80030410(object);
}

/* Unverified decompiler-derived draft */
uint32 menu_draw_shared_lives(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800529DC, "SCUS_942.49");
    uint32 enabled = sub_80052978();
    uint32 selected = menu_settings.tournament.shared_lives;
    return menu_draw_option(y, &detail_shared_lives, 2, menu_yes_no_labels, selected, 3, enabled == 0);
}

/* Original SCUS_942.49 0x80015538, complete MIPS and pseudocode reviewed */
uint32 sub_80015538(const uint16 *vector, const uint16 *normal, uint16 *output)
{
    FUNCTION_MARKER(0x80015538, "SCUS_942.49");
    sint32 wide[3];
    wide[0] = (sint16)vector[0];
    wide[1] = (sint16)vector[1];
    wide[2] = (sint16)vector[2];
    sint32 projection = sub_80013A90((const uint32 *)wide, normal);
    sub_80014A3C(output, normal, projection, 12);
    return projection;
}

/* Original SCUS_942.49 0x800155A4, complete MIPS and pseudocode reviewed */
uint32 sub_800155A4(const uint32 *vector, const uint16 *normal, uint32 *output)
{
    FUNCTION_MARKER(0x800155A4, "SCUS_942.49");
    uint32 projected[3];
    sub_800154EC(vector, normal, projected);
    uint32 x = vector[0];
    uint32 y = vector[1];
    uint32 projected_x = projected[0];
    uint32 z = vector[2];
    uint32 projected_y = projected[1];
    uint32 projected_z = projected[2];
    output[0] = x - projected_x;
    output[1] = y - projected_y;
    output[2] = z - projected_z;
    return projected_z;
}

/* Original SCUS_942.49 0x80025F98, complete MIPS and pseudocode reviewed */
const VEHICLE_GROUP *vehicle_find_group(const VEHICLE_MODEL *model, uint32 kind)
{
    FUNCTION_MARKER(0x80025F98, "SCUS_942.49");
    for (uint32 i = 0; i < model->geometry->group_count; ++i)
    {
        if ((uint32)model->groups[i].kind == kind)
            return &model->groups[i];
    }
    return NULL;
}

/* Unverified decompiler-derived draft */
const VEHICLE_PROFILE *assets_vehicle_profile(uint32 kind)
{
    FUNCTION_MARKER(0x80026B24, "SCUS_942.49");
    uint32 resource_index = 0;
    while (resource_index < 16 && assets.vehicles[resource_index].kind != kind)
    {
        ++resource_index;
    }
    if (resource_index == 16)
        draft_unimplemented("Missing vehicle resource");
    const VEHICLE_RESOURCE *car = &assets.vehicles[resource_index];
    return car->has_profile ? &car->profile : NULL;
}

/* Original SCUS_942.49 0x80013BA0, complete MIPS and pseudocode reviewed */
uint32 sub_80013BA0(uint32 input)
{
    FUNCTION_MARKER(0x80013BA0, "SCUS_942.49");
    xport_gte_write_data(30, input);
    uint32 leading_pairs = xport_gte_read_data(31) >> 1;
    uint32 iterations = 22 - leading_pairs;
    uint32 normalized = input << ((leading_pairs * 2) & 31);
    uint32 root = 0;
    uint32 remainder = 0;
    do
    {
        remainder |= normalized >> 30;
        normalized <<= 2;
        root <<= 1;
        uint32 trial = (root << 1) + 1;
        --iterations;
        if ((sint32)remainder >= (sint32)trial)
        {
            remainder -= trial;
            ++root;
        }
        remainder <<= 2;
    } while (iterations);
    return root;
}

/* Original SCUS_942.49 0x80032E4C, complete MIPS and pseudocode reviewed */
uint32 sub_80032E4C(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80032E4C, "SCUS_942.49");
    object_create(19, (const uint32[]){vehicle, 30, 15});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    return object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1300});
}

/* Original SCUS_942.49 0x80015724, complete MIPS and pseudocode reviewed */
uint32 sub_80015724(uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x80015724, "SCUS_942.49");
    uint32 x_sign = (sint32)x >> 31;
    uint32 y_sign = (sint32)y >> 31;
    uint32 absolute_x = (x ^ x_sign) - x_sign;
    uint32 absolute_y = (y ^ y_sign) - y_sign;
    uint32 difference = absolute_x - absolute_y;
    uint32 difference_sign = (sint32)difference >> 31;
    sint32 selected = (difference & difference_sign) + absolute_y;
    return absolute_x + absolute_y - selected / 2;
}

/* Original SCUS_942.49 0x80013F78, complete MIPS and pseudocode reviewed */
uint32 *sub_80013F78(uint32 *output, uint32 scale, const sint16 *vector)
{
    FUNCTION_MARKER(0x80013F78, "SCUS_942.49");
    sint32 x = vector[0];
    sint32 y = vector[1];
    sint32 z = vector[2];
    xport_gte_write_data(8, scale);
    xport_gte_write_data(9, x);
    xport_gte_write_data(10, y);
    xport_gte_write_data(11, z);
    xport_gte_execute(0x190003D);
    output[0] = xport_gte_read_data(25);
    output[1] = xport_gte_read_data(26);
    output[2] = xport_gte_read_data(27);
    return output;
}

/* Original SCUS_942.49 0x80014EA8, complete MIPS and pseudocode reviewed */
uint32 sub_80014EA8(const sint16 *axis, uint32 angle, MATRIX *matrix)
{
    FUNCTION_MARKER(0x80014EA8, "SCUS_942.49");
    uint32 quaternion[4];
    sub_80014CC4(axis, angle, quaternion);
    return sub_80014D6C(quaternion, matrix);
}

/* Adapt fixed projectile arguments to the constructor payload */
uint32 sub_80026F64(GAME_OBJECT *object, uint32 owner, uint32 position, uint32 axis, uint32 length)
{
    FUNCTION_MARKER(0x80026F64, "SCUS_942.49");
    uint32 payload[4] = {owner, position, axis, length};
    return sub_80026E28(object, payload);
}

/* Unverified decompiler-derived draft */
uint32 game_format(char *output, uint32 capacity, const char *format, ...)
{
    FUNCTION_MARKER(0x800496E0, "SCUS_942.49");
    va_list arguments;
    va_start(arguments, format);
    uint32 result = game_format_args(output, capacity, format, &arguments);
    va_end(arguments);
    return result;
}
