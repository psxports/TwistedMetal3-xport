#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Original SCUS_942.49 0x80030EA0, complete MIPS and Ghidra pseudocode reviewed */
uint32 sub_80030EA0(uint32 object, uint32 state)
{
    FUNCTION_MARKER(0x80030EA0, "SCUS_942.49");
    uint32 speed = r_u32(0x80089D18);
    w_u32(state + 4100, (speed * 30 + 2048) >> 12);
    return sub_800276AC(object + 8, 0, 256, 0, 0, 0xFFFFFFFF);
}

uint32 sub_80046ECC(uint32 index, uint32 context)
{
    FUNCTION_MARKER(0x80046ECC, "SCUS_942.49");
    uint32 result = match_settings.in_progress;
    if (result != 0)
    {
        result = (sint32)index < (sint32)match_settings.human_players;
        if (result != 0)
            result = hud_message(context, "YOU LOST THE MATCH");
    }
    return result;
}

/* Original SCUS_942.49 0x8002E61C, complete MIPS and Ghidra pseudocode reviewed */
uint32 sub_8002E61C(uint32 object, uint32 mode)
{
    FUNCTION_MARKER(0x8002E61C, "SCUS_942.49");
    uint32 kind = r_u8(object + 326);
    uint32 size = r_u16(0x8008A7D8 + kind * 2);
    return sub_800276AC(object + 8, 0, size, mode, 0, 0xFFFFFFFF);
}

uint32 skid_set_end(GAME_OBJECT *object, const VECTOR *position, const SVECTOR *axis, uint32 width)
{
    FUNCTION_MARKER(0x80038480, "SCUS_942.49");
    return skid_set_edge(&object->skid.vertices[2], &object->skid.vertices[3], position, axis, width);
}

uint32 menu_adjust_value(uint32 value, uint32 minimum, uint32 maximum, uint32 wrap)
{
    FUNCTION_MARKER(0x8004EB10, "SCUS_942.49");
    uint32 controller = menu_controller;
    uint32 input = pad_inputs[controller].pressed;
    if ((input & 0x2000) && (wrap || (sint32)value < (sint32)maximum))
    {
        ++value;
        object_create(22, &(const SOUND_SPAWN){.sample = 18, .flags = 0});
    }
    if ((sint32)maximum < (sint32)value)
        value = minimum;
    controller = menu_controller;
    input = pad_inputs[controller].pressed;
    if ((input & 0x8000) && (wrap || (sint32)minimum < (sint32)value))
    {
        --value;
        object_create(22, &(const SOUND_SPAWN){.sample = 18, .flags = 0});
    }
    if ((sint32)value < (sint32)minimum)
        value = maximum;
    return value;
}

uint32 menu_draw_player_count(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800523C4, "SCUS_942.49");
    char labels[4][8];
    const char *strings[4];
    uint32 count = menu_player_capacity();
    /* every positive enumeration result is at most four */
    for (uint32 index = 0; (sint32)index < (sint32)count; ++index)
    {
        game_format(labels[index], sizeof(labels[index]), "%d", index + 1);
        strings[index] = labels[index];
    }
    uint32 selected = menu_settings.local_players - 1;
    /* skip an uninitialized label while menu settings are being normalized */
    if ((sint32)selected >= 0 && ((sint32)count <= 0 || selected >= count))
        selected = 0xFFFFFFFF;
    return menu_draw_option(y, &detail_player_count, count, strings, selected, 3, 0);
}

/* Detect a fatal terrain surface at any vehicle particle */
uint32 sub_80023BFC(uint32 vehicle)
{
    FUNCTION_MARKER(0x80023BFC, "SCUS_942.49");
    uint32 index;
    for (index = 0; index < 8; ++index)
    {
        uint32 particle = vehicle + 1592 + index * 112;
        uint32 surface;
        sub_8001F668(particle);
        surface = r_u8(vehicle + 1687 + index * 112);
        if ((uint32)surface >= terrain.material_count)
            draft_unimplemented("Invalid surface material");
        if (terrain.materials[surface].kind == 7)
        {
            uint32 health = r_u32(vehicle + 4092);
            return vehicle_apply_damage(vehicle, 0, health, 0, "FELL TO DEATH");
        }
    }
    return 0;
}

uint32 assets_load_vehicle(uint8 *buffer, uint32 bytes)
{
    FUNCTION_MARKER(0x80048590, "SCUS_942.49");
    static const uint16 positions[16][2] = {
        {640, 0}, {832, 0}, {640, 64}, {832, 64},
        {640, 128}, {832, 128}, {640, 192}, {832, 192},
        {256, 256}, {448, 256}, {256, 320}, {448, 320},
        {256, 384}, {448, 384}, {256, 448}, {448, 448}
    };
    uint32 index = assets.vehicle_count;
    if (index >= 16 || bytes < 24)
        draft_unimplemented("Invalid car resource");
    uint32 image_offset, sound_offset;
    memcpy(&image_offset, buffer + 16, sizeof(image_offset));
    memcpy(&sound_offset, buffer + 20, sizeof(sound_offset));
    if (image_offset < 24 || sound_offset > bytes || image_offset + 8ULL > sound_offset)
        draft_unimplemented("Invalid car texture span");
    assets.vehicles[index].data = buffer;
    uint8 *image = buffer + image_offset;
    PSX_RECT rect;
    memcpy(&rect, image, sizeof(rect));
    uint16 x = positions[index][0], y = positions[index][1];
    vehicle_load_models(&assets.vehicles[index], image_offset, (uint16)rect.x, (uint16)rect.y, x, y);
    rect.x = x;
    rect.y = y;
    memcpy(image, &rect, sizeof(rect));
    assets_upload_rectangle(image, sound_offset - image_offset);
    index = assets.vehicle_count;
    assets.vehicle_count = index + 1;
    uint32 start, end;
    memcpy(&start, buffer, sizeof(start));
    memcpy(&end, buffer + 4, sizeof(end));
    if (start < 24 || start > end || end > image_offset || (start != end && end - start < 424))
        draft_unimplemented("Invalid vehicle profile");
    VEHICLE_RESOURCE *car = &assets.vehicles[index];
    car->has_profile = start != end;
    VEHICLE_PROFILE *profile = &car->profile;
    if (car->has_profile)
    {
        const uint8 *data = buffer + start;
        _Static_assert(sizeof(AI_ACTION_GROUP) == 20, "CAR action layout");
        memcpy(&profile->radar, data + 0, sizeof(profile->radar));
        memcpy(&profile->drive_mode, data + 3, sizeof(profile->drive_mode));
        memcpy(&profile->particle_size, data + 4, sizeof(profile->particle_size));
        memcpy(&profile->wheel_size, data + 6, sizeof(profile->wheel_size));
        memcpy(&profile->extent, data + 8, sizeof(profile->extent));
        memcpy(&profile->base_force, data + 20, sizeof(profile->base_force));
        memcpy(&profile->drive_force, data + 24, sizeof(profile->drive_force));
        memcpy(&profile->mass, data + 28, sizeof(profile->mass));
        memcpy(&profile->brake_base, data + 32, sizeof(profile->brake_base));
        memcpy(&profile->brake_gain, data + 40, sizeof(profile->brake_gain));
        memcpy(&profile->scale_y, data + 44, sizeof(profile->scale_y));
        memcpy(&profile->scale_x, data + 46, sizeof(profile->scale_x));
        memcpy(&profile->scale_z, data + 48, sizeof(profile->scale_z));
        memcpy(&profile->pitch_base, data + 50, sizeof(profile->pitch_base));
        memcpy(&profile->pitch_gain, data + 52, sizeof(profile->pitch_gain));
        memcpy(&profile->engine_sample, data + 54, sizeof(profile->engine_sample));
        memcpy(&profile->special_sample, data + 55, sizeof(profile->special_sample));
        memcpy(&profile->volume_base, data + 56, sizeof(profile->volume_base));
        memcpy(&profile->volume_gain, data + 58, sizeof(profile->volume_gain));
        memcpy(&profile->attack, data + 60, sizeof(profile->attack));
        memcpy(&profile->defense, data + 62, sizeof(profile->defense));
        memcpy(&profile->material, data + 64, sizeof(profile->material));
        memcpy(&profile->health, data + 66, sizeof(profile->health));
        memcpy(&profile->acceleration, data + 84, sizeof(profile->acceleration));
        memcpy(&profile->braking, data + 85, sizeof(profile->braking));
        memcpy(&profile->route_speed, data + 86, sizeof(profile->route_speed));
        memcpy(&profile->prediction, data + 88, sizeof(profile->prediction));
        memcpy(&profile->avoidance_radius, data + 90, sizeof(profile->avoidance_radius));
        memcpy(&profile->sight_range, data + 92, sizeof(profile->sight_range));
        memcpy(&profile->pursuit_range, data + 104, sizeof(profile->pursuit_range));
        memcpy(&profile->close_range, data + 106, sizeof(profile->close_range));
        memcpy(&profile->delay_scale, data + 112, sizeof(profile->delay_scale));
        memcpy(&profile->attack_angle, data + 120, sizeof(profile->attack_angle));
        memcpy(&profile->attack_range, data + 128, sizeof(profile->attack_range));
        memcpy(&profile->damage_threshold, data + 134, sizeof(profile->damage_threshold));
        memcpy(&profile->groups, data + 140, sizeof(profile->groups));
        memcpy(&profile->attack_zone, data + 380, sizeof(profile->attack_zone));
        memcpy(&profile->turbo_gain, data + 422, sizeof(profile->turbo_gain));
    }
    uint32 sound = sound_append_vehicle_bank(buffer + sound_offset, bytes - sound_offset);
    if (car->has_profile)
        profile->special_sample = (uint8)sound;
    return image_offset;
}

void sub_800284C8(uint32 object)
{
    /* Original destructor immediately returns */
}

void sub_8002C32C(GAME_OBJECT *object)
{
    /* Original update immediately returns */
}

/* Type 13 textured geometry render callback */
uint32 sub_8003680C(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view_matrix)
{
    FUNCTION_MARKER(0x8003680C, "SCUS_942.49");
    uint32 descriptor = r_u32(object + 0x68);
    uint32 group = descriptor + 8;
    uint32 required = (uint32)r_s16(group + 2) * 40;
    uint32 matrix[8], matrix_address, vertex, scratch, face, *bucket;
    sint32 depth, count;
    uint32 index, result;
    if (required >= (uint32)(end - *cursor) * 4)
        return required;
    sub_8005B8D4();
    matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B614(view_matrix, object + 0x44, matrix_address);
    for (index = 0; index < 8; ++index)
    {
        xport_gte_write_control(index, matrix[index]);
    }
    xport_gte_write_data(0, r_u32(object));
    xport_gte_write_data(1, r_u32(object + 4));
    xport_gte_execute(0x480012);
    depth = (sint32)xport_gte_read_data(16);
    result = matrix[4];
    if (depth > 0)
    {
        depth >>= 2;
        sint32 limit = (sint32)frame_render.ordering_count;
        if (depth >= limit)
            depth = (sint32)((uint32)limit - 1);
        bucket = ordering_table + depth;
        descriptor = r_u32(object + 0x68);
        if (!r_u8(descriptor + 22))
        {
            w_u32(0x8007E564, -r_s16(descriptor + 16));
            descriptor = r_u32(object + 104);
            w_u32(0x8007E568, -r_s16(descriptor + 18));
            descriptor = r_u32(object + 104);
            w_u32(0x8007E56C, -r_s16(descriptor + 20));
            sub_8005B614(matrix_address, 0x8007e550, matrix_address);
        }
        for (index = 0; index < 8; ++index)
        {
            xport_gte_write_control(index, matrix[index]);
        }
        count = r_s16(group + 6);
        sint32 vertex_offset = r_s16(group + 4);
        vertex = r_u32(object + 112) + (uint32)vertex_offset * 8;
        scratch = 0x1f800000;
        for (; count > 0; count -= 3)
        {
            for (index = 0; index < 6; ++index)
            {
                xport_gte_write_data(index, r_u32(vertex + index * 4));
            }
            xport_gte_execute(0x280030);
            for (index = 0; index < 3; ++index)
            {
                w_u32(scratch + index * 4, xport_gte_read_data(12 + index));
            }
            vertex += 24;
            scratch += 12;
        }
        sint32 face_offset = r_s16(group);
        count = r_s16(group + 2);
        result = r_u32(object + 108);
        face = result + (uint32)face_offset * 20;
        for (; count > 0; --count, face += 20)
        {
            uint32 command = r_u8(face + 3) & 0x7f;
            uint32 *packet;
            result = 0x2c;
            if (command != 0x24 && command != 0x2c)
                continue;
            uint32 vertex_count = command == 0x24 ? 3 : 4;
            uint32 indices[4], projected[4];
            for (index = 0; index < vertex_count; ++index)
            {
                indices[index] = r_u8(face + 16 + index);
            }
            packet = *cursor;
            for (index = 0; index < vertex_count; ++index)
            {
                projected[index] = r_u32(0x1F800000 + 4 * indices[index]);
            }
            for (index = 0; index < vertex_count; ++index)
            {
                packet[2 + 2 * index] = projected[index];
            }
            uint32 uv0 = r_u32(face + 4);
            uint32 uv1 = r_u32(face + 8);
            uint16 uv2 = r_u16(face + 12);
            uint16 uv3;
            if (command == 0x2c)
                uv3 = r_u16(face + 14);
            packet[1] = (command << 24) | 0x0060707F;
            packet[3] = uv0;
            packet[5] = uv1;
            packet[7] = (packet[7] & 0xFFFF0000u) | (uint16)uv2;
            if (command == 0x2c)
                packet[9] = (packet[9] & 0xFFFF0000u) | (uint16)uv3;
            setlen(packet, command == 0x24 ? 7 : 9);
            *cursor = packet + (command == 0x24 ? 8 : 10);
            AddPrim(bucket, packet);
            result = packet[0];
        }
    }
    sub_8005B978();
    return result;
}

uint32 timer_initialize(GAME_OBJECT *object, const uint32 *payload)
{
    FUNCTION_MARKER(0x8003614C, "SCUS_942.49");
    GAME_TIMER *timer = &object->timer;
    timer->remaining = payload[0];
    timer->action = (TIMER_ACTION)payload[1];
    timer->count = payload[2];
    if (timer->count > 8)
        draft_unimplemented("Invalid timer payload");
    for (uint32 index = 0; index < timer->count; ++index)
    {
        timer->arguments[index] = payload[index + 3];
    }
    return 1;
}

/* dispatch before requesting removal */
uint32 timer_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x800361A8, "SCUS_942.49");
    GAME_TIMER *timer = &object->timer;
    --timer->remaining;
    if ((sint32)timer->remaining > 0)
        return timer->remaining;
    uint32 count = timer->count;
    if (count <= 8)
    {
        uint32 arguments[8];
        for (uint32 index = 0; index < count; ++index)
        {
            arguments[index] = timer->arguments[index];
        }
        switch (timer->action)
        {
            case TIMER_REQUEST_MODE:
                XASSERT(count == 1);
                match_request_mode(arguments[0]);
                break;
            case TIMER_SET_FLAG:
                XASSERT(count == 2);
                match_set_timed_flag((MATCH_TIMED_FLAG)arguments[0], arguments[1]);
                break;
            case TIMER_GROUP_VISIBILITY:
                XASSERT(count == 3);
                if (arguments[0] >= terrain.sector_count)
                    draft_unimplemented("Invalid delayed sector visibility");
                world_set_stage_visibility(&terrain.sectors[arguments[0]], arguments[1], (uint8)arguments[2]);
                break;
            case TIMER_PLAY_MUSIC:
                XASSERT(count == 4 && arguments[0] == 2);
                music_play(arguments[0], (MUSIC_MODE)arguments[1], &arguments[2]);
                break;
            case TIMER_SPAWN_EFFECTS:
                XASSERT(count == 5);
                sub_800276F0((sint16)arguments[0], (sint16)arguments[1], (sint16)arguments[2], arguments[3], arguments[4]);
                break;
            case TIMER_SPAWN_VEHICLE:
                XASSERT(count == 8);
                match_spawn_vehicle(arguments[0], arguments[1], arguments[2], arguments[3],
                                    arguments[4], arguments[5], arguments[6], arguments[7]);
                break;
        }
    }
    return object_request_removal(object);
}

/* Draw a vertically centered list of text entries */
uint32 hud_draw_centered_lines(const HUD_FONT *font, const char *const *strings, sint32 count, uint32 center_y)
{
    FUNCTION_MARKER(0x80045B84, "SCUS_942.49");
    uint32 height = font->line_height;
    uint32 step = height + (height >> 1);
    uint32 half = count / 2;
    uint32 y;
    uint32 result;
    if (count & 1)
    {
        result = half;
        y = center_y - ((height >> 1) + half * step);
    }
    else
    {
        result = step;
        y = center_y - (half * step - (height >> 2));
    }
    if (count <= 0)
        return result;
    uint32 index = 0;
    do
    {
        const char *text = strings[index];
        if (text)
        {
            uint32 red = terrain.environment.text.red;
            uint32 green = terrain.environment.text.green;
            uint32 blue = terrain.environment.text.blue;
            hud_draw_text(text, font, 160, y, frame_render.draw->ordering, 22, red, green, blue, 2, 2);
        }
        height = font->line_height;
        ++index;
        y += height + (height >> 1);
    } while ((sint32)index < count);
    return 0;
}

/* Generate five button masks while preserving the gameplay RNG state */
void password_generate_buttons(uint16 *output, uint32 seed)
{
    FUNCTION_MARKER(0x800511CC, "SCUS_942.49");
    uint32 saved_state = match_random_state();
    match_seed_random(seed);
    uint32 index = 0;
    while (index < 5)
    {
        uint32 button = 1 << (match_random() & 15);
        if (button == 0x200 || button == 0x400)
            continue;
        output[index] = (uint16)button;
        ++index;
    }
    output[5] = 0;
    match_seed_random(saved_state);
}

void sub_80031774(uint32 object)
{
    FUNCTION_MARKER(0x80031774u, "SCUS_942.49");
    /* Original destructor immediately returns */
}

/* Original SCUS_942.49 0x800321F4, complete MIPS and pseudocode reviewed */
uint32 sub_800321F4(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x800321F4, "SCUS_942.49");
    uint32 active = r_u32(vehicle + 4368);
    if (active)
    {
        sub_8002DEA4(active);
        w_u32(vehicle + 4368, 0);
    }
    else
    {
        MATRIX matrix = {0};
        SVECTOR position = {0};
        uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
        uint32 position_address = draft_local_address(&position, sizeof(position));
        GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
        sub_80026B88(vehicle, 2, &position);
        uint32 created = object_create(8, (const uint32[]){15, 16, vehicle, target, position_address, matrix_address, mode});
        if (created)
        {
            w_u16(created + 324, 0);
            uint32 model = r_u32(vehicle);
            sint32 count = r_s32(model);
            for (sint32 index = 0; index < count; ++index)
            {
                if (r_s8(model + 59) == 4)
                {
                    w_u16(created + 324, index);
                    break;
                }
                model += 24;
            }
            w_u32(vehicle + 4368, created);
        }
    }
    uint32 sound = vehicle->vehicle.profile->special_sample;
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
    return r_u32(vehicle + 4368);
}
