#include "game_draft_signatures.h"

/* Unverified listing-derived normal C control flow */
/* TODO Supply missing boundary and local buffer adapters during integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Unverified listing-derived control flow */
uint32 menu_draw_game_type(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800522BC, "SCUS_942.49");
    uint32 selected = menu_settings.game_type;
    return menu_draw_option(y, &detail_game_type, 2, menu_game_type_labels, selected, 3, 0);
}

/* Original leaf constructor omitted from the IDA function exports */
uint32 portal_initialize(GAME_OBJECT *object, const WORLD_OBJECT *record)
{
    FUNCTION_MARKER(0x8002C2B4, "SCUS_942.49");
    object->portal = &record->portal;
    memcpy(object->position, record->portal.position, sizeof(object->position));
    object->radius = record->portal.radius;
    return 1;
}

/* Vehicle destruction pieces, blast effects and retirement */
uint32 sub_80023628(GAME_OBJECT *object, uint32 origin)
{
    FUNCTION_MARKER(0x80023628, "SCUS_942.49");
    uint32 position[4];
    uint32 velocity[4];
    uint32 color = 0x808080;
    uint32 flags;
    SVECTOR effect_position = {0};
    uint32 position_address = draft_local_address(position, sizeof(position));
    uint32 velocity_address = draft_local_address(velocity, sizeof(velocity));
    uint32 color_address = draft_local_address(&color, sizeof(color));
    uint32 flags_address = draft_local_address(&flags, sizeof(flags));
    uint32 effect_address = draft_local_address(&effect_position, sizeof(effect_position));
    uint32 matrix = object + 1536;
    uint32 model;
    uint32 offset = 36;
    uint32 index = 0;
    uint32 radius;
    uint32 origin_x;
    uint32 origin_y;
    uint32 origin_z;

    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    model = r_u32(object);
    while ((sint32)index < r_s32(model))
    {
        uint32 piece_x;
        uint32 piece_y;
        uint32 piece_z;
        uint32 random_x;
        uint32 random_y;
        uint32 random_z;
        uint32 position_x;
        uint32 position_y;
        uint32 position_z;
        uint32 old_x;
        uint32 old_y;
        uint32 old_z;
        uint32 delta_x;
        uint32 delta_y;
        uint32 delta_z;
        uint32 mesh;
        uint32 texture;
        uint32 material;
        sub_8005C3C4(model + offset + 16, position_address, flags_address);
        origin_x = r_u32(origin);
        origin_z = r_u32(origin + 8);
        origin_y = r_u32(origin + 4);
        velocity[0] = position[0] - origin_x;
        velocity[2] = position[2] - origin_z;
        velocity[1] = position[1] - origin_y;
        if ((sint32)velocity[1] > 0)
            velocity[1] = 0 - velocity[1];
        velocity[1] <<= 2;
        VectorNormal((VECTOR *)velocity, (VECTOR *)velocity);
        random_x = match_random();
        piece_x = velocity[0] * ((sint32)random_x % 1024 + 512);
        random_y = match_random();
        piece_y = velocity[1] * ((sint32)random_y % 1024 + 512);
        random_z = match_random();
        piece_z = velocity[2] * ((sint32)random_z % 1024 + 512);
        velocity[0] = piece_x;
        velocity[1] = piece_y;
        velocity[2] = piece_z;
        position_x = r_u32(object + 1556);
        position_y = r_u32(object + 1560);
        old_x = r_u32(object + 1568);
        position_z = r_u32(object + 1564);
        old_y = r_u32(object + 1572);
        old_z = r_u32(object + 1576);
        delta_x = position_x - old_x;
        delta_y = position_y - old_y;
        delta_z = position_z - old_z;
        velocity[0] += ((delta_x << 4) - delta_x) << 13;
        velocity[1] += ((delta_y << 4) - delta_y) << 13;
        velocity[2] += ((delta_z << 4) - delta_z) << 13;
        mesh = r_u32(object) + offset;
        texture = r_u32(object + 12);
        material = r_u32(object + 24);
        object_create(13, (const uint32[]){position_address, velocity_address, matrix, mesh, texture, material});
        model = r_u32(object);
        ++index;
        offset += 24;
    }
    radius = r_u32(object - 24) << 1;
    origin_x = r_u32(origin);
    origin_y = r_u32(origin + 4);
    origin_z = r_u32(origin + 8);
    effect_position.vx = origin_x;
    effect_position.vy = origin_y;
    effect_position.vz = origin_z;
    sub_800276AC(effect_address, 0, radius, 0, 0, 0xFFFFFFFF);
    object_create(9, (const uint32[]){effect_address, color_address, 80, 0x555, 128, 30, 0, 0, 0, 5, 1, 512, 512, 1});
    effect_position.vy = (uint32)(uint16)effect_position.vy - ((sint32)radius >> 1);
    sub_800276AC(effect_address, 2, radius, 0, 0, 0xFFFFFFFE);
    object_create(22, &(const SOUND_SPAWN){.sample = 21, .flags = 4, .pitch = 1100});
    if (object->vehicle.role == 1)
        pad_player_feedback(object->vehicle.player, 17);
    return object_request_removal(object);
}

/* Initialize a detached vehicle fragment */
uint32 sub_80036374(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x80036374, "SCUS_942.49");
    const uint32 *position = (const uint32 *)psx_addr(payload[0], 12);
    const uint32 *velocity = (const uint32 *)psx_addr(payload[1], 12);
    uint32 matrix = payload[2];
    uint32 x = position[0];
    uint32 y = position[1];
    uint32 z = position[2];
    w_u16(object + 2, y);
    w_u16(object + 4, z);
    w_u16(object, x);
    sint32 stored_x = r_s16(object);
    uint32 gravity = r_u32(0x80089CE0);
    w_u32(object + 8, (uint32)stored_x << 12);
    sint32 stored_y = r_s16(object + 2);
    w_u32(object + 16, (sint32)(z << 16) >> 4);
    w_u32(object + 12, (uint32)stored_y << 12);
    uint32 velocity_x = velocity[0];
    uint32 velocity_y = velocity[1];
    uint32 velocity_z = velocity[2];
    gravity <<= 12;
    w_u32(object + 20, velocity_x);
    w_u32(object + 24, velocity_y);
    w_u32(object + 28, velocity_z);
    w_u32(object + 32, gravity);
    gravity = sub_80015684(gravity, 8738, 18);
    w_u32(object + 32, gravity);
    gravity = sub_80015684(gravity, 8738, 18);
    w_u32(object + 32, gravity);
    sub_80014C04((uint32 *)psx_addr(object + 20, 12), (const uint32 *)psx_addr(object + 20, 12), 8738, 18);
    for (uint32 offset = 0; offset < 32; offset += 16)
    {
        uint32 first = r_u32(matrix + offset);
        uint32 second = r_u32(matrix + offset + 4);
        uint32 third = r_u32(matrix + offset + 8);
        uint32 fourth = r_u32(matrix + offset + 12);
        w_u32(object + 68 + offset, first);
        w_u32(object + 72 + offset, second);
        w_u32(object + 76 + offset, third);
        w_u32(object + 80 + offset, fourth);
    }
    stored_x = r_s16(object);
    stored_y = r_s16(object + 2);
    sint32 stored_z = r_s16(object + 4);
    w_u32(object + 88, stored_x);
    w_u32(object + 92, stored_y);
    w_u32(object + 96, stored_z);
    sint32 random_x = match_random();
    sint32 random_y = match_random();
    sint32 random_z = match_random();
    SVECTOR axis;
    axis.vx = random_x % 128 - 64;
    axis.vy = random_y % 128 - 64;
    axis.vz = random_z % 128 - 64;
    VectorNormalSS(&axis, &axis);
    sint32 random = match_random();
    sub_80014EA8(&axis.vx, random % 409, (MATRIX *)psx_addr(object + 36, 32));
    random = match_random();
    w_u32(object + 100, random % 4 + 1);
    w_u32(object + 104, payload[3]);
    w_u32(object + 108, payload[4]);
    w_u32(object + 112, payload[5]);
    return 1;
}

/* Original SCUS_942.49 0x800365E8, complete MIPS and pseudocode reviewed */
uint32 sub_800365E8(uint32 object)
{
    FUNCTION_MARKER(0x800365E8, "SCUS_942.49");
    WORLD_HIT collision;
    sint16 point[4], effect[4];
    uint32 effect_address = DRAFT_LOCAL_ADDRESS(effect, sizeof(effect));
    uint32 vy = r_u32(object + 24);
    uint32 gravity = r_u32(object + 32);
    uint32 x = r_u32(object + 8);
    uint32 vx = r_u32(object + 20);
    w_u32(object + 24, vy + gravity);
    uint32 y = r_u32(object + 12);
    uint32 z = r_u32(object + 16);
    vy = r_u32(object + 24);
    uint32 vz = r_u32(object + 28);
    w_u32(object + 8, x + vx);
    w_u32(object + 12, y + vy);
    w_u32(object + 16, z + vz);
    x = r_u32(object + 8) + 2048;
    z = r_u32(object + 16) + 2048;
    w_u32(object + 88, (sint32)x >> 12);
    y = r_u32(object + 12) + 2048;
    w_u32(object + 96, (sint32)z >> 12);
    w_u32(object + 92, (sint32)y >> 12);
    sub_8005BA24(object + 68, object + 36);
    uint32 result = r_u32(object + 100) - 1;
    w_u32(object + 100, result);
    if ((sint32)result > 0)
        return result;
    w_u32(object + 100, 4);
    x = r_u32(object + 88);
    y = r_u32(object + 92);
    z = r_u32(object + 96);
    point[0] = (sint16)x;
    point[1] = (sint16)y;
    point[2] = (sint16)z;
    if (world_trace_segment((const sint16 *)psx_addr(object, 6), point, 0, &collision) == 1)
    {
        uint32 descriptor = r_u32(object + 104);
        uint32 vertices = r_u32(object + 112);
        uint32 radius = sub_8002612C(descriptor, vertices);
        uint32 diameter = radius << 1;
        x = collision.position[0] + 2048;
        y = collision.position[1] + 2048;
        effect[0] = (sint16)((sint32)x >> 12);
        z = collision.position[2] + 2048;
        effect[1] = (sint16)((sint32)y >> 12);
        effect[2] = (sint16)((sint32)z >> 12);
        uint32 material = collision.material;
        sint32 texture = terrain.materials[material].kind;
        sub_800276AC(effect_address, 0, diameter, texture, 0, 0xFFFFFFFF);
        uint32 effect_y = (uint16)effect[1];
        effect[1] = effect_y - radius;
        material = collision.material;
        texture = terrain.materials[material].kind;
        sub_800276AC(effect_address, 2, diameter, texture, 0, 0xFFFFFFFE);
        return object_request_removal(object);
    }
    sint32 point_x = point[0];
    uint32 point_y = (uint16)point[1];
    uint32 point_z = (uint16)point[2];
    w_u16(object, point_x);
    w_u16(object + 2, point_y);
    w_u16(object + 4, point_z);
    sub_80015298((MATRIX *)psx_addr(object + 68, 18));
    point_x = point[0];
    sint32 signed_y = point[1];
    sint32 signed_z = point[2];
    w_u16(object - 20, point_x);
    w_u16(object - 18, signed_y);
    w_u16(object - 16, signed_z);
    return object - 20;
}

/* Original SCUS_942.49 0x8002612C, complete MIPS and pseudocode reviewed */
uint32 sub_8002612C(uint32 descriptor, uint32 vertices)
{
    FUNCTION_MARKER(0x8002612C, "SCUS_942.49");
    sint32 center[3] = {0, 0, 0};
    sint32 difference[4];
    uint32 difference_address = DRAFT_LOCAL_ADDRESS(difference, sizeof(difference));
    uint32 point = vertices;
    sint32 index = 0;
    while (index < r_s16(descriptor + 6))
    {
        sint32 x = r_s16(point);
        sint32 y = r_s16(point + 2);
        sint32 z = r_s16(point + 4);
        center[0] += x;
        center[1] += y;
        center[2] += z;
        ++index;
        point += 8;
    }
    uint32 axis;
    for (axis = 0; axis < 3; ++axis)
    {
        sint32 count = r_s16(descriptor + 6);
        if (count == 0)
            center[axis] = center[axis] < 0 ? 1 : -1;
        else
            center[axis] /= count;
    }
    point = vertices;
    index = 0;
    sint32 maximum = 0;
    while (index < r_s16(descriptor + 6))
    {
        sint32 x = r_s16(point);
        sint32 y = r_s16(point + 2);
        sint32 z = r_s16(point + 4);
        difference[0] = x - center[0];
        difference[2] = z - center[2];
        difference[1] = y - center[1];
        sub_8005C0FC(difference_address, difference_address);
        uint32 x_squared = difference[0];
        uint32 y_squared = difference[1];
        uint32 z_squared = difference[2];
        uint32 sum = x_squared + y_squared + z_squared;
        if (maximum < (sint32)sum)
            maximum = sum;
        ++index;
        point += 8;
    }
    return sub_8005B124(maximum);
}

uint32 hud_remove_message(uint32 player)
{
    FUNCTION_MARKER(0x800415A8, "SCUS_942.49");
    HUD_MESSAGES *messages = &frame_render.messages[player];
    for (uint32 i = 1; i < messages->count; ++i)
    {
        strcpy(messages->lines[i - 1], messages->lines[i]);
    }
    return --messages->count;
}

uint32 password_generate(uint32 seed, uint32 level, uint32 vehicle, uint16 *output)
{
    FUNCTION_MARKER(0x800512BC, "SCUS_942.49");
    uint32 result;
    seed += 3 * level + 24 * vehicle;
    do
    {
        password_generate_buttons(output, seed);
        seed += 384;
        result = password_is_cheat(output);
    } while (result != 0);
    return result;
}

uint32 cheat_matches(const uint16 *input, const uint16 *expected)
{
    FUNCTION_MARKER(0x80047FF8, "SCUS_942.49");
    while (*input && *expected)
    {
        uint32 value = *input++;
        uint32 swapped = ((value & 0xAAAA) >> 1) | ((value & 0x5555) << 1);
        if (swapped != *expected++)
            return 0;
    }
    return !*input && !*expected;
}

uint32 password_is_cheat(const uint16 *input)
{
    FUNCTION_MARKER(0x80048140, "SCUS_942.49");
    for (uint32 index = 0; index < CHEAT_COUNT; ++index)
    {
        if (cheat_matches(input, cheat_codes[index]))
            return 1;
    }
    return 0;
}

const BUTTON_ICON *controls_find_icon(uint32 mask, uint32 mode)
{
    FUNCTION_MARKER(0x8004F6E0, "SCUS_942.49");
    static const BUTTON_ICON icons[18] = {
        {0x0020, "a"},
        {0x0010, "c"},
        {0x0020, "d"},
        {0x0010, "f"},
        {0x0040, "h"},
        {0x0080, "i"},
        {0x8000, "k"},
        {0x2000, "l"},
        {0x1000, "m"},
        {0x4000, "n"},
        {0x0100, "o"},
        {0x0800, "p"},
        {0x0004, "q"},
        {0x0008, "r"},
        {0x0001, "s"},
        {0x0002, "t"},
        {0x0200, "u"},
        {0x0400, "v"},
    };
    for (uint32 index = 0; index < 18; ++index)
    {
        const BUTTON_ICON *icon = &icons[index];
        if ((icon->mask & mask) == 0)
            continue;
        char kind = icon->label[0];
        if (mode == 1 ? (kind == 'h' || kind == 'i') : (kind == 'a' || kind == 'f'))
            continue;
        return icon;
    }
    return NULL;
}

const char *controls_icon_label(uint32 mask, uint32 mode)
{
    FUNCTION_MARKER(0x8004F78C, "SCUS_942.49");
    const BUTTON_ICON *icon = controls_find_icon(mask & 0xFFFF, mode);
    return icon ? icon->label : NULL;
}
