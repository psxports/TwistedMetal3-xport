#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_80089E04 DRAFT_U32(0x80089E04u)
#define dword_8007BCE4 DRAFT_U32(0x8007BCE4u)
#define dword_80089C80 DRAFT_U32(0x80089C80u)
#define dword_80089EA0 DRAFT_U32(0x80089EA0u)
#define dword_80089EC0 DRAFT_U32(0x80089EC0u)
#define dword_80089EBC DRAFT_U32(0x80089EBCu)
#define dword_80089E98 DRAFT_U32(0x80089E98u)

/* Unverified decompiler-derived draft */
uint32 hud_draw_text(const char *text, const HUD_FONT *font, uint32 input_x, uint32 input_y, uint32 *ordering_table, uint32 flags, ...)
{
    FUNCTION_MARKER(0x80049284, "SCUS_942.49");
    uint32 x = input_x;
    uint32 y = input_y;
    FRAME_PACKETS *packets = frame_render.draw;
    uint32 rgb[3], shadow_rgb[3], shadow_x, shadow_y;
    va_list arguments;

    if (packets->text_mode_count >= 96)
        return x;
    va_start(arguments, flags);
    if ((flags & 2) != 0)
    {
        rgb[0] = va_arg(arguments, uint32);
        rgb[1] = va_arg(arguments, uint32);
        rgb[2] = va_arg(arguments, uint32);
    }
    if ((flags & 8) != 0)
        x -= hud_text_width(font, text);
    else if ((flags & 4) != 0)
    {
        uint32 width = hud_text_width(font, text);
        sint32 half_width = (sint32)width / 2;
        x -= half_width;
    }
    if ((flags & 0x40) != 0)
        y -= font->line_height >> 1;
    if ((flags & 0x10) != 0)
    {
        shadow_x = va_arg(arguments, uint32);
        shadow_y = va_arg(arguments, uint32);
    }
    if ((flags & 0x20) != 0)
    {
        shadow_rgb[0] = va_arg(arguments, uint32);
        shadow_rgb[1] = va_arg(arguments, uint32);
        shadow_rgb[2] = va_arg(arguments, uint32);
    }
    va_end(arguments);
    for (const char *character = text;; ++character)
    {
        const uint8 *character_data = (const uint8 *)character;
        if (*character_data == 0)
            break;
        uint32 advance;
        if (packets->glyph_count >= 512)
            break;
        SPRT *sprite = &packets->glyphs[packets->glyph_count];
        if (font->glyphs)
            advance = hud_set_proportional_glyph(sprite, font, *character_data);
        else
            advance = hud_set_grid_glyph(sprite, font, *character_data);
        if ((sint32)advance < 0)
        {
            x -= advance;
            continue;
        }
        setXY0(sprite, x, y);
        sprite->p[0].attr = font->clut;
        setSemiTrans(sprite, flags & 1);
        if (flags & 2)
        {
            setRGB0(sprite, rgb[0], rgb[1], rgb[2]);
            setShadeTex(sprite, 0);
        }
        else
            setShadeTex(sprite, 1);
        AddPrim(ordering_table, sprite);
        x += advance;
        ++packets->glyph_count;
    }
    DR_TPAGE *mode = &packets->text_modes[packets->text_mode_count++];
    SetDrawMode1(mode, 0, match_settings.options.dither, font->page);
    AddPrim(ordering_table, mode);
    if ((flags & 0x10) != 0)
    {
        uint32 red = 0, green = 0, blue = 0;
        if ((flags & 0x20) != 0)
        {
            red = shadow_rgb[0];
            green = shadow_rgb[1];
            blue = shadow_rgb[2];
        }
        hud_draw_text(text, font, input_x + shadow_x, input_y + shadow_y, ordering_table, (flags | 2) & 0xFFFFFFCF, red, green, blue);
    }
    return x;
}

/* Original SCUS_942.49 0x80029660, complete MIPS and pseudocode reviewed */
uint32 effect_draw_mesh(const EFFECT_MESH *mesh, uint32 *ordering_table, uint32 **packet_pointer, uint32 *packet_end)
{
    FUNCTION_MARKER(0x80029660, "SCUS_942.49");
    uint32 face_count = mesh->face_count;
    uint32 *packet = *packet_pointer;
    if ((uint32)(packet_end - packet) <= face_count * 13)
        return 0;
    uint32 projected[45], depths[45];
    for (uint32 i = 0; i < mesh->vertex_count; i += 3)
    {
        uint32 words[6];
        memcpy(words, mesh->vertices + i, sizeof(words));
        for (uint32 word = 0; word < 6; ++word)
        {
            xport_gte_write_data(word, words[word]);
        }
        xport_gte_execute(0x4A280030);
        for (uint32 index = 0; index < 3; ++index)
        {
            projected[i + index] = xport_gte_read_data(12 + index);
        }
        for (uint32 index = 0; index < 3; ++index)
        {
            depths[i + index] = xport_gte_read_data(17 + index);
        }
    }
    for (uint32 face = 0; face < face_count; ++face)
    {
        const EFFECT_FACE *primitive = &mesh->faces[face];
        const WORLD_UV *texture = primitive->uv;
        uint32 opcode = primitive->opcode;
        uint32 quad = opcode == 0x2C || opcode == 0x2E;
        if (!quad && opcode != 0x24 && opcode != 0x26)
            return 0;
        uint32 double_sided = primitive->double_sided;
        uint32 index0 = primitive->indices[0];
        uint32 index1 = primitive->indices[1];
        uint32 index2 = primitive->indices[2];
        uint32 screen0 = projected[index0];
        uint32 screen1 = projected[index1];
        uint32 screen2 = projected[index2];
        xport_gte_write_data(12, screen0);
        xport_gte_write_data(13, screen1);
        xport_gte_write_data(14, screen2);
        packet[3] = texture->first | ((uint32)texture->clut << 16);
        packet[5] = texture->second | ((uint32)texture->page << 16);
        xport_gte_execute(0x4B400006);
        sint32 depth;
        uint32 size;
        if (quad)
        {
            packet[2] = screen0;
            packet[4] = screen1;
            packet[6] = screen2;
            sint32 first_area = xport_gte_read_data(24);
            uint32 index3 = primitive->indices[3];
            uint32 screen3 = projected[index3];
            xport_gte_write_data(12, screen3);
            packet[7] = (packet[7] & 0xFFFF0000u) | texture->third;
            packet[9] = (packet[9] & 0xFFFF0000u) | texture->fourth;
            xport_gte_execute(0x4B400006);
            uint32 depth0 = depths[index0];
            uint32 depth1 = depths[index1];
            uint32 sum = depth0 + depth1;
            uint32 depth2 = depths[index2];
            uint32 depth3 = depths[index3];
            sum += depth2;
            sum += depth3;
            depth = (sint32)sum >> 4;
            sint32 second_area = xport_gte_read_data(24);
            if ((!double_sided && second_area > 0 && first_area <= 0) || depth < 41)
            {
                continue;
            }
            uint32 gray = primitive->gray;
            setRGB0(packet, gray, gray, gray);
            uint32 last_screen = screen3;
            setcode(packet, opcode);
            packet[8] = last_screen;
            size = 40;
        }
        else
        {
            uint32 depth0 = depths[index0];
            uint32 depth1 = depths[index1];
            uint32 depth2 = depths[index2];
            uint32 sum = depth0 + depth1 + depth2 + depth0;
            depth = (sint32)sum >> 4;
            sint32 area = xport_gte_read_data(24);
            packet[7] = (packet[7] & 0xFFFF0000u) | texture->third;
            if ((!double_sided && area <= 0) || depth < 41)
            {
                continue;
            }
            packet[2] = screen0;
            packet[4] = screen1;
            packet[6] = screen2;
            uint32 gray = primitive->gray;
            setcode(packet, opcode);
            setRGB0(packet, gray, gray, gray);
            size = 32;
        }
        uint32 limit = frame_render.ordering_count;
        if (depth >= (sint32)limit)
            depth = limit - 1;
        uint32 *bucket = ordering_table + depth;
        setlen(packet, size == 40 ? 9 : 7);
        AddPrim(bucket, packet);
        packet += size / 4;
        *packet_pointer = packet;
    }
    return 1;
}

/* Unverified decompiler-derived draft */
uint32 sub_80033F18(uint32 object)
{
    FUNCTION_MARKER(0x80033F18, "SCUS_942.49");
    uint32 source = r_u32(object + 64);
    sint16 source_x = r_s16(source - 20);
    sint16 source_y = r_s16(source - 18);
    sint16 source_z = r_s16(source - 16);
    w_u16(object + 72, source_x);
    w_u16(object + 74, source_y);
    w_u16(object + 76, source_z);
    uint32 target = r_u32(object + 68);
    if (target && vehicle_is_registered(target))
    {
        sint16 x = r_s16(target - 20);
        sint16 y = r_s16(target - 18);
        sint16 z = r_s16(target - 16);
        w_u16(object + 80, x);
        w_u16(object + 82, y);
        w_u16(object + 84, z);
    }
    else
    {
        SVECTOR offset, rotated;
        uint32 cosine = rcos((sint32)(r_u32(object + 92) << 7));
        offset.vx = (sint32)((cosine << 10) + 2048) >> 12;
        offset.vy = 64;
        uint32 sine = rsin((sint32)(r_u32(object + 92) << 7));
        offset.vz = (sint32)((sine << 10) + 2048) >> 12;
        offset.pad = 0;
        ApplyMatrixSV((MATRIX *)psx_addr(source + 8, sizeof(MATRIX)), &offset, &rotated);
        sint16 x = source_x + rotated.vx;
        sint16 y = source_y + rotated.vy;
        sint16 z = source_z + rotated.vz;
        w_u16(object + 80, x);
        w_u16(object + 82, y);
        w_u16(object + 84, z);
    }
    sint32 end_x = r_s16(object + 80);
    sint32 start_x = r_s16(object + 72);
    sint32 start_y = r_s16(object + 74);
    sint32 start_z = r_s16(object + 76);
    sint32 delta_start_x = r_s16(object + 72);
    w_u16(object + 88, 0);
    w_u32(object + 20, start_x);
    w_u32(object + 24, start_y);
    w_u32(object + 28, start_z);
    sint32 end_y = r_s16(object + 82);
    sint32 end_z = r_s16(object + 84);
    sint32 delta_start_y = r_s16(object + 74);
    sint32 delta_start_z = r_s16(object + 76);
    VECTOR direction;
    direction.vx = end_x - delta_start_x;
    direction.vy = end_y - delta_start_y;
    direction.vz = end_z - delta_start_z;
    sint32 length = sub_80013D64((const uint32 *)&direction.vx);
    sint32 spread = length / 2;
    if (spread < 40)
        spread = 40;
    w_u16(object + (r_u16(object + 88) << 3) + 96, 0);
    w_u16(object + (r_u16(object + 88) << 3) + 98, 0);
    w_u16(object + (r_u16(object + 88) << 3) + 100, 0);
    sint32 minimum_step = length / 16;
    if (minimum_step < 40)
        minimum_step = 40;
    uint16 next_count = r_u16(object + 88) + 1;
    w_u16(object + 88, next_count);
    uint32 distance = 0;
    while (next_count < 15 && (sint32)distance < length)
    {
        sint32 random = match_random();
        sint32 step = random % spread;
        if (step < minimum_step)
            step = minimum_step;
        distance += step;
        if ((sint32)distance >= length)
        {
            w_u16(object + (r_u16(object + 88) << 3) + 96, 0);
            distance = length;
            w_u16(object + (r_u16(object + 88) << 3) + 100, 0);
        }
        else
        {
            random = match_random();
            uint32 point = object + (r_u16(object + 88) << 3);
            sint32 jitter_divisor = spread / 8;
            w_u16(point + 96, random % jitter_divisor);
            random = match_random();
            point = object + (r_u16(object + 88) << 3);
            w_u16(point + 100, random % jitter_divisor);
        }
        w_u16(object + (r_u16(object + 88) << 3) + 98, distance);
        next_count = r_u16(object + 88) + 1;
        w_u16(object + 88, next_count);
    }
    VectorNormal(&direction, &direction);
    w_u16(object + 2, direction.vx);
    w_u16(object + 8, direction.vy);
    w_u16(object + 14, direction.vz);
    w_u16(object + 6, 0);
    w_u16(object, direction.vz);
    w_u16(object + 12, 0u - direction.vx);
    sub_800150FC((MATRIX *)psx_addr(object, 18), 1, 0);
    sint16 x = r_s16(object + 80);
    sint16 y = r_s16(object + 82);
    sint16 z = r_s16(object + 84);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    uint32 frame = r_u32(object + 92) + 1;
    w_u32(object + 92, frame);
    return frame;
}

/* Unverified decompiler-derived draft */
uint32 assets_load_terrain(uint32 logical_base, uint8 *buffer, uint32 result)
{
    FUNCTION_MARKER(0x8004864C, "SCUS_942.49");
    uint32 offset, next_offset, index;

    if (result < 32)
        draft_unimplemented("Truncated TER directory");
    uint32 offsets[8];
    memcpy(offsets, buffer, sizeof(offsets));
    offset = offsets[0];
    next_offset = offsets[1];
    if (offset > next_offset || next_offset > result || offsets[2] < next_offset || offsets[2] > result)
        draft_unimplemented("Invalid terrain section range");
    world_load_terrain(buffer + offset, next_offset - offset, result - offset);
    _Static_assert(sizeof(WORLD_TEXTURE) == 8, "texture descriptor layout");
    uint32 texture_bytes = offsets[2] - next_offset;
    terrain.texture_count = texture_bytes / sizeof(WORLD_TEXTURE);
    terrain.first_effect = 25;
    if (match_settings.flow.display_mode == 2 || (match_settings.game_type == 1 && cheat_enabled(0) != 0))
        terrain.first_effect = 27;
    if (terrain.texture_count < (uint32)terrain.first_effect ||
        terrain.texture_count > sizeof(terrain.textures) / sizeof(terrain.textures[0]))
        draft_unimplemented("Invalid terrain texture count");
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
        draft_unimplemented("Invalid terrain environment span");
    if (offset == offsets[2])
    {
        /* default environment at 0x8007bad0 */
        static const WORLD_ENVIRONMENT defaults = {
            .overlay = {64, 64, 64},
            .text = {96, 96, 128},
            .title = {96, 96, 128},
            .gradient = {{0, 0, 0}, {0, 0, 255}, {0, 0, 96}, {0, 0, 0}},
            .flash = {255, 120, 120},
            .action_delay_scale = 8192,
            .alternate_delay_divisor = 4096,
            .health_delay_scale = 2048,
            .pickup_delay_scale = 4096,
            .hard_health_delay_scale = 4096,
            .route_delay = {112, 112, 112},
            .attacker_limit = {1, 2, 4},
            .health_threshold = {1229, 1638, 2475},
            .wave_capacity = 255,
            .face_budget = {{800, 1000}, {500, 700}}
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
            draft_unimplemented("Truncated terrain environment");
        memcpy(&terrain.environment, buffer + offsets[2], sizeof(terrain.environment));
    }
    if (offsets[4] < offset || offsets[4] > result)
        draft_unimplemented("Invalid terrain navigation span");
    world_load_navigation(buffer + offset, offsets[4] - offset);
    offset = offsets[4];
    next_offset = offsets[5];
    if (offset < offsets[3] || offset > next_offset || next_offset > result)
        draft_unimplemented("Invalid terrain backdrop span");
    world_load_backdrop(buffer + offset, next_offset - offset);
    offset = offsets[6];
    if (offset > result || offsets[5] > offset || offset - offsets[5] != 7092 || result - offset < 628)
        draft_unimplemented("Invalid pickup or animation directory");
    if (offsets[7] > result || offsets[7] < offset || offsets[7] - offset != 1268)
        draft_unimplemented("Invalid effect animation section");
    memcpy(terrain.animation_uv, buffer + offset + 628, sizeof(terrain.animation_uv));
    /* the last projection group extends into the relocated animation directory */
    const uint8 *models = buffer + offsets[5];
    uint32 face_count, vertex_count;
    memcpy(&face_count, models + 136, 4);
    memcpy(&vertex_count, models + 140, 4);
    _Static_assert(sizeof(PICKUP_FACE) == 20 && sizeof(SVECTOR) == 8, "pickup geometry layout");
    if (face_count != 211 || vertex_count != 339)
        draft_unimplemented("Invalid pickup geometry counts");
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
        if (mesh->vertex_count > 34 || first_vertex + mesh->vertex_count > vertex_count ||
            face_offset % 20 || face_offset / 20 + mesh->face_count > face_count)
            draft_unimplemented("Invalid pickup mesh span");
        mesh->vertices = terrain.pickup_vertices + first_vertex;
        mesh->faces = terrain.pickup_faces + face_offset / 20;
        for (uint32 j = 0; j < mesh->face_count; ++j)
        {
            const PICKUP_FACE *face = &mesh->faces[j];
            uint32 code = face->color >> 24;
            if (code != 0x30 && code != 0x38)
                draft_unimplemented("Invalid pickup face");
            for (uint32 k = 0; k < (code == 0x30 ? 3u : 4u); ++k)
            {
                if (face->indices[k] >= mesh->vertex_count)
                    draft_unimplemented("Invalid pickup vertex");
            }
        }
    }
    offset = offsets[7];
    if (offset < offsets[6] + 628 || offset > result || result - offset < 4708)
        draft_unimplemented("Invalid effect geometry section");
    const uint8 *effects = buffer + offset;
    memcpy(&face_count, effects + 904, 4);
    memcpy(&vertex_count, effects + 908, 4);
    if (face_count != 113 || vertex_count != 164)
        draft_unimplemented("Invalid effect mesh counts");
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
            draft_unimplemented("Invalid effect face UV");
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
        if (projected > 45 || first_vertex + mesh->vertex_count > vertex_count || first_vertex + projected > 165 ||
            face_offset % 12 || face_offset / 12 + mesh->face_count > face_count)
            draft_unimplemented("Invalid effect mesh span");
        mesh->vertices = terrain.effect_vertices + first_vertex;
        mesh->faces = terrain.effect_faces + face_offset / 12;
        for (uint32 j = 0; j < mesh->face_count; ++j)
        {
            const EFFECT_FACE *face = &mesh->faces[j];
            uint32 corners = face->opcode == 0x2C || face->opcode == 0x2E ? 4 : 3;
            for (uint32 k = 0; k < corners; ++k)
            {
                if (face->indices[k] >= mesh->vertex_count)
                    draft_unimplemented("Invalid effect vertex");
            }
        }
    }
    for (uint32 bank = 0; bank < 2; ++bank)
    {
        const uint8 *directory = bank ? effects + 72 : buffer + offsets[6];
        EFFECT_ANIMATION *groups = bank ? terrain.effect_sprites : terrain.effect_animations;
        const WORLD_UV *coordinates = bank ? terrain.effect_uv : terrain.animation_uv;
        uint32 capacity = bank ? 93 : 53;
        for (uint32 i = 0; i < (bank ? 8u : 6u); ++i)
        {
            EFFECT_ANIMATION *animation = &groups[i];
            const uint8 *entry = directory + i * 104;
            memcpy(&animation->count, entry, 2);
            memcpy(&animation->width, entry + 2, 2);
            memcpy(&animation->height, entry + 4, 2);
            if (animation->count > 24 || (!animation->count && !(bank && i == 1)) || (!bank && !i && animation->count < 3))
                draft_unimplemented("Invalid effect animation length");
            for (uint32 j = 0; j < 24; ++j)
            {
                uint32 relative;
                memcpy(&relative, entry + 8 + j * 4, 4);
                if (relative % 12 || relative / 12 >= capacity)
                    draft_unimplemented("Invalid effect animation coordinates");
                animation->frames[j] = &coordinates[relative / 12];
            }
        }
    }
    return result;
}

/* Unverified decompiler-derived draft */
/* Original SCUS_942.49 0x8002EAE0, complete MIPS and pseudocode reviewed */
uint32 sub_8002EAE0(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002EAE0, "SCUS_942.49");
    if (r_u16(object + 110))
    {
        if (r_u8(object + 321) == 1)
            sub_8002DF70(object);
        uint32 age = r_u32(object + 148) + 1;
        uint16 countdown = r_u16(object + 110) - 1;
        w_u16(object + 110, countdown);
        w_u32(object + 148, age);
        return countdown ? age : object_request_removal(object);
    }
    uint32 radius = r_u16(object + 104);
    uint32 moving = sub_80026F98(object, object, radius, radius);
    sint32 x = r_s16(object + 8);
    sint32 y = r_s16(object + 10);
    sint32 z = r_s16(object + 12);
    w_u32(object + 136, x);
    w_u32(object + 140, y);
    w_u32(object + 144, z);
    if (!moving)
        return sub_8002DEA4(object);
    uint32 target = r_u32(object + 164);
    uint32 strength = r_u16(object + 108);
    if (target && !vehicle_is_registered(target))
        target = 0;
    if (strength && target)
    {
        sint32 target_y = r_s16(target - 18);
        sint32 target_z = r_s16(target - 16);
        sint32 target_x = r_s16(target - 20);
        uint32 position_x = r_u32(object + 136);
        uint32 position_y = r_u32(object + 140);
        uint32 position_z = r_u32(object + 144);
        uint32 delta[3];
        delta[0] = target_x - position_x;
        delta[1] = target_y - position_y;
        delta[2] = target_z - position_z;
        sint16 direction[4] = {0};
        sint16 desired[4] = {0};

        uint32 desired_address = draft_local_address(desired, sizeof(desired));
        VectorNormalSS((SVECTOR *)psx_addr(object + 16, sizeof(SVECTOR)), (SVECTOR *)direction);
        VectorNormalS((VECTOR *)delta, (SVECTOR *)desired);
        if (r_u16(object + 322))
        {
            uint32 age = r_u32(object + 148);
            uint32 period = r_u16(object + 322);
            uint32 difference = (age << 1) - period;
            uint32 mask = (sint32)difference >> 31;
            uint32 magnitude = 0 - (difference & mask);
            if (magnitude)
            {
                sint32 random = match_random();
                sint32 divisor = magnitude;
                sint32 remainder = random % divisor;
                uint32 angle = magnitude + remainder;
                if (angle & 1)
                    angle = 0 - angle;
                sub_80031B90(desired_address, angle);
            }
        }
        uint32 weight;
        if (r_u8(object + 334))
            weight = 4096;
        else
        {
            uint32 dot = 0;
            for (uint32 i = 0; i < 3; ++i)
            {
                uint32 product = direction[i] * desired[i];
                dot += product;
            }
            sint32 projection = (sint32)(dot + 2048) >> 12;
            uint32 negative = -projection;
            uint32 mask = (sint32)negative >> 31;
            weight = 0 - (negative & mask);
        }
        uint32 scaled = (sint32)(weight * strength + 2048) >> 12;
        uint32 adjustment[3];

        sub_80013FB4(adjustment, scaled, desired);
        direction[0] = direction[0] + adjustment[0];
        direction[2] = direction[2] + adjustment[2];
        direction[1] = direction[1] + adjustment[1];
        VectorNormalSS((SVECTOR *)direction, (SVECTOR *)direction);
        uint32 velocity[3];

        uint32 speed = r_u16(object + 112);
        sub_80013FB4(velocity, speed, direction);
        w_u16(object + 16, velocity[0]);
        w_u16(object + 18, velocity[1]);
        w_u16(object + 20, velocity[2]);
        uint32 normalized[3];
        VectorNormal((VECTOR *)velocity, (VECTOR *)normalized);
        w_u16(object + 120, normalized[0]);
        w_u16(object + 126, normalized[1]);
        w_u16(object + 132, normalized[2]);
        if (normalized[0] && normalized[2])
        {
            w_u16(object + 122, 0);
            w_u16(object + 116, normalized[2]);
            w_u16(object + 128, 0 - normalized[0]);
        }
        sub_800150FC((MATRIX *)psx_addr(object + 116, 18), 2, 0);
    }
    if (r_u8(object + 321))
        sub_8002DF70(object);
    uint32 age = r_u32(object + 148) + 1;
    uint32 lifetime = r_u32(object + 152);
    w_u32(object + 148, age);
    if (lifetime < age)
    {
        object->projectile_hit.material = 0;
        return sub_8002DEA4(object);
    }
    return age;
}

/* Original SCUS_942.49 0x8002DF70, complete MIPS and pseudocode reviewed */
uint32 sub_8002DF70(uint32 object)
{
    FUNCTION_MARKER(0x8002DF70, "SCUS_942.49");
    uint32 kind = r_u8(object + 321);
    if (kind == 2 || kind == 3)
    {
        SVECTOR velocity = {0};
        velocity.vx = r_s16(object + 16) / 4;
        velocity.vy = kind == 2 ? -256 : -64;
        velocity.vz = r_s16(object + 20) / 4;
        uint32 effect_kind = kind == 2 ? 2 : 5;
        uint32 size = r_u16(object + 266);
        uint32 velocity_address = draft_local_address(&velocity, sizeof(velocity));
        return sub_800276AC(object + 8, effect_kind, size, 0, velocity_address, 0xFFFFFFFE);
    }
    uint32 interval = r_u8(object + 317);
    uint32 age = r_u32(object + 148);
    uint32 remainder = interval ? age % interval : age;
    if (!remainder)
    {
        uint32 previous = r_u16(object + 216);
        sint32 count = r_u8(object + 316);
        uint16 next = previous + 1;
        w_u16(object + 216, next);
        if ((sint16)next >= count)
            w_u16(object + 216, 0);
    }
    SVECTOR axis = {0};
    uint32 axis_address = draft_local_address(&axis, sizeof(axis));
    uint32 result = 0;
    for (uint32 vertex = 0; vertex < 3; ++vertex)
    {
        uint32 size = r_u16(object + 266);
        if (vertex == 0)
        {
            axis.vx = -(sint32)size;
            axis.vy = 0;
        }
        else if (vertex == 1)
        {
            axis.vx = size;
            axis.vy = 0;
        }
        else
        {
            axis.vx = 0;
            axis.vy = size;
        }
        axis.vz = -(sint32)size;
        uint32 offset = 168 + vertex * 50;
        sint32 index = r_s16(object + 216);
        uint32 output = object + index * 6 + offset;
        sub_8005BB84(object + 116, axis_address, output);
        for (uint32 component = 0; component < 3; ++component)
        {
            index = r_s16(object + 216);
            uint32 position = r_u16(object + 136 + component * 4);
            result = object + index * 6;
            uint32 point_address = result + offset + component * 2;
            uint32 point = r_u16(point_address);
            w_u16(point_address, point + position);
        }
    }
    return result;
}


/* Unverified decompiler-derived draft */
