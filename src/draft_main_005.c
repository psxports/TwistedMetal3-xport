#include "game_draft_signatures.h"

uint32 sub_800312F0(uint32 object, const uint32 *parameters)
{
    FUNCTION_MARKER(0x800312F0, "SCUS_942.49");
    const sint16 *position = (const sint16 *)psx_addr(parameters[0], 6);
    sint32 x = position[0];
    sint32 y = position[1];
    sint32 z = position[2];
    w_u16(object + 40, x);
    w_u16(object + 42, y);
    w_u16(object + 44, z);
    x = position[0];
    y = position[1];
    z = position[2];
    w_u16(object + 32, x);
    w_u16(object + 34, y);
    w_u16(object + 36, z);
    const sint16 *velocity = (const sint16 *)psx_addr(parameters[1], 6);
    x = velocity[0];
    y = velocity[1];
    z = velocity[2];
    w_u16(object + 48, x);
    w_u16(object + 50, y);
    w_u16(object + 52, z);
    w_u16(object + 46, 800);
    w_u32(object - 24, 100);
    w_u32(object + 56, 0);
    w_u16(object + 62, 0);
    w_u16(object + 60, 0);
    return 1;
}

/* Unverified drafts, pending guest buffers and original ABI integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_800896A4 DRAFT_U32(0x800896A4u)
#define dword_80089760 DRAFT_U32(0x80089760u)
#define dword_80089764 DRAFT_U32(0x80089764u)
#define dword_80089DAC DRAFT_U32(0x80089DACu)

/* Original SCUS_942.49 0x80031A10, complete MIPS and pseudocode reviewed */
uint32 sub_80031A10(uint32 object)
{
    FUNCTION_MARKER(0x80031A10, "SCUS_942.49");
    SVECTOR normal = {0};
    normal.vx = r_s16(object + 120);
    normal.vy = r_s16(object + 126);
    normal.vz = r_s16(object + 132);
    uint32 velocity[3];
    velocity[0] = r_s16(object + 16);
    velocity[1] = r_s16(object + 18);
    velocity[2] = r_s16(object + 20);

    sint32 projection = sub_80013A90(velocity, (const uint16 *)&normal.vx);
    sub_80013FB4(velocity, projection / 8, &normal.vx);
    SVECTOR emission = {0};
    uint32 emission_address = draft_local_address(&emission, sizeof(emission));
    uint32 angle = 682;
    for (uint32 index = 0; index < 6; ++index)
    {
        uint32 cosine = sub_8005AFF4(angle);
        uint32 x = (sint32)(cosine * 768 + 2048) >> 12;
        uint32 sine = sub_8005AF24(angle);
        uint32 z = (sint32)(sine * 768 + 2048) >> 12;
        angle += 682;
        emission.vx = x + velocity[0];
        emission.vz = z + velocity[2];
        emission.vy = velocity[1] - 1536;
        object_create(17, (const uint32[]){object + 8, emission_address});
    }
    uint32 owner = r_u32(object + 160);
    uint32 result = vehicle_is_registered(owner);
    if (result)
        return vehicle_consume_ammo(owner, r_u8(object + 327));
    return result;
}

/* Original SCUS_942.49 0x80028354, complete MIPS and pseudocode reviewed */
void sub_80028354(GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x80028354, "SCUS_942.49");
    sint32 lifetime = r_s32(effect + 136);
    uint32 color = r_u32(effect + 268);
    uint32 fade = r_u32(effect + 132);
    uint32 age_word = r_u16(effect + 128) + 1;
    w_u16(effect + 128, age_word);
    sint16 age = age_word;
    w_u32(effect + 268, color - fade);
    uint32 radius = r_u16(effect + 130);
    uint32 step;
    if (age < lifetime / 4)
        step = r_u16(effect + 144);
    else
        step = r_u16(effect + 146);
    w_u16(effect + 130, radius + step);
    sint32 signed_radius = r_s16(effect + 130);
    sint32 velocity_x = r_s16(effect + 252);
    sint32 velocity_y = r_s16(effect + 254);
    uint32 y = r_u32(effect + 300);
    effect->radius = signed_radius;
    uint32 x = r_u32(effect + 296);
    w_u32(effect + 300, y + velocity_y);
    sint32 velocity_z = r_s16(effect + 256);
    w_u32(effect + 296, x + velocity_x);
    uint32 z = r_u32(effect + 304);
    x = r_u32(effect + 296);
    uint32 next_z = z + velocity_z;
    y = r_u32(effect + 300);
    effect->position[0] = (sint16)x;
    w_u32(effect + 304, next_z);
    effect->position[2] = (sint16)next_z;
    effect->position[1] = (sint16)y;
    sint32 current_age = r_s16(effect + 128);
    lifetime = r_s32(effect + 136);
    if (lifetime < current_age)
    {
        effect_remove_proxies(effect);
        object_request_removal(effect);
        return;
    }
    if (r_s16(effect + 258))
    {
        sint16 point[3];
        sint32 point_y = effect->position[1];
        point[0] = effect->position[0];
        point[1] = point_y;
        point[2] = next_z;
        effect_remove_proxies(effect);
        uint32 result = effect_create_proxies(effect, point);
        if (!result)
            object_request_removal(effect);
        return;
    }
    effect_clear_hits(effect);
}

/* Original SCUS_942.49 0x80017A48, complete MIPS and pseudocode reviewed */
void pickup_register_health(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80017A48, "SCUS_942.49");
    if (!terrain.ai_enabled)
        return;
    sint32 selected = -1;
    sint32 minimum = 999999;
    for (sint32 index = terrain.navigation.point_count - 1; index >= 0; --index)
    {
        const NAV_POINT *point = &terrain.navigation.points[index];
        const NAV_LAYER *layer = &terrain.navigation.layers[point->layer];
        sint32 height = object->pickup.transform.t[1];
        if (height >= layer->lower && height < layer->upper)
        {
            uint32 dx = (uint32)point->x - object->pickup.transform.t[0];
            uint32 dz = (uint32)point->z - object->pickup.transform.t[2];
            sint32 distance = sub_8005B124(dx * dx + dz * dz);
            if (distance < minimum)
            {
                minimum = distance;
                selected = index;
            }
        }
    }
    if (selected < 0)
        return;
    if (terrain.health_count >= sizeof(terrain.health) / sizeof(terrain.health[0]))
        draft_unimplemented("Too many health locations");
    terrain.health[terrain.health_count++] = (HEALTH_LOCATION){object, (sint16)selected};
}

/* Original SCUS_942.49 0x80030CD8, complete MIPS and IDA pseudocode reviewed */
uint32 sub_80030CD8(uint32 object, uint32 mode)
{
    FUNCTION_MARKER(0x80030CD8, "SCUS_942.49");
    /* Retain both reads in each aligned LWL/LWR pair */
    r_u32(0x80089760);
    uint32 xy = r_u32(0x80089760);
    r_u32(0x80089764);
    uint32 zp = r_u32(0x80089764);
    SVECTOR axis;
    axis.vx = xy;
    axis.vy = xy >> 16;
    axis.vz = zp;
    axis.pad = zp >> 16;
    SVECTOR position = {0};
    position.vx = r_s16(object + 8);
    position.vy = r_s16(object + 10);
    position.vz = r_s16(object + 12);
    uint32 color = 0x202020;
    uint32 axis_address = draft_local_address(&axis, sizeof(axis));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    sub_800274E0(object + 8, 0, 160, 8, 3, 768, mode, axis_address, 0xFFFFFFFF);
    axis.vx = 0;
    axis.vy = 0;
    axis.vz = 0;
    sub_800276AC(position_address, 1, 768, mode, axis_address, 0xFFFFFFFF);
    uint32 start = r_u32(0x80089D48);
    uint32 finish = r_u32(0x80089D4C);
    position.vy -= 96;
    uint32 owner = r_u32(object + 160);
    uint32 color_address = draft_local_address(&color, sizeof(color));
    return object_create(9, (const uint32[]){position_address, color_address, 32, 1024, 384, 15, owner, 0, 0, RING_UNTEXTURED, 1, start, finish, 1});
}

/* Unverified decompiler-derived draft */
uint32 sub_8003163C(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    uint32 matrix_words[8];
    SVECTOR vertices[4] = {{-70, 0, -400, 0}, {70, 0, -400, 0}, {-70, 0, 0, 0}, {70, 0, 0, 0}};
    uint32 matrix, result;
    uint16 frame;
    sint16 width, height;
    FUNCTION_MARKER(0x8003163C, "SCUS_942.49");
    const EFFECT_ANIMATION *sprite = &terrain.effect_sprites[0];
    width = sprite->width;
    height = sprite->height;
    const WORLD_UV *billboard_texture = sprite->frames[0];
    billboard_draw_sprite(object + 40, width, height, 0x80808080, billboard_texture, ordering_table, cursor, 1, end);
    sub_8005B8D4();
    matrix = DRAFT_LOCAL_ADDRESS(matrix_words, sizeof(matrix_words));
    sub_8005B614(view, object, matrix);
    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    frame = r_u16(object + 60);
    const WORLD_UV *texture = terrain.effect_animations[3].frames[frame];
    result = billboard_draw_quad(vertices, 0x808080, texture, ordering_table, cursor, 1, end, 64);
    sub_8005B978();
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_80040C04(sint32 distance, uint16 scale, sint32 lateral, sint32 forward, sint16 *left_output, sint16 *right_output)
{
    FUNCTION_MARKER(0x80040C04, "SCUS_942.49");
    uint32 attenuation;
    uint32 gain;
    uint32 magnitude;
    uint32 product;
    sint32 pan;
    sint32 left;
    sint32 right;
    if (distance < 1024)
        attenuation = (uint32)distance << 3;
    else
    {
        uint32 excess = (uint32)distance - 1023;
        attenuation = excess + excess / 2 + 8184;
    }
    if ((sint32)attenuation >= 24576)
        attenuation = 24575;
    gain = 24575 - attenuation;
    if (scale)
    {
        product = gain * scale;
        gain = (sint32)product / 256;
        if ((sint32)gain >= 24576)
            gain = 24575;
    }
    magnitude = forward;
    if (forward < 0)
        magnitude = 0 - magnitude;
    pan = ratan2(lateral, (sint32)magnitude / 8);
    product = gain * (1024 - (uint32)pan);
    left = (sint32)product / 2048;
    product = gain * ((uint32)pan + 1024);
    right = (sint32)product / 2048;
    if (left >= 24576)
        left = 24575;
    if (right >= 24576)
        right = 24575;
    if (forward < 0)
    {
        if (right < left)
            left = -left;
        else
            right = -right;
    }
    *left_output = left;
    *right_output = right;
    return gain;
}

/* Unverified decompiler-derived draft */
uint32 billboard_initialize(GAME_OBJECT *object, const WORLD_OBJECT *record)
{
    FUNCTION_MARKER(0x80035D74, "SCUS_942.49");
    const BILLBOARD_RECORD *billboard = &record->billboard;
    object->billboard.record = billboard;
    memcpy(object->position, billboard->position, sizeof(object->position));
    const SVECTOR *origin = billboard->vertices;
    for (uint32 axis = 0; axis < 2; ++axis)
    {
        const SVECTOR *corner = &billboard->vertices[axis + 1];
        uint32 delta[3] = {corner->vx - origin->vx, corner->vy - origin->vy, corner->vz - origin->vz};
        sint16 length = (sint16)sub_80013D64(delta);
        if (axis == 0)
            object->billboard.width = length;
        else
            object->billboard.height = length;
    }
    object->billboard.angle = 0;
    return 1;
}

/* Original SCUS_942.49 0x80031FE8, complete MIPS and pseudocode reviewed */
uint32 sub_80031FE8(uint32 object, uint32 mode)
{
    FUNCTION_MARKER(0x80031FE8, "SCUS_942.49");
    sint32 y = r_s16(object + 10);
    sint32 z = r_s16(object + 12);
    sint32 x = r_s16(object + 8);
    SVECTOR position = {0};
    position.vx = x;
    position.vy = y;
    position.vz = z;
    uint32 color = 48;
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 color_address = draft_local_address(&color, sizeof(color));
    sub_800276AC(position_address, 0, 1024, mode, 0, 0xFFFFFFFF);
    sub_800276AC(position_address, 1, 1024, mode, 0, 0xFFFFFFFF);
    uint32 finish = r_u32(0x80089D2C);
    position.vy -= 32;
    uint32 owner = r_u32(object + 160);
    uint32 texture = 0;
    uint32 start = r_u32(0x80089D28);
    return object_create(9, (const uint32[]){position_address, color_address, 80, 1024, 384, 10, owner, 0, 0, texture, 1, start, finish, 1});
}

/* Measure the selected mesh radius and width */
uint32 vehicle_measure_wheel(const VEHICLE_MODEL *model, uint32 tag, VEHICLE_WHEEL *wheel)
{
    FUNCTION_MARKER(0x80026008, "SCUS_942.49");
    wheel->radius = 0;
    wheel->width = 0;
    const VEHICLE_GROUP *group = vehicle_find_group(model, tag);
    if (!group)
        return 0;
    const VEHICLE_MESH_RANGE *range = &group->ranges[0];
    for (sint32 i = 0; i < range->vertex_count; ++i)
    {
        const SVECTOR *v = &model->vertices[range->first_vertex + i];
        sint32 z = v->vz < 0 ? -v->vz : v->vz;
        sint32 y = v->vy < 0 ? -v->vy : v->vy;
        sint32 x = v->vx < 0 ? -v->vx : v->vx;
        if (wheel->radius < z)
            wheel->radius = (sint16)z;
        if (wheel->radius < y)
            wheel->radius = (sint16)y;
        if (wheel->width < x)
            wheel->width = (sint16)x;
    }
    uint32 diameter = (uint32)wheel->width << 1;
    wheel->width = (sint16)diameter;
    return diameter;
}

/* Original SCUS_942.49 0x80039BA8, complete MIPS and pseudocode reviewed */
uint32 sub_80039BA8(uint32 object)
{
    FUNCTION_MARKER(0x80039BA8, "SCUS_942.49");
    WORLD_HIT collision;
    sint32 x = r_s16(object);
    sint32 y = r_s16(object + 2);
    sint32 z = r_s16(object + 4);
    w_u16(object + 16, x);
    w_u16(object + 18, y);
    w_u16(object + 20, z);
    x = r_s16(object);
    y = r_s16(object + 2);
    uint32 fall_speed = r_u16(object + 10);
    z = r_s16(object + 4);
    sint32 dx = r_s16(object + 8);
    w_u16(object + 10, fall_speed + 2);
    sint32 dy = r_s16(object + 10);
    sint32 dz = r_s16(object + 12);
    w_u16(object, x + dx);
    w_u16(object + 4, z + dz);
    w_u16(object + 2, y + dy);
    if (world_trace_segment((const sint16 *)psx_addr(object + 16, 6), (const sint16 *)psx_addr(object, 6), 3, &collision) == 1)
        object_request_removal(object);
    sint32 timer = r_s8(object + 7);
    uint32 result = r_u8(object + 7);
    result -= 1;
    if (timer == -1)
        return result;
    w_u8(object + 7, result);
    result <<= 24;
    if ((sint32)result < 0)
    {
        uint32 animation = r_u8(object + 27);
        uint32 frame = r_u8(object + 6);
        uint32 delay = terrain.materials[animation].falling.delay;
        ++frame;
        w_u8(object + 6, frame);
        w_u8(object + 7, delay);
        animation = r_u8(object + 27);
        sint32 frame_count = terrain.materials[animation].falling.frame_count;
        if ((sint8)frame >= frame_count)
            w_u8(object + 6, 0);
        return sub_8003983C(object);
    }
    return result;
}

/* Original SCUS_942.49 0x80028C74, complete MIPS and pseudocode reviewed */
uint32 sub_80028C74(GAME_OBJECT *effect, const uint32 *parameters)
{
    FUNCTION_MARKER(0x80028C74, "SCUS_942.49");
    const EFFECT_DESCRIPTOR *descriptor = (const EFFECT_DESCRIPTOR *)psx_addr(parameters[0], sizeof(*descriptor));
    w_u16(effect, (uint16)descriptor->x);
    w_u16(effect + 2, (uint16)descriptor->y);
    sint32 x = r_s16(effect);
    uint32 z = (uint16)descriptor->z;
    sint32 y = r_s16(effect + 2);
    w_u16(effect - 20, x);
    w_u16(effect + 4, z);
    w_u16(effect - 18, y);
    w_u16(effect - 16, z);
    w_u8(effect + 6, 0);
    uint32 flags = descriptor->sound;
    w_u8(effect + 10, 10);
    w_u8(effect + 11, 10);
    w_u8(effect + 8, 0);
    w_u8(effect + 9, 0);
    w_u8(effect + 13, 20);
    w_u8(effect + 7, flags);
    uint32 kind = descriptor->material;
    if (kind >= 6)
        draft_unimplemented("Invalid effect animation");
    effect->animation = &terrain.effect_animations[kind];
    w_u16(effect + 14, descriptor->radius);
    uint32 height = descriptor->height;
    w_u8(effect + 18, 128);
    w_u8(effect + 19, 128);
    w_u8(effect + 20, 128);
    w_u8(effect + 21, 0);
    w_u16(effect + 16, height);
    uint32 appearance = descriptor->appearance;
    uint32 radius_word = r_u16(effect + 14);
    w_u8(effect + 12, appearance);
    sint16 radius = radius_word;
    w_u32(effect - 24, radius / 2);
    uint32 sound = r_u8(effect + 11);
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = effect, .pitch = 1400});
    return 1;
}

/* Unverified decompiler-derived draft */
uint32 portal_teleport(GAME_OBJECT *vehicle, GAME_OBJECT *source)
{
    MATRIX matrix;
    sint32 player;
    FUNCTION_MARKER(0x8004B75C, "SCUS_942.49");
    const PORTAL_RECORD *portal = source->portal;
    matrix.t[0] = portal->destination.vx;
    matrix.t[1] = portal->destination.vy;
    matrix.t[2] = portal->destination.vz;
    matrix.m[0][2] = portal->direction.vx;
    matrix.m[1][2] = portal->direction.vy;
    matrix.m[2][2] = portal->direction.vz;
    matrix.m[1][0] = 0;
    matrix.m[0][0] = portal->direction.vz;
    matrix.m[2][0] = (sint16)-portal->direction.vx;
    sub_800150FC(&matrix, 2, 0);
    /* established consumers discard matrix padding */
    memset((uint8 *)&matrix + 18, 0, 2);
    sub_80023EC0(vehicle, &matrix);
    player = (sint32)vehicle->vehicle.player;
    if (player < (sint32)match_settings.local_players)
        frame_render.cameras[player].reset = 1;
    vehicle_refresh_portal_route(vehicle);
    object_create(22, &(const SOUND_SPAWN){.sample = 11, .flags = 5, .owner = vehicle, .pitch = 1600});
    return 1;
}

/* Original SCUS_942.49 0x80032C64, complete MIPS and pseudocode reviewed */
uint32 sub_80032C64(uint32 vehicle, uint32 output)
{
    FUNCTION_MARKER(0x80032C64, "SCUS_942.49");
    uint32 velocity[3];
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        uint32 first = r_u32(vehicle + 2408 + axis * 4);
        uint32 second = r_u32(vehicle + 2296 + axis * 4);
        velocity[axis] = (sint32)(first + second) / 2;
    }
    SVECTOR direction = {0};
    direction.vx = r_s16(vehicle + 1540);
    direction.vy = r_s16(vehicle + 1546);
    direction.vz = r_s16(vehicle + 1552);

    uint32 projection = sub_80013A90(velocity, (const uint16 *)&direction.vx);
    sint32 speed = (sint32)(projection + 2048) >> 12;
    sub_80013FB4(velocity, speed, &direction.vx);
    direction.vx = velocity[0];
    direction.vy = velocity[1];
    direction.vz = velocity[2];
    w_u16(output + 4, 0);
    w_u16(output + 2, 0);
    w_u16(output, 0);
    sub_800140C8((sint16 *)psx_addr(output, 6), 136, &direction.vx, (const sint16 *)psx_addr(output, 6));
    return output;
}

/* Unverified decompiler-derived draft */
uint32 sub_80031104(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80031104, "SCUS_942.49");
    if (r_u8(object + 321) == 1)
        sub_8002E2D4(object, ordering_table, cursor, end);
    uint32 result = r_u16(object + 110);
    if (result)
        return result;
    sub_8005B8D4();
    uint32 matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B614(view, object + 116, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    effect_draw_mesh(&terrain.effect_meshes[4], ordering_table, cursor, end);
    sub_8005B978();
    result = r_u8(object + 335);
    if (result)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

/* Original SCUS_942.49 0x80018B0C, complete MIPS and pseudocode reviewed */
uint32 sub_80018B0C(GAME_OBJECT *vehicle, uint32 direction_mode)
{
    FUNCTION_MARKER(0x80018B0C, "SCUS_942.49");
    sint32 axis_x = r_s16(vehicle + 1540);
    sint32 axis_y = r_s16(vehicle + 1546);
    sint32 axis_z = r_s16(vehicle + 1552);
    w_u32(vehicle + 4388, direction_mode);
    sint16 axis[4] = {0};
    axis[0] = axis_x;
    axis[1] = axis_y;
    axis[2] = axis_z;
    if (r_u32(vehicle + 4388) == 1)
    {
        axis[0] = -axis_x;
        axis[1] = -axis_y;
        axis[2] = -axis_z;
    }
    uint32 impulse[3];
    sub_80013F78(impulse, 4096, axis);
    for (uint32 i = 0; i < 8; ++i)
    {
        uint32 point = vehicle + 1592 + i * 112;
        uint32 x = r_u32(point + 44);
        uint32 y = r_u32(point + 48);
        uint32 z = r_u32(point + 52);
        w_u32(point + 44, x + impulse[0]);
        w_u32(point + 52, z + impulse[2]);
        w_u32(point + 48, y + impulse[1]);
    }
    w_u32(vehicle + 4384, 60);
    uint32 sound_id = vehicle->vehicle.profile->special_sample;
    return object_create(22, &(const SOUND_SPAWN){.sample = sound_id, .flags = 1, .owner = vehicle});
}

/* Original SCUS_942.49 0x8001AF24, complete MIPS and pseudocode reviewed */
AI_STATE vehicle_check_health_route(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001AF24, "SCUS_942.49");
    sint32 state = vehicle->vehicle.objective;
    if (state == 1 || state == 3 || state == 4 || state == 5)
    {
        sint32 health = vehicle->vehicle.health_ratio;
        sint32 threshold = vehicle->vehicle.health_threshold;
        if (threshold < health)
            return AI_STAY;
        GAME_OBJECT *target = vehicle->vehicle.target;
        if (target && target->vehicle.health_ratio < health)
            return AI_STAY;
        if (!vehicle_route_to_health(vehicle))
            return AI_STAY;
        vehicle_set_target(vehicle, 0, 0);
        vehicle->vehicle.objective = 2;
        return AI_FOLLOW_ROUTE;
    }
    if (state == 2)
    {
        sint32 health = vehicle->vehicle.health_ratio;
        sint32 threshold = vehicle->vehicle.health_threshold;
        if (threshold < health && vehicle_choose_route(vehicle))
            return AI_FOLLOW_ROUTE;
    }
    return AI_STAY;
}

/* Unverified decompiler-derived draft */
uint32 sub_80038E30(uint32 object)
{
    FUNCTION_MARKER(0x80038E30, "SCUS_942.49");
    uint32 height = r_u16(object + 10);
    uint32 growth = r_u16(object + 14);
    sint32 signed_growth = r_s16(object + 14);
    uint32 sum = height + growth;
    w_u16(object + 10, sum);
    if (signed_growth >= 0)
    {
        uint32 width = r_u16(object + 8) + 129;
        w_u16(object + 8, width);
    }
    else if ((sint32)(sum << 16) < 0)
        return object_request_removal(object);
    growth = r_u16(object + 14);
    w_u16(object + 14, growth - 16);
    sint32 signed_timer = r_s8(object + 7);
    uint32 timer = r_u8(object + 7);
    uint32 result = timer - 1;
    if (signed_timer == -1)
        return result;
    w_u8(object + 7, result);
    result <<= 24;
    if ((sint32)result >= 0)
        return result;
    uint32 kind = r_u8(object + 13);
    uint32 frame = r_u8(object + 6);
    uint32 period = terrain.materials[kind].expanding.delay;
    ++frame;
    w_u8(object + 6, frame);
    w_u8(object + 7, period);
    kind = r_u8(object + 13);
    sint32 frame_count = terrain.materials[kind].expanding.frame_count;
    if ((sint8)frame >= frame_count)
        w_u8(object + 6, 0);
    return sub_80038B10(object);
}

/* Unverified decompiler-derived draft */
uint32 sub_80032AA4(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80032AA4, "SCUS_942.49");
    uint32 result = r_u16(object + 110);
    if (result)
        return result;
    sub_8005B8D4();
    uint32 matrix_words[8];
    uint32 matrix = DRAFT_LOCAL_ADDRESS(matrix_words, sizeof(matrix_words));
    sub_8005B614(view, object + 116, matrix);
    sub_8005BD24(matrix);
    sub_8005BDB4(matrix);
    effect_draw_mesh(&terrain.effect_meshes[1], ordering_table, cursor, end);
    sub_8005B978();
    result = r_u8(object + 335);
    if (result)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

/* Original SCUS_942.49 0x80013D08 including its shared 0x80013C00 tail */
uint32 sub_80013D08(const uint32 *vector)
{
    FUNCTION_MARKER(0x80013D08, "SCUS_942.49");
    uint64 sum = 0;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        sint64 component = (sint32)vector[(index * 4) / 4];
        sum += component * component;
    }
    uint32 high = sum >> 32;
    uint32 low = sum;
    xport_gte_write_data(30, high);
    uint32 leading_pairs = xport_gte_read_data(31) >> 1;
    uint32 remaining = 32 - leading_pairs;
    uint32 shift = leading_pairs * 2;
    /* Keep masked shifts, including the original shift-by-zero case */
    high = (high << (shift & 31)) | (low >> ((32 - shift) & 31));
    low <<= shift & 31;
    uint32 root = 0;
    uint32 remainder = 0;
    do
    {
        remainder |= high >> 30;
        high = (high << 2) | (low >> 30);
        low <<= 2;
        root <<= 1;
        uint32 trial = (root << 1) + 1;
        --remaining;
        if ((sint32)remainder >= (sint32)trial)
        {
            remainder -= trial;
            ++root;
        }
        remainder <<= 2;
    } while (remaining);
    return root;
}

/* Original SCUS_942.49 0x8003983C, complete MIPS and pseudocode reviewed */
uint32 sub_8003983C(uint32 object)
{
    FUNCTION_MARKER(0x8003983C, "SCUS_942.49");
    uint32 animation = r_u8(object + 27);
    sint32 first_frame = terrain.materials[animation].falling.first_frame;
    sint32 frame = r_s8(object + 6);
    sint32 slot = terrain.first_effect + first_frame + frame;
    if ((uint32)slot >= terrain.texture_count)
        draft_unimplemented("Invalid terrain effect texture");
    const WORLD_TEXTURE *texture = &terrain.textures[slot];
    uint32 flipped = r_u8(object + 26);
    uint32 clut = texture->clut;
    w_u16(object + 34, clut);
    uint32 page = texture->page;
    w_u16(object + 38, page);
    uint32 u;
    if (flipped)
    {
        u = texture->right;
        w_u8(object + 40, u);
        w_u8(object + 32, u);
        u = texture->left;
    }
    else
    {
        u = texture->left;
        w_u8(object + 40, u);
        w_u8(object + 32, u);
        u = texture->right;
    }
    w_u8(object + 42, u);
    w_u8(object + 36, u);
    uint32 v = texture->top;
    w_u8(object + 37, v);
    w_u8(object + 33, v);
    v = texture->bottom;
    w_u8(object + 43, v);
    w_u8(object + 41, v);
    return v;
}

/* Original SCUS_942.49 0x8001C91C, complete MIPS and pseudocode reviewed */
uint32 sub_8001C91C(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001C91C, "SCUS_942.49");
    uint32 target_x = (uint16)vehicle->vehicle.barrier_hit[0];
    uint32 own_x = (uint16)vehicle->vehicle.location[0];
    sint32 dx = (sint16)(target_x - own_x);
    uint32 squared_x = dx * dx;
    uint32 target_z = (uint16)vehicle->vehicle.barrier_hit[1];
    uint32 own_z = (uint16)vehicle->vehicle.location[1];
    sint32 dz = (sint16)(target_z - own_z);
    uint32 squared_z = dz * dz;
    uint32 root = sub_8005B124(squared_x + squared_z);
    sint32 divisor = vehicle->vehicle.predicted_speed;
    sint32 numerator = root << 12;
    sint32 ratio;
    if (!divisor)
        ratio = numerator < 0 ? 1 : -1;
    else if (numerator == -2147483647 - 1 && divisor == -1)
        ratio = numerator;
    else
        ratio = numerator / divisor;
    if (ratio < 0)
        ratio = 0;
    else if (ratio > 4096)
        ratio = 4096;
    sint32 maximum = vehicle->vehicle.profile->acceleration;
    sint32 acceleration = maximum * ratio / 4096;
    vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
    vehicle->vehicle.desired_brake = 0;
    return acceleration;
}

/* Original SCUS_942.49 0x8002F2A8, complete MIPS and pseudocode reviewed */
uint32 sub_8002F2A8(uint32 position)
{
    FUNCTION_MARKER(0x8002F2A8, "SCUS_942.49");
    uint32 size = 32;
    uint32 lifetime = 36;
    /* Aligned LWL/LWR pairs read each source word twice */
    r_u32(0x80089760);
    uint32 xy = r_u32(0x80089760);
    r_u32(0x80089764);
    uint32 zp = r_u32(0x80089764);
    SVECTOR axis;
    axis.vx = xy;
    axis.vy = xy >> 16;
    axis.vz = zp;
    axis.pad = zp >> 16;
    uint32 axis_address = draft_local_address(&axis, sizeof(axis));
    sub_800276AC(position, 0, 1200, 0, axis_address, 0xFFFFFFFF);
    axis.vx = 0;
    axis.vy = 0;
    axis.vz = 0;
    sub_800276AC(position, 1, 1200, 0, axis_address, 0xFFFFFFFF);
    uint32 size_address = draft_local_address(&size, sizeof(size));
    uint32 lifetime_address = draft_local_address(&lifetime, sizeof(lifetime));
    return object_create(5, (const uint32[]){position, size_address, lifetime_address});
}

/* Unverified decompiler-derived draft */
uint32 sub_80028E84(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80028E84u, "SCUS_942.49");
    const EFFECT_ANIMATION *animation = object->animation;
    uint32 frame = r_u8(object + 21u);
    sint32 frame_count = animation->count;
    if ((sint32)frame >= frame_count)
        return 0u;
    SVECTOR position = {0};
    position.vx = r_s16(object - 20u);
    const WORLD_UV *texture = animation->frames[frame];
    position.vy = r_s16(object - 18u);
    position.vz = r_s16(object - 16u);
    sint32 center_height = r_s16(object + 16u);
    position.vy = (sint16)(position.vy - center_height / 2);
    sint32 width = r_s16(object + 14u);
    sint32 height = r_s16(object + 16u);
    uint32 position_address = DRAFT_LOCAL_ADDRESS(&position, sizeof(position));
    return billboard_draw_sprite(position_address, width, height, 0x303030u, texture, ordering_table, cursor, 1u, end);
}

/* Unverified decompiler-derived draft */
uint32 pause_run(uint32 options)
{
    FUNCTION_MARKER(0x80039EC0, "SCUS_942.49");
    frame_clock_disconnect();
    if (match_settings.remote_players)
        serial_set_timeout(0, (SERIAL_TIMEOUT_CONFIG){NULL, 2, NULL, 0});
    if (!match_settings.pause_player)
        match_settings.pause_player = 1;
    DrawSync(0);
    uint32 player = match_settings.pause_player - 1;
    uint32 result = pause_menu(player, options);
    DrawSync(0);
    uint32 mode = match_settings.remote_players;
    match_settings.pause_player = 0;
    if (mode)
        serial_set_timeout(1, (SERIAL_TIMEOUT_CONFIG){&frame_clock.ticks, 5, NULL, 0});
    frame_clock_reset();
    return result;
}

/* Original SCUS_942.49 0x80032118, complete MIPS and pseudocode reviewed */
uint32 sub_80032118(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80032118, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    uint32 projectile = object_create(8, (const uint32[]){15, 15, vehicle, target, position_address, matrix_address, mode});
    if (projectile)
        w_u32(projectile + 84, 0);
    uint32 sound = vehicle->vehicle.profile->special_sample;
    return object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
}

/* Unverified decompiler-derived draft */
uint32 skid_initialize(GAME_OBJECT *object, const SKID_SPAWN *spawn)
{
    FUNCTION_MARKER(0x800384BC, "SCUS_942.49");
    const VECTOR *position = spawn->position;
    SKID_MARK *mark = &object->skid;
    skid_set_start(object, position, spawn->axis, spawn->width);
    mark->vertices[2] = mark->vertices[0];
    mark->vertices[3] = mark->vertices[1];
    mark->next = NULL;
    uint32 color = world_sample_light(position->vx, position->vz);
    mark->shade[0] = mark->shade[1] = (uint8)((color << 4) + color);
    mark->surface = (uint8)spawn->surface;
    object->position[0] = (sint16)position->vx;
    object->position[1] = (sint16)position->vy;
    object->position[2] = (sint16)position->vz;
    return (uint32)position->vx;
}

/* Original SCUS_942.49 0x80031DFC, complete MIPS and pseudocode reviewed */
uint32 sub_80031DFC(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80031DFC, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    object_create(8, (const uint32[]){15, 17, vehicle, target, position_address, matrix_address, mode});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    return object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1000});
}

/* Unverified decompiler-derived draft */
uint32 skid_set_edge(SVECTOR *first, SVECTOR *second, const VECTOR *position, const SVECTOR *axis, uint32 width)
{
    FUNCTION_MARKER(0x80038398, "SCUS_942.49");
    SVECTOR center = {(sint16)position->vx, (sint16)position->vy, (sint16)position->vz};
    *first = center;
    skid_offset_vertex(first, axis, (sint32)width / 2, 12);
    *second = center;
    return skid_offset_vertex(second, axis, (sint32)(0u - width) / 2, 12);
}

/* Original SCUS_942.49 0x80033754, complete MIPS and pseudocode reviewed */
uint32 sub_80033754(uint32 vehicle, uint32 weapon, uint32 mode)
{
    FUNCTION_MARKER(0x80033754, "SCUS_942.49");
    MATRIX matrix = {0};
    SVECTOR position = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    sint32 kind = r_s16(vehicle + (weapon << 4) + 4124);
    return object_create(8, (const uint32[]){weapon, (uint32)kind, vehicle, target, position_address, matrix_address, mode});
}

/* Original SCUS_942.49 0x80027A58, complete MIPS and pseudocode reviewed */
uint32 sub_80027A58(GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x80027A58, "SCUS_942.49");
    uint32 timer = r_u16(effect + 14);
    uint32 interval = r_u16(effect + 6);
    if (timer >= interval)
    {
        uint32 frame = r_u8(effect + 27) + 1;
        const EFFECT_ANIMATION *animation = effect->animation;
        w_u8(effect + 27, frame);
        sint32 frame_count = animation->count;
        frame &= 255;
        if ((sint32)frame >= frame_count)
            object_request_removal(effect);
        w_u16(effect + 14, 0);
    }
    timer = r_u16(effect + 14);
    sint32 x = r_s16(effect + 8);
    w_u16(effect + 14, timer + 1);
    sint32 y = r_s16(effect + 10);
    sint32 velocity_x = r_s16(effect);
    sint32 z = r_s16(effect + 12);
    sint32 velocity_y = r_s16(effect + 2);
    w_u16(effect + 8, x + velocity_x);
    sint32 velocity_z = r_s16(effect + 4);
    w_u16(effect + 10, y + velocity_y);
    w_u16(effect + 12, z + velocity_z);
    return velocity_y;
}

/* Original SCUS_942.49 0x8001498C, complete MIPS and pseudocode reviewed */
uint32 sub_8001498C(uint32 *output, const uint32 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x8001498C, "SCUS_942.49");
    sint32 components[3];
    components[0] = (sint32)input[0];
    components[1] = (sint32)input[1];
    components[2] = (sint32)input[2];
    uint32 previous[3];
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
