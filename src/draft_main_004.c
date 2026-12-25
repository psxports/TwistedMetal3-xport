#include "game_draft_signatures.h"

/* Unverified drafts, pending guest buffers and original ABI integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_80089DAC DRAFT_U32(0x80089DACu)
#define dword_80086A30 DRAFT_U32(0x80086A30u)
#define dword_80086A10 DRAFT_U32(0x80086A10u)
#define dword_80086A0C DRAFT_U32(0x80086A0Cu)
#define dword_80086A2C DRAFT_U32(0x80086A2Cu)
#define dword_80086A1C DRAFT_U32(0x80086A1Cu)
#define dword_80086A04 DRAFT_U32(0x80086A04u)
#define dword_80086A14 DRAFT_U32(0x80086A14u)
#define dword_80086A18 DRAFT_U32(0x80086A18u)
#define dword_80086A20 DRAFT_U32(0x80086A20u)
#define dword_80086A24 DRAFT_U32(0x80086A24u)
#define dword_80086A28 DRAFT_U32(0x80086A28u)
#define dword_800869F8 DRAFT_U32(0x800869F8u)
#define dword_80089E04 DRAFT_U32(0x80089E04u)
#define dword_80087E10 DRAFT_U32(0x80087E10u)
#define dword_80087E0C DRAFT_U32(0x80087E0Cu)
#define dword_80089768 DRAFT_U32(0x80089768u)
#define dword_8008976C DRAFT_U32(0x8008976Cu)

/* Unverified decompiler-derived draft */
uint32 menu_draw_help(const MENU_HELP *help)
{
    FUNCTION_MARKER(0x8004D344, "SCUS_942.49");
    uint32 controller = menu_controller;
    uint32 disconnected = pad_inputs[controller].disconnected_frames;
    if (disconnected)
        return hud_draw_text("NO CONTROLLER", &small_font, 160, 208, &frame_render.draw->layers[1], 20, 1u, 1u);

    uint32 width = 0;
    for (uint32 index = 0; index < help->count; ++index)
    {
        const MENU_HINT *hint = &help->hints[index];
        if (hint->icons)
            width += hud_text_width(&button_font, hint->icons) + 4;
        if (hint->text)
            width += hud_text_width(&small_font, hint->text) + 8;
    }

    uint32 x = (uint32)((sint32)(328 - width) / 2);
    for (uint32 index = 0; index < help->count; ++index)
    {
        const MENU_HINT *hint = &help->hints[index];
        if (hint->icons)
        {
            char icons[32];
            uint32 length = 0;
            uint8 type = pad_inputs[menu_controller].profile;
            /* retain the TM3-HELP-ICON-001 extent guard */
            while (length < sizeof(icons) - 1 && hint->icons[length])
            {
                char character = hint->icons[length];
                if (type == 1)
                {
                    if (character == 'h')
                        character = 'a';
                    else if (character == 'c')
                        character = 'f';
                }
                icons[length++] = character;
            }
            if (!hint->icons[length])
            {
                icons[length] = 0;
                sint32 height_difference = (sint32)button_font.height - small_font.line_height;
                uint32 y = 208 - (uint32)(height_difference / 2);
                x = hud_draw_text(icons, &button_font, x, y, frame_render.draw->ordering, 0) + 4;
            }
            else
                x += hud_text_width(&button_font, hint->icons) + 4;
        }
        if (hint->text)
            x = hud_draw_text(hint->text, &small_font, x, 208, frame_render.draw->ordering, 16, 1u, 1u) + 8;
    }
    return 0;
}

/* Original SCUS_942.49 0x8002A47C, complete MIPS and pseudocode reviewed */
uint32 billboard_draw_ordered_sprite(uint32 position, uint32 width, uint32 height, uint32 color, const WORLD_UV *texture, uint32 *ordering, uint32 **cursor, uint32 blend, uint32 *limit)
{
    FUNCTION_MARKER(0x8002A47C, "SCUS_942.49");
    if (limit - *cursor <= 12)
        return 0;
    sub_8005B8D4();
    MATRIX matrix = {0};
    VECTOR translated;
    sint32 flags;
    RotTrans((SVECTOR *)psx_addr(position, sizeof(SVECTOR)), &translated, &flags);
    matrix.t[0] = translated.vx;
    matrix.t[1] = translated.vy;
    matrix.t[2] = translated.vz;
    uint32 negative_width = 0 - width;
    sint32 left = (sint32)(negative_width + (negative_width >> 31)) >> 1;
    sint32 right = (sint32)(width + (width >> 31)) >> 1;
    uint32 negative_height = 0 - height;
    sint32 top = (sint32)(negative_height + (negative_height >> 31)) >> 1;
    sint32 bottom = (sint32)(height + (height >> 31)) >> 1;
    SVECTOR corners[4] = {0};
    corners[0].vx = left;
    corners[0].vy = top;
    corners[1].vx = right;
    corners[1].vy = top;
    corners[2].vx = left;
    corners[2].vy = bottom;
    corners[3].vx = right;
    corners[3].vy = bottom;
    matrix.m[0][0] = 4096;
    matrix.m[1][1] = 4096;
    matrix.m[2][2] = 4096;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    sint32 projection;
    uint32 *packet = *cursor;
    sint32 xy[4];
    sint32 depth = RotTransPers4(corners, corners + 1, corners + 2, corners + 3, &xy[0], &xy[1], &xy[2], &xy[3], &projection, &flags);
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[2 + 2 * i] = (uint32)xy[i];
    }
    uint32 result = 1;
    if (depth >= 9)
    {
        packet[1] = color;
        packet[3] = texture->first | ((uint32)texture->clut << 16);
        packet[5] = texture->second | ((uint32)texture->page << 16);
        packet[7] = (packet[7] & 0xFFFF0000u) | texture->third;
        packet[9] = (packet[9] & 0xFFFF0000u) | texture->fourth;
        setlen(packet, 9);
        setcode(packet, 0x2C);
        if (blend)
        {
            packet[5] &= 0xFF9FFFFFu;
            if (blend != 4)
                packet[5] |= blend << 21;
            setSemiTrans(packet, 1);
        }
        AddPrim(ordering, packet);
        *cursor = packet + 10;
        result = gpu_packet_link((uintptr)*cursor);
    }
    sub_8005B978();
    return result;
}

/* Original SCUS_942.49 0x8002FAF8, complete MIPS and pseudocode reviewed */
uint32 sub_8002FAF8(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002FAF8, "SCUS_942.49");
    uint32 angular_speed = r_u32(object + 44);
    if (angular_speed <= 0x1FFFFF)
        w_u32(object + 44, angular_speed + 16384);
    SVECTOR rotation = {0};
    rotation.vy = r_u16(object + 36);
    uint32 rotation_address = draft_local_address(&rotation, sizeof(rotation));
    sub_8005C5F4(rotation_address, object);
    angular_speed = r_u32(object + 44);
    uint32 angle = r_u16(object + 36) + ((angular_speed + 2048) >> 12);
    uint16 wrapped_angle = angle;
    w_u16(object + 36, angle);
    if (wrapped_angle > 4096)
        w_u16(object + 36, angle - 4096);
    sint32 coefficient = r_s16(object + 4);
    sint32 magnitude = coefficient < 0 ? -coefficient : coefficient;
    uint32 red = (magnitude - 1) / 16;
    coefficient = r_s16(object + 16);
    magnitude = coefficient < 0 ? -coefficient : coefficient;
    uint32 green = (magnitude - 1) / 16;
    uint32 products[9];
    coefficient = r_s16(object);
    uint32 scale = r_u32(object + 40);
    products[0] = coefficient * scale;
    for (uint32 index = 1; index < 6; ++index)
    {
        products[index] = r_s16(object + index * 2) * scale;
    }
    coefficient = r_s16(object + 12);
    scale = r_u32(object + 40);
    products[6] = coefficient * scale;
    w_u32(object + 80, (red << 16) | (green << 8));
    w_u16(object, (products[0] + 2048) >> 12);
    products[7] = r_s16(object + 14) * scale;
    for (uint32 index = 1; index < 5; ++index)
    {
        w_u16(object + index * 2, (products[index] + 2048) >> 12);
    }
    products[8] = r_s16(object + 16) * scale;
    uint16 age = r_u16(object + 34) + 1;
    w_u16(object + 10, (products[5] + 2048) >> 12);
    w_u16(object + 34, age);
    for (uint32 index = 6; index < 9; ++index)
    {
        w_u16(object + index * 2, (products[index] + 2048) >> 12);
    }
    if (age >= 181)
    {
        effect_remove_proxies(object);
        return object_request_removal(object);
    }
    scale = r_u32(object + 40);
    if (scale < 0x7F80)
        w_u32(object + 40, scale + 128);
    effect_clear_hits(object);
    uint32 enhanced = cheat_enabled(12);
    sint32 limit = enhanced ? 19998 : 9999;
    uint32 step = enhanced ? 80 : 40;
    sint32 volume = r_s16(object + 74);
    uint32 next_volume = r_u16(object + 74) + step;
    if (volume < limit)
    {
        sint32 sound = r_s16(object + 72);
        w_u16(object + 74, next_volume);
        GAME_OBJECT *handle = sound_find(object, sound);
        if (handle)
            return sound_set_pitch(handle, r_s16(object + 74));
        return 0;
    }
    return next_volume;
}

/* Original SCUS_942.49 0x8002D110, complete MIPS and pseudocode reviewed */
uint32 sub_8002D110(void)
{
    FUNCTION_MARKER(0x8002D110, "SCUS_942.49");
    uint32 minimum = 0x7FFFFFFF;
    uint32 maximum = 0;
    for (uint32 row = 0; row < 24; ++row)
    {
        uint32 first = r_u32(0x8008A6A8 + row * 4);
        uint32 mask = (sint32)first >> 31;
        uint32 magnitude = (first ^ mask) - mask;
        if (magnitude < minimum)
            minimum = magnitude;
        if (magnitude > maximum)
            maximum = magnitude;
        uint32 second = r_u32(0x8008A920 + row * 4);
        mask = (sint32)second >> 31;
        magnitude = (second ^ mask) - mask;
        if (magnitude < minimum)
            minimum = magnitude;
        if (magnitude > maximum)
            maximum = magnitude;
    }
    uint32 step = (maximum - minimum) / 6;
    for (uint32 i = 0; i < 6; ++i)
        w_u32(0x8008A690 + i * 4, (i + 1) * step);
    for (uint32 bucket = 0; bucket < 5; ++bucket)
    {
        uint32 threshold = 0x8008A690 + bucket * 4;
        for (;;)
        {
            uint32 count = 0;
            uint32 lower = 0;
            for (uint32 row = 0; row < 24; ++row)
            {
                uint32 duplicate = 0;
                for (uint32 column = 0; column < 2; ++column)
                {
                    uint32 source = column ? 0x8008A6A8 : 0x8008A920;
                    uint32 value = r_u32(source + row * 4);
                    uint32 mask = (sint32)value >> 31;
                    uint32 magnitude = (value ^ mask) - mask;
                    lower = bucket ? r_u32(threshold - 4) : 0;
                    uint32 upper = r_u32(threshold);
                    if (magnitude < upper && lower < magnitude)
                    {
                        for (uint32 i = 0; i < count; ++i)
                        {
                            if (r_u32(0x8008A490 + i * 4) == magnitude)
                            {
                                duplicate = 1;
                                break;
                            }
                        }
                        if (!duplicate)
                        {
                            w_u32(0x8008A490 + count * 4, magnitude);
                            ++count;
                        }
                    }
                }
            }
            if (count < 9)
                break;
            uint32 upper = r_u32(threshold);
            uint32 difference = upper - lower;
            sint32 half = (sint32)(difference + (difference >> 31)) >> 1;
            w_u32(threshold, upper - (uint32)half);
        }
    }
    return 0;
}

/* Unverified decompiler-derived draft */
uint32 sub_8003992C(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x8003992C, "SCUS_942.49");
    uint32 kind = payload[2];
    uint32 point = payload[0];
    uint32 velocity = payload[1];
    w_u8(object + 27, kind);
    sint32 random = match_random();
    kind = r_u8(object + 27);
    if ((uint32)kind >= terrain.material_count)
        draft_unimplemented("Invalid surface material");
    sint32 divisor = terrain.materials[kind].falling.frame_count;
    sint32 frame = divisor ? random % divisor : random;
    kind = r_u8(object + 27);
    w_u8(object + 6, frame);
    const SURFACE_EFFECT *type = &terrain.materials[kind].falling;
    sint32 count = type->frame_count;
    uint32 timer = 0xFFFFFFFF;
    if (count >= 2)
        timer = type->delay;
    w_u8(object + 7, timer);
    random = match_random();
    w_u8(object + 26, random % 2);
    sub_8003983C(object);
    uint32 x = r_u32(point);
    uint32 y = r_u32(point + 4);
    uint32 z = r_u32(point + 8);
    w_u16(object, x);
    w_u16(object + 2, y);
    w_u16(object + 4, z);
    sub_80014AD4((uint16 *)psx_addr(object + 8, 6), (const uint32 *)psx_addr(velocity, 12), 8738, 18);
    sub_80014A3C((uint16 *)psx_addr(object + 8, 6), (const uint16 *)psx_addr(object + 8, 6), 2048, 12);
    uint32 length = sub_80013D64((const uint32 *)psx_addr(velocity, 12));
    uint32 scaled = (sint32)(1365 * length + 2048) >> 12;
    uint32 value = -((sint32)(136 * scaled + 2048) >> 12);
    w_u16(object + 10, value);
    if ((sint16)value < -24)
        w_u16(object + 10, -24);
    random = match_random();
    sint32 base_size = (sint32)((length << 6) + 2048) >> 12;
    value = base_size + random % 16 - 8;
    w_u16(object + 22, value);
    if ((sint16)value < 16)
        w_u16(object + 22, 16);
    else if ((sint16)value >= 33)
        w_u16(object + 22, 32);
    random = match_random();
    value = base_size + random % 16 - 8;
    w_u16(object + 14, value);
    if ((sint16)value < 16)
        w_u16(object + 14, 16);
    else if ((sint16)value >= 33)
        w_u16(object + 14, 32);
    w_u8(object + 31, 44);
    x = r_u32(point);
    z = r_u32(point + 8);
    uint32 color = world_sample_light(x, z);
    color = (color << 4) + color;
    w_u8(object + 28, color);
    w_u8(object + 29, color);
    w_u8(object + 30, color);
    x = r_u32(point);
    y = r_u32(point + 4);
    z = r_u32(point + 8);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    return object - 20;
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
        if (start < 24 || end > bytes || start > end || (start & 3))
            draft_unimplemented("Invalid CAR model offsets");
        if (start == end)
        {
            if (!lod)
                draft_unimplemented("Missing CAR base model");
            continue;
        }
        uint32 length = end - start;
        if (length < 8)
            draft_unimplemented("Truncated CAR model");
        uint8 *block = car->data + start;
        uint32 geometry, order;
        memcpy(&geometry, block, sizeof(geometry));
        memcpy(&order, block + 4, sizeof(order));
        if (geometry < 8 || (geometry & 3) || geometry + 36ULL > order || order > length)
            draft_unimplemented("Invalid CAR geometry");
        VEHICLE_MODEL *model = &car->models[lod];
        const VEHICLE_GEOMETRY *header = (const VEHICLE_GEOMETRY *)(block + geometry);
        uint64 size = 36ULL + header->group_count * 24ULL + header->face_count * 20ULL + header->vertex_count * 8ULL;
        if (size > order - geometry || 20ULL + 16ULL * header->group_count > length - order)
            draft_unimplemented("Truncated CAR geometry");
        model->geometry = header;
        model->groups = (VEHICLE_GROUP *)(block + geometry + 36);
        model->faces = (VEHICLE_FACE *)(model->groups + header->group_count);
        model->vertices = (const SVECTOR *)(model->faces + header->face_count);
        model->order = block + order;
        for (uint32 i = 0; i < header->group_count; ++i)
        {
            for (uint32 j = 0; j < 2; ++j)
            {
                const VEHICLE_MESH_RANGE *range = &model->groups[i].ranges[j];
                if (range->first_face < 0 || range->face_count < 0 || range->first_vertex < 0 || range->vertex_count < 0 ||
                    (uint32)(range->first_face + range->face_count) > header->face_count ||
                    (uint32)(range->first_vertex + range->vertex_count) > header->vertex_count)
                    draft_unimplemented("Invalid CAR mesh range");
            }
        }
        for (uint32 i = 0; i < header->face_count; ++i)
        {
            VEHICLE_FACE *face = &model->faces[i];
            uint32 clut = face->clut;
            face->clut = (uint16)sub_8005AD74(((clut & 63) << 4) + dx, (clut >> 6) + dy);
            uint32 page = face->page;
            uint32 page_x = (page << 6) & 0x7C0;
            uint32 page_y = ((page << 4) & 0x100) | ((page >> 2) & 0x200);
            uint32 shifted_y = page_y + dy;
            face->page = (uint16)((page & 0x1E0) | ((shifted_y & 0x100) >> 4) | (((page_x + dx) & 0x3FF) >> 6) | ((shifted_y & 0x200) << 2));
            uint32 du = page_x + dx - ((face->page << 6) & 0x7C0);
            uint32 dv = shifted_y - (((face->page << 4) & 0x100) | ((face->page >> 2) & 0x200));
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

/* Unverified decompiler-derived draft */
uint32 sub_80038C00(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x80038C00, "SCUS_942.49");
    uint32 position = payload[0];
    sint32 size = (sint32)payload[1];
    uint32 kind = payload[2];
    uint32 x = r_u32(position);
    uint32 y = r_u32(position + 4);
    uint32 z = r_u32(position + 8);
    w_u16(object, x);
    w_u16(object + 2, y);
    w_u16(object + 4, z);
    x = r_u32(position);
    z = r_u32(position + 8);
    uint32 color = world_sample_light(x, z);
    color = (color << 4) + color;
    w_u8(object + 16, color);
    w_u8(object + 17, color);
    w_u8(object + 18, color);
    w_u16(object + 8, size);
    if ((sint16)size < 128)
        w_u16(object + 8, 128);
    sint32 height = size / 4;
    w_u16(object + 10, height);
    if ((sint16)height < 512)
        w_u16(object + 10, 512);
    if (r_s16(object + 8) >= 769)
        w_u16(object + 8, 768);
    if (r_s16(object + 10) >= 1281)
        w_u16(object + 10, 1280);
    sint32 growth = size / 8 + 40;
    w_u16(object + 14, growth);
    if ((sint16)growth >= 161)
        w_u16(object + 14, 160);
    w_u8(object + 13, kind);
    sint32 random = match_random();
    kind = r_u8(object + 13);
    if ((uint32)kind >= terrain.material_count)
        draft_unimplemented("Invalid surface material");
    sint32 frame_count = terrain.materials[kind].expanding.frame_count;
    sint32 frame = frame_count ? random % frame_count : random;
    kind = r_u8(object + 13);
    w_u8(object + 6, frame);
    const SURFACE_EFFECT *type = &terrain.materials[kind].expanding;
    sint32 count = type->frame_count;
    uint32 timer = 0xFFFFFFFF;
    if (count >= 2)
        timer = type->delay;
    w_u8(object + 7, timer);
    random = match_random();
    w_u8(object + 12, random % 2);
    sub_80038B10(object);
    sint32 sound_count = type->sound_count;
    if (sound_count > 0)
    {
        sint32 first_sound = type->first_sound;
        random = match_random();
        sint32 sound = first_sound + random % sound_count;
        y = r_u32(position + 4);
        z = r_u32(position + 8);
        x = r_u32(position);
        object_create(22, &(const SOUND_SPAWN){.sample = (uint32)sound, .flags = 2, .position = {x, y, z}});
    }
    x = r_u32(position);
    y = r_u32(position + 4);
    z = r_u32(position + 8);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    return object - 20;
}

/* Unverified decompiler-derived draft */
uint32 menu_draw_label(const char *text, uint32 x, uint32 y, uint32 item, uint32 selected, uint32 button_mask, uint32 enabled, const HUD_FONT *font)
{
    FUNCTION_MARKER(0x8004D628, "SCUS_942.49");
    uint32 red;
    uint32 green;
    uint32 blue;
    uint32 pressed = 0;
    uint32 shadow;
    uint32 flags;

    if (item != selected)
    {
        red = terrain.environment.text.red;
        green = terrain.environment.text.green;
        blue = terrain.environment.text.blue;
        return hud_draw_text(text, font, x, y, &frame_render.draw->layers[1], 18, red, green, blue, 1, 1);
    }
    {
        uint32 mode = match_settings.flow.display_mode;
        uint32 phase = menu_state.label_phase;
        uint32 sine;
        uint32 factor;
        uint32 product;
        if (mode == 2)
            phase += 409;
        else
            phase += 273;
        menu_state.label_phase = phase;
        sine = sub_8005AF24(phase);
        factor = (sint32)sine / 2 + 4096;
        product = terrain.environment.text.red * factor;
        red = (sint32)product >> 12;
        product = terrain.environment.text.green * factor;
        green = (sint32)product >> 12;
        product = terrain.environment.text.blue * factor;
        blue = (sint32)product >> 12;
    }
    if (enabled)
    {
        uint32 controller = menu_controller;
        uint32 buttons = pad_inputs[controller].buttons;
        if ((buttons & (uint16)button_mask) != 0)
            pressed = selected != 0xFFFFFFFF;
    }
    if (pressed)
    {
        x += 1;
        y += 1;
        shadow = 0;
        flags = 2;
    }
    else
    {
        x -= 2;
        y -= 2;
        shadow = 3;
        flags = 18;
    }
    return hud_draw_text(text, font, x, y, &frame_render.draw->layers[1], flags, red, green, blue, shadow, shadow);
}

/* Claim a trigger when the vehicle intersects its selected box face */
uint32 vehicle_try_drill_contact(GAME_OBJECT *vehicle, GAME_OBJECT *target)
{
    FUNCTION_MARKER(0x800220D4, "SCUS_942.49");
    if (r_s32(target + 4392) <= 0)
        return 0;
    GAME_OBJECT *owner = target->vehicle.drill_target;
    if (owner)
        return owner == vehicle ? 3 : 0;
    sint32 maximum_x = target->vehicle.bounds.maximum[0];
    sint32 maximum_y = target->vehicle.bounds.maximum[1];
    sint32 minimum_x = target->vehicle.bounds.minimum[0];
    sint32 maximum_z = target->vehicle.bounds.maximum[2];
    sint32 minimum_z = target->vehicle.bounds.minimum[2];
    sint32 minimum_y = target->vehicle.bounds.minimum[1];
    sint16 sum_x = maximum_x + minimum_x;
    sint16 sum_y = maximum_y + minimum_y;
    sint16 sum_z = maximum_z + minimum_z;
    SVECTOR midpoint = {0};
    midpoint.vx = sum_x / 2;
    midpoint.vy = sum_y / 2;
    midpoint.vz = sum_z / 2;
    MATRIX inverse = {0};
    TransposeMatrix((MATRIX *)psx_addr(target + 1536, sizeof(MATRIX)), &inverse);
    uint32 vehicle_x = r_u32(vehicle + 1580);
    uint32 vehicle_y = r_u32(vehicle + 1584);
    uint32 target_x = r_u32(target + 1556);
    uint32 vehicle_z = r_u32(vehicle + 1588);
    uint32 target_y = r_u32(target + 1560);
    uint32 target_z = r_u32(target + 1564);
    SVECTOR relative = {0};
    relative.vx = vehicle_x - target_x;
    relative.vy = vehicle_y - target_y;
    relative.vz = vehicle_z - target_z;
    VECTOR rotated = {0};
    ApplyMatrix(&inverse, &relative, &rotated);
    VECTOR direction = {0};
    direction.vx = (uint32)rotated.vx - midpoint.vx;
    direction.vy = (uint32)rotated.vy - midpoint.vy;
    direction.vz = (uint32)rotated.vz - midpoint.vz;
    VectorNormal(&direction, &direction);
    VECTOR intersection = {0};
    sint16 face = vehicle_intersect_box(&midpoint.vx, (const uint32 *)&direction.vx, target->vehicle.bounds.minimum, target->vehicle.bounds.maximum, (uint32 *)&intersection.vx);
    if (face != 2)
        return 0;
    target->vehicle.drill_target = vehicle;
    return 3;
}

/* Unverified decompiler-derived draft */
uint32 sub_80030F2C(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80030F2C, "SCUS_942.49");
    if (r_u8(object + 321) == 1)
        sub_8002E2D4(object, ordering_table, cursor, end);
    uint32 result = r_u16(object + 110);
    if (result)
        return result;
    const EFFECT_ANIMATION *sprite = &terrain.effect_sprites[0];
    sint32 width = sprite->width;
    sint32 height = sprite->height;
    const WORLD_UV *sprite_texture = sprite->frames[0];
    billboard_draw_sprite(object + 8, width, height, 0xA00000, sprite_texture, ordering_table, cursor, 1, end);
    sub_8005B8D4();
    uint32 matrix[8];
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B614(view, object + 116, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 frame = r_u8(object + 329);
    const WORLD_UV *texture = terrain.effect_animations[3].frames[frame];
    SVECTOR vertices[4] = {{-70, 0, -400, 0}, {70, 0, -400, 0}, {-70, 0, 0, 0}, {70, 0, 0, 0}};
    billboard_draw_quad(vertices, 0xA00000, texture, ordering_table, cursor, 1, end, 64);
    vertices[3].vx = 0;
    vertices[2].vx = 0;
    vertices[1].vx = 0;
    vertices[0].vx = 0;
    vertices[2].vy = 70;
    vertices[0].vy = 70;
    vertices[3].vy = -70;
    vertices[1].vy = -70;
    billboard_draw_quad(vertices, 0xA00000, texture, ordering_table, cursor, 1, end, 64);
    sub_8005B978();
    result = r_u8(object + 335);
    if (result)
        return sub_8002E6CC(object, ordering_table, cursor, end);
    return result;
}

/* Unverified decompiler-derived draft */
uint32 billboard_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80035F60u, "SCUS_942.49");
    const BILLBOARD_RECORD *record = object->billboard.record;
    if (record->mode == 2)
        return billboard_draw_quad(record->vertices, record->color, record->uv, ordering_table, cursor, record->blend, end, 0);
    SVECTOR vertices[4] = {{0}};
    sint32 width = object->billboard.width;
    vertices[0].vx = vertices[2].vx = (sint16)(-width / 2);
    vertices[1].vx = vertices[3].vx = (sint16)(width / 2);
    sint32 height = object->billboard.height;
    vertices[0].vy = vertices[1].vy = (sint16)(-height / 2);
    vertices[2].vy = vertices[3].vy = (sint16)(height / 2);
    sub_8005B8D4();
    SVECTOR position = {0};
    MATRIX matrix = {0};
    VECTOR translated;
    sint32 flags;
    position.vx = object->position[0];
    position.vy = object->position[1];
    position.vz = object->position[2];
    RotTrans(&position, &translated, &flags);
    matrix.t[0] = translated.vx;
    matrix.t[1] = translated.vy;
    matrix.t[2] = translated.vz;
    matrix.m[0][0] = 4096;
    matrix.m[1][1] = 4096;
    matrix.m[2][2] = 4096;
    if (match_settings.pause_player == 0u && record->mode == 1u)
    {
        billboard_advance_angle(object, &position);
        sint32 angle = object->billboard.angle;
        RotMatrixZ(angle, &matrix);
    }
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    uint32 result = billboard_draw_quad(vertices, record->color, record->uv, ordering_table, cursor, record->blend, end, 0);
    sub_8005B978();
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_80034560(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x80034560, "SCUS_942.49");
    w_u32(object, payload[0]);
    uint32 lifetime = payload[1];
    uint32 owner = r_u32(object);
    w_u32(object + 104, lifetime);
    uint32 radius = payload[3];
    uint32 position = payload[2];
    w_u32(object + 112, radius);
    w_u32(object + 116, payload[4]);
    uint32 mode = payload[5];
    w_u32(object + 4, 0);
    w_u32(object + 120, mode);
    if (owner)
    {
        for (uint32 offset = 0; offset < 32; offset += 16)
        {
            uint32 first = r_u32(owner + 1536 + offset);
            uint32 second = r_u32(owner + 1540 + offset);
            uint32 third = r_u32(owner + 1544 + offset);
            uint32 fourth = r_u32(owner + 1548 + offset);
            w_u32(object + 8 + offset, first);
            w_u32(object + 12 + offset, second);
            w_u32(object + 16 + offset, third);
            w_u32(object + 20 + offset, fourth);
        }
        uint32 x = r_u32(owner + 1556);
        uint32 y = r_u32(owner + 1560);
        uint32 z = r_u32(owner + 1564);
        w_u16(object - 20, x);
        w_u16(object - 18, y);
        w_u16(object - 16, z);
        uint32 sound = owner->vehicle.profile->special_sample;
        uint32 voice = object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = owner, .pitch = 1558});
        w_u32(object + 4, voice);
    }
    else
    {
        w_u32(object + 12, 0);
        w_u32(object + 20, 0);
        w_u32(object + 8, 4096);
        w_u32(object + 16, 4096);
        w_u16(object + 24, 4096);
        sint16 x = r_s16(position);
        sint16 y = r_s16(position + 2);
        sint16 z = r_s16(position + 4);
        w_u16(object - 20, x);
        w_u16(object - 18, y);
        w_u16(object - 16, z);
        object_create(22, &(const SOUND_SPAWN){.sample = 26, .flags = 0});
        frame_render.flash_red = (uint8)(255);
        frame_render.flash_green = (uint8)(255);
        frame_render.flash_blue = (uint8)(255);
        frame_render.flash_enabled = 1;
    }
    for (uint32 index = 0; index < 16; ++index)
        w_u32(object + 100 - (index << 2), 0);
    w_u16(object + 124, -80);
    w_u16(object + 126, -80);
    w_u16(object + 128, 0);
    w_u16(object + 132, 80);
    w_u16(object + 134, -80);
    w_u16(object + 136, 0);
    w_u16(object + 140, -80);
    w_u16(object + 142, 80);
    w_u16(object + 144, 0);
    w_u16(object + 148, 80);
    w_u16(object + 150, 80);
    w_u16(object + 152, 0);
    mode = r_u32(object + 120);
    w_u16(object + 160, 0);
    w_u16(object + 162, 0);
    uint32 beam = object_create(24, (const uint32[]){object, 0, mode});
    w_u32(object + 40, beam);
    w_u16(object + 156, 1);
    w_u32(object + 108, 0);
    return 1;
}

/* Original SCUS_942.49 0x80032720, complete MIPS and pseudocode reviewed */
uint32 sub_80032720(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x80032720, "SCUS_942.49");
    /* Retain both reads in each aligned LWL/LWR pair */
    r_u32(0x80089768);
    uint32 xy = r_u32(0x80089768);
    r_u32(0x8008976C);
    uint32 zp = r_u32(0x8008976C);
    SVECTOR seed;
    seed.vx = xy;
    seed.vy = xy >> 16;
    seed.vz = zp;
    seed.pad = zp >> 16;
    MATRIX matrix = {0};
    SVECTOR position = {0};
    SVECTOR offset = {0};
    uint32 matrix_address = draft_local_address(&matrix, sizeof(matrix));
    uint32 position_address = draft_local_address(&position, sizeof(position));
    uint32 seed_address = draft_local_address(&seed, sizeof(seed));
    uint32 offset_address = draft_local_address(&offset, sizeof(offset));
    GAME_OBJECT *target = vehicle_aim_weapon(mode, vehicle, &matrix);
    sub_80026B88(vehicle, 2, &position);
    sub_8005BB84(vehicle + 1536, seed_address, offset_address);
    offset.vx += position.vx;
    offset.vy += position.vy;
    offset.vz += position.vz;
    object_create(8, (const uint32[]){3, 3, vehicle, target, offset_address, matrix_address, mode});
    object_create(8, (const uint32[]){15, 19, vehicle, target, position_address, matrix_address, mode});
    sub_80026B88(vehicle, 0, &position);
    object_create(8, (const uint32[]){15, 20, vehicle, target, position_address, matrix_address, mode});
    sub_80026B88(vehicle, 1, &position);
    object_create(8, (const uint32[]){15, 20, vehicle, target, position_address, matrix_address, mode});
    uint32 sound = vehicle->vehicle.profile->special_sample;
    return object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 5, .owner = vehicle, .pitch = 1200});
}

void sub_800343BC(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x800343BC, "SCUS_942.49");
    uint32 matrix[8];
    SVECTOR corners[4] = {0};
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sub_8005B8D4();
    sub_8005B614(view, object, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    uint32 index = 1;
    uint32 count = r_u16(object + 88);
    if (index < count)
    {
        do
        {
            uint32 point = object + 88 + 8 * index;
            sint32 first_x = r_s16(point);
            sint32 first_y = r_s16(point + 2);
            sint32 first_z = r_s16(point + 4);
            corners[0].vx = first_x;
            corners[0].vy = first_y;
            corners[0].vz = first_z;
            corners[1].vx = (sint16)(uint16)(first_x + (index == 1 ? 0 : 32));
            corners[1].vy = first_y;
            corners[1].vz = first_z;
            sint32 second_x = r_s16(point + 8);
            sint32 second_y = r_s16(point + 10);
            sint32 second_z = r_s16(point + 12);
            corners[2].vx = second_x;
            corners[2].vy = second_y;
            corners[2].vz = second_z;
            corners[3].vx = (sint16)(uint16)(second_x + 32);
            corners[3].vy = second_y;
            corners[3].vz = second_z;
        const WORLD_UV *texture = terrain.effect_sprites[3].frames[0];
            billboard_draw_quad(corners, 0x808080, texture, ordering_table, cursor, 1, end, 200);
            count = r_u16(object + 88);
            ++index;
        } while (index < count);
    }
    sub_8005B978();
}

/* Unverified decompiler-derived draft */
uint32 sub_800150FC(MATRIX *matrix, uint32 fixed_column, uint32 other_column)
{
    FUNCTION_MARKER(0x800150FCu, "SCUS_942.49");
    sint16 other[3], cross[3], fixed[3];
    uint32 remaining_column, component;

    if (fixed_column == 0u)
        remaining_column = other_column == 1u ? 2u : 1u;
    else if (fixed_column == 1u)
        remaining_column = other_column == 0u ? 2u : 0u;
    else if (fixed_column == 2u)
        remaining_column = other_column == 0u ? 1u : 0u;
    else
    {
        /* original callers pass fixed 1 or 2 and other 0 */
        draft_unimplemented("150FC fixed column outside original call contract");
        return 0u;
    }

    for (component = 0u; component < 3u; ++component)
        other[component] = matrix->m[component][other_column];
    for (component = 0u; component < 3u; ++component)
        fixed[component] = matrix->m[component][fixed_column];
    VectorNormalSS((SVECTOR *)fixed, (SVECTOR *)fixed);
    sub_80013EC8(fixed, other, cross);
    VectorNormalSS((SVECTOR *)cross, (SVECTOR *)cross);
    sub_80013EC8(cross, fixed, other);

    for (component = 0u; component < 3u; ++component)
        matrix->m[component][other_column] = other[component];
    for (component = 0u; component < 3u; ++component)
        matrix->m[component][remaining_column] = cross[component];
    for (component = 0u; component < 3u; ++component)
        matrix->m[component][fixed_column] = fixed[component];
    return (uint16)fixed[2];
}
