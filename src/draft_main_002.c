#include "game_draft_signatures.h"

/* Unverified drafts, pending guest buffers and original ABI integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_80089EF0 DRAFT_U32(0x80089EF0u)
#define dword_80089EF4 DRAFT_U32(0x80089EF4u)
#define dword_80089EF8 DRAFT_U32(0x80089EF8u)
#define dword_80089EFC DRAFT_U32(0x80089EFCu)
#define dword_80089F04 DRAFT_U32(0x80089F04u)
#define dword_80089F08 DRAFT_U32(0x80089F08u)

/* Unverified decompiler-derived draft */
void sub_800254A0(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x800254A0, "SCUS_942.49");
    uint32 viewer = frame_render.viewer;
    GAME_CAMERA *camera = &frame_render.cameras[viewer];
    if (camera->mode == 0 && camera->vehicle == object)
        return;
    if (r_u32(object + 64) != 0 && r_u32(object + 4100) == 0 && camera->vehicle != object)
        return;
    uint32 x = r_u32(object + 1556);
    uint32 y = r_u32(object + 1560);
    uint32 z = r_u32(object + 1564);
    w_u16(0x1F800000, x);
    w_u16(0x1F800002, y);
    w_u16(0x1F800004, z);
    xport_gte_write_data(0, r_u32(0x1F800000));
    xport_gte_write_data(1, r_u32(0x1F800004));
    xport_gte_execute(0x480012);
    sint32 camera_depth = (sint32)xport_gte_read_data(27);
    if (camera_depth <= 0)
        return;
    uint32 bucket_word = 4 * (camera_depth >> 4) - 96;
    if ((sint32)bucket_word < 0)
        bucket_word = 0;
    else
    {
        sint32 limit = (sint32)frame_render.ordering_count;
        if ((sint32)bucket_word >= limit)
            bucket_word = (uint32)limit - 1;
    }
    if (r_s16(object + 4118) != 0)
    {
        xport_gte_write_data(0, r_u32(object + 4112));
        xport_gte_write_data(1, r_u32(object + 4116));
        xport_gte_execute(0x480012);
        sint32 first_depth = (sint32)xport_gte_read_data(27);
        sint32 offset_x = r_s16(object + 1540);
        sint32 point_x = r_s16(object + 4112);
        sint32 offset_y = r_s16(object + 1546);
        sint32 point_y = r_s16(object + 4114);
        sint32 offset_z = r_s16(object + 1552);
        sint32 point_z = r_s16(object + 4116);
        w_u16(0x1F800002, point_y + offset_y / 64);
        w_u16(0x1F800004, point_z + offset_z / 64);
        w_u16(0x1F800000, point_x + offset_x / 64);
        xport_gte_write_data(0, r_u32(0x1F800000));
        xport_gte_write_data(1, r_u32(0x1F800004));
        xport_gte_execute(0x480012);
        sint32 second_depth = (sint32)xport_gte_read_data(27);
        uint32 sprite_bucket = bucket_word;
        if (first_depth < second_depth)
        {
            sprite_bucket = bucket_word + 1;
            sint32 limit = (sint32)frame_render.ordering_count;
            if ((sint32)sprite_bucket >= limit)
                sprite_bucket = (uint32)limit - 1;
        }
        const EFFECT_ANIMATION *sprite = &terrain.effect_sprites[6];
        sint32 width = sprite->width / 4;
        sint32 height = sprite->height / 4;
        const WORLD_UV *texture = sprite->frames[0];
        billboard_draw_ordered_sprite(object + 4112, width, height, 0x404040, texture, ordering_table + sprite_bucket, cursor, 1, end);
    }
    uint32 *ordering_entry = ordering_table + bucket_word;
    x = r_u32(object + 1556);
    viewer = frame_render.viewer;
    y = r_u32(object + 1560);
    const uint32 *camera_position = frame_render.cameras[viewer].position;
    uint32 camera_x = camera_position[0];
    z = r_u32(object + 1564);
    uint32 camera_y = camera_position[1];
    uint32 camera_z = camera_position[2];
    uint32 dx = x - camera_x;
    uint32 dy = y - camera_y;
    uint32 dz = z - camera_z;
    w_u32(0x1F800000, dx);
    w_u32(0x1F800004, dy);
    w_u32(0x1F800008, dz);
    sint32 distance = (sint32)sub_80015764(dx, dy, dz);
    uint32 lod = distance < 2048 ? 0 : distance < 8192 ? 1 : 2;
    sub_8005B8D4();
    uint32 phase = r_u32(object + 4072);
    uint32 model_matrix = object + 1536;
    if (phase != 0)
    {
        uint32 first = r_u32(object + 1536);
        uint32 second = r_u32(object + 1540);
        uint32 third = r_u32(object + 1544);
        w_u32(0x1F800080, first);
        w_u32(0x1F800084, second);
        w_u32(0x1F800088, third);
        first = r_u32(object + 1548);
        second = r_u32(object + 1552);
        third = r_u32(object + 1556);
        w_u32(0x1F80008C, first);
        w_u32(0x1F800090, second);
        w_u32(0x1F800094, third);
        first = r_u32(object + 1560);
        second = r_u32(object + 1564);
        w_u32(0x1F800098, first);
        w_u32(0x1F80009C, second);
        phase = r_u32(object + 4072) - 6;
        uint32 magnitude = (sint32)phase < 0 ? 0 - phase : phase;
        sint32 scaled_phase = (sint32)(magnitude << 12);
        sint64 product = (sint64)scaled_phase * 0x2AAAAAAB;
        sint32 scale = (product >> 32) - (scaled_phase >> 31);
        VECTOR scale_vector = {scale, scale, scale, 0};
        ScaleMatrixL((MATRIX *)psx_addr(0x1F800080, sizeof(MATRIX)), &scale_vector);
        model_matrix = 0x1F800080;
    }
    sub_8005B614(view, model_matrix, 0x1F800080);
    uint32 sample_sum = 0;
    uint32 point = object + 336;
    for (uint32 index = 0; index < 4; ++index)
    {
        sint32 sample_x = r_s16(point + 1604);
        sint32 sample_z = r_s16(point + 1608);
        point -= 112;
        sample_sum += world_sample_light(sample_x, sample_z);
    }
    uint32 scaled_sum = sample_sum * 255;
    uint32 light_adjustment = r_u32(object + 60);
    uint32 average = ((uint64)scaled_sum * 0x88888889) >> 37;
    uint32 base_light = ((average << 11) + 2048) >> 12;
    uint32 brightness = base_light + ((light_adjustment * base_light + 2048) >> 12);
    if (brightness < 32)
        brightness = 32;
    else if (brightness > 140)
        brightness = 140;
    uint32 state_1004 = r_u32(object + 4100);
    w_u32(object + 56, brightness);
    uint32 (*renderer)(uint32, uint32 *, uint32 **, uint32 *, uint32, uint32) = sub_80023F94;
    if (state_1004 != 0)
    {
        renderer = sub_80024648;
        if (r_u32(object + 64) != 0)
        {
            viewer = frame_render.viewer;
            camera = &frame_render.cameras[viewer];
            if (camera->vehicle != object)
                renderer = sub_80024DF0;
        }
    }
    if (lod == 2)
    {
        uint32 groups = r_u32(object + 44);
        renderer(groups, ordering_entry, cursor, end, object, lod);
    }
    else
    {
        VectorNormalS((VECTOR *)psx_addr(0x1F800000, 12), (SVECTOR *)psx_addr(0x1F800000, sizeof(SVECTOR)));
        sub_8005C5B4(object + 1536, 0x1F800008);
        uint32 rotation[5];
        for (uint32 index = 0; index < 5; ++index)
        {
            rotation[index] = r_u32(0x1F800008 + 4 * index);
        }
        for (uint32 index = 0; index < 5; ++index)
        {
            xport_gte_write_control(index, rotation[index]);
        }
        xport_gte_write_data(0, r_u32(0x1F800000));
        xport_gte_write_data(1, r_u32(0x1F800004));
        xport_gte_execute(0x486012);
        sint32 direction_x = (sint32)xport_gte_read_data(25);
        sint32 direction_y = (sint32)xport_gte_read_data(26);
        sint32 direction_z = (sint32)xport_gte_read_data(27);
        uint32 orientation = direction_y >= 0 ? 8 : 0;
        if (direction_z > 2048)
            orientation |= 2;
        else if (direction_z < -2047)
            orientation |= 6;
        else if (direction_z < 0)
            orientation |= 4;
        if (direction_x < 0)
            orientation |= 1;
        uint32 geometry = r_u32(object + 4 * lod);
        uint32 group_size = r_u32(geometry) + 1;
        uint32 groups = r_u32(object + 4 * lod + 36);
        groups += orientation * group_size;
        renderer(groups, ordering_entry, cursor, end, object, lod);
        if (lod == 0)
            sub_80025AC0(object, ordering_entry, cursor, end, view);
    }
    sub_8005B978();
}

/* Unverified decompiler-derived draft */
uint32 sound_mix_voices(void)
{
    FUNCTION_MARKER(0x80040F1C, "SCUS_942.49");

    typedef struct
    {
        GAME_OBJECT *sound;
        sint32 distance;
        VECTOR relative;
        GAME_CAMERA *listener;
    } SOUND_CANDIDATE;

    SOUND_CANDIDATE selected[24];
    GAME_OBJECT *previous_owners[24] = {0};
    uint8 key_status[24];
    VECTOR nearest_relative;
    VECTOR transformed;
    sint16 volumes[2];
    GAME_OBJECT *node = object_lists.sounds;
    uint32 count = 0;
    uint32 used = 0;
    uint32 index;

    /* todo: reconcile shared ApplyMatrixLV state at final integration */
    while (node)
    {
        GAME_OBJECT *sound = node;
        sint32 voice = sound->sound.voice;
        sint32 nearest_distance;
        GAME_CAMERA *nearest_listener = NULL;
        uint32 slot;
        /* omit invalid voices instead of indexing outside the 24 voice arrays */
        if (voice >= 24)
        {
            node = sound->next;
            continue;
        }
        if (voice >= 0)
            previous_owners[voice] = sound;
        if (sound->sound.flags & 3)
        {
            sint32 player = 0;
            nearest_distance = 0x7FFFFFFF;
            if ((sint32)match_settings.local_players > 0)
            {
                GAME_CAMERA *listener = frame_render.cameras;
                do
                {
                    uint32 x = sound->sound.position[0];
                    uint32 y = sound->sound.position[1];
                    uint32 listener_x = listener->position[0];
                    uint32 z = sound->sound.position[2];
                    uint32 listener_z = listener->position[2];
                    uint32 listener_y = listener->position[1];
                    uint32 dx = x - listener_x;
                    uint32 dz = z - listener_z;
                    uint32 dy = y - listener_y;
                    sint32 distance = sub_80015764(dx, dy, dz);
                    if (distance < nearest_distance)
                    {
                        nearest_distance = distance;
                        nearest_listener = listener;
                        nearest_relative.vx = dx;
                        nearest_relative.vy = dy;
                        nearest_relative.vz = dz;
                        nearest_relative.pad = 0;
                    }
                    ++listener;
                    ++player;
                } while (player < (sint32)match_settings.local_players);
            }
            /* a positional candidate needs its own listener and relative position */
            if (!nearest_listener)
            {
                node = sound->next;
                continue;
            }
        }
        else
        {
            nearest_distance = 0;
            nearest_listener = 0;
        }
        if (count < 24)
            slot = count++;
        else
        {
            sint32 farthest_distance = -1;
            uint32 farthest = 24;
            for (index = 0; index < count; ++index)
            {
                if (farthest_distance < selected[index].distance)
                {
                    farthest_distance = selected[index].distance;
                    farthest = index;
                }
            }
            if (nearest_distance >= farthest_distance || farthest == 24)
            {
                node = sound->next;
                continue;
            }
            slot = farthest;
        }
        selected[slot].sound = sound;
        selected[slot].distance = nearest_distance;
        selected[slot].listener = nearest_listener;
        /* nonspatial relative coordinates are never consumed */
        if (nearest_listener)
            selected[slot].relative = nearest_relative;
        node = sound->next;
    }
    /* include pending starts before the native mixer raises their envelope */
    spu_bind_key_status_guest(0, 0);
    SpuGetAllKeysStatus(key_status);
    for (index = 0; index < count; ++index)
    {
        SOUND_CANDIDATE *candidate = &selected[index];
        GAME_OBJECT *sound = candidate->sound;
        sint32 voice = sound->sound.voice;
        if (voice < 0 || voice >= 24)
            continue;
        if (key_status[voice] == 3 || !key_status[voice])
        {
            sub_80061574(0, 1 << voice);
            if (!sound_sample_loops(sound->sound.sample))
                object_request_removal(sound);
            else
                sound->sound.voice = -1;
            continue;
        }
        if (candidate->listener)
        {
            uint32 pitch;
            uint16 scale;
            ApplyMatrixLV(&candidate->listener->view, &candidate->relative, &transformed);
            scale = sound->sound.volume;
            sub_80040C04(candidate->distance, scale, transformed.vx, transformed.vz, &volumes[0], &volumes[1]);
            sound_set_voice_volume(sound->sound.voice, volumes[0], volumes[1]);
            if (sound->sound.flags & 3)
                pitch = sound_listener_pitch(candidate->listener, sound);
            else
                pitch = sound->sound.pitch;
            sound_set_voice_pitch(sound->sound.voice, pitch);
        }
        else
            sound_set_voice_volume(voice, 0x3FFF, 0x3FFF);
        used |= 1u << (sound->sound.voice & 31);
    }
    for (index = 0; index < count; ++index)
    {
        SOUND_CANDIDATE *candidate = &selected[index];
        GAME_OBJECT *sound = candidate->sound;
        if (sound->sound.voice < 0)
        {
            uint32 voice = 0;
            GAME_OBJECT *displaced;
            uint32 pitch;
            uint32 position;
            sint32 length;
            uint32 sample;
            while (voice < 24 && (used & (1 << voice)))
            {
                ++voice;
            }
            if (voice == 24)
                continue;
            sound->sound.voice = voice;
            displaced = previous_owners[voice];
            if (displaced)
                displaced->sound.voice = -1;
            if (candidate->listener)
            {
                uint16 scale;
                ApplyMatrixLV(&candidate->listener->view, &candidate->relative, &transformed);
                scale = sound->sound.volume;
                sub_80040C04(candidate->distance, scale, transformed.vx, transformed.vz, &volumes[0], &volumes[1]);
            }
            else
            {
                volumes[1] = 0x3FFF;
                volumes[0] = 0x3FFF;
            }
            if (sound->sound.flags & 3)
                pitch = sound_listener_pitch(candidate->listener, sound);
            else
                pitch = sound->sound.pitch;
            length = sound->sound.duration;
            if (length > 0)
                position = (sint32)(sound->sound.age << 12) / length;
            else
                position = 0;
            sample = sound->sound.sample;
            voice = sound->sound.voice;
            sound_play_at_offset(sample, position, voice, pitch, volumes[0], volumes[1]);
            used |= 1u << (sound->sound.voice & 31);
        }
    }
    return sub_80061574(0, ~used);
}

/* Unverified decompiler-derived draft */
uint32 menu_draw_choices(uint32 *ordering, const HUD_FONT *font, uint32 y, uint32 count, const char *const *strings, uint32 selected, uint32 flags)
{
    FUNCTION_MARKER(0x8004E4B8, "SCUS_942.49");
    MENU_PACKETS *packets = &frame_render.draw->menu;
    TILE *box = &packets->option_box;
    uint32 width = 0;

    for (uint32 index = 0; (sint32)index < (sint32)count; ++index)
    {
        uint32 measured = hud_text_width(font, strings[index]);
        if (flags & 1)
            width += measured;
        else if ((sint32)width < (sint32)measured)
            width = measured;
    }
    if (flags & 1)
        setWH(box, 9 + width + 7 * count, 8 + font->line_height);
    else
        setWH(box, 16 + width, 3 + count * (font->line_height + 5));
    if (flags & 2)
        y -= (box->h + 2) / 2;
    {
        uint32 box_width = (uint16)box->w;
        uint32 box_height = (uint16)box->h;
        uint32 left = -20 - box_width;
        if (-20 - box->w < 0)
            left = frame_render.view_width - 20 - box_width;
        uint32 top = (sint32)(y + box->h + 1) >= 202 ? 200 - box_height : y + 1;
        setXY0(box, left, top);
        TILE *shadow = &packets->option_shadow;
        setXY0(shadow, left + 5, top + 5);
        setWH(shadow, box_width + 2, box_height + 2);
        TILE *edges = packets->option_edges;
        setXY0(&edges[0], left - 1, top - 1);
        setWH(&edges[0], box_width + 2, 1);
        setXY0(&edges[1], left + box_width, top - 1);
        setWH(&edges[1], 1, box_height + 2);
        setXY0(&edges[2], left - 1, top + box_height);
        setWH(&edges[2], box_width + 2, 1);
        setXY0(&edges[3], left - 1, top - 1);
        setWH(&edges[3], 1, box_height + 2);
    }
    {
        uint32 mode = match_settings.flow.display_mode;
        uint32 phase = menu_state.option_phase;
        phase += mode == 2 ? 409 : 273;
        menu_state.option_phase = phase;
        uint32 sine = sub_8005AF24(phase);
        uint32 factor = (sint32)sine / 2 + 4096;
        uint32 pulse = 127 * factor;
        uint32 offset_x = 0;
        uint32 offset_y = 0;
        for (uint32 index = 0; (sint32)index < (sint32)count; ++index)
        {
            uint32 green = 40;
            uint32 red = 35;
            uint32 blue = 45;
            if (index == selected)
            {
                green = (sint32)pulse >> 12;
                red = green;
                blue = green;
            }
            sint32 left = box->p[0].x;
            sint32 top = box->p[0].y;
        const char *text = strings[index];
            hud_draw_text(text, font, left + offset_x + 8, top + offset_y + 4, ordering, 2, red, green, blue, 0, 0);
            if (flags & 1)
            {
                uint32 measured = hud_text_width(font, strings[index]);
                offset_x += 7 + measured;
            }
            else
                offset_y += 5 + font->line_height;
        }
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        AddPrim(ordering, &packets->option_edges[index]);
    }
    AddPrim(ordering, box);
    AddPrim(ordering, &packets->option_shadow);
    return *ordering;
}
