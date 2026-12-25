#include "game_draft_support.h"
#include "game_draft_signatures.h"

/* Unverified draft; TODO items require later review */
uint32 menu_draw_vehicle(uint32 unused, uint32 y, uint32 player)
{
    FUNCTION_MARKER(0x80053C40, "SCUS_942.49");
    uint32 vehicle = menu_settings.vehicle_types[player];
    const char *text = vehicle_names[vehicle];
    uint32 controller;
    uint32 buttons;
    GAME_OBJECT *object;
    uint32 result;

    hud_draw_text(text, &small_font, 300, y, &frame_render.draw->layers[1], 24, 1, 1);
    if (match_settings.flow.display_mode != 2)
        return 2;
    controller = menu_controller;
    buttons = pad_inputs[controller].buttons;
    if (!(buttons & 0x800) || (buttons & 4))
        frame_render.cameras[0].orbit = frame_render.cameras[0].orbit + 25;
    else if (buttons & 8)
        frame_render.cameras[0].orbit = frame_render.cameras[0].orbit - 25;
    XASSERT(vehicle < VEHICLE_CAPACITY);
    object = match_settings.registry.vehicles[vehicle];
    frame_render.cameras[0].reset = 1;
    frame_render.cameras[0].mode = 4;
    frame_render.cameras[0].vehicle = object;
    object = match_settings.registry.vehicles[vehicle];
    object->vehicle.input.weapon = 15;
    result = sub_80033CFC(object);
    object->vehicle.input.fire_weapon = result == 0;
    return result;
}

/* Unverified draft; TODO items require later review */
uint32 sound_listener_pitch(const GAME_CAMERA *listener, const GAME_OBJECT *sound)
{
    FUNCTION_MARKER(0x80040DC8, "SCUS_942.49");
    VECTOR relative;
    SVECTOR direction;
    SVECTOR velocity;
    uint32 x, y, z, previous_x, previous_y, previous_z;
    uint32 source_projection;
    uint32 listener_projection;
    uint32 ratio;
    sint32 numerator;
    sint32 denominator;
    sint32 pitch;

    /* shared normalization profile remains an integration dependency */
    x = sound->sound.position[0];
    y = sound->sound.position[1];
    previous_x = listener->position[0];
    z = sound->sound.position[2];
    previous_z = listener->position[2];
    previous_y = listener->position[1];
    relative.vx = x - previous_x;
    relative.vz = z - previous_z;
    relative.vy = y - previous_y;
    relative.pad = 0;
    /* secondary GTE state is overwritten before a supported consumer */
    direction.pad = 0;
    VectorNormalS(&relative, &direction);
    x = sound->sound.position[0];
    y = sound->sound.position[1];
    previous_x = sound->sound.previous[0];
    z = sound->sound.position[2];
    previous_y = sound->sound.previous[1];
    previous_z = sound->sound.previous[2];
    velocity.vx = x - previous_x;
    velocity.vy = y - previous_y;
    velocity.vz = z - previous_z;
    velocity.pad = 0;
    source_projection = sub_80013E5C(&velocity, &direction);
    x = listener->position[0];
    previous_x = listener->previous[0];
    y = listener->position[1];
    z = listener->position[2];
    previous_z = listener->previous[2];
    previous_y = listener->previous[1];
    velocity.vx = x - previous_x;
    velocity.vz = z - previous_z;
    velocity.vy = y - previous_y;
    listener_projection = sub_80013E5C(&velocity, &direction);
    numerator = (listener_projection + 546) << 12;
    denominator = source_projection + 546;
    if (!denominator)
        ratio = numerator < 0 ? 1 : 0xFFFFFFFF;
    else if (numerator == (-2147483647 - 1) && denominator == -1)
        ratio = 0x80000000;
    else
        ratio = numerator / denominator;
    pitch = sound->sound.pitch;
    if (ratio >= 8193)
        return pitch;
    return (sint32)(pitch * ratio + 2048) >> 12;
}

/* Original SCUS_942.49 0x80030410, complete MIPS and pseudocode reviewed */
uint32 sub_80030410(uint32 object)
{
    FUNCTION_MARKER(0x80030410, "SCUS_942.49");
    uint32 vehicle = r_u32(object + 56);
    if (!vehicle_is_registered(vehicle))
        return 0;
    for (uint32 group = 0; group < 2; ++group)
    {
        uint32 source = vehicle + 1536 + group * 16;
        uint32 a = r_u32(source);
        uint32 b = r_u32(source + 4);
        uint32 c = r_u32(source + 8);
        uint32 d = r_u32(source + 12);
        uint32 destination = object + 24 + group * 16;
        w_u32(destination, a);
        w_u32(destination + 4, b);
        w_u32(destination + 8, c);
        w_u32(destination + 12, d);
    }
    sub_80026B88(vehicle, 2, (SVECTOR *)psx_addr(object + 8, sizeof(SVECTOR)));
    sint32 x = r_s16(vehicle + 1540);
    sint32 y = r_s16(vehicle + 1546);
    sint32 z = r_s16(vehicle + 1552);
    w_u16(object, x);
    w_u16(object + 2, y);
    w_u16(object + 4, z);
    uint32 velocity[3];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 a = r_u32(vehicle + 2408 + axis * 4);
        uint32 b = r_u32(vehicle + 2296 + axis * 4);
        velocity[axis] = (sint32)(a + b) / 2;
    }

    uint32 projection = sub_80013A90(velocity, (const uint16 *)psx_addr(object, 6));
    sint32 speed = ((sint32)(projection + 2048) >> 12) + 4000;
    sub_80013FB4(velocity, speed, (const sint16 *)psx_addr(object, 6));
    w_u16(object + 16, velocity[0]);
    w_u16(object + 18, velocity[1]);
    w_u16(object + 20, velocity[2]);
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80033D4C(GAME_OBJECT *vehicle, uint32 *force)
{
    FUNCTION_MARKER(0x80033D4C, "SCUS_942.49");
    if (cheat_enabled(15))
    {
        uint32 x = force[0];
        uint32 z = force[2];
        force[0] = x << 1;
        uint32 y = force[1];
        force[2] = z << 1;
        force[1] = y << 1;
    }
    for (uint32 index = 0; index < 8; ++index)
    {
        uint32 node = vehicle + 1592 + index * 112;
        uint32 x = r_u32(node + 68);
        uint32 y = r_u32(node + 72);
        uint32 force_x = force[0];
        uint32 z = r_u32(node + 76);
        uint32 force_z = force[2];
        uint32 force_y = force[1];
        w_u32(node + 68, x + force_x);
        w_u32(node + 76, z + force_z);
        w_u32(node + 72, y + force_y);
    }
    sint32 rounded_force[3];
    rounded_force[0] = (sint32)(force[0] + 2048) >> 12;
    rounded_force[1] = (sint32)(force[1] + 2048) >> 12;
    rounded_force[2] = (sint32)(force[2] + 2048) >> 12;
    sint32 magnitude = sub_80013D64((const uint32 *)rounded_force);
    uint32 feedback = 1;
    for (uint32 index = 0; index < 6; ++index)
    {
        if (magnitude < r_s32(0x8008A690 + (index << 2)))
        {
            feedback += index;
            break;
        }
    }
    if (vehicle->vehicle.role == 1)
        return pad_player_feedback(vehicle->vehicle.player, feedback);
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80031CDC(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80031CDC, "SCUS_942.49");
    sub_8005B8D4();
    uint32 local_matrix[8], combined_matrix[8];
    for (uint32 block = 0; block < 2; ++block)
    {
        uint32 offset = block * 16;
        uint32 first = r_u32(object + 116 + offset);
        uint32 second = r_u32(object + 120 + offset);
        uint32 third = r_u32(object + 124 + offset);
        uint32 fourth = r_u32(object + 128 + offset);
        local_matrix[block * 4] = first;
        local_matrix[block * 4 + 1] = second;
        local_matrix[block * 4 + 2] = third;
        local_matrix[block * 4 + 3] = fourth;
    }
    uint32 local_address = DRAFT_LOCAL_ADDRESS(local_matrix, sizeof(local_matrix));
    uint32 combined_address = DRAFT_LOCAL_ADDRESS(combined_matrix, sizeof(combined_matrix));
    uint32 yaw = r_u32(object + 148) << 7;
    sub_8005CA24(yaw, local_address);
    sub_8005B614(view, local_address, combined_address);
    sub_8005BD24(combined_address);
    sub_8005BDB4(combined_address);
    effect_draw_mesh(&terrain.effect_meshes[6], ordering_table, cursor, end);
    sub_8005B978();
    uint32 result = r_u8(object + 335);
    if (result)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

/* Original SCUS_942.49 0x80014EDC, complete MIPS and pseudocode reviewed */
uint32 sub_80014EDC(const uint32 *origin, const sint16 *axis, uint32 angle, MATRIX *matrix)
{
    FUNCTION_MARKER(0x80014EDC, "SCUS_942.49");
    sub_80014EA8(axis, angle, matrix);
    sint32 coefficient = matrix->m[0][0];
    sint32 origin_x = (sint32)origin[0];
    uint32 product_x = (sint64)coefficient * origin_x;
    coefficient = matrix->m[0][1];
    sint32 origin_y = (sint32)origin[1];
    uint32 product_y = (sint64)coefficient * origin_y;
    coefficient = matrix->m[0][2];
    sint32 origin_z = (sint32)origin[2];
    uint32 product_z = (sint64)coefficient * origin_z;
    uint32 projection = (sint32)(product_x + product_y + product_z + 2048) >> 12;
    coefficient = matrix->m[1][0];
    matrix->t[0] = (uint32)origin_x - projection;

    origin_x = (sint32)origin[0];
    product_x = (sint64)coefficient * origin_x;
    coefficient = matrix->m[1][1];
    origin_y = (sint32)origin[1];
    product_y = (sint64)coefficient * origin_y;
    coefficient = matrix->m[1][2];
    origin_z = (sint32)origin[2];
    product_z = (sint64)coefficient * origin_z;
    projection = (sint32)(product_x + product_y + product_z + 2048) >> 12;
    matrix->t[1] = (uint32)origin_y - projection;

    coefficient = matrix->m[2][0];
    origin_x = (sint32)origin[0];
    product_x = (sint64)coefficient * origin_x;
    coefficient = matrix->m[2][1];
    origin_y = (sint32)origin[1];
    product_y = (sint64)coefficient * origin_y;
    coefficient = matrix->m[2][2];
    origin_z = (sint32)origin[2];
    product_z = (sint64)coefficient * origin_z;
    projection = (sint32)(product_x + product_y + product_z + 2048) >> 12;
    matrix->t[2] = (uint32)origin_z - projection;
    return projection;
}

/* Original SCUS_942.49 0x8002BF14, complete MIPS and Ghidra pseudocode reviewed */
uint32 sub_8002BF14(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002BF14, "SCUS_942.49");
    uint32 units = pickup->pickup.units;
    uint32 product = r_u32(vehicle + 4096) * units;
    sint64 magic_product = (sint64)(sint32)product * 0x51EB851F;
    sint32 high_product = magic_product >> 32;
    sint32 amount = (high_product >> 5) - ((sint32)product >> 31);
    uint32 difference = 1 - match_settings.registry.count;
    uint32 mask = (sint32)difference >> 31;
    uint32 divisor = 1 - (difference & mask);
    uint32 mode = match_settings.difficulty;
    sint32 scale = mode == 2 ? terrain.environment.hard_health_delay_scale : terrain.environment.health_delay_scale;
    uint32 lifetime = pickup->pickup.base_delay;
    uint32 scaled = scale * lifetime;
    scaled *= match_settings.participant_count;
    sint32 numerator = scaled;
    sint32 denominator = divisor;
    uint32 quotient;
    /* Preserve the original unguarded MIPS signed DIV results */
    if (denominator == 0)
        quotient = numerator < 0 ? 1 : 0xFFFFFFFF;
    else if (numerator == (-2147483647 - 1) && denominator == -1)
        quotient = 0x80000000;
    else
        quotient = numerator / denominator;
    uint32 duration = (sint32)(quotient + 2048) >> 12;
    duration &= 0xFFFF;
    pickup->pickup.delay = (uint16)(duration * 30);
    vehicle_apply_damage(vehicle, 0, 0 - (uint32)amount, 0, 0);
    return 1;
}

/* Original SCUS_942.49 0x80028B60, complete MIPS and pseudocode reviewed */
uint32 sub_80028B60(uint32 position, uint32 size)
{
    FUNCTION_MARKER(0x80028B60, "SCUS_942.49");
    uint32 vertical_range = size << 2;
    uint32 delta = vertical_range - 128;
    uint32 mask = (sint32)delta >> 31;
    vertical_range -= delta & mask;
    sint32 horizontal_range = (sint32)size / 2;
    if (horizontal_range < 32)
        horizontal_range = 32;
    sint32 random = match_random();
    sint32 vertical_divisor = (sint32)vertical_range >> 1;
    sint32 remainder = random % vertical_divisor;
    sint16 direction[3];
    direction[0] = 0;
    direction[2] = 0;
    uint32 vertical = remainder;
    vertical -= vertical_range;
    direction[1] = vertical;
    random = match_random();
    remainder = random % horizontal_range;
    sint32 half_range = horizontal_range / 2;
    sint32 x = r_s16(position);
    sint32 y = r_s16(position + 2);
    sint32 offset = remainder - half_range;
    sint32 z = r_s16(position + 4);
    sint16 point[3];
    point[0] = x + offset;
    point[1] = y + offset / 4;
    point[2] = z + offset;
    uint32 point_address = draft_local_address(point, sizeof(point));
    uint32 direction_address = draft_local_address(direction, sizeof(direction));
    return object_create(4, (const uint32[]){5, point_address, direction_address, size, 0, 0xFFFFFFFE, 30});
}

uint32 assets_load_menu(uint8 *buffer, uint32 result)
{
    FUNCTION_MARKER(0x80048A90, "SCUS_942.49");
    uint32 offsets[15];
    if (result < sizeof(offsets))
        draft_unimplemented("Missing menu directory");
    memcpy(offsets, buffer, sizeof(offsets));
    if ((offsets[0] & 3) || offsets[0] < sizeof(offsets) || offsets[0] > result - 28)
        draft_unimplemented("Invalid menu model offset");
    typedef struct
    {
        uint8 vertex_count;
        uint8 face_count;
        uint16 first_vertex;
        uint32 face_offset;
    } MENU_GROUP;
    _Static_assert(sizeof(MENU_GROUP) == 8 && sizeof(MENU_FACE) == 20 && sizeof(SVECTOR) == 8, "menu geometry layout");
    uint32 counts[3];
    memcpy(counts, buffer + offsets[0], sizeof(counts));
    uint32 groups = counts[0], faces = counts[1], vertices = counts[2];
    if (groups != 8 || offsets[1] > result ||
        offsets[0] + 28ULL + groups * 8ULL + faces * 20ULL + vertices * 8ULL > offsets[1])
        draft_unimplemented("Invalid menu model directory");
    const uint8 *directory = buffer + offsets[0] + 28;
    const MENU_FACE *polygons = (const MENU_FACE *)(directory + groups * sizeof(MENU_GROUP));
    const SVECTOR *points = (const SVECTOR *)(polygons + faces);
    for (uint32 index = 0; index < groups; ++index)
    {
        MENU_GROUP group;
        memcpy(&group, directory + index * sizeof(group), sizeof(group));
        uint32 first = group.face_offset / sizeof(MENU_FACE);
        if (group.face_offset % sizeof(MENU_FACE) || first + group.face_count > faces ||
            group.first_vertex + group.vertex_count > vertices)
            draft_unimplemented("Invalid menu mesh span");
        MENU_MESH *mesh = &assets.menu.meshes[index];
        mesh->faces = polygons + first;
        mesh->vertices = points + group.first_vertex;
        mesh->face_count = group.face_count;
        for (uint32 face = 0; face < mesh->face_count; ++face)
        {
            const MENU_FACE *polygon = &mesh->faces[face];
            uint32 corners = (polygon->color >> 24) == 56 ? 4 : 3;
            for (uint32 corner = 0; corner < corners; ++corner)
            {
                if (polygon->vertex[corner] >= group.vertex_count)
                    draft_unimplemented("Invalid menu vertex index");
            }
        }
    }
    for (uint32 index = 0; index < 14; ++index)
    {
        uint32 offset = offsets[index + 1];
        uint32 end = index == 13 ? result : offsets[index + 2];
        if ((offset & 3) || offset < offsets[0] + 28 || end <= offset || end > result)
            draft_unimplemented("Invalid portrait span");
        TIM_VIEW image = {buffer + offset, end - offset};
        assets.menu.portraits[index] = image;
        const WORLD_TEXTURE *portrait = &terrain.textures[25];
        uint32 packed_clut, packed_page, u, v, x, y;
        packed_clut = portrait->clut;
        packed_page = portrait->page;
        u = portrait->left;
        v = portrait->top;
        x = ((packed_page << 6) & 0x7C0) + (u >> 1);
        y = ((packed_page << 4) & 0x100) | ((packed_page >> 2) & 0x200) | v;
        tim_position(image, x, y, (packed_clut & 63) << 4, packed_clut >> 6);
    }
    return result;
}

/* Original SCUS_942.49 0x8002F9F8, complete MIPS and pseudocode reviewed */
uint32 sub_8002F9F8(GAME_OBJECT *effect, const uint32 *parameters)
{
    FUNCTION_MARKER(0x8002F9F8, "SCUS_942.49");
    uint32 owner = parameters[0];
    const sint16 *position = (const sint16 *)psx_addr(parameters[1], 6);
    w_u32(effect + 48, owner);
    w_u32(effect + 4, 0);
    w_u32(effect + 12, 0);
    w_u32(effect, 4096);
    w_u32(effect + 8, 4096);
    w_u16(effect + 16, 4096);
    w_u32(effect + 20, position[0]);
    sint32 x = position[0];
    sint32 y = position[1];
    sint32 z = position[2];
    uint32 height = sub_80013420(x, y, z);
    w_u32(effect + 24, height);
    z = position[2];
    uint32 stored_x = r_u32(effect + 20);
    uint32 stored_y = r_u32(effect + 24);
    effect->position[0] = (sint16)stored_x;
    w_u32(effect + 28, z);
    effect->position[1] = (sint16)stored_y;
    effect->position[2] = (sint16)z;
    effect->radius = 2048;
    w_u32(effect + 40, 512);
    w_u32(effect + 44, 40960);
    w_u16(effect + 74, 1200);
    w_u16(effect + 72, 4);
    sint32 duration = r_s16(effect + 74);
    w_u16(effect + 34, 0);
    w_u16(effect + 36, 0);
    object_create(22, &(const SOUND_SPAWN){.sample = 4, .flags = 13, .owner = effect, .pitch = duration, .volume = 255});
    w_u16(effect + 76, 0);
    w_u32(effect + 80, 0);
    return effect_create_proxies(effect, position);
}

/* Original SCUS_942.49 0x80032D5C, complete MIPS and pseudocode reviewed */
uint32 sub_80032D5C(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80032D5C, "SCUS_942.49");
    uint32 x = r_u32(vehicle + 1556);
    uint32 y = r_u32(vehicle + 1560);
    uint32 z = r_u32(vehicle + 1564);
    SVECTOR position = {0};
    position.vx = x;
    position.vy = y;
    position.vz = z;
    SVECTOR velocity = {0};
    uint32 color = 0x808080;
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 velocity_address = draft_local_address(&velocity, sizeof(velocity));
    uint32 color_address = draft_local_address(&color, sizeof(color));
    sub_80032C64(vehicle, velocity_address);
    uint32 finish = r_u32(0x80089D3C);
    position.vy -= 20;
    uint32 texture = 4;
    uint32 start = r_u32(0x80089D38);
    object_create(9, (const uint32[]){position_address, color_address, 40, 0, 200, 15, vehicle, velocity_address, vehicle + 1536, texture, 1, start, finish, 0});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    return object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 940});
}

/* Unverified draft; TODO items require later review */
uint32 sub_80051C04(void)
{
    FUNCTION_MARKER(0x80051C04, "SCUS_942.49");
    uint32 limit;
    if (menu_settings.game_type == 1)
        limit = 4;
    else
    {
        if ((sint32)menu_settings.remote_players >= 2)
            menu_settings.remote_players = 1;
        limit = 2 - menu_settings.remote_players;
    }
    if ((sint32)limit <= 0)
        limit = 1;
    if ((sint32)limit < (sint32)menu_settings.local_players)
        menu_settings.local_players = limit;
    sint32 available = 0;
    while (available < 4)
    {
        if (pad_inputs[available].disconnected_frames)
            break;
        ++available;
    }
    if ((sint32)menu_settings.local_players >= available + 1)
        menu_settings.local_players = available ? available : 1;
    if (menu_settings.game_type != 1)
        return 1;
    uint32 players = menu_settings.local_players;
    uint32 others = menu_settings.remote_players;
    uint32 result = (sint32)(players + others) < 2;
    if (!result)
        menu_settings.opponents = 0;
    return result;
}

uint32 hud_message_args(sint32 player, const char *format, va_list *arguments)
{
    FUNCTION_MARKER(0x800416A0, "SCUS_942.49");
    if ((uint32)player >= 4)
        return 0;
    if (player >= (sint32)match_settings.local_players)
        return 0x800D0000;
    HUD_MESSAGES *messages = &frame_render.messages[player];
    if (!frame_render.message_capacity)
        draft_unimplemented("HUD message queue not initialized");
    if (messages->count == frame_render.message_capacity)
    {
        hud_remove_message(player);
        messages->remaining = 60;
    }
    else if (!messages->count)
        messages->remaining = 60;
    if (messages->count >= 3)
        draft_unimplemented("Invalid HUD message count");
    game_format_args(messages->lines[messages->count], sizeof(messages->lines[0]), format, arguments);
    return ++messages->count;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8002F1C0(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view_matrix)
{
    FUNCTION_MARKER(0x8002F1C0, "SCUS_942.49");
    if (r_u8(object + 321) == 1)
        sub_8002E2D4(object, ordering_table, cursor, end);
    uint32 result = r_u16(object + 110);
    if (result)
        return result;
    sub_8005B8D4();
    uint32 matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B614(view_matrix, object + 116, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    effect_draw_mesh(&terrain.effect_meshes[0], ordering_table, cursor, end);
    sub_8005B978();
    result = r_u8(object + 335);
    if (result)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004B500(uint32 vehicle, uint32 effect)
{
    FUNCTION_MARKER(0x8004B500, "SCUS_942.49");
    uint32 active = r_u32(vehicle + 0xFD4);
    w_u32(vehicle + 0xFD8, 1);
    if (active)
    {
        if (active == effect)
            return 0;
        w_u8(active + 8, 0);
        w_u8(active + 9, 0);
        vehicle_schedule_turbo(vehicle);
        return 1;
    }

    EFFECT_DESCRIPTOR descriptor;

    sint32 x = r_s16(vehicle - 20);
    sint32 y = r_s16(vehicle - 18);
    sint32 z = r_s16(vehicle - 16);
    descriptor.kind = 6;
    descriptor.scale = 128;
    descriptor.lifetime = 20;
    descriptor.material = 3;
    descriptor.sound = 4;
    descriptor.flags = 0;
    descriptor.x = x;
    descriptor.radius = 120;
    descriptor.height = 120;
    descriptor.appearance = 0;
    descriptor.z = z;
    descriptor.y = y;
    uint32 parameters = DRAFT_LOCAL_ADDRESS(&descriptor, sizeof(descriptor));
    uint32 created = object_create(6, (const uint32[]){parameters});
    w_u32(vehicle + 0xFD4, created);
    return 1;
}

/* Original SCUS_942.49 0x8001B010, complete MIPS and pseudocode reviewed */
AI_STATE vehicle_try_random_route(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001B010, "SCUS_942.49");
    uint32 remaining = vehicle->vehicle.route_timer - 1;
    vehicle->vehicle.route_timer = (uint16)remaining;
    if ((sint16)remaining >= 0)
        return AI_STAY;
    uint32 random = match_random();
    uint32 jitter = random % 300 / 4;
    uint32 base_delay = vehicle->vehicle.route_delay;
    vehicle->vehicle.route_timer = (uint16)(base_delay + jitter);
    random = match_random();
    uint32 route_length = random % 4 + 2;
    if (!vehicle_route_randomly(vehicle, route_length))
        return AI_STAY;
    vehicle_set_target(vehicle, 0, 0);
    vehicle->vehicle.objective = 5;
    return AI_FOLLOW_ROUTE;
}

/* Install a vehicle pose and reset particle and wheel motion */
uint32 sub_80023EC0(GAME_OBJECT *vehicle, const MATRIX *matrix)
{
    FUNCTION_MARKER(0x80023EC0, "SCUS_942.49");
    uint32 words[4];
    uint32 block;
    uint32 index;
    for (block = 0; block < 2; ++block)
    {
        memcpy(words, (const uint8 *)matrix + block * 16, sizeof(words));
        for (index = 0; index < 4; ++index)
            w_u32(vehicle + 1536 + block * 16 + index * 4, words[index]);
    }
    vehicle_transform_particles(vehicle);
    for (index = 0; index < 8; ++index)
    {
        uint32 particle = vehicle + 1592 + index * 112;
        sint16 x = r_s16(particle + 12);
        sint16 y = r_s16(particle + 14);
        sint16 z = r_s16(particle + 16);
        w_u16(particle + 4, x);
        w_u16(particle + 6, y);
        w_u16(particle + 8, z);
        w_u32(particle + 32, 0);
        w_u32(particle + 36, 0);
        w_u32(particle + 40, 0);
    }
    for (index = 0; index < 4; ++index)
    {
        vehicle->vehicle.wheels[index].travel = 0;
        vehicle->vehicle.wheels[index].rotation = 0;
    }
    return 0;
}

/* Original SCUS_942.49 0x8001441C, complete MIPS and pseudocode reviewed */
uint32 sub_8001441C(uint32 pitch, uint32 yaw, uint32 matrix)
{
    FUNCTION_MARKER(0x8001441C, "SCUS_942.49");
    sint32 signed_pitch = pitch;
    sint32 pitch_sign = signed_pitch >> 31;
    if (pitch == 0x80000000)
        xport_mips_overflow_exception(0x8001442C);
    uint32 pitch_index = ((signed_pitch + pitch_sign) ^ pitch_sign) & 0xFFF;
    uint32 pitch_pair = r_u32(0x80081E38 + pitch_index * 4);
    sint32 signed_yaw = yaw;
    sint32 yaw_sign = signed_yaw >> 31;
    if (yaw == 0x80000000)
        xport_mips_overflow_exception(0x80014448);
    uint32 yaw_index = ((signed_yaw + yaw_sign) ^ yaw_sign) & 0xFFF;
    uint32 yaw_pair = r_u32(0x80081E38 + yaw_index * 4);
    sint32 pitch_cosine = (sint32)pitch_pair >> 16;
    sint32 pitch_sine = (sint16)pitch_pair;
    pitch_sine = (pitch_sine + pitch_sign) ^ pitch_sign;
    sint32 yaw_cosine = (sint32)yaw_pair >> 16;
    sint32 yaw_sine = (sint16)yaw_pair;
    xport_gte_write_data(8, yaw_cosine);
    xport_gte_write_data(9, pitch_sine);
    xport_gte_write_data(10, pitch_cosine);
    yaw_sine = (yaw_sine + yaw_sign) ^ yaw_sign;
    xport_gte_execute(0x198003D);
    uint32 negative_pitch_sine = -pitch_sine;
    uint32 pitch_word = (negative_pitch_sine << 16) | (uint16)pitch_cosine;
    uint32 first_sine = xport_gte_read_data(9);
    uint32 first_cosine = xport_gte_read_data(10);
    xport_gte_write_data(8, yaw_sine);
    xport_gte_write_data(9, pitch_sine);
    xport_gte_write_data(10, pitch_cosine);
    uint32 negative_yaw_sine = (uint16)(-yaw_sine);
    xport_gte_execute(0x198003D);
    w_u32(matrix + 8, pitch_word);
    w_u32(matrix + 12, negative_yaw_sine | (first_sine << 16));
    w_u16(matrix + 16, first_cosine);
    uint32 second_sine = xport_gte_read_data(9);
    uint32 second_cosine = xport_gte_read_data(10);
    w_u32(matrix, (uint16)yaw_cosine | (second_sine << 16));
    w_u32(matrix + 4, (uint16)second_cosine);
    return matrix;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80038B10(uint32 object)
{
    FUNCTION_MARKER(0x80038B10, "SCUS_942.49");
    uint32 kind = r_u8(object + 13);
    sint32 first_frame = terrain.materials[kind].expanding.first_frame;
    sint32 frame = r_s8(object + 6);
    sint32 slot = terrain.first_effect + first_frame + frame;
    if ((uint32)slot >= terrain.texture_count)
        draft_unimplemented("Invalid terrain effect texture");
    const WORLD_TEXTURE *texture = &terrain.textures[slot];
    uint32 flipped = r_u8(object + 12);
    w_u16(object + 22, texture->clut);
    w_u16(object + 26, texture->page);
    uint32 u = flipped ? texture->right : texture->left;
    w_u8(object + 28, u);
    w_u8(object + 20, u);
    u = flipped ? texture->left : texture->right;
    w_u8(object + 30, u);
    w_u8(object + 24, u);
    uint32 v = texture->top;
    w_u8(object + 25, v);
    w_u8(object + 21, v);
    v = texture->bottom;
    w_u8(object + 31, v);
    w_u8(object + 29, v);
    return v;
}

/* Original SCUS_942.49 0x8002F938, complete MIPS and pseudocode reviewed */
uint32 sub_8002F938(uint32 object)
{
    FUNCTION_MARKER(0x8002F938, "SCUS_942.49");
    SVECTOR position = {0};
    position.vx = r_s16(object - 20);
    position.vy = r_s16(object - 18);
    position.vz = r_s16(object - 16);
    uint32 color = 0x400000;
    uint32 start = r_u32(0x80089D68);
    uint32 finish = r_u32(0x80089D6C);
    position.vy -= 100;
    uint32 owner = r_u32(object + 48);
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 color_address = draft_local_address(&color, sizeof(color));
    object_create(9, (const uint32[]){position_address, color_address, 48, 1024, 384, 15, owner, 0, 0, RING_UNTEXTURED, 1, start, finish, 1});
    position.vy -= 100;
    return sub_8002F2A8(position_address);
}

/* Original SCUS_942.49 0x8002F584, complete MIPS and pseudocode reviewed */
uint32 sub_8002F584(GAME_OBJECT *effect, const uint32 *parameters)
{
    FUNCTION_MARKER(0x8002F584, "SCUS_942.49");
    uint32 mode = parameters[0];
    uint32 owner = parameters[1];
    const sint16 *position = (const sint16 *)psx_addr(parameters[2], 6);
    w_u16(effect + 32, mode);
    w_u32(effect + 36, owner);
    w_u32(effect + 4, 0);
    w_u32(effect + 12, 0);
    w_u32(effect, 4096);
    w_u32(effect + 8, 4096);
    w_u16(effect + 16, 4096);
    w_u32(effect + 20, position[0]);
    sint32 x = position[0];
    sint32 y = position[1];
    sint32 z = position[2];
    uint32 height = sub_80013420(x, y, z);
    w_u32(effect + 24, height);
    z = position[2];
    uint32 stored_x = r_u32(effect + 20);
    uint32 stored_y = r_u32(effect + 24);
    effect->position[0] = (sint16)stored_x;
    w_u32(effect + 28, z);
    effect->position[1] = (sint16)stored_y;
    effect->position[2] = (sint16)z;
    effect->radius = 28;
    object_create(22, &(const SOUND_SPAWN){.sample = 20, .flags = 13, .owner = effect, .pitch = 870, .volume = 0x3FFF});
    return 1;
}

/* Original SCUS_942.49 0x80030348, complete MIPS and pseudocode reviewed */
uint32 sub_80030348(uint32 object)
{
    FUNCTION_MARKER(0x80030348, "SCUS_942.49");
    if (!sub_80030410(object))
        return object_request_removal(object);
    uint32 age = r_u32(object + 68);
    sint32 lifetime = r_s32(object + 60);
    if ((sint32)age >= lifetime)
        return object_request_removal(object);
    w_u32(object + 68, age + 1);
    uint32 frame = r_u32(object + 72);
    frame += 1;
    w_u32(object + 72, frame);
    sint32 frame_count = terrain.effect_sprites[2].count;
    if ((sint32)frame >= frame_count)
        w_u32(object + 72, 0);
    frame = r_u32(object + 72);
    uint32 owner = r_u32(object + 56);
    return object_create(29, (const uint32[]){owner, frame, object + 24, object + 8, object + 16, 100, 40, 15});
}

/* Unverified draft; TODO items require later review */
uint32 hud_set_proportional_glyph(SPRT *sprite, const HUD_FONT *font, uint32 character)
{
    FUNCTION_MARKER(0x80048FF0, "SCUS_942.49");
    character &= 0xFF;
    if (character == 32)
        return 0u - font->space_width;
    character = sub_800564E4(character) & 0xFF;
    XASSERT(character >= 32 && character < 96);
    const HUD_GLYPH *glyph = &font->glyphs[character - 32];
    setWH(sprite, glyph->right - glyph->left + 1, glyph->bottom - glyph->top + 1);
    setUV0(sprite, glyph->left + font->left, glyph->top + font->top);
    return glyph->right - glyph->left + font->spacing;
}

/* Unverified draft; TODO items require later review */
uint32 hud_text_width(const HUD_FONT *font, const char *text)
{
    FUNCTION_MARKER(0x80049130, "SCUS_942.49");
    uint32 width = 0;
    for (; *text; ++text)
    {
        if (!font->glyphs)
            width += font->width;
        else if (*text == ' ')
            width += font->space_width;
        else
        {
            uint32 character = sub_800564E4((uint8)*text) & 0xFF;
            XASSERT(character >= 32 && character < 96);
            const HUD_GLYPH *glyph = &font->glyphs[character - 32];
            width += glyph->right - glyph->left + font->spacing;
        }
    }
    return width;
}

/* Unverified draft; TODO items require later review */
/* Original SCUS_942.49 0x8002E560, complete MIPS and pseudocode reviewed */
uint32 sub_8002E560(uint32 object, uint32 target)
{
    FUNCTION_MARKER(0x8002E560, "SCUS_942.49");
    uint32 kind = r_u8(object + 326);
    uint32 size = r_u16(0x8008A7D8 + kind * 2);
    sub_800276AC(object + 8, 0, size, 0, 0, 0xFFFFFFFF);
    sint16 direction[3];
    direction[0] = r_s16(object + 120);
    direction[1] = r_s16(object + 126);
    direction[2] = r_s16(object + 132);
    uint32 impulse[3];

    uint32 force = r_u16(object + 114);
    sub_80013F78(impulse, force, direction);
    kind = r_u8(object + 326);
    uint32 vertical = r_u32(0x8008A850 + kind * 4);
    impulse[1] -= vertical << 12;
    return sub_80033D4C(target, impulse);
}

uint32 world_reset_sectors(void)
{
    FUNCTION_MARKER(0x80012B64, "SCUS_942.49");
    for (uint32 index = 0; index < terrain.sector_count; ++index)
    {
        WORLD_SECTOR *sector = &terrain.sectors[index];
        sector->damage = 0;
        sector->moving = 0;
        sector->pickups = NULL;
        if (sector->current)
        {
            world_set_stage_visibility(sector, sector->current, 0);
            world_set_sector_collision(sector, 0);
            sector->current = 0;
            world_set_stage_visibility(sector, 0, 1);
            world_set_sector_collision(sector, 1);
        }
    }
    return 0;
}

/* Unverified draft; TODO items require later review */
uint32 billboard_advance_angle(GAME_OBJECT *object, const SVECTOR *position)
{
    FUNCTION_MARKER(0x80035E98u, "SCUS_942.49");
    sint32 angle = object->billboard.angle;
    uint32 angle_word = (uint16)object->billboard.angle;
    if (angle != 0)
    {
        uint32 sum = angle_word + object->billboard.record->speed;
        sint16 narrowed = (sint16)sum;
        uint32 result = narrowed < 4097;
        object->billboard.angle = narrowed;
        if (narrowed >= 4097)
        {
            result = sum - 4096u;
            object->billboard.angle = (sint16)(result);
        }
        return result;
    }
    uint32 viewer = frame_render.viewer;
    GAME_CAMERA *camera = &frame_render.cameras[viewer];
    sint32 x = position->vx;
    uint32 camera_x = camera->position[0];
    sint32 z = position->vz;
    uint32 camera_z = camera->position[2];
    uint32 dx = (uint32)x - camera_x;
    uint32 dz = (uint32)z - camera_z;
    uint32 absolute_x = (sint32)dx < 0 ? 0u - dx : dx;
    uint32 absolute_z = (sint32)dz < 0 ? 0u - dz : dz;
    uint32 difference = absolute_x - absolute_z;
    uint32 selected = difference & (uint32)((sint32)difference >> 31);
    uint32 larger = absolute_x - selected;
    uint32 smaller = selected + absolute_z;
    sint32 half = (sint32)smaller / 2;
    object->billboard.angle = (sint16)(larger + (uint32)half);
    return (uint32)half;
}

/* Unverified draft; TODO items require later review */
uint32 hud_tick_messages(void)
{
    FUNCTION_MARKER(0x80041BE0, "SCUS_942.49");
    uint32 paused = match_settings.pause_player;
    uint32 phase;
    sint32 player_count;
    uint32 player = 0;
    if (paused)
        return paused;
    phase = frame_render.icon_angle;
    player_count = (sint32)match_settings.local_players;
    if (player_count > 4)
        draft_unimplemented("Invalid HUD player count");
    phase = (phase + 68) & 0xFFF;
    frame_render.icon_angle = phase;
    if (player_count <= 0)
        return phase;
    do
    {
        HUD_MESSAGES *messages = &frame_render.messages[player];
        if (messages->count)
        {
            --messages->remaining;
            if ((sint32)messages->remaining <= 0)
            {
                hud_remove_message(player);
                messages->remaining = 60;
            }
        }
        player_count = (sint32)match_settings.local_players;
        ++player;
    } while ((sint32)player < player_count);
    return 0;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8002F880(uint32 vehicle)
{
    FUNCTION_MARKER(0x8002F880, "SCUS_942.49");
    uint32 effect = r_u32(vehicle + 4208);
    if (effect)
    {
        object_request_removal(effect);
        w_u32(vehicle + 4208, 0);
    }
    else
    {
        sint16 position[4];
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            sint32 first = r_s16(vehicle + 2164 + axis * 2);
            sint32 second = r_s16(vehicle + 2052 + axis * 2);
            position[axis] = (first + second) / 2;
        }
        sint32 kind = r_s16(vehicle + 4202);
        sint32 parameter = r_s16(vehicle + 4204);
        uint32 position_address = DRAFT_LOCAL_ADDRESS(position, sizeof(position));
        /* slot 5 supplies mode, owner and position to constructor 10 */
        effect = object_create(kind, (const uint32[]){(uint32)parameter, vehicle, position_address});
        w_u32(vehicle + 4208, effect);
    }
    return r_u32(vehicle + 4208);
}

/* Original SCUS_942.49 0x80032B74, complete MIPS and pseudocode reviewed */
uint32 sub_80032B74(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80032B74, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    object_create(8, (const uint32[]){15, 18, vehicle, target, position_address, matrix_address, mode});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    return object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
}

/* Original SCUS_942.49 0x800148DC, complete MIPS and pseudocode reviewed */
uint32 sub_800148DC(uint32 *output, const uint16 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x800148DC, "SCUS_942.49");
    sint32 components[3];
    uint32 previous[3];
    components[0] = (sint16)input[0];
    components[1] = (sint16)input[1];
    components[2] = (sint16)input[2];
    previous[0] = output[0];
    previous[1] = output[1];
    previous[2] = output[2];
    uint32 high_shift = 32 - shift;
    uint32 low_shift = (shift - 1) & 31;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> low_shift;
        uint32 high = (uint32)(product >> 32) << (high_shift & 31);
        uint32 rounded = ((low >> 1) | high) + (low & 1);
        output[(index * 4) / 4] = previous[index] + rounded;
    }
    return high_shift;
}

uint32 menu_draw_player_vehicle(uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x80053E90u, "SCUS_942.49");
    return menu_draw_vehicle(x, y, menu_controller);
}
