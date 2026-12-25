#include "batch.h"

void sector_motion_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x800353D0, "SCUS_942.49");
    const SECTOR_STAGE *stage = object->motion.stage;
    const WORLD_PRIMITIVE *primitives = terrain.motion_records + stage->first_primitive;
    MATRIX matrix;
    PushMatrix();
    CompMatrix(view, &object->motion.transform, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    world_draw_primitives(primitives, stage->primitive_count, ordering_table, cursor, end);
    PopMatrix();
}

uint32 prop_random_direction(SVECTOR *output)
{
    FUNCTION_MARKER(0x800355EC, "SCUS_942.49");
    uint32 random = match_random();
    output->vx = (sint16)(1023 - (random & 2047));
    random = match_random();
    output->vy = (sint16)(255 - (random & 511));
    random = (uint32)match_random() & 2047;
    output->vz = (sint16)(1023 - random);
    return random;
}

uint32 prop_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8003564C, "SCUS_942.49");
    if (!object->prop.health)
        return object_request_removal(object);
    const PROP_RECORD *prop = object->prop.record;
    MATRIX *matrix = &object->prop.transform;
    SVECTOR direction = {0};
    if (prop->mode == 1)
    {
        GAME_OBJECT *owner = NULL;
        for (sint32 i = 0; i < (sint32)match_settings.registry.count; ++i)
        {
            GAME_OBJECT *candidate = match_settings.registry.vehicles[i];
            if (r_s16(candidate + 4280))
            {
                owner = candidate;
                break;
            }
        }
        if (owner)
        {
            sint32 best_distance = 0x7FFFFFFF;
            GAME_OBJECT *target = NULL;
            for (sint32 i = 0; i < (sint32)match_settings.registry.count; ++i)
            {
                GAME_OBJECT *candidate = match_settings.registry.vehicles[i];
                if (candidate == owner)
                    continue;
                sint32 distance = (sint32)sub_80015764(candidate->position[0] - prop->position[0],
                    candidate->position[1] - prop->position[1], candidate->position[2] - prop->position[2]);
                if (distance < best_distance)
                {
                    best_distance = distance;
                    target = candidate;
                }
            }
            if (target)
            {
                direction.vx = (sint16)(target->position[0] - prop->position[0]);
                direction.vy = (sint16)(target->position[1] - prop->position[1]);
                direction.vz = (sint16)(target->position[2] - prop->position[2]);
                VectorNormalSS(&direction, &direction);
                matrix->m[0][2] = direction.vx;
                matrix->m[1][2] = direction.vy;
                matrix->m[2][2] = direction.vz;
                matrix->m[1][0] = 0;
                matrix->m[0][0] = direction.vz;
                matrix->m[2][0] = (sint16)-direction.vx;
                sub_800150FC(matrix, 2, 0);
            }
        }
    }
    else if (prop->mode == 2)
    {
        uint32 delta[3];
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            delta[axis] = object->position[axis] - prop->position[axis];
        }
        sint32 distance = (sint32)sub_80013D64(delta) / 2;
        uint32 refresh = 1;
        if (distance < prop->range && object->prop.minimum_y < matrix->t[1] && prop->position[1] >= matrix->t[1])
        {
            refresh = (sint32)object->prop.age % 120 == 0;
            if (refresh)
                prop_random_direction(&direction);
        }
        else
        {
            direction.vx = (sint16)(0u - delta[0]);
            direction.vy = (sint16)(0u - delta[1]);
            direction.vz = (sint16)(0u - delta[2]);
        }
        if (refresh)
        {
            VectorNormalSS(&direction, &direction);
            if (!direction.vx && !direction.vy && !direction.vz)
            {
                prop_random_direction(&direction);
                VectorNormalSS(&direction, &direction);
            }
            sint32 random = (sint32)match_random();
            uint32 maximum = prop->speed;
            sint32 remainder = maximum ? random % (sint32)maximum : random;
            uint32 speed = maximum + (maximum >> 1) - (uint32)remainder;
            sint16 components[3] = {direction.vx, direction.vy, direction.vz};
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                uint32 product = (uint32)components[axis] * speed + 2048;
                object->prop.velocity[axis] = (sint16)((sint32)product >> 12);
            }
        }
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            matrix->t[axis] = (sint32)((uint32)matrix->t[axis] + object->prop.velocity[axis]);
            object->position[axis] = (sint16)matrix->t[axis];
        }
    }
    if (prop->mode != 1)
    {
        if (prop->rotation[0])
            RotMatrixX(prop->rotation[0], matrix);
        if (prop->rotation[1])
            RotMatrixY(prop->rotation[1], matrix);
        if (prop->rotation[2])
            RotMatrixZ(prop->rotation[2], matrix);
    }
    ++object->prop.age;
    return sub_80015298(matrix);
}

void prop_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80035B68, "SCUS_942.49");
    MATRIX matrix;
    PushMatrix();
    CompMatrix(view, &object->prop.transform, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    const PROP_RECORD *prop = object->prop.record;
    world_draw_primitives(prop->primitives, prop->count, ordering_table, cursor, end);
    PopMatrix();
}

uint32 prop_release(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80035C00, "SCUS_942.49");
    sint32 x = object->position[0];
    sint32 y = object->position[1];
    sint32 z = object->position[2];
    uint32 radius = object->radius;
    uint32 difference = 1 - ((uint32)1 << (radius & 31));
    uint32 range = 1 - (difference & (uint32)((sint32)difference >> 31));
    uint32 midpoint = range + (uint32)((sint32)(range + (range >> 31)) >> 1);
    uint32 delay = 0;
    for (uint32 index = 0; index < 8; ++index)
    {
        sint32 random = (sint32)match_random();
        sint32 offset = 512 - random % 1024;
        random = (sint32)match_random();
        sint32 remainder = random % (sint32)range;
        uint32 power = midpoint - (uint32)remainder;
        sint32 px = (sint16)(uint16)(x + offset);
        sint32 py = (sint16)(uint16)(y + offset);
        sint32 pz = (sint16)(uint16)(z + offset);
        object_create(12, (const uint32[]){delay, TIMER_SPAWN_EFFECTS, 5, (uint32)px, (uint32)py, (uint32)pz, 0, power});
        delay += 15;
    }
    if (object->prop.record->mode == 1)
        terrain.aiming_prop = NULL;
    return 1;
}

uint32 debris_initialize(GAME_OBJECT *object, const DEBRIS_SPAWN *spawn)
{
    FUNCTION_MARKER(0x80036BBC, "SCUS_942.49");
    DEBRIS *debris = &object->debris;
    *debris = (DEBRIS){0};
    for (uint32 i = 0; i < 3; ++i)
    {
        debris->previous[i] = (sint16)spawn->center[i];
        debris->position[i] = (uint32)debris->previous[i] << 12;
    }
    uint32 gravity = r_u32(0x80089CE0) << 12;
    gravity = sub_80015684(gravity, 8738, 18);
    debris->gravity = sub_80015684(gravity, 8738, 18);
    sub_80014C04(debris->velocity, spawn->velocity, 8738, 18);
    sub_80014128(&debris->transform);
    for (uint32 i = 0; i < 3; ++i)
    {
        debris->transform.t[i] = debris->previous[i];
    }
    SVECTOR random_axis = {0};
    random_axis.vx = (sint32)match_random() % 128 - 64;
    random_axis.vy = (sint32)match_random() % 128 - 64;
    random_axis.vz = (sint32)match_random() % 128 - 64;
    VectorNormalSS(&random_axis, &random_axis);
    sint16 direction[3] = {random_axis.vx, random_axis.vy, random_axis.vz};
    sub_80014EA8(direction, (sint32)match_random() % 409, &debris->rotation);
    debris->timer = (sint32)match_random() % 4 + 1;
    const WORLD_FACE *face = spawn->face;
    uint32 indices[4];
    uint32 count = world_face_indices(face, indices);
    for (uint32 i = 0; i < count; ++i)
    {
        const SVECTOR *vertex = &spawn->vertices[indices[i]];
        SVECTOR *relative = &debris->vertices[i];
        relative->vx = (sint16)((uint32)vertex->vx - spawn->center[0]);
        relative->vy = (sint16)((uint32)vertex->vy - spawn->center[1]);
        relative->vz = (sint16)((uint32)vertex->vz - spawn->center[2]);
        sint32 x = relative->vx, y = relative->vy, z = relative->vz;
        uint32 squared = (uint32)(x * x) + (uint32)(y * y) + (uint32)(z * z);
        sint32 radius = SquareRoot0((sint32)squared);
        if (debris->radius < radius)
            debris->radius = radius;
    }
    uint32 kind = face->colors[0] >> 24;
    uint32 stride = kind >= 52 ? 3 : 2;
    uint32 words = kind == 36 ? 7 : kind == 60 ? 12 : 9;
    debris->packet[0] = words << 24;
    debris->packet[1] = face->colors[0];
    const WORLD_UV *uv = face->uv;
    debris->packet[3] = uv->first | ((uint32)uv->clut << 16);
    debris->packet[3 + stride] = uv->second | ((uint32)uv->page << 16);
    debris->packet[3 + 2 * stride] = uv->third;
    if (count == 4)
        debris->packet[3 + 3 * stride] = uv->fourth;
    if (kind >= 52)
    {
        for (uint32 i = 1; i < count; ++i)
        {
            debris->packet[1 + stride * i] = face->colors[i] & 0xFFFFFF;
        }
    }
    return 1;
}

void debris_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80037344, "SCUS_942.49");
    DEBRIS *debris = &object->debris;
    debris->velocity[1] += debris->gravity;
    for (uint32 i = 0; i < 3; ++i)
    {
        debris->position[i] += debris->velocity[i];
        debris->transform.t[i] = (sint32)(debris->position[i] + 2048) >> 12;
    }
    MulMatrix(&debris->transform, &debris->rotation);
    if ((sint32)--debris->timer > 0)
        return;
    debris->timer = 4;
    sint16 endpoint[3], impact[4];
    WORLD_HIT collision;
    uint32 impact_address = DRAFT_LOCAL_ADDRESS(impact, sizeof(impact));
    for (uint32 i = 0; i < 3; ++i)
    {
        endpoint[i] = (sint16)debris->transform.t[i];
    }
    if (world_trace_segment(debris->previous, endpoint, 0, &collision) == 1)
    {
        impact[0] = (sint16)((sint32)(collision.position[0] + 2048) >> 12);
        impact[2] = (sint16)((sint32)(collision.position[2] + 2048) >> 12);
        impact[1] = (sint16)((sint32)(collision.position[1] + 2048) >> 12);
        uint32 diameter = (uint32)debris->radius << 1;
        sint32 random = (sint32)match_random();
        if (random % 3 == 0)
        {
            uint32 kind = (match_random() & 1) ? 0xFFFFFFFE : 0xFFFFFFFF;
            sint32 material = terrain.materials[collision.material].kind;
            sub_800276AC(impact_address, 0, diameter, material, 0, kind);
            impact[1] = (sint16)(uint16)(impact[1] - ((sint32)diameter >> 1));
        }
        if (!(match_random() & 3))
        {
            sint32 material = terrain.materials[collision.material].kind;
            sub_800276AC(impact_address, 2, diameter, material, 0, 0xFFFFFFFE);
        }
        object_request_removal(object);
        return;
    }
    memcpy(debris->previous, endpoint, sizeof(endpoint));
    sub_80015298(&debris->transform);
    memcpy(object->position, endpoint, sizeof(endpoint));
}

void debris_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x800375AC, "SCUS_942.49");
    uint32 *packet = *cursor;
    if (end - packet <= 13)
        return;
    PushMatrix();
    DEBRIS *debris = &object->debris;
    MATRIX matrix = {0};
    CompMatrix(view, &debris->transform, &matrix);
    uint32 controls[8], vertices[8];
    memcpy(controls, &matrix, sizeof(controls));
    memcpy(vertices, debris->vertices, sizeof(vertices));
    for (uint32 index = 0; index < 8; ++index)
    {
        xport_gte_write_control(index, controls[index]);
    }
    for (uint32 index = 0; index < 6; ++index)
    {
        xport_gte_write_data(index, vertices[index]);
    }
    xport_gte_execute(0x4A280030);
    uint32 kind = debris->packet[1] >> 24;
    uint32 packet_words = kind == 36 ? 8 : kind == 60 ? 13 : 10;
    memcpy(packet, debris->packet, packet_words * sizeof(*packet));
    xport_gte_execute(0x4B58002D);
    uint32 stride = kind >= 52 ? 3 : 2;
    packet[2] = xport_gte_read_data(12);
    packet[2 + stride] = xport_gte_read_data(13);
    packet[2 + stride * 2] = xport_gte_read_data(14);
    sint32 depth = xport_gte_read_data(7);
    uint32 quad = kind == 44 || kind == 60;
    if (quad)
    {
        xport_gte_write_data(0, vertices[6]);
        xport_gte_write_data(1, vertices[7]);
        xport_gte_execute(0x4A180001);
    }
    if (depth <= 0)
    {
        PopMatrix();
        return;
    }
    sint32 limit = (sint32)frame_render.ordering_count;
    if (depth >= limit)
        depth = (sint32)((uint32)limit - 1);
    if (quad)
        packet[2 + stride * 3] = xport_gte_read_data(14);
    setlen(packet, packet_words - 1);
    AddPrim(ordering_table + depth, packet);
    *cursor = packet + packet_words;
    PopMatrix();
}

uint32 sub_800379E0(uint32 object, const uint32 *arguments)
{
    FUNCTION_MARKER(0x800379E0, "SCUS_942.49");
    w_u32(object, arguments[0]);
    const MATRIX *matrix = (const MATRIX *)psx_addr(arguments[1], sizeof(MATRIX));
    for (uint32 block = 0; block < 2; ++block)
    {
        uint32 words[4];
        memcpy(words, (const uint8 *)matrix + block * 16, sizeof(words));
        for (uint32 word = 0; word < 4; ++word)
            w_u32(object + 4 + block * 16 + word * 4, words[word]);
    }
    const SVECTOR *position = (const SVECTOR *)psx_addr(arguments[2], sizeof(SVECTOR));
    for (uint32 copy = 0; copy < 3; ++copy)
    {
        sint32 x = position->vx;
        sint32 y = position->vy;
        sint32 z = position->vz;
        w_u16(object + 36 + copy * 8, x);
        w_u16(object + 38 + copy * 8, y);
        w_u16(object + 40 + copy * 8, z);
    }
    sint16 direction[4];
    uint32 velocity[4];

    uint32 speed = arguments[3];
    direction[0] = matrix->m[0][2];
    direction[1] = matrix->m[1][2];
    direction[2] = matrix->m[2][2];
    sub_80013FB4(velocity, speed, direction);
    uint32 x = velocity[0], y = velocity[1], z = velocity[2];
    w_u16(object + 60, x);
    w_u16(object + 62, y);
    w_u16(object + 64, z);
    uint32 first = (uint16)arguments[4];
    sint32 px = r_s16(object + 44);
    w_u16(object + 42, first);
    uint32 second = (uint16)arguments[5];
    w_u16(object + 50, second);
    uint32 variant = arguments[6];
    w_u16(object - 20, px);
    sint32 py = r_s16(object + 46);
    w_u16(object + 76, 14);
    w_u32(object + 72, variant);
    sint32 pz = r_s16(object + 48);
    w_u32(object + 68, 0);
    w_u16(object + 58, 0);
    w_u16(object - 18, py);
    w_u16(object - 16, pz);
    object_create(22, &(const SOUND_SPAWN){.sample = (uint32)r_s16(object + 76), .flags = 13, .owner = object, .pitch = 1180, .volume = 160});
    object_create(22, &(const SOUND_SPAWN){.sample = (uint32)r_s16(object + 76), .flags = 0});
    frame_render.flash_red = (uint8)(terrain.environment.flash.red);
    frame_render.flash_green = (uint8)(terrain.environment.flash.green);
    uint32 blue = terrain.environment.flash.blue;
    frame_render.flash_enabled = 1;
    frame_render.flash_blue = (uint8)(blue);
    return 1;
}

uint32 sub_80037F30(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80037F30, "SCUS_942.49");
    SVECTOR corners[4] = {0};
    sint16 offset[4] = {-256, 0, 0, 0}, transformed[4];
    uint32 offset_address = DRAFT_LOCAL_ADDRESS(offset, sizeof(offset));
    uint32 transformed_address = DRAFT_LOCAL_ADDRESS(transformed, sizeof(transformed));
    sub_8005B8D4();
    sub_8005BB84(object + 4, offset_address, transformed_address);
    for (uint32 endpoint = 0; endpoint < 2; ++endpoint)
    {
        uint32 position = object + 36 + endpoint * 8;
        SVECTOR *corner = &corners[endpoint + 0];
        setVector(corner, transformed[0] + r_s16(position), transformed[1] + r_s16(position + 2), transformed[2] + r_s16(position + 4));
    }
    offset[0] = 256;
    offset[1] = 0;
    offset[2] = 0;
    sub_8005BB84(object + 4, offset_address, transformed_address);
    for (uint32 endpoint = 0; endpoint < 2; ++endpoint)
    {
        uint32 position = object + 36 + endpoint * 8;
        SVECTOR *corner = &corners[endpoint + 2];
        setVector(corner, transformed[0] + r_s16(position), transformed[1] + r_s16(position + 2), transformed[2] + r_s16(position + 4));
    }
    sub_8005B978();
    const WORLD_UV *texture = terrain.effect_sprites[7].frames[0];
    return draw_split_strip(corners, ordering_table, cursor, end, texture);
}

uint32 sub_80037BFC(uint32 object)
{
    FUNCTION_MARKER(0x80037BFC, "SCUS_942.49");
    uint32 red = frame_render.flash_red;
    uint32 green = frame_render.flash_green;
    frame_render.flash_red = (uint8)(red > 12 ? red - 12 : 0);
    uint32 blue = frame_render.flash_blue;
    frame_render.flash_green = (uint8)(green > 12 ? green - 12 : 0);
    frame_render.flash_blue = (uint8)(blue > 12 ? blue - 12 : 0);
    sint32 x = r_s16(object + 44);
    sint32 y = r_s16(object + 46);
    sint32 z = r_s16(object + 48);
    w_u16(object + 52, x);
    w_u16(object + 54, y);
    w_u16(object + 56, z);
    sub_800140C8((sint16 *)psx_addr(object + 44, 6), 136, (const sint16 *)psx_addr(object + 60, 6), (const sint16 *)psx_addr(object + 44, 6));
    x = (r_s16(object + 52) + r_s16(object + 44)) / 2;
    y = (r_s16(object + 54) + r_s16(object + 46)) / 2;
    z = (r_s16(object + 56) + r_s16(object + 48)) / 2;
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    WORLD_HIT collision;
    uint32 vector[4], tint[2], color = 0x808080;
    sint16 impact[4];
    uint32 tint_address = DRAFT_LOCAL_ADDRESS(tint, sizeof(tint));
    uint32 color_address = DRAFT_LOCAL_ADDRESS(&color, sizeof(color));
    uint32 impact_address = DRAFT_LOCAL_ADDRESS(impact, sizeof(impact));
    vector[0] = r_s16(object + 44) - r_s16(object + 52);
    vector[2] = r_s16(object + 48) - r_s16(object + 56);
    vector[1] = r_s16(object + 46) - r_s16(object + 54);
    sint32 radius = (sint32)sub_80013D64(vector) / 2;
    w_u32(object - 24, radius);
    if (world_trace_segment((const sint16 *)psx_addr(object + 52, 6), (const sint16 *)psx_addr(object + 44, 6), 0, &collision) == 1)
    {
        tint[0] = r_u32(0x80089774);
        tint[1] = r_u32(0x80089778);
        if (collision.sector != 0xFFFFFFFF)
            world_damage_sector((sint16)r_u16(object + 50), collision.sector, object + 44);
        else if (terrain.materials[collision.material].kind == 7)
        {
            uint32 result = object_request_removal(object);
            w_u16(object + 58, 1);
            return result;
        }
        impact[0] = (sint16)((sint32)(collision.position[0] + 2048) >> 12);
        impact[1] = (sint16)((sint32)(collision.position[1] + 2048) >> 12);
        impact[2] = (sint16)((sint32)(collision.position[2] + 2048) >> 12);
        sint32 material = terrain.materials[collision.material].kind;
        sub_800274E0(impact_address, 0, 128, 8, 1, 768, material, tint_address, 0xFFFFFFFF);
        uint32 texture = 5;
        uint32 first = r_u32(object + 72);
        uint32 second = r_u32(object + 72);
        object_create(9, (const uint32[]){impact_address, color_address, 80, 1365, 384, 20, 0, 0, 0, texture, 1, first, second, 1});
    }
    uint32 age = r_u32(object + 68);
    uint32 limit = r_u16(object + 42);
    uint32 result = age + 1;
    w_u32(object + 68, result);
    if (age > limit)
        return object_request_removal(object);
    return result;
}

uint32 draw_split_strip(const SVECTOR *corners, uint32 *ordering_table, uint32 **cursor, uint32 *end, const WORLD_UV *texture)
{
    FUNCTION_MARKER(0x80038118, "SCUS_942.49");
    SVECTOR segment[4] = {corners[0], corners[1], corners[2], corners[3]};
    uint32 vector[4] = {
        (uint32)(segment[0].vx - segment[1].vx),
        (uint32)(segment[0].vy - segment[1].vy),
        (uint32)(segment[0].vz - segment[1].vz), 0
    };
    if ((sint32)sub_80013D64(vector) / 2 < 513)
        return billboard_draw_quad(segment, 0x585858, texture, ordering_table, cursor, 1, end, 128);
    for (uint32 index = 0; index < 4; index += 2)
    {
        SVECTOR *first = &segment[index];
        const SVECTOR *second = &segment[index + 1];
        first->vx = (sint16)((first->vx + second->vx) / 2);
        first->vy = (sint16)((first->vy + second->vy) / 2);
        first->vz = (sint16)((first->vz + second->vz) / 2);
    }
    draw_split_strip(segment, ordering_table, cursor, end, texture);
    segment[1] = segment[0];
    segment[3] = segment[2];
    segment[0] = corners[0];
    segment[2] = corners[2];
    return draw_split_strip(segment, ordering_table, cursor, end, texture);
}

uint32 sub_80039154(uint32 object)
{
    FUNCTION_MARKER(0x80039154, "SCUS_942.49");
    uint32 material = r_u8(object + 21);
    if ((uint32)material >= terrain.material_count)
        draft_unimplemented("Invalid surface material");
    sint32 index = terrain.materials[material].spray.first_frame + r_s8(object + 6);
    sint32 slot = terrain.first_effect + index;
    if ((uint32)slot >= terrain.texture_count)
        draft_unimplemented("Invalid terrain effect texture");
    const WORLD_TEXTURE *texture = &terrain.textures[slot];
    uint32 clut = texture->clut;
    w_u16(object + 30, clut);
    uint32 page = texture->page;
    if (!terrain.materials[material].spray.mode)
        page = (page & 0x180) | (((page << 4) & 0x100) >> 4) | 0x20 | (page & 15) | (page & 0x800);
    w_u16(object + 34, page);
    uint32 u;
    if (r_u8(object + 20))
    {
        u = texture->right;
        w_u8(object + 36, u);
        w_u8(object + 28, u);
        u = texture->left;
    }
    else
    {
        u = texture->left;
        w_u8(object + 36, u);
        w_u8(object + 28, u);
        u = texture->right;
    }
    w_u8(object + 38, u);
    w_u8(object + 32, u);
    uint32 v = texture->top;
    w_u8(object + 33, v);
    w_u8(object + 29, v);
    v = texture->bottom;
    w_u8(object + 39, v);
    w_u8(object + 37, v);
    return v;
}

uint32 sub_800392C8(uint32 object, const uint32 *arguments)
{
    FUNCTION_MARKER(0x800392C8, "SCUS_942.49");
    uint32 position = arguments[0];
    uint32 velocity = arguments[1];
    uint32 material = arguments[2];
    uint32 x = r_u32(position), y = r_u32(position + 4), z = r_u32(position + 8);
    w_u16(object, x);
    w_u16(object + 2, y);
    w_u16(object + 4, z);
    sub_80014AD4((uint16 *)psx_addr(object + 8, 6), (const uint32 *)psx_addr(velocity, 12), 8738, 18);
    sub_80014A3C((uint16 *)psx_addr(object + 8, 6), (const uint16 *)psx_addr(object + 8, 6), 1365, 12);
    w_u8(object + 21, material);
    sint32 length = sub_80013D64((const uint32 *)psx_addr(velocity, 12));
    w_u16(object + 16, length / 16);
    w_u16(object + 18, length / 32);
    w_u8(object + 14, 1);
    sint32 random = (sint32)match_random();
    if ((uint32)(uint8)material >= terrain.material_count)
        draft_unimplemented("Invalid surface material");
    const SURFACE_EFFECT *spray = &terrain.materials[(uint8)material].spray;
    sint32 count = spray->frame_count;
    sint32 frame = !count ? random : count == -1 ? 0 : random % count;
    w_u8(object + 6, frame);
    uint32 timer = spray->frame_count >= 2 ? spray->delay : 0xFFFFFFFF;
    w_u8(object + 7, timer);
    random = (sint32)match_random();
    w_u8(object + 20, random % 2);
    sub_80039154(object);
    w_u8(object + 27, 44);
    if (!spray->mode)
        w_u8(object + 27, 46);
    uint32 intensity = world_sample_light(r_u32(position), r_u32(position + 8)) * 17;
    w_u8(object + 24, intensity);
    w_u8(object + 25, intensity);
    w_u8(object + 26, intensity);
    x = r_u32(position);
    y = r_u32(position + 4);
    z = r_u32(position + 8);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    return object - 20;
}

uint32 sub_80039490(uint32 object)
{
    FUNCTION_MARKER(0x80039490, "SCUS_942.49");
    sint32 x = r_s16(object), y = r_s16(object + 2), z = r_s16(object + 4);
    sint32 dx = r_s16(object + 8), dy = r_s16(object + 10), dz = r_s16(object + 12);
    w_u16(object, x + dx);
    uint32 growing = r_u8(object + 14);
    w_u16(object + 2, y + dy);
    w_u16(object + 4, z + dz);
    if (growing)
    {
        w_u16(object + 18, r_u16(object + 18) + 129);
        uint32 width = r_u16(object + 16) + 257;
        sint32 height = r_s16(object + 18);
        w_u16(object + 16, width);
        if (height >= 1280)
            w_u8(object + 14, 0);
    }
    else
    {
        const SURFACE_EFFECT *spray = &terrain.materials[r_u8(object + 21)].spray;
        if (!spray->mode)
        {
            uint32 red = r_u8(object + 24);
            if (red <= 14)
                return object_request_removal(object);
            w_u8(object + 24, red - 14);
            uint32 green = r_u8(object + 25), blue = r_u8(object + 26);
            w_u8(object + 25, green - 14);
            w_u8(object + 26, blue - 14);
        }
        else
        {
            sint32 height = r_s16(object + 18) >> 2;
            sint32 width = r_s16(object + 16) >> 2;
            w_u16(object + 18, height);
            w_u16(object + 16, width);
            if (!height || !width)
                return object_request_removal(object);
        }
    }
    sint32 timer = r_s8(object + 7);
    uint32 result = (uint32)r_u8(object + 7) - 1;
    if (timer == -1)
        return result;
    w_u8(object + 7, result);
    result <<= 24;
    if ((sint32)result >= 0)
        return result;
    const SURFACE_EFFECT *spray = &terrain.materials[r_u8(object + 21)].spray;
    uint32 frame = r_u8(object + 6) + 1;
    uint32 reset = spray->delay;
    w_u8(object + 6, frame);
    w_u8(object + 7, reset);
    if ((sint8)(uint8)frame >= spray->frame_count)
        w_u8(object + 6, 0);
    return sub_80039154(object);
}

void sub_80039634(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80039634, "SCUS_942.49");
    if (end - *cursor <= 10)
        return;
    sub_8005B8D4();
    SVECTOR corners[4] = {0};
    MATRIX matrix = {0};
    uint32 flags;
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
    uint32 flags_address = DRAFT_LOCAL_ADDRESS(&flags, sizeof(flags));
    sint32 left = -r_s16(object + 16) / 32;
    corners[2].vx = left;
    corners[0].vx = left;
    sint32 right = r_s16(object + 16) / 32;
    corners[3].vx = right;
    corners[1].vx = right;
    sint32 top = -r_s16(object + 18) / 16;
    corners[1].vy = top;
    corners[0].vy = top;
    sub_80014128(&matrix);
    sub_8005C3C4(object, matrix_address + 20, flags_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 *packet = *cursor;
    for (uint32 word = 0; word < 6; ++word)
    {
        uint32 packed;
        memcpy(&packed, (const uint8 *)corners + word * 4, sizeof(packed));
        xport_gte_write_data(word, packed);
    }
    xport_gte_execute(0x4A280030);
    packet[3] = r_u32(object + 28);
    packet[5] = r_u32(object + 32);
    packet[2] = xport_gte_read_data(12);
    packet[4] = xport_gte_read_data(13);
    packet[6] = xport_gte_read_data(14);
    sint32 depth = xport_gte_read_data(19);
    uint32 packed;
    memcpy(&packed, &corners[3], sizeof(packed));
    xport_gte_write_data(0, packed);
    memcpy(&packed, (const uint8 *)&corners[3] + 4, sizeof(packed));
    xport_gte_write_data(1, packed);
    xport_gte_execute(0x4A180001);
    packet[7] = (packet[7] & 0xFFFF0000u) | r_u16(object + 36);
    packet[9] = (packet[9] & 0xFFFF0000u) | r_u16(object + 38);
    if (depth > 0)
    {
        packet[8] = xport_gte_read_data(14);
        sint32 bucket = (depth >> 2) - 24;
        if (bucket < 0)
            bucket = 0;
        if (bucket < (sint32)frame_render.ordering_count)
        {
            uint32 *entry = ordering_table + bucket;
            packet[1] = r_u32(object + 24);
            setlen(packet, 9);
            AddPrim(entry, packet);
            packet += 10;
        }
    }
    sub_8005B978();
    *cursor = packet;
}

uint32 sub_8003E698(void)
{
    FUNCTION_MARKER(0x8003E698, "SCUS_942.49");
    PadStartCom();
    return 1;
}

void sub_8003E6B8(void)
{
    FUNCTION_MARKER(0x8003E6B8, "SCUS_942.49");
    PadStopCom();
}

void sub_80040870(void)
{
    FUNCTION_MARKER(0x80040870, "SCUS_942.49");
    sound_stop_all();
    sub_800614D4();
}

uint32 sub_80041484(void)
{
    FUNCTION_MARKER(0x80041484, "SCUS_942.49");
    uint8 status[24];
    uint32 status_address = DRAFT_LOCAL_ADDRESS(status, sizeof(status));
    sub_800619E8(status_address);
    SpuVoiceAttr attr = {0};
    attr.mask = 3;
    attr.volume.left = 0;
    attr.volume.right = 0;
    sound_stop_voice(0);
    for (uint32 voice = 0; voice < 24; ++voice)
    {
        if (status[voice] != 3)
        {
            attr.voice = (uint32)1 << voice;
            SpuSetVoiceAttr(&attr);
        }
    }
    return 0;
}

uint32 sub_80041518(void)
{
    FUNCTION_MARKER(0x80041518, "SCUS_942.49");
    uint8 status[24];
    uint32 status_address = DRAFT_LOCAL_ADDRESS(status, sizeof(status));
    sub_800619E8(status_address);
    SpuVoiceAttr attr = {0};
    attr.mask = 3;
    attr.volume.left = 1;
    attr.volume.right = 1;
    for (uint32 voice = 0; voice < 24; ++voice)
    {
        if (status[voice] != 3)
        {
            attr.voice = (uint32)1 << voice;
            SpuSetVoiceAttr(&attr);
        }
    }
    return 0;
}

void hud_draw_compact(uint32 *ordering_table, uint32 player_index)
{
    FUNCTION_MARKER(0x80042614, "SCUS_942.49");
    GAME_OBJECT *player = frame_render.cameras[player_index].vehicle;
    if (!player)
        return;
    PLAYER_HUD *hud = &frame_render.draw->players[player_index];
    char text[32];
    const HUD_FONT *font = &compact_font;
    game_format(text, sizeof(text), "%d", r_u32(player + 0xFD0));
    uint32 red, green, blue;
    if (player->vehicle.input.reverse)
    {
        red = 160;
        green = 80;
        blue = 0;
    }
    else
    {
        red = 28;
        green = 112;
        blue = 128;
    }
    hud_draw_text(text, font, 28, (uint32)frame_render.view_height - 24, ordering_table, 26, red, green, blue, 1u, 1u);
    if (!match_settings.game_type)
    {
        game_format(text, sizeof(text), "%d", match_settings.players[player_index].lives);
        hud_draw_text(text, font, 28, (uint32)frame_render.view_height - 48, ordering_table, 26, 128u, 128u, 0u, 1u, 1u);
    }
    uint32 product = r_u32(player + 0xFFC) * 99;
    sint32 divisor = r_s32(player + 0x1000);
    sint32 percentage = divisor ? (sint32)((sint64)(sint32)product / divisor) : ((sint32)product < 0 ? 1 : -1);
    game_format(text, sizeof(text), "%d", (uint32)percentage);
    hud_draw_text(text, font, 28, (uint32)frame_render.view_height - 40, ordering_table, 26, 64u, 128u, 0u, 1u, 1u);
    product = player->vehicle.turbo_energy * 99;
    divisor = (sint32)player->vehicle.turbo_capacity;
    percentage = divisor ? (sint32)((sint64)(sint32)product / divisor) : ((sint32)product < 0 ? 1 : -1);
    game_format(text, sizeof(text), "%d", (uint32)percentage);
    hud_draw_text(text, font, 28, (uint32)frame_render.view_height - 32, ordering_table, 24, 1u, 1u);
    sint32 ammunition = r_s16(player + player->vehicle.input.weapon * 16 + 0x1018);
    if (!ammunition)
        strcpy(text, "EMPTY");
    else
    {
        if (ammunition > 0)
        {
            game_format(text, sizeof(text), "%d", (uint32)ammunition);
            hud_draw_text(text, font, (uint32)frame_render.view_width - 16, (uint32)frame_render.view_height - 32, ordering_table, 24, 1u, 1u);
        }
        if (sub_80033CFC(player))
        {
            if (match_get_iteration() & 16)
            {
                strcpy(text, "DETONATE");
            }
            else
            {
                strcpy(text, " ");
            }
        }
        else
            game_format(text, sizeof(text), "%s", weapon_names[player->vehicle.input.weapon]);
    }
    hud_draw_text(text, font, (uint32)frame_render.view_width - 16, (uint32)frame_render.view_height - 24, ordering_table, 24, 1u, 1u);
    product = player->vehicle.command_energy * 99;
    divisor = (sint32)player->vehicle.command_capacity;
    percentage = divisor ? (sint32)((sint64)(sint32)product / divisor) : ((sint32)product < 0 ? 1 : -1);
    game_format(text, sizeof(text), "%d", (uint32)percentage);
    hud_draw_text(text, font, (uint32)frame_render.view_width - 16, (uint32)frame_render.view_height - 40, ordering_table, 26, 80u, 80u, 128u, 1u, 1u);
    GAME_OBJECT *target = player->vehicle.target;
    if (!vehicle_is_registered(target))
        target = 0;
    const char *target_name = "NO TARGET";
    if (target)
    {
        product = r_u32(target + 0xFFC) * 99;
        divisor = r_s32(target + 0x1000);
        percentage = divisor ? (sint32)((sint64)(sint32)product / divisor) : ((sint32)product < 0 ? 1 : -1);
        target_name = vehicle_names[target->vehicle.type];
        game_format(text, sizeof(text), "%d", (uint32)percentage);
        hud_draw_text(text, font, 28, 32, ordering_table, 26, 64u, 128u, 0u, 1u, 1u);
    }
    hud_draw_text(target_name, font, 16, 24, ordering_table, 16, 1u, 1u);
    uint32 count = sub_800468F4(player_index);
    game_format(text, sizeof(text), "%d", count);
    hud_draw_text(text, font, 28, 40, ordering_table, 24, 1u, 1u);
    hud_draw_radar(player, target, hud, ordering_table);
    AddPrim(ordering_table, &hud->center);
}


uint32 hud_draw_score_lines(const HUD_FONT *font, const char *const *lines, sint32 count, uint32 x, uint32 y, uint32 flags)
{
    FUNCTION_MARKER(0x80045A20, "SCUS_942.49");
    uint32 red = terrain.environment.text.red;
    uint32 green = terrain.environment.text.green;
    uint32 blue = terrain.environment.text.blue;
    if (flags & 2)
    {
        uint32 scale = frame_render.scoreboard_scale;
        red = (sint32)(scale * red) >> 12;
        green = (sint32)(scale * green) >> 12;
        blue = (sint32)(scale * blue) >> 12;
    }
    for (sint32 index = 0; index < count; ++index)
    {
        const char *text = lines[index];
        if (text)
            hud_draw_text(text, font, x, y, frame_render.draw->ordering, flags | 0x12, red, green, blue, 2u, 2u);
        uint32 height = font->line_height;
        y += height + (height >> 1);
    }
    return y;
}


uint32 sub_8004689C(uint32 owner)
{
    FUNCTION_MARKER(0x8004689C, "SCUS_942.49");
    sint32 count = (sint32)match_settings.registry.count;
    uint32 different = 0;
    for (sint32 index = 0; index < count; ++index)
    {
        GAME_OBJECT *player = match_settings.registry.vehicles[index];
        if (player->vehicle.player != owner)
            ++different;
    }
    return different;
}

uint32 serial_transfer_tournament_settings(void)
{
    FUNCTION_MARKER(0x80047128, "SCUS_942.49");
    uint32 outgoing = serial_get_role() == 2 ? 44 : 0;
    uint32 incoming = serial_get_role() != 2 ? 44 : 0;
    TOURNAMENT_SETTINGS *data = &menu_settings.tournament;
    return serial_transfer(data, outgoing, data, incoming);
}

uint32 serial_transfer_battle_settings(void)
{
    FUNCTION_MARKER(0x80047190, "SCUS_942.49");
    uint32 outgoing = serial_get_role() == 2 ? 44 : 0;
    uint32 incoming = serial_get_role() != 2 ? 44 : 0;
    BATTLE_SETTINGS *data = &menu_settings.battle;
    if (serial_transfer(data, outgoing, data, incoming) != 1)
        return 0;
    outgoing = serial_get_role() == 2 ? 4 : 0;
    incoming = serial_get_role() != 2 ? 4 : 0;
    if (serial_transfer(&menu_settings.stage, outgoing, &menu_settings.stage, incoming) != 1)
        return 0;
    outgoing = serial_get_role() == 2 ? 4 : 0;
    incoming = serial_get_role() != 2 ? 4 : 0;
    if (serial_transfer(&menu_settings.opponents, outgoing, &menu_settings.opponents, incoming) != 1)
        return 0;
    if (menu_settings.battle.opponent_selection != 2)
        return 1;
    outgoing = 0;
    if (serial_get_role() == 2)
        outgoing = menu_settings.opponents << 2;
    incoming = 0;
    if (serial_get_role() != 2)
        incoming = menu_settings.opponents << 2;
    uint32 players = menu_settings.local_players + menu_settings.remote_players;
    if (players > 8 || menu_settings.opponents > 8 - players)
        draft_unimplemented("Invalid Link opponent count");
    uint32 *vehicles = menu_settings.vehicle_types + players;
    return serial_transfer(vehicles, outgoing, vehicles, incoming) == 1;
}

uint32 serial_transfer_game_type_settings(void)
{
    FUNCTION_MARKER(0x80047314, "SCUS_942.49");
    uint32 kind = menu_settings.game_type;
    if (!kind)
        return serial_transfer_tournament_settings();
    if (kind == 1)
        return serial_transfer_battle_settings();
    return 1;
}

uint32 password_matches(const uint16 *first, const uint16 *second)
{
    FUNCTION_MARKER(0x80047F90, "SCUS_942.49");
    while (*first && *first == *second)
    {
        ++first;
        ++second;
    }
    return !*first && !*second;
}

void cheat_disable(uint32 index)
{
    FUNCTION_MARKER(0x80048094, "SCUS_942.49");
    cheat_flags[index] = 0;
}

void cheat_enable(uint32 index)
{
    FUNCTION_MARKER(0x800480AC, "SCUS_942.49");
    cheat_flags[index] = 1;
}

uint32 cheat_activate(const uint16 *text)
{
    FUNCTION_MARKER(0x800480C8, "SCUS_942.49");
    for (uint32 index = 0; index < CHEAT_COUNT; ++index)
    {
        if (cheat_matches(text, cheat_codes[index]))
        {
            cheat_flags[index] = 1;
            return index;
        }
    }
    return 0xFFFFFFFF;
}

uint32 sub_8004835C(uint32 image)
{
    FUNCTION_MARKER(0x8004835C, "SCUS_942.49");
    uint16 rectangle[4];
    uint32 rectangle_address = DRAFT_LOCAL_ADDRESS(rectangle, sizeof(rectangle));
    for (uint32 component = 0; component < 4; ++component)
        rectangle[component] = r_u16(image + component * 2);
    uint32 pixel = image + 8;
    uint32 index = 0;
    sint32 count = (sint32)((uint32)r_u16(image + 4) * r_u16(image + 6));
    if (count > 0)
    {
        do
        {
            w_u16(pixel, r_u16(pixel) | 0x8000);
            count = (sint32)((uint32)r_u16(image + 4) * r_u16(image + 6));
            ++index;
            pixel += 2;
        } while ((sint32)index < count);
    }
    sub_800579FC(rectangle_address, image + 8);
    return sub_80057750(0);
}

uint32 tim_upload_and_copy(TIM_VIEW state)
{
    FUNCTION_MARKER(0x80048A40, "SCUS_942.49");
    tim_upload(state);
    PSX_RECT rectangle = {320, 0, 320, 240};
    if (MoveImage(&rectangle, 0, 240) >= 0)
        sdk_gpu_submission_complete();
    DrawSync(0);
    return 0;
}

uint32 sub_800491F8(uint32 output, const HUD_FONT *font, const char *text, uint32 right)
{
    FUNCTION_MARKER(0x800491F8, "SCUS_942.49");
    uint32 width = hud_text_width(font, text);
    w_u32(output, right - width);
    return width;
}

uint32 sub_8004B6E0(uint32 effect, uint32 parameters)
{
    FUNCTION_MARKER(0x8004B6E0, "SCUS_942.49");
    sub_8004B500(effect, 0);
    uint32 amount = r_u16(parameters + 50);
    uint32 owner = r_u32(parameters);
    vehicle_apply_damage(effect, owner, amount, 0, 0);
    return 1;
}

void prop_on_destroyed(GAME_OBJECT *trigger, GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8004B85C, "SCUS_942.49");
    if ((sint16)trigger->prop.health > 0)
        return;
    if (!vehicle_is_registered(vehicle) || vehicle->vehicle.role != 1)
        return;
    uint32 amount = r_u32(vehicle + 0x1000);
    w_u16(vehicle + 0x1108, 8);
    vehicle_apply_damage(vehicle, 0, 0 - amount, 0, 0);
    object_create(22, &(const SOUND_SPAWN){.sample = 32, .flags = 0});
}

uint32 projectile_hit_prop(GAME_OBJECT *projectile, GAME_OBJECT *trigger)
{
    FUNCTION_MARKER(0x8004B8D8, "SCUS_942.49");
    if ((sint16)trigger->prop.health == 255)
        return 0;
    sint32 first_y = projectile->position[1];
    sint32 first_z = projectile->position[2];
    sint32 first_x = projectile->position[0];
    sint32 second_x = trigger->position[0];
    sint32 second_y = trigger->position[1];
    sint32 second_z = trigger->position[2];
    sint32 radius = (sint32)trigger->radius;
    sint32 delta[3] = {first_x - second_x, first_y - second_y, first_z - second_z};
    if ((sint32)sub_80013D64((const uint32 *)delta) >= radius)
        return 0;
    sint32 current = (sint16)trigger->prop.health;
    uint32 amount = r_u16(projectile + 104);
    uint32 reduction = current < (sint32)amount ? (uint32)current : amount;
    uint32 previous = trigger->prop.health;
    trigger->prop.health = (uint16)(previous - reduction);
    object_request_removal(projectile);
    prop_on_destroyed(trigger, r_u32(projectile + 160));
    return 1;
}

uint32 effect_hit_prop(GAME_OBJECT *effect, GAME_OBJECT *trigger)
{
    FUNCTION_MARKER(0x8004B9CC, "SCUS_942.49");
    if ((sint16)trigger->prop.health == 255)
        return 0;
    sint32 first_y = effect->position[1];
    sint32 first_z = effect->position[2];
    sint32 first_x = effect->position[0];
    sint32 second_x = trigger->position[0];
    sint32 second_y = trigger->position[1];
    sint32 second_z = trigger->position[2];
    sint32 radius = (sint32)trigger->radius;
    sint32 delta[3] = {first_x - second_x, first_y - second_y, first_z - second_z};
    if ((sint32)sub_80013D64((const uint32 *)delta) >= radius)
        return 0;
    sint32 current = (sint16)trigger->prop.health;
    uint32 reduction = current < 10 ? (uint32)current : 10;
    uint32 previous = trigger->prop.health;
    trigger->prop.health = (uint16)(previous - reduction);
    prop_on_destroyed(trigger, r_u32(effect + 24));
    object_request_removal(effect);
    return 1;
}

uint32 sub_8004D1A8(uint32 source, uint32 destination, uint32 x_offset, uint32 y_offset)
{
    FUNCTION_MARKER(0x8004D1A8, "SCUS_942.49");
    POLY_F3 *packet = (POLY_F3 *)psx_addr(destination, sizeof(POLY_F3));
    setPolyF3(packet);
    w_u8(destination + 4, 0);
    w_u8(destination + 5, 0);
    w_u8(destination + 6, 0);
    uint32 last_y = 0;
    for (uint32 corner = 0; corner < 3; ++corner)
    {
        w_u16(destination + 8 + corner * 4, (uint32)r_u16(source + 8 + corner * 8) + x_offset);
        last_y = (uint32)r_u16(source + 10 + corner * 8) + y_offset;
        w_u16(destination + 10 + corner * 4, last_y);
    }
    return last_y;
}

uint32 menu_make_shadow(const POLY_G4 *source, POLY_F4 *destination, uint32 x_offset, uint32 y_offset)
{
    FUNCTION_MARKER(0x8004D260, "SCUS_942.49");
    setPolyF4(destination);
    setSemiTrans(destination, 1);
    setRGB0(destination, 0, 0, 0);
    uint32 last_y = 0;
    for (uint32 corner = 0; corner < 4; ++corner)
    {
        const XY *xy = &source->p[corner].xy;
        destination->p[corner].x = (sint16)((uint16)xy->x + x_offset);
        last_y = (uint16)xy->y + y_offset;
        destination->p[corner].y = (sint16)last_y;
    }
    return last_y;
}

uint32 sub_8004EC18(uint32 controller, uint32 selection, uint32 item_count, sint32 layout)
{
    FUNCTION_MARKER(0x8004EC18, "SCUS_942.49");
    uint32 stride = (uint32)layout;
    uint32 up = 0x1000, down = 0x4000, left = 0x8000, right = 0x2000;
    if (layout < 0)
    {
        up = 0x8000;
        down = 0x2000;
        left = 0x1000;
        right = 0x4000;
        stride = 0 - stride;
        uint32 numerator = item_count - 1 + stride;
        stride = (uint32)(sint32)((sint64)(sint32)numerator / (sint32)stride);
    }
    PAD_INPUT *input = &pad_inputs[controller];
    if (input->pressed & left)
    {
        sint32 remainder = stride ? (sint32)((sint64)(sint32)selection % (sint32)stride) : (sint32)selection;
        if (remainder)
            --selection;
        else
        {
            uint32 last = item_count - 1;
            sint32 difference = (sint32)(selection + stride - last);
            selection = last + (difference < 0 ? (uint32)difference : 0);
        }
        object_create(22, &(const SOUND_SPAWN){.sample = 18, .flags = 0});
    }
    if (input->pressed & right)
    {
        uint32 next = selection + 1;
        sint32 remainder = stride ? (sint32)((sint64)(sint32)next % (sint32)stride) : (sint32)next;
        if (remainder && selection != item_count - 1)
            selection = next;
        else
        {
            remainder = stride ? (sint32)((sint64)(sint32)selection % (sint32)stride) : (sint32)selection;
            selection -= (uint32)remainder;
        }
        object_create(22, &(const SOUND_SPAWN){.sample = 18, .flags = 0});
    }
    if (input->pressed & up)
    {
        sint32 quotient = stride ? (sint32)((sint64)(sint32)selection / (sint32)stride) : ((sint32)selection < 0 ? 1 : -1);
        if (!quotient)
        {
            selection += stride;
            while ((sint32)(item_count - 1) >= (sint32)selection)
                selection += stride;
        }
        selection -= stride;
        object_create(22, &(const SOUND_SPAWN){.sample = 18, .flags = 0});
    }
    if (input->pressed & down)
    {
        selection += stride;
        if ((sint32)(item_count - 1) < (sint32)selection)
        {
            sint32 remainder = stride ? (sint32)((sint64)(sint32)selection % (sint32)stride) : (sint32)selection;
            selection = (uint32)remainder;
        }
        object_create(22, &(const SOUND_SPAWN){.sample = 18, .flags = 0});
    }
    return selection;
}

uint32 menu_show_image(uint32 index, const MENU_HELP *text)
{
    FUNCTION_MARKER(0x8004EE6C, "SCUS_942.49");
    if (index >= ASSET_COUNT)
        return 0;
    uint32 bytes = asset_files[index].bytes;
    uint32 capacity = (bytes + 2048) & ~2047u;
    TIM_VIEW image = {heap_allocate(capacity, capacity), bytes};
    if (!image.data)
        return 0;
    assets_load_file(index, image.data, capacity, NULL);
    DrawSync(0);
    tim_position(image, 0, 0, 0, 0);
    tim_upload(image);
    tim_position(image, 320, 0, 0, 0);
    tim_upload(image);
    heap_release(image.data);
    if (text)
    {
        DRAWENV environment = {0};
        for (uint32 page = 0; page < 2; ++page)
        {
            SetDefDrawEnv(&environment, page * 320, 0, 320, 240);
            if (PutDrawEnv(&environment))
                sdk_gpu_submission_complete();
            frame_advance();
            for (uint32 item = 0; item < 3; ++item)
            {
                AddPrim(frame_render.draw->ordering, &frame_render.draw->layers[item]);
            }
            menu_draw_help(text);
            DrawOTag(&frame_render.draw->ordering[2047]);
            sdk_gpu_submission_complete();
            sub_80057750(0);
        }
    }
    return 1;
}

void menu_show_credits(void)
{
    FUNCTION_MARKER(0x8004F028, "SCUS_942.49");
    sound_stop_all();
    sub_8005FA24(2);
    sound_play_sample(17, 0, 0x3FFF, 0x3FFF);
    uint32 page = 0;
    for (;;)
    {
        if (!menu_show_image(ASSET_CREDITS + page, &menu_help[HELP_NEXT_BACK]))
        {
            PAD_INPUT *input = &pad_inputs[menu_controller];
            input->released = (uint16)(input->released | 0x40);
            return;
        }
        for (;;)
        {
            /* advance host input while waiting on the static credits page */
            VSync(0);
            pad_poll(8);
            uint32 buttons = pad_inputs[menu_controller].pressed;
            if (buttons & 0x10)
            {
                --page;
                break;
            }
            if (buttons & 0x40)
                break;
        }
        uint32 slot = menu_controller;
        if (pad_inputs[slot].pressed & 0x40)
            ++page;
        if (page < 15)
            continue;
        if (pad_inputs[slot].pressed & 0x40)
        {
            do
            {
                VSync(0);
                pad_poll(8);
            } while (!(pad_inputs[menu_controller].released & 0x40));
        }
        sound_stop_all();
        uint32 duration = match_settings.flow.display_mode == 2 ? 8 : match_settings.stage;
        music_play(1, MUSIC_STAGE, (const uint32[]){duration});
        w_u32(0x80089BFC, 0);
        return;
    }
}

void menu_show_portrait(void)
{
    FUNCTION_MARKER(0x8004F1EC, "SCUS_942.49");
    sound_stop_all();
    sub_8005FA24(2);
    sound_play_sample(17, 0, 0x3FFF, 0x3FFF);
    MENU_PAGE *menu = menu_state.page;
    uint32 category = menu_vehicle_category(menu->parent);
    uint32 index;
    if (category == 1)
        index = menu_controller;
    else
    {
        uint32 first_count = menu_settings.local_players;
        uint32 second_count = menu_settings.remote_players;
        index = first_count + second_count + menu_state.opponent;
    }
    uint32 selected_type = menu_settings.vehicle_types[index];
    uint32 image_type = selected_type;
    if (selected_type == 4 && cheat_enabled(23))
        image_type = 14;
    if (!menu_show_image(ASSET_PORTRAITS + image_type, &menu_help[HELP_BACK]))
    {
        PAD_INPUT *input = &pad_inputs[menu_controller];
        input->pressed = (uint16)(input->pressed | 0x10);
        return;
    }
    uint32 duration = match_settings.flow.display_mode == 2 ? 8 : match_settings.stage;
    uint32 phase = music_track_count();
    music_play(2, MUSIC_WITH_INTRO, (const uint32[]){phase + selected_type - 24, duration});
    do
    {
        /* service host events and interrupt-owned pad state while this screen waits */
        VSync(0);
        pad_poll(8);
    } while (!(pad_inputs[menu_controller].pressed & 0x10));
    sound_stop_all();
    duration = match_settings.flow.display_mode == 2 ? 8 : match_settings.stage;
    music_play(1, MUSIC_STAGE, (const uint32[]){duration});
    w_u32(0x80089BFC, 0);
}

void menu_set_back_enabled(uint32 action)
{
    FUNCTION_MARKER(0x8004C620, "SCUS_942.49");
    menu_state.back_enabled = action;
}

void controls_edit_binding(void)
{
    FUNCTION_MARKER(0x8004F4E4, "SCUS_942.49");
    if (capturing_binding)
    {
        MENU_PAGE *menu = menu_state.page;
        uint32 controller = menu_controller;
        menu->items[0].help = &menu_help[HELP_CAPTURE];
        PAD_INPUT *input = &pad_inputs[controller];
        uint32 released = input->released;
        if (released && !(released & 0x900))
        {
            uint32 preset = input->profile;
            uint32 selection = selected_binding;
            capturing_binding = 0;
            XASSERT(preset < 3 && selection < 12);
            uint16 *binding = &menu_settings.players[controller].controls.profiles[preset].buttons[selection];
            *binding |= (uint16)released;
            menu_set_back_enabled(1);
        }
        return;
    }
    uint32 controller = menu_controller;
    uint32 selection = selected_binding;
    MENU_PAGE *menu = menu_state.page;
    menu->items[0].help = &menu_help[HELP_BIND];
    selection = sub_8004EC18(controller, selection, 12, -2);
    controller = menu_controller;
    PAD_INPUT *input = &pad_inputs[controller];
    uint32 released = input->released;
    selected_binding = selection;
    if (released & 0x800)
    {
        uint32 preset = input->profile;
        XASSERT(preset < 3 && selection < 12);
        menu_settings.players[controller].controls.profiles[preset].buttons[selection] = 0;
    }
    controller = menu_controller;
    input = &pad_inputs[controller];
    if (input->released & 0x40)
    {
        capturing_binding = 1;
        menu_set_back_enabled(0);
    }
    controller = menu_controller;
    input = &pad_inputs[controller];
    if (input->released & 8)
    {
        controls_set_defaults(&menu_settings.players[controller].controls, input->profile);
        controller = menu_controller;
    }
    input = &pad_inputs[controller];
    if ((input->buttons & 3) == 3)
        controls_set_alternate(&menu_settings.players[controller].controls, input->profile);
}
