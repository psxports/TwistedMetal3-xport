#include "game.h"
#include "psx_spu.h"

MATRIX *transform_auger_drill(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2]);
MATRIX *transform_axel_steering(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2]);
MATRIX *transform_darkside_wheel(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2]);
MATRIX *transform_firestarter_steering(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2]);
MATRIX *transform_grimm_steering(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2]);
MATRIX *transform_minion_wheel(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2]);
MATRIX *transform_outlaw_lights(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2]);
MATRIX *transform_sweet_tooth_lights(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2]);
uint32 vehicle_draw_body(const uint8 *groups, uint32 *ordering, uint32 **cursor, uint32 *limit, GAME_OBJECT *object, const VEHICLE_MODEL *model, MATRIX *base);
uint32 vehicle_draw_frozen(const uint8 *groups, uint32 *ordering, uint32 **cursor, uint32 *limit, GAME_OBJECT *object, const VEHICLE_MODEL *model, MATRIX *base);
uint32 vehicle_draw_ice(const uint8 *groups, uint32 *ordering, uint32 **cursor, uint32 *limit, GAME_OBJECT *object, const VEHICLE_MODEL *model, MATRIX *base);
uint32 vehicle_draw_shadow(GAME_OBJECT *object, uint32 *ordering, uint32 **cursor, uint32 *end, MATRIX *view);
void vehicle_set_damage_model(GAME_OBJECT *vehicle, uint32 damaged);

uint32 vehicle_draw_body(const uint8 *groups, uint32 *ordering, uint32 **cursor, uint32 *limit, GAME_OBJECT *object, const VEHICLE_MODEL *model, MATRIX *base)
{
    FUNCTION_MARKER(0x80023F94, "SCUS_942.49");
    uint32 *packet = *cursor;
    if ((uint32)(limit - packet) <= model->geometry->face_count * 10 + 2)
        return 0;
    VEHICLE_STATE *vehicle = &object->vehicle;
    MATRIX wheels[4] = {0}, extra[2] = {0};
    MATRIX *loaded = NULL;
    uint32 result = vehicle->brightness;
    uint32 semitransparent = vehicle->invisibility;
    uint32 color = result << 16 | result << 8 | result;
    if (semitransparent)
        color |= 0x02000000;
    if (groups[0])
        result = 0;
    for (uint32 n = 1; n <= groups[0]; ++n)
    {
        const VEHICLE_GROUP *group = &model->groups[groups[n]];
        const VEHICLE_MESH_RANGE *range = &group->ranges[vehicle->damaged];
        sint32 selector = group->kind;
        MATRIX *matrix = base;
        if (selector >= 0 && selector < 4)
        {
            static const uint8 wheel_index[4] = {0, 1, 3, 2};
            const VEHICLE_WHEEL *wheel = &vehicle->wheels[wheel_index[selector]];
            matrix = &wheels[selector];
            matrix->t[0] = group->center[0];
            matrix->t[1] = group->center[1] + wheel->compression;
            matrix->t[2] = group->center[2];
            sint32 angle = (sint16)wheel->phase;
            if (selector == 2)
                matrix_pitch(angle, matrix);
            else
            {
                sint32 yaw = selector == 3 ? 2048 : wheel->steering;
                if (selector == 1 || selector == 3)
                    angle = -angle;
                if (selector == 1)
                    yaw += 2048;
                matrix_pitch_yaw(angle, yaw, matrix);
            }
            CompMatrix(base, matrix, matrix);
        }
        else if (selector >= 4 && vehicle->transform)
        {
            matrix = vehicle->transform(object, group, base, extra);
            if (!matrix)
                continue;
        }
        if (loaded != matrix)
        {
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            loaded = matrix;
        }
        uint32 screen[63];
        const uint8 *vertices = (const uint8 *)model->vertices;
        for (sint32 vertex = 0; vertex < range->vertex_count; vertex += 3)
        {
            uint32 triple[6];
            memcpy(triple, vertices + (range->first_vertex + vertex) * sizeof(SVECTOR), sizeof(triple));
            for (uint32 i = 0; i < 6; ++i)
            {
                xport_gte_write_data(i, triple[i]);
            }
            xport_gte_execute(0x4A280030);
            for (uint32 i = 0; i < 3; ++i)
            {
                screen[vertex + i] = xport_gte_read_data(12 + i);
            }
        }
        for (sint32 face_index = 0; face_index < range->face_count; ++face_index)
        {
            const VEHICLE_FACE *face = &model->faces[range->first_face + face_index];
            uint32 code = face->color >> 24;
            uint32 command = code & 0x7F;
            if (command == 0x24 || command == 0x2C)
            {
                if (!(code & 0x80))
                {
                    uint32 indices[3];
                    for (uint32 i = 0; i < 3; ++i)
                    {
                        indices[i] = face->vertices[i];
                    }
                    for (uint32 i = 0; i < 3; ++i)
                    {
                        xport_gte_write_data(12 + i, screen[indices[i]]);
                    }
                    xport_gte_execute(0x4B400006);
                    sint32 area = xport_gte_read_data(24);
                    if (area <= 0)
                    {
                        if (command == 0x24)
                            continue;
                        xport_gte_write_data(12, screen[face->vertices[3]]);
                        xport_gte_execute(0x4B400006);
                        area = xport_gte_read_data(24);
                        if (area > 0)
                            continue;
                    }
                }
                uint32 indices[4], xy[4];
                uint32 count = command == 0x24 ? 3 : 4;
                uint32 *current_packet = packet;
                for (uint32 i = 0; i < count; ++i)
                {
                    indices[i] = face->vertices[i];
                }
                for (uint32 i = 0; i < count; ++i)
                {
                    xy[i] = screen[indices[i]];
                }
                if (count == 4)
                    current_packet[8] = xy[3];
                current_packet[2] = xy[0];
                current_packet[4] = xy[1];
                current_packet[6] = xy[2];
                uint32 uv0 = face->u0 | face->v0 << 8 | (uint32)face->clut << 16;
                uint32 uv1 = face->u1 | face->v1 << 8 | (uint32)face->page << 16;
                sint16 uv2 = face->u2 | face->v2 << 8;
                sint16 uv3;
                if (count == 4)
                    uv3 = face->u3 | face->v3 << 8;
                current_packet[1] = count == 3 ? (color | 0x24000000) : color | command << 24;
                current_packet[3] = uv0;
                current_packet[5] = uv1;
                current_packet[7] = current_packet[7] & 0xFFFF0000 | (uint16)uv2;
                if (count == 4)
                    current_packet[9] = current_packet[9] & 0xFFFF0000 | (uint16)uv3;
                setlen(current_packet, count == 3 ? 7 : 9);
                AddPrim(ordering, current_packet);
                packet += count == 3 ? 8 : 10;
            }
        }
    }
    if (semitransparent)
    {
        setlen(packet, 1);
        result = match_settings.options.dither;
        packet[1] = result ? 0xE1000260 : 0xE1000060;
        packet += 2;
    }
    *cursor = packet;
    return result;
}

uint32 vehicle_draw_frozen(const uint8 *groups, uint32 *ordering, uint32 **cursor, uint32 *limit, GAME_OBJECT *object, const VEHICLE_MODEL *model, MATRIX *base)
{
    FUNCTION_MARKER(0x80024648, "SCUS_942.49");
    uint32 *packet = *cursor;
    if ((uint32)(limit - packet) <= model->geometry->face_count * 19 + 2)
        return 0;
    VEHICLE_STATE *vehicle = &object->vehicle;
    MATRIX wheels[4] = {0}, extra[2] = {0};
    MATRIX *loaded = NULL;
    uint32 result = vehicle->brightness;
    uint32 color = result << 16 | result << 8 | result;
    if (vehicle->invisibility)
        color |= 0x02000000;
    uint32 glow = (result < 127 ? result : 127) << 1;
    for (uint32 n = 1; n <= groups[0]; ++n)
    {
        const VEHICLE_GROUP *group = &model->groups[groups[n]];
        const VEHICLE_MESH_RANGE *range = &group->ranges[vehicle->damaged];
        sint32 selector = group->kind;
        MATRIX *matrix = base;
        if (selector >= 0 && selector < 4)
        {
            static const uint8 wheel_index[4] = {0, 1, 3, 2};
            const VEHICLE_WHEEL *wheel = &vehicle->wheels[wheel_index[selector]];
            matrix = &wheels[selector];
            matrix->t[0] = group->center[0];
            matrix->t[1] = group->center[1] + wheel->compression;
            matrix->t[2] = group->center[2];
            sint32 angle = (sint16)wheel->phase;
            if (selector == 2)
                matrix_pitch(angle, matrix);
            else
            {
                sint32 yaw = selector == 3 ? 2048 : wheel->steering;
                if (selector == 1 || selector == 3)
                    angle = -angle;
                if (selector == 1)
                    yaw += 2048;
                matrix_pitch_yaw(angle, yaw, matrix);
            }
            CompMatrix(base, matrix, matrix);
        }
        else if (selector >= 4 && vehicle->transform)
        {
            matrix = vehicle->transform(object, group, base, extra);
            if (!matrix)
                continue;
        }
        if (loaded != matrix)
        {
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            loaded = matrix;
        }
        uint32 screen[63];
        const uint8 *vertices = (const uint8 *)model->vertices;
        for (sint32 vertex = 0; vertex < range->vertex_count; vertex += 3)
        {
            uint32 triple[6];
            memcpy(triple, vertices + (range->first_vertex + vertex) * sizeof(SVECTOR), sizeof(triple));
            for (uint32 i = 0; i < 6; ++i)
            {
                xport_gte_write_data(i, triple[i]);
            }
            xport_gte_execute(0x4A280030);
            for (uint32 i = 0; i < 3; ++i)
            {
                screen[vertex + i] = xport_gte_read_data(12 + i);
            }
        }
        for (sint32 face_index = 0; face_index < range->face_count; ++face_index)
        {
            const VEHICLE_FACE *face = &model->faces[range->first_face + face_index];
            uint32 code = face->color >> 24;
            uint32 command = code & 0x7F;
            if (command == 0x24 || command == 0x2C)
            {
                if (!(code & 0x80))
                {
                    uint32 indices[3];
                    for (uint32 i = 0; i < 3; ++i)
                    {
                        indices[i] = face->vertices[i];
                    }
                    for (uint32 i = 0; i < 3; ++i)
                    {
                        xport_gte_write_data(12 + i, screen[indices[i]]);
                    }
                    xport_gte_execute(0x4B400006);
                    sint32 area = xport_gte_read_data(24);
                    if (area <= 0)
                    {
                        if (command == 0x24)
                            continue;
                        xport_gte_write_data(12, screen[face->vertices[3]]);
                        xport_gte_execute(0x4B400006);
                        area = xport_gte_read_data(24);
                        if (area > 0)
                            continue;
                    }
                }
                uint32 indices[4], xy[4];
                uint32 count = command == 0x24 ? 3 : 4;
                uint32 *current_packet = packet;
                for (uint32 i = 0; i < count; ++i)
                {
                    indices[i] = face->vertices[i];
                }
                for (uint32 i = 0; i < count; ++i)
                {
                    xy[i] = screen[indices[i]];
                }
                for (uint32 i = 0; i < count; ++i)
                {
                    current_packet[2 + 2 * i] = xy[i];
                }
                uint32 uv0 = face->u0 | face->v0 << 8 | (uint32)face->clut << 16;
                uint32 uv1 = face->u1 | face->v1 << 8 | (uint32)face->page << 16;
                sint16 uv2 = face->u2 | face->v2 << 8;
                sint16 uv3;
                if (count == 4)
                    uv3 = face->u3 | face->v3 << 8;
                current_packet[1] = count == 3 ? (color | 0x24000000) : color | command << 24;
                current_packet[3] = uv0;
                current_packet[5] = uv1;
                current_packet[7] = current_packet[7] & 0xFFFF0000 | (uint16)uv2;
                if (count == 4)
                    current_packet[9] = current_packet[9] & 0xFFFF0000 | (uint16)uv3;
                uint32 *overlay = current_packet + (count == 3 ? 8 : 10);
                for (uint32 i = 0; i < count; ++i)
                {
                    overlay[2 + 2 * i] = xy[i];
                }
                if (count == 3)
                {
                    setlen(overlay, 6);
                    setcode(overlay, 0x32);
                    setRGB0(overlay, glow, glow, glow);
                    setRGB1((POLY_G3 *)overlay, 0, glow, glow);
                    setRGB2((POLY_G3 *)overlay, 0, 0, glow);
                }
                else
                {
                    setlen(overlay, 8);
                    setcode(overlay, 0x3A);
                    setRGB0(overlay, 0, glow, glow);
                    setRGB1((POLY_G4 *)overlay, 0, 0, glow);
                    setRGB2((POLY_G4 *)overlay, 0, glow, glow);
                    setRGB3((POLY_G4 *)overlay, glow, glow, glow);
                }
                AddPrim(ordering, overlay);
                setlen(current_packet, count == 3 ? 7 : 9);
                AddPrim(ordering, current_packet);
                packet = overlay + (count == 3 ? 7 : 9);
            }
        }
    }
    setlen(packet, 1);
    result = match_settings.options.dither;
    packet[1] = result ? 0xE1000220 : 0xE1000020;
    *cursor = packet + 2;
    return result;
}

uint32 vehicle_draw_ice(const uint8 *groups, uint32 *ordering, uint32 **cursor, uint32 *limit, GAME_OBJECT *object, const VEHICLE_MODEL *model, MATRIX *base)
{
    FUNCTION_MARKER(0x80024DF0, "SCUS_942.49");
    uint32 *packet = *cursor;
    if ((uint32)(limit - packet) <= model->geometry->face_count * 9 + 2)
        return 0;
    VEHICLE_STATE *vehicle = &object->vehicle;
    MATRIX wheels[4] = {0}, extra[2] = {0};
    MATRIX *loaded = NULL;
    uint32 tint = (vehicle->brightness < 127 ? vehicle->brightness : 127) << 1;
    for (uint32 n = 1; n <= groups[0]; ++n)
    {
        const VEHICLE_GROUP *group = &model->groups[groups[n]];
        const VEHICLE_MESH_RANGE *range = &group->ranges[vehicle->damaged];
        sint32 selector = group->kind;
        MATRIX *matrix = base;
        if (selector >= 0 && selector < 4)
        {
            static const uint8 wheel_index[4] = {0, 1, 3, 2};
            const VEHICLE_WHEEL *wheel = &vehicle->wheels[wheel_index[selector]];
            matrix = &wheels[selector];
            matrix->t[0] = group->center[0];
            matrix->t[1] = group->center[1] + wheel->compression;
            matrix->t[2] = group->center[2];
            sint32 angle = (sint16)wheel->phase;
            if (selector == 2)
                matrix_pitch(angle, matrix);
            else
            {
                sint32 yaw = selector == 3 ? 2048 : wheel->steering;
                if (selector == 1 || selector == 3)
                    angle = -angle;
                if (selector == 1)
                    yaw += 2048;
                matrix_pitch_yaw(angle, yaw, matrix);
            }
            CompMatrix(base, matrix, matrix);
        }
        else if (selector >= 4 && vehicle->transform)
        {
            matrix = vehicle->transform(object, group, base, extra);
            if (!matrix)
                continue;
        }
        if (loaded != matrix)
        {
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            loaded = matrix;
        }
        uint32 screen[63];
        const uint8 *vertices = (const uint8 *)model->vertices;
        for (sint32 vertex = 0; vertex < range->vertex_count; vertex += 3)
        {
            uint32 triple[6];
            memcpy(triple, vertices + (range->first_vertex + vertex) * sizeof(SVECTOR), sizeof(triple));
            for (uint32 i = 0; i < 6; ++i)
            {
                xport_gte_write_data(i, triple[i]);
            }
            xport_gte_execute(0x4A280030);
            for (uint32 i = 0; i < 3; ++i)
            {
                screen[vertex + i] = xport_gte_read_data(12 + i);
            }
        }
        for (sint32 face_index = 0; face_index < range->face_count; ++face_index)
        {
            const VEHICLE_FACE *face = &model->faces[range->first_face + face_index];
            uint32 flags = face->color >> 24;
            uint32 kind = flags & 127;
            if (kind == 36 || kind == 44)
            {
                if (!(flags & 128))
                {
                    uint32 second = face->vertices[1];
                    uint32 third = face->vertices[2];
                    xport_gte_write_data(12, screen[face->vertices[0]]);
                    xport_gte_write_data(13, screen[second]);
                    xport_gte_write_data(14, screen[third]);
                    xport_gte_execute(0x4B400006);
                    sint32 area = xport_gte_read_data(24);
                    if (kind == 36 && area <= 0)
                    {
                        continue;
                    }
                    if (kind == 44 && area <= 0)
                    {
                        xport_gte_write_data(12, screen[face->vertices[3]]);
                        xport_gte_execute(0x4B400006);
                        if ((sint32)xport_gte_read_data(24) > 0)
                        {
                            continue;
                        }
                    }
                }
                uint32 xy0 = screen[face->vertices[0]];
                uint32 xy1 = screen[face->vertices[1]];
                uint32 xy2 = screen[face->vertices[2]];
                uint32 xy3 = kind == 44 ? screen[(uint32)(kind == 44 ? face->vertices[3] : 0)] : 0;
                if (kind == 36)
                {
                    setlen(packet, 6);
                    setcode(packet, 0x32);
                    setRGB0(packet, tint, tint, tint);
                    setRGB1((POLY_G3 *)packet, 0, tint, tint);
                    setRGB2((POLY_G3 *)packet, 0, 0, tint);
                }
                else
                {
                    setlen(packet, 8);
                    setcode(packet, 0x3A);
                    setRGB0(packet, 0, tint, tint);
                    setRGB1((POLY_G4 *)packet, 0, 0, tint);
                    setRGB2((POLY_G4 *)packet, 0, tint, tint);
                    setRGB3((POLY_G4 *)packet, tint, tint, tint);
                }
                packet[2] = xy0;
                packet[4] = xy1;
                packet[6] = xy2;
                if (kind == 44)
                    packet[8] = xy3;
                AddPrim(ordering, packet);
                packet += kind == 36 ? 7 : 9;
            }
        }
    }
    setlen(packet, 1);
    uint32 mode = match_settings.options.dither;
    packet[1] = mode ? 0xE1000220 : 0xE1000020;
    *cursor = packet + 2;
    return mode;
}

void vehicle_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x800254A0, "SCUS_942.49");
    uint32 viewer = frame_render.viewer;
    GAME_CAMERA *camera = &frame_render.cameras[viewer];
    if (camera->mode == 0 && camera->vehicle == object)
        return;
    if (object->vehicle.invisibility && object->vehicle.freeze_timer == 0 && camera->vehicle != object)
        return;
    uint32 z = object->vehicle.pose.t[2];
    xport_gte_write_data(0, (uint16)object->vehicle.pose.t[0] | ((uint32)object->vehicle.pose.t[1]) << 16);
    xport_gte_write_data(1, (uint16)z);
    xport_gte_execute(0x480012);
    sint32 camera_depth = xport_gte_read_data(27);
    if (camera_depth <= 0)
        return;
    uint32 bucket_word = 4 * (camera_depth >> 4) - 96;
    if ((sint32)bucket_word < 0)
        bucket_word = 0;
    else
    {
        if ((sint32)bucket_word >= (sint32)frame_render.ordering_count)
            bucket_word = frame_render.ordering_count - 1;
    }
    if (object->vehicle.gun_position.pad != 0)
    {
        SVECTOR *gun = &object->vehicle.gun_position;
        xport_gte_write_data(0, (uint16)gun->vx | (uint32)gun->vy << 16);
        xport_gte_write_data(1, (uint16)gun->vz | (uint32)gun->pad << 16);
        xport_gte_execute(0x480012);
        sint32 first_depth = xport_gte_read_data(27);
        uint32 tip_z = (uint16)(object->vehicle.gun_position.vz + object->vehicle.pose.m[2][2] / 64);
        xport_gte_write_data(0, ((uint16)(object->vehicle.gun_position.vx + object->vehicle.pose.m[0][2] / 64)) | (uint32)((uint16)(object->vehicle.gun_position.vy + object->vehicle.pose.m[1][2] / 64)) << 16);
        xport_gte_write_data(1, tip_z);
        xport_gte_execute(0x480012);
        sint32 second_depth = xport_gte_read_data(27);
        uint32 sprite_bucket = bucket_word;
        if (first_depth < second_depth)
        {
            sprite_bucket = bucket_word + 1;
            if ((sint32)sprite_bucket >= (sint32)frame_render.ordering_count)
                sprite_bucket = frame_render.ordering_count - 1;
        }
        const EFFECT_ANIMATION *sprite = &terrain.effect_sprites[6];
        const WORLD_UV *texture = sprite->frames[0];
        billboard_draw_ordered_sprite(gun, sprite->width / 4, sprite->height / 4, 0x404040, texture, ordering_table + sprite_bucket, cursor, 1, end);
    }
    uint32 *ordering_entry = ordering_table + bucket_word;
    viewer = frame_render.viewer;
    const uint32 *camera_position = frame_render.cameras[viewer].position;
    uint32 dx = object->vehicle.pose.t[0] - camera_position[0];
    uint32 dy = object->vehicle.pose.t[1] - camera_position[1];
    uint32 dz = object->vehicle.pose.t[2] - camera_position[2];
    sint32 distance = approximate_length_3d(dx, dy, dz);
    uint32 lod = distance < 2048 ? 0 : distance < 8192 ? 1 : 2;
    PushMatrix();
    uint32 phase = object->vehicle.flip_timer;
    MATRIX model_matrix = object->vehicle.pose;
    if (phase != 0)
    {
        phase = object->vehicle.flip_timer - 6;
        sint32 scaled_phase = ((sint32)phase < 0 ? 0 - phase : phase) << 12;
        sint32 scale = (((sint64)scaled_phase * 0x2AAAAAAB) >> 32) - (scaled_phase >> 31);
        VECTOR scale_vector = {scale, scale, scale, 0};
        ScaleMatrixL(&model_matrix, &scale_vector);
    }
    MATRIX base;
    CompMatrix(view, &model_matrix, &base);
    uint32 sample_sum = 0;
    for (uint32 index = 0; index < 4; ++index)
    {
        const VEHICLE_PARTICLE *point = &object->vehicle.particles[3 - index];
        sample_sum += world_sample_light(point->position[0], point->position[2]);
    }
    uint32 base_light = (((uint32)(((uint64)(sample_sum * 255) * 0x88888889) >> 37) << 11) + 2048) >> 12;
    uint32 brightness = base_light + ((object->vehicle.damage_brightness * base_light + 2048) >> 12);
    if (brightness < 32)
        brightness = 32;
    else if (brightness > 140)
        brightness = 140;
    object->vehicle.brightness = brightness;
    const VEHICLE_MODEL *model = object->vehicle.models[lod];
    uint32 (*renderer)(const uint8 *groups, uint32 *ordering, uint32 **cursor, uint32 *limit, GAME_OBJECT *object, const VEHICLE_MODEL *model, MATRIX *base) = vehicle_draw_body;
    if (object->vehicle.freeze_timer)
        renderer = object->vehicle.invisibility && frame_render.cameras[frame_render.viewer].vehicle != object ? vehicle_draw_ice : vehicle_draw_frozen;
    if (lod == 2)
    {
        renderer(model->order, ordering_entry, cursor, end, object, model, &base);
    }
    else
    {
        VECTOR offset = {(sint32)dx, (sint32)dy, (sint32)dz, 0};
        SVECTOR direction = {0};
        VectorNormalS(&offset, &direction);
        MATRIX inverse = {0};
        TransposeMatrix(&object->vehicle.pose, &inverse);
        SetRotMatrix(&inverse);
        xport_gte_write_data(0, (uint16)direction.vx | (uint32)direction.vy << 16);
        xport_gte_write_data(1, (uint16)direction.vz);
        xport_gte_execute(0x486012);
        sint32 direction_x = xport_gte_read_data(25);
        sint32 direction_y = xport_gte_read_data(26);
        sint32 direction_z = xport_gte_read_data(27);
        uint32 orientation = direction_y >= 0 ? 8 : 0;
        if (direction_z > 2048)
            orientation |= 2;
        else if (direction_z < -2047)
            orientation |= 6;
        else if (direction_z < 0)
            orientation |= 4;
        if (direction_x < 0)
            orientation |= 1;
        renderer(model->order + orientation * (model->geometry->group_count + 1), ordering_entry, cursor, end, object, model, &base);
        if (lod == 0)
            vehicle_draw_shadow(object, ordering_entry, cursor, end, view);
    }
    PopMatrix();
}

uint32 vehicle_draw_shadow(GAME_OBJECT *object, uint32 *ordering, uint32 **cursor, uint32 *end, MATRIX *view)
{
    SVECTOR vertices[4] = {0};
    MATRIX matrix = object->vehicle.pose;
    sint32 projection, flags;
    uint32 primary = 0, secondary = 0;
    sint32 largest = 0, second_largest = 0;
    uint32 *packet;
    FUNCTION_MARKER(0x80025AC0, "SCUS_942.49");
    packet = *cursor;
    if (end - packet <= 8)
        return 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint32 component = object->vehicle.pose.m[1][axis];
        sint32 magnitude = component < 0 ? -component : component;
        if (magnitude > largest)
        {
            second_largest = largest;
            largest = magnitude;
            secondary = primary;
            primary = axis;
            if (component < 0)
                primary += 3;
        }
        else if (magnitude > second_largest)
        {
            second_largest = magnitude;
            secondary = axis;
            if (component < 0)
                secondary += 3;
        }
    }
    /* a zero row leaves the original secondary selector undefined */
    if (largest == 0)
        return 0;
    if (primary >= 3)
    {
        primary -= 3;
        secondary = secondary < 3 ? secondary + 3 : secondary - 3;
    }
    if (primary < secondary)
    {
        if (secondary >= 3 && primary < secondary - 3)
            --secondary;
        --secondary;
    }
    static const uint8 shadow_corners[3][4][4] = {
        {{0, 6, 3, 5}, {0, 7, 2, 5}, {1, 7, 2, 4}, {1, 6, 3, 4}},
        {{0, 6, 3, 5}, {7, 6, 3, 2}, {7, 1, 4, 2}, {0, 1, 4, 5}},
        {{0, 7, 2, 5}, {7, 6, 3, 2}, {3, 4, 1, 6}, {4, 5, 0, 1}},
    };
    const uint8 *selector = shadow_corners[primary][secondary];
    if (object->vehicle.flip_timer)
    {
        uint32 phase = object->vehicle.flip_timer - 6;
        sint32 shifted = ((sint32)phase < 0 ? 0 - phase : phase) << 12;
        sint32 scale = (((sint64)shifted * 0x2AAAAAAB) >> 32) - (shifted >> 31);
        VECTOR scale_vector = {scale, scale, scale, 0};
        ScaleMatrixL(&matrix, &scale_vector);
    }
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    for (uint32 index = 0; index < 4; ++index)
    {
        const SVECTOR *point = &object->vehicle.bounds.corners[selector[index]];
        xport_gte_write_data(0, (uint16)point->vx | (uint32)(uint16)point->vy << 16);
        xport_gte_write_data(1, (uint16)point->vz);
        xport_gte_execute(0x480012);
        uint32 x = xport_gte_read_data(25);
        uint32 z = xport_gte_read_data(27);
        vertices[index].vx = x;
        vertices[index].vz = z;
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        const sint16 *position = object->vehicle.particles[selector[index]].position;
        sint32 x = position[0];
        sint32 y = position[1];
        sint32 z = position[2];
        vertices[index].vy = world_ground_height_from(x, y, z);
    }
    uint32 shade = object->vehicle.brightness >> 3;
    uint32 color = shade | shade << 8 | shade << 16 | 0x2A000000;
    for (uint32 block = 0; block < 2; ++block)
    {
        uint32 words[4];
        memcpy(words, (const uint8 *)view + block * sizeof(words), sizeof(words));
        for (uint32 index = 0; index < 4; ++index)
        {
            xport_gte_write_control(block * 4 + index, words[index]);
        }
    }
    sint32 xy[4];
    RotTransPers4(&vertices[0], &vertices[1], &vertices[2], &vertices[3], &xy[0], &xy[1], &xy[2], &xy[3], &projection, &flags);
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[2 + i] = xy[i];
    }
    packet[1] = color;
    setlen(packet, 5);
    AddPrim(ordering, packet);
    uint32 *draw_mode = packet + 6;
    setlen(draw_mode, 1);
    draw_mode[1] = match_settings.options.dither ? 0xE1000200 : 0xE1000000;
    AddPrim(ordering, draw_mode);
    *cursor = draw_mode + 2;
    return *ordering;
}

/* Select the vehicle damage appearance */
void vehicle_set_damage_model(GAME_OBJECT *vehicle, uint32 damaged)
{
    FUNCTION_MARKER(0x80025F0C, "SCUS_942.49");
    vehicle->vehicle.damaged = damaged;
}

/* Update the damage appearance and intensity from current health */
uint32 vehicle_update_damage_appearance(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80025F14, "SCUS_942.49");
    sint32 numerator = ((uint32)vehicle->vehicle.health) << 12;
    sint32 quotient;
    uint32 fraction;
    uint32 delta;
    uint32 intensity;
    if (vehicle->vehicle.max_health == 0)
        quotient = numerator < 0 ? 1 : -1;
    else if (numerator == -2147483647 - 1 && vehicle->vehicle.max_health == -1)
        quotient = numerator;
    else
        quotient = numerator / vehicle->vehicle.max_health;
    vehicle_set_damage_model(vehicle, quotient < 2048);
    fraction = quotient;
    delta = fraction - 1024;
    fraction -= delta & (sint32)delta >> 31;
    delta = fraction - 3072;
    intensity = ((delta & (sint32)delta >> 31) + 2048) << 1;
    vehicle->vehicle.damage_brightness = intensity;
    return intensity;
}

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

/* Accumulate the model bounds with optional mesh translations */
uint32 vehicle_measure_bounds(const VEHICLE_MODEL *model, VEHICLE_BOX *box)
{
    FUNCTION_MARKER(0x800262D0, "SCUS_942.49");
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        box->minimum[axis] = 9999;
        box->maximum[axis] = -9999;
    }
    for (uint32 i = 0; i < model->geometry->group_count; ++i)
    {
        const VEHICLE_GROUP *group = &model->groups[i];
        const VEHICLE_MESH_RANGE *range = &group->ranges[0];
        for (sint32 j = 0; j < range->vertex_count; ++j)
        {
            const SVECTOR *vertex = &model->vertices[range->first_vertex + j];
            sint16 point[3] = {vertex->vx, vertex->vy, vertex->vz};
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                if (group->translated)
                    point[axis] = (sint16)(point[axis] + group->center[axis]);
                if (point[axis] < box->minimum[axis])
                    box->minimum[axis] = point[axis];
                if (box->maximum[axis] < point[axis])
                    box->maximum[axis] = point[axis];
            }
        }
    }
    return 0;
}

MATRIX *transform_auger_drill(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2])
{
    FUNCTION_MARKER(0x8002647C, "SCUS_942.49");
    MATRIX *matrix = extra;
    matrix->t[0] = group->center[0];
    matrix->t[1] = group->center[1];
    matrix->t[2] = group->center[2];
    matrix_roll(object->vehicle.drill.phase, matrix);
    CompMatrix(base, matrix, matrix);
    return matrix;
}

MATRIX *transform_axel_steering(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2])
{
    FUNCTION_MARKER(0x800264E8, "SCUS_942.49");
    MATRIX *matrix = extra;
    matrix->t[0] = group->center[0];
    matrix->t[1] = group->center[1];
    matrix->t[2] = group->center[2];
    matrix_yaw(object->vehicle.steering_angle, matrix);
    CompMatrix(base, matrix, matrix);
    return matrix;
}

MATRIX *transform_firestarter_steering(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2])
{
    FUNCTION_MARKER(0x80026554, "SCUS_942.49");
    MATRIX *matrix = extra;
    matrix->t[0] = group->center[0];
    matrix->t[1] = group->center[1];
    matrix->t[2] = group->center[2];
    matrix_yaw(object->vehicle.steering_angle, matrix);
    CompMatrix(base, matrix, matrix);
    return matrix;
}

MATRIX *transform_grimm_steering(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2])
{
    FUNCTION_MARKER(0x800265C0, "SCUS_942.49");
    MATRIX *matrix = extra;
    matrix->t[0] = group->center[0];
    matrix->t[1] = group->center[1];
    matrix->t[2] = group->center[2];
    matrix_yaw(object->vehicle.steering_angle, matrix);
    CompMatrix(base, matrix, matrix);
    return matrix;
}

MATRIX *transform_minion_wheel(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2])
{
    FUNCTION_MARKER(0x8002662C, "SCUS_942.49");
    const VEHICLE_WHEEL *wheel = &object->vehicle.wheels[group->kind == 4 ? 3 : 2];
    MATRIX *matrix = &extra[group->kind == 4 ? 0 : 1];
    matrix->t[0] = group->center[0];
    matrix->t[1] = group->center[1] + wheel->compression;
    matrix->t[2] = group->center[2];
    matrix_pitch((sint16)wheel->phase, matrix);
    CompMatrix(base, matrix, matrix);
    return matrix;
}

/* Select the base matrix for the matching vehicle attachment */
MATRIX *transform_outlaw_lights(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2])
{
    FUNCTION_MARKER(0x800266B4, "SCUS_942.49");
    return (uint32)group->kind == object->vehicle.lights.frame + 4 ? base : NULL;
}

MATRIX *transform_sweet_tooth_lights(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2])
{
    FUNCTION_MARKER(0x800266D8, "SCUS_942.49");
    if ((uint32)group->kind != object->vehicle.beacon.frame + 4)
        return NULL;
    MATRIX *matrix = extra;
    matrix->t[0] = group->center[0];
    matrix->t[1] = group->center[1];
    matrix->t[2] = group->center[2];
    matrix_yaw(object->vehicle.beacon.angle, matrix);
    CompMatrix(base, matrix, matrix);
    return matrix;
}

MATRIX *transform_darkside_wheel(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2])
{
    FUNCTION_MARKER(0x80026760, "SCUS_942.49");
    const VEHICLE_WHEEL *wheel = &object->vehicle.wheels[group->kind == 4 ? 3 : 2];
    MATRIX *matrix = &extra[group->kind == 4 ? 0 : 1];
    matrix->t[0] = group->center[0];
    matrix->t[1] = group->center[1] + wheel->compression;
    matrix->t[2] = group->center[2];
    matrix_pitch((sint16)wheel->phase, matrix);
    CompMatrix(base, matrix, matrix);
    return matrix;
}

/* Original SCUS_942.49 0x800267E8, reviewed empty return body */
void vehicle_release_noop(void)
{
    FUNCTION_MARKER(0x800267E8, "SCUS_942.49");
}

uint32 vehicle_bind_models(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x800267F0, "SCUS_942.49");
    uint32 kind = object->vehicle.type;
    uint32 resource_index = 0;
    while (resource_index < 16 && assets.vehicles[resource_index].kind != kind)
    {
        ++resource_index;
    }
    if (resource_index == 16)
        game_fail("Missing vehicle resource");
    const VEHICLE_RESOURCE *car = &assets.vehicles[resource_index];
    static MATRIX *(*const transforms[16])(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2]) = {[0] = transform_auger_drill, [1] = transform_axel_steering, [3] = transform_firestarter_steering, [5] = transform_grimm_steering, [7] = transform_minion_wheel, [8] = transform_outlaw_lights, [11] = transform_sweet_tooth_lights, [14] = transform_darkside_wheel};
    if (kind >= 16)
        game_fail("Invalid CAR transform selector");
    object->vehicle.transform = transforms[kind];
    object->vehicle.damage_brightness = 3072;
    object->vehicle.damaged = 0;
    for (uint32 level = 0; level < 3; ++level)
    {
        const VEHICLE_MODEL *model = &car->models[level];
        if (!model->geometry && !level)
            game_fail("Missing CAR base model");
        if (!model->geometry)
            model = object->vehicle.models[level - 1];
        object->vehicle.models[level] = model;
        for (uint32 i = 0; i < model->geometry->group_count; ++i)
        {
            VEHICLE_GROUP *group = &model->groups[i];
            if (group->translated)
                continue;
            const VEHICLE_MESH_RANGE *range = &group->ranges[0];
            sint32 sum_x = 0, sum_y = 0, sum_z = 0;
            sint32 count = range->vertex_count;
            for (sint32 j = 0; j < count; ++j)
            {
                const SVECTOR *vertex = &model->vertices[range->first_vertex + j];
                sum_x += vertex->vx;
                sum_y += vertex->vy;
                sum_z += vertex->vz;
            }
            group->center[0] = (sint16)(count ? sum_x / count : -1);
            group->center[1] = (sint16)(count ? sum_y / count : -1);
            group->center[2] = (sint16)(count ? sum_z / count : -1);
        }
    }
    return 0;
}

const VEHICLE_PROFILE *assets_vehicle_profile(uint32 kind)
{
    FUNCTION_MARKER(0x80026B24, "SCUS_942.49");
    uint32 resource_index = 0;
    while (resource_index < 16 && assets.vehicles[resource_index].kind != kind)
    {
        ++resource_index;
    }
    if (resource_index == 16)
        game_fail("Missing vehicle resource");
    const VEHICLE_RESOURCE *car = &assets.vehicles[resource_index];
    return car->has_profile ? &car->profile : NULL;
}

uint32 vehicle_muzzle_position(GAME_OBJECT *vehicle, uint32 muzzle_index, SVECTOR *position)
{
    FUNCTION_MARKER(0x80026B88, "SCUS_942.49");
    SVECTOR point = vehicle->vehicle.models[0]->geometry->points[muzzle_index];
    ApplyMatrixSV(&vehicle->vehicle.pose, &point, position);
    position->vx += ((uint16)vehicle->vehicle.pose.t[0]);
    position->vy += ((uint16)vehicle->vehicle.pose.t[1]);
    uint32 result = ((uint16)position->vz) + ((uint16)vehicle->vehicle.pose.t[2]);
    position->vz = result;
    return result;
}

/* Relocate model CLUT, texture-page and UV coordinates */
uint32 vehicle_load_models(VEHICLE_RESOURCE *car, uint32 bytes, uint32 old_x, uint32 old_y, uint32 new_x, uint32 new_y)
{
    FUNCTION_MARKER(0x80026C08, "SCUS_942.49");
    _Static_assert(sizeof(VEHICLE_GEOMETRY) == 36 && sizeof(VEHICLE_GROUP) == 24 && sizeof(VEHICLE_FACE) == 20 && sizeof(SVECTOR) == 8, "CAR geometry layout");
    uint32 dx = (uint16)new_x - (uint16)old_x;
    uint32 dy = (uint16)new_y - (uint16)old_y;
    uint32 offsets[4];
    memcpy(offsets, car->data + 4, sizeof(offsets));
    for (uint32 lod = 0; lod < 3; ++lod)
    {
        uint32 start = offsets[lod], end = offsets[lod + 1];
        if (start < 24 || end > bytes || start > end || start & 3)
            game_fail("Invalid CAR model offsets");
        if (start == end)
        {
            if (!lod)
                game_fail("Missing CAR base model");
            continue;
        }
        uint32 length = end - start;
        if (length < 8)
            game_fail("Truncated CAR model");
        uint8 *block = car->data + start;
        uint32 geometry, order;
        memcpy(&geometry, block, sizeof(geometry));
        memcpy(&order, block + 4, sizeof(order));
        if (geometry < 8 || geometry & 3 || geometry + 36ULL > order || order > length)
            game_fail("Invalid CAR geometry");
        VEHICLE_MODEL *model = &car->models[lod];
        const VEHICLE_GEOMETRY *header = (const VEHICLE_GEOMETRY *)(block + geometry);
        uint64 size = 36ULL + header->group_count * 24ULL + header->face_count * 20ULL + header->vertex_count * 8ULL;
        if (size > order - geometry || 20ULL + 16ULL * header->group_count > length - order)
            game_fail("Truncated CAR geometry");
        model->geometry = header;
        model->groups = (VEHICLE_GROUP *)(block + geometry + 36);
        model->faces = (VEHICLE_FACE *)(model->groups + header->group_count);
        model->vertices = (const SVECTOR *)(model->faces + header->face_count);
        model->order = block + order;
        for (uint32 orientation = 0; orientation < 16; ++orientation)
        {
            const uint8 *list = model->order + orientation * (header->group_count + 1);
            if (*list > header->group_count)
                game_fail("Invalid CAR draw count");
            uint32 faces[2] = {0};
            for (uint32 n = 1; n <= *list; ++n)
            {
                if (list[n] >= header->group_count)
                    game_fail("Invalid CAR group index");
                const VEHICLE_GROUP *group = &model->groups[list[n]];
                for (uint32 variant = 0; variant < 2; ++variant)
                {
                    faces[variant] += (uint16)group->ranges[variant].face_count;
                    if (faces[variant] > header->face_count)
                        game_fail("Invalid CAR face budget");
                }
            }
        }
        for (uint32 i = 0; i < header->group_count; ++i)
        {
            for (uint32 j = 0; j < 2; ++j)
            {
                const VEHICLE_MESH_RANGE *range = &model->groups[i].ranges[j];
                if (range->first_face < 0 || range->face_count < 0 || range->first_vertex < 0 || range->vertex_count < 0 || (uint32)(range->first_face + range->face_count) > header->face_count || (uint32)(range->first_vertex + range->vertex_count) > header->vertex_count)
                    game_fail("Invalid CAR mesh range");
                if (range->vertex_count > 63)
                    game_fail("Oversized CAR mesh");
                for (sint32 n = 0; n < range->face_count; ++n)
                {
                    const VEHICLE_FACE *face = &model->faces[range->first_face + n];
                    uint32 command = face->color >> 24 & 127;
                    uint32 points = command == 36 ? 3 : command == 44 ? 4 : 0;
                    for (uint32 k = 0; k < points; ++k)
                    {
                        if (face->vertices[k] >= range->vertex_count)
                            game_fail("Invalid CAR vertex index");
                    }
                }
                if (geometry + size - 8ULL * header->vertex_count + 8ULL * (range->first_vertex + (uint32)((range->vertex_count + 2) / 3 * 3)) > length)
                    game_fail("Truncated CAR projection triple");
            }
        }
        for (uint32 i = 0; i < header->face_count; ++i)
        {
            VEHICLE_FACE *face = &model->faces[i];
            uint32 clut = face->clut;
            face->clut = GetClut(((clut & 63) << 4) + dx, (clut >> 6) + dy);
            uint32 page_x = (uint32)face->page << 6 & 0x7C0;
            uint32 shifted_y = ((uint32)face->page << 4 & 0x100 | (uint32)face->page >> 2 & 0x200) + dy;
            face->page = (uint16)(face->page & 0x1E0 | (shifted_y & 0x100) >> 4 | (page_x + dx & 0x3FF) >> 6 | (shifted_y & 0x200) << 2);
            uint32 du = page_x + dx - (face->page << 6 & 0x7C0);
            uint32 dv = shifted_y - (face->page << 4 & 0x100 | face->page >> 2 & 0x200);
            face->u0 = (uint8)(face->u0 + du);
            face->v0 = (uint8)(face->v0 + dv);
            face->u1 = (uint8)(face->u1 + du);
            face->v1 = (uint8)(face->v1 + dv);
            face->u2 = (uint8)(face->u2 + du);
            face->v2 = (uint8)(face->v2 + dv);
            face->u3 = (uint8)(face->u3 + du);
            face->v3 = (uint8)(face->v3 + dv);
        }
    }
    return 0;
}
