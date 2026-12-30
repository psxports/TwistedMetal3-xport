#include "game.h"
#include "online.h"
#include "psx_spu.h"

uint32 assets_restore_loading_screen(void);
uint32 assets_upload_rectangle(uint8 *image, uint32 bytes);
uint32 tim_upload_and_copy(TIM_VIEW state);

uint32 assets_restore_loading_screen(void)
{
    FUNCTION_MARKER(0x800481A8, "SCUS_942.49");
    PSX_RECT rectangle = {320, 0, 320, 240};
    sint32 result = MoveImage(&rectangle, 0, 0);
    if (result >= 0)
        sdk_gpu_submission_complete();
    return result;
}

uint32 assets_draw_progress(uint32 input)
{
    FUNCTION_MARKER(0x800481E8, "SCUS_942.49");
#if USE_NET
    if (room)
        net_session_poll(room);
#endif
    uint32 fraction = fixed_multiply_rounded(assets.current_bytes, input, 12);
    sint32 denominator = assets.total_bytes;
    sint32 numerator = (assets.completed_bytes + fraction) << 8;
    uint32 quotient;
    uint32 progress;
    uint16 page;
    uint32 draw_mode[2] = {0};
    TILE tile = {0};

    if (denominator == 0)
        quotient = numerator < 0 ? 1 : 0xFFFFFFFF;
    else
        quotient = (sint64)numerator / denominator;
    progress = quotient << 4;
    VSync(0);
    assets_restore_loading_screen();
    page = GetTPage(0, 2, 0, 0);
    setDrawMode1(draw_mode, 0, match_settings.options.dither, page);
    DrawPrimNative(draw_mode, sizeof(draw_mode));
    DrawSync(0);
    setTile(&tile);
    tile.rgbc.r = 35;
    tile.rgbc.g = 35;
    tile.rgbc.b = 20;
    tile.p[0].x = 41;
    tile.p[0].y = 168;
    tile.w = (sint32)(242 * (4096 - progress) + 2048) >> 12;
    tile.h = 10;
    tile.rgbc.code |= 2;
    DrawPrimNative(&tile, sizeof(tile));
    return DrawSync(0);
}

uint32 assets_upload_rectangle(uint8 *image, uint32 bytes)
{
    FUNCTION_MARKER(0x80048304, "SCUS_942.49");
    PSX_RECT rectangle;
    if (bytes < sizeof(rectangle) || ((uintptr)image & 3))
        game_fail("Invalid image rectangle");
    memcpy(&rectangle, image, sizeof(rectangle));
    if (rectangle.w <= 0 || rectangle.h <= 0)
        game_fail("Invalid image dimensions");
    uint32 words = ((uint32)rectangle.w * rectangle.h + 1) / 2;
    if (words > (bytes - sizeof(rectangle)) / 4)
        game_fail("Truncated image pixels");
    if (LoadImagePSX(&rectangle, (uint32 *)(image + sizeof(rectangle))) >= 0)
        sdk_gpu_submission_complete();
    return DrawSync(0);
}

uint32 assets_load_images(uint8 *images, uint32 bytes)
{
    FUNCTION_MARKER(0x80048530, "SCUS_942.49");
    uint32 offsets[3];
    if (bytes < sizeof(offsets))
        game_fail("Truncated IMG directory");
    memcpy(offsets, images, sizeof(offsets));
    if (offsets[0] < sizeof(offsets) || offsets[0] >= offsets[1] || offsets[1] > offsets[2] || offsets[2] >= bytes)
        game_fail("Invalid IMG sections");
    assets_upload_rectangle(images + offsets[0], offsets[1] - offsets[0]);
    if (offsets[1] != offsets[2])
        assets_upload_rectangle(images + offsets[1], offsets[2] - offsets[1]);
    assets_upload_rectangle(images + offsets[2], bytes - offsets[2]);
    return 0;
}

uint32 assets_load_vehicle(uint8 *buffer, uint32 bytes)
{
    FUNCTION_MARKER(0x80048590, "SCUS_942.49");
    static const uint16 positions[16][2] = {
        {640, 0  },
        {832, 0  },
        {640, 64 },
        {832, 64 },
        {640, 128},
        {832, 128},
        {640, 192},
        {832, 192},
        {256, 256},
        {448, 256},
        {256, 320},
        {448, 320},
        {256, 384},
        {448, 384},
        {256, 448},
        {448, 448},
    };
    uint32 index = assets.vehicle_count;
    if (index >= 16 || bytes < 24)
        game_fail("Invalid car resource");
    uint32 image_offset, sound_offset;
    memcpy(&image_offset, buffer + 16, sizeof(image_offset));
    memcpy(&sound_offset, buffer + 20, sizeof(sound_offset));
    if (image_offset < 24 || sound_offset > bytes || image_offset + 8ULL > sound_offset)
        game_fail("Invalid car texture span");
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
    if (start < 24 || start > end || end > image_offset || start != end && end - start < 424)
        game_fail("Invalid vehicle profile");
    VEHICLE_RESOURCE *car = &assets.vehicles[index];
    car->has_profile = start != end;
    VEHICLE_PROFILE *profile = &car->profile;
    if (car->has_profile)
    {
        const uint8 *data = buffer + start;
        _Static_assert(sizeof(AI_ACTION_GROUP) == 20, "CAR action layout");
        memcpy(&profile->radar, data, sizeof(profile->radar));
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

uint32 assets_load_terrain(uint32 logical_base, uint8 *buffer, uint32 result, uint32 stage)
{
    FUNCTION_MARKER(0x8004864C, "SCUS_942.49");
    uint32 offset, next_offset, index;

    if (result < 32)
        game_fail("Truncated TER directory");
    uint32 offsets[8];
    memcpy(offsets, buffer, sizeof(offsets));
    offset = offsets[0];
    next_offset = offsets[1];
    if (offset > next_offset || next_offset > result || offsets[2] < next_offset || offsets[2] > result)
        game_fail("Invalid terrain section range");
    world_load_terrain(buffer + offset, next_offset - offset, result - offset);
    _Static_assert(sizeof(WORLD_TEXTURE) == 8, "texture descriptor layout");
    uint32 texture_bytes = offsets[2] - next_offset;
    terrain.texture_count = texture_bytes / sizeof(WORLD_TEXTURE);
    terrain.first_effect = 25;
    // CKSHOUSE has only 27 textures even when both bonus codes are active
    if (match_settings.flow.display_mode == 2 || match_settings.game_type == 1 && cheat_enabled(0) != 0 && stage != 9)
        terrain.first_effect = 27;
    if (terrain.texture_count < (uint32)terrain.first_effect || terrain.texture_count > sizeof(terrain.textures) / sizeof(terrain.textures[0]))
        game_fail("Invalid terrain texture count");
    memcpy(terrain.textures, buffer + next_offset, terrain.texture_count * sizeof(WORLD_TEXTURE));
    if (match_settings.game_type == 1)
    {
        for (index = 0; index < 3; ++index)
        {
            if (cheat_enabled(index) != 0)
                cheat_disable(index);
        }
    }
    _Static_assert(sizeof(WORLD_ENVIRONMENT) == 308 && sizeof(AI_ACTION_GROUP) == 20, "TER environment layout");
    offset = offsets[3];
    if (offset > result || offset < offsets[2])
        game_fail("Invalid terrain environment span");
    if (offset == offsets[2])
    {
        /* default environment at 0x8007bad0 */
        static const WORLD_ENVIRONMENT defaults = {
            .overlay = {64, 64, 64},
              .text = {96, 96, 128},
              .title = {96, 96, 128},
              .gradient = {{0, 0, 0}, {0, 0, 255}, {0, 0, 96}, {0, 0, 0}},
              .flash = {255, 120, 120},
              .action_delay_scale = 8192, .alternate_delay_divisor = 4096, .health_delay_scale = 2048, .pickup_delay_scale = 4096, .hard_health_delay_scale = 4096, .route_delay = {112, 112, 112},
              .attacker_limit = {1, 2, 4},
              .health_threshold = {1229, 1638, 2475},
              .wave_capacity = 255, .face_budget = {{800, 1000}, {500, 700}}
        };
        terrain.environment = defaults;
        for (uint32 i = 0; i < 12; ++i)
        {
            AI_ACTION_GROUP *weights = &terrain.environment.groups[i];
            weights->weight = 100;
            memset(weights->actions, 100, sizeof(weights->actions));
        }
    }
    else
    {
        if (offset - offsets[2] < sizeof(terrain.environment))
            game_fail("Truncated terrain environment");
        memcpy(&terrain.environment, buffer + offsets[2], sizeof(terrain.environment));
    }
    if (offsets[4] < offset || offsets[4] > result)
        game_fail("Invalid terrain navigation span");
    world_load_navigation(buffer + offset, offsets[4] - offset);
    offset = offsets[4];
    next_offset = offsets[5];
    if (offset < offsets[3] || offset > next_offset || next_offset > result)
        game_fail("Invalid terrain backdrop span");
    world_load_backdrop(buffer + offset, next_offset - offset);
    offset = offsets[6];
    if (offset > result || offsets[5] > offset || offset - offsets[5] != 7092 || result - offset < 628)
        game_fail("Invalid pickup or animation directory");
    if (offsets[7] > result || offsets[7] < offset || offsets[7] - offset != 1268)
        game_fail("Invalid effect animation section");
    memcpy(terrain.animation_uv, buffer + offset + 628, sizeof(terrain.animation_uv));
    /* the last projection group extends into the relocated animation directory */
    const uint8 *models = buffer + offsets[5];
    uint32 face_count, vertex_count;
    memcpy(&face_count, models + 136, 4);
    memcpy(&vertex_count, models + 140, 4);
    _Static_assert(sizeof(PICKUP_FACE) == 20 && sizeof(SVECTOR) == 8, "pickup geometry layout");
    if (face_count != 211 || vertex_count != 339)
        game_fail("Invalid pickup geometry counts");
    memcpy(terrain.pickup_faces, models + 156, sizeof(terrain.pickup_faces));
    memcpy(terrain.pickup_vertices, models + 156 + sizeof(terrain.pickup_faces), sizeof(terrain.pickup_vertices));
    uint32 first_frame;
    memcpy(&first_frame, buffer + offset + 8, 4);
    first_frame += logical_base + offset + 628;
    memcpy((uint8 *)terrain.pickup_vertices + sizeof(terrain.pickup_vertices) - 4, &first_frame, 4);
    for (uint32 i = 0; i < 17; ++i)
    {
        PICKUP_MESH *mesh = &terrain.pickup_meshes[i];
        const uint8 *entry = models + 8 * i;
        mesh->vertex_count = entry[0];
        mesh->face_count = entry[1];
        uint16 first_vertex;
        uint32 face_offset;
        memcpy(&first_vertex, entry + 2, 2);
        memcpy(&face_offset, entry + 4, 4);
        if (mesh->vertex_count > 34 || (uint32)first_vertex + mesh->vertex_count > vertex_count || face_offset % 20 || face_offset / 20 + mesh->face_count > face_count)
            game_fail("Invalid pickup mesh span");
        mesh->vertices = terrain.pickup_vertices + first_vertex;
        mesh->faces = terrain.pickup_faces + face_offset / 20;
        for (uint32 j = 0; j < mesh->face_count; ++j)
        {
            const PICKUP_FACE *face = &mesh->faces[j];
            uint32 code = face->color >> 24;
            if (code != 0x30 && code != 0x38)
                game_fail("Invalid pickup face");
            for (uint32 k = 0; k < (code == 0x30 ? 3 : 4u); ++k)
            {
                if (face->indices[k] >= mesh->vertex_count)
                    game_fail("Invalid pickup vertex");
            }
        }
    }
    offset = offsets[7];
    if (offset < offsets[6] + 628 || offset > result || result - offset < 4708)
        game_fail("Invalid effect geometry section");
    const uint8 *effects = buffer + offset;
    memcpy(&face_count, effects + 904, 4);
    memcpy(&vertex_count, effects + 908, 4);
    if (face_count != 113 || vertex_count != 164)
        game_fail("Invalid effect mesh counts");
    const uint8 *faces = effects + 924;
    const uint8 *vertices = faces + 12 * face_count;
    const uint8 *uv = vertices + 8 * vertex_count;
    /* final projection triple includes the first eight bytes of the uv table */
    memcpy(terrain.effect_vertices, vertices, sizeof(terrain.effect_vertices));
    memcpy(terrain.effect_uv, uv, sizeof(terrain.effect_uv));
    for (uint32 i = 0; i < face_count; ++i)
    {
        const uint8 *record = faces + 12 * i;
        EFFECT_FACE *face = &terrain.effect_faces[i];
        face->gray = record[0];
        face->double_sided = record[1];
        face->opcode = record[3];
        memcpy(face->indices, record + 4, 4);
        uint32 relative;
        memcpy(&relative, record + 8, 4);
        if (relative % 12 || relative >= sizeof(terrain.effect_uv))
            game_fail("Invalid effect face UV");
        face->uv = &terrain.effect_uv[relative / 12];
    }
    for (uint32 i = 0; i < 9; ++i)
    {
        const uint8 *record = effects + 8 * i;
        EFFECT_MESH *mesh = &terrain.effect_meshes[i];
        mesh->vertex_count = record[0];
        mesh->face_count = record[1];
        uint16 first_vertex;
        uint32 face_offset;
        memcpy(&first_vertex, record + 2, 2);
        memcpy(&face_offset, record + 4, 4);
        uint32 projected = (mesh->vertex_count + 2) / 3 * 3;
        if (projected > 45 || (uint32)first_vertex + mesh->vertex_count > vertex_count || first_vertex + projected > 165 || face_offset % 12 || face_offset / 12 + mesh->face_count > face_count)
            game_fail("Invalid effect mesh span");
        mesh->vertices = terrain.effect_vertices + first_vertex;
        mesh->faces = terrain.effect_faces + face_offset / 12;
        for (uint32 j = 0; j < mesh->face_count; ++j)
        {
            const EFFECT_FACE *face = &mesh->faces[j];
            uint32 corners = face->opcode == 0x2C || face->opcode == 0x2E ? 4 : 3;
            for (uint32 k = 0; k < corners; ++k)
            {
                if (face->indices[k] >= mesh->vertex_count)
                    game_fail("Invalid effect vertex");
            }
        }
    }
    for (uint32 bank = 0; bank < 2; ++bank)
    {
        const uint8 *directory = bank ? effects + 72 : buffer + offsets[6];
        EFFECT_ANIMATION *groups = bank ? terrain.effect_sprites : terrain.effect_animations;
        const WORLD_UV *coordinates = bank ? terrain.effect_uv : terrain.animation_uv;
        uint32 capacity = bank ? 93 : 53;
        for (uint32 i = 0; i < (bank ? 8 : 6u); ++i)
        {
            EFFECT_ANIMATION *animation = &groups[i];
            const uint8 *entry = directory + i * 104;
            memcpy(&animation->count, entry, 2);
            memcpy(&animation->width, entry + 2, 2);
            memcpy(&animation->height, entry + 4, 2);
            if (animation->count > 24 || !animation->count && !(bank && i == 1) || !bank && !i && animation->count < 3)
                game_fail("Invalid effect animation length");
            for (uint32 j = 0; j < 24; ++j)
            {
                uint32 relative;
                memcpy(&relative, entry + 8 + j * 4, 4);
                if (relative % 12 || relative / 12 >= capacity)
                    game_fail("Invalid effect animation coordinates");
                animation->frames[j] = &coordinates[relative / 12];
            }
        }
    }
    return result;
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

uint32 assets_load_menu(uint8 *buffer, uint32 result)
{
    FUNCTION_MARKER(0x80048A90, "SCUS_942.49");
    uint32 offsets[15];
    if (result < sizeof(offsets))
        game_fail("Missing menu directory");
    memcpy(offsets, buffer, sizeof(offsets));
    if (offsets[0] & 3 || offsets[0] < sizeof(offsets) || offsets[0] > result - 28)
        game_fail("Invalid menu model offset");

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
    if (groups != 8 || offsets[1] > result || offsets[0] + 28ULL + groups * 8ULL + faces * 20ULL + vertices * 8ULL > offsets[1])
        game_fail("Invalid menu model directory");
    const uint8 *directory = buffer + offsets[0] + 28;
    const MENU_FACE *polygons = (const MENU_FACE *)(directory + groups * sizeof(MENU_GROUP));
    const SVECTOR *points = (const SVECTOR *)(polygons + faces);
    for (uint32 index = 0; index < groups; ++index)
    {
        MENU_GROUP group;
        memcpy(&group, directory + index * sizeof(group), sizeof(group));
        uint32 first = group.face_offset / sizeof(MENU_FACE);
        if (group.face_offset % sizeof(MENU_FACE) || first + group.face_count > faces || (uint32)group.first_vertex + group.vertex_count > vertices)
            game_fail("Invalid menu mesh span");
        MENU_MESH *mesh = &assets.menu.meshes[index];
        mesh->faces = polygons + first;
        mesh->vertices = points + group.first_vertex;
        mesh->face_count = group.face_count;
        for (uint32 face = 0; face < mesh->face_count; ++face)
        {
            const MENU_FACE *polygon = &mesh->faces[face];
            uint32 corners = polygon->color >> 24 == 56 ? 4 : 3;
            for (uint32 corner = 0; corner < corners; ++corner)
            {
                if (polygon->vertex[corner] >= group.vertex_count)
                    game_fail("Invalid menu vertex index");
            }
        }
    }
    for (uint32 index = 0; index < 14; ++index)
    {
        uint32 offset = offsets[index + 1];
        uint32 end = index == 13 ? result : offsets[index + 2];
        if (offset & 3 || offset < offsets[0] + 28 || end <= offset || end > result)
            game_fail("Invalid portrait span");
        TIM_VIEW image = {buffer + offset, end - offset};
        assets.menu.portraits[index] = image;
        const WORLD_TEXTURE *portrait = &terrain.textures[25];
        uint32 packed_clut;
        packed_clut = portrait->clut;
        tim_position(image, ((uint32)portrait->page << 6 & 0x7C0) + ((uint32)portrait->left >> 1), (uint32)portrait->page << 4 & 0x100 | (uint32)portrait->page >> 2 & 0x200 | portrait->top, (packed_clut & 63) << 4, packed_clut >> 6);
    }
    return result;
}

uint32 assets_align_cursor(uint32 *cursor)
{
    FUNCTION_MARKER(0x80049F50, "SCUS_942.49");
    uint32 value = *cursor;
    uint32 result = value + 1;
    while ((value & 3) != 0)
    {
        *cursor = result;
        value = result;
        result = value + 1;
    }
    return result;
}
