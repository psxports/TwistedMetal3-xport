#include "game.h"
#include "psx_spu.h"

uint32 proxy_initialize(GAME_OBJECT *object, const PROXY_SPAWN *spawn)
{
    FUNCTION_MARKER(0x8002886C, "SCUS_942.49");
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        object->position[axis] = spawn->position[axis];
    }
    object->proxy_owner = spawn->owner;
    object->radius = spawn->radius;
    return 1;
}

uint32 effect_create_proxies(GAME_OBJECT *owner, const sint16 *position)
{
    FUNCTION_MARKER(0x800288AC, "SCUS_942.49");
    EFFECT_CONTACTS *contacts = &owner->contacts;
    uint32 success = 1;
    contacts->hits = NULL;
    for (uint32 index = 0; index < 4; ++index)
    {
        PROXY_SPAWN spawn = {.owner = owner, .radius = 2949};
        spawn.position[0] = (sint16)(position[0] + (index < 2 ? 1024 : -1024));
        spawn.position[1] = position[1];
        spawn.position[2] = (sint16)(position[2] + (index == 0 || index == 3 ? 1024 : -1024));
        contacts->children[index] = object_create(16, &spawn);
        if (!contacts->children[index])
            success = 0;
    }
    if (!success)
    {
        for (uint32 index = 0; index < 4; ++index)
        {
            if (contacts->children[index])
                object_request_removal(contacts->children[index]);
        }
    }
    return success;
}

void effect_clear_hits(GAME_OBJECT *owner)
{
    FUNCTION_MARKER(0x80028B0C, "SCUS_942.49");
    HIT_TARGET *node = owner->contacts.hits;
    while (node)
    {
        HIT_TARGET *next = node->next;
        heap_release(node);
        node = next;
    }
    owner->contacts.hits = NULL;
}

uint32 effect_remove_proxies(GAME_OBJECT *owner)
{
    FUNCTION_MARKER(0x80028A3C, "SCUS_942.49");
    effect_clear_hits(owner);
    for (uint32 index = 0; index < 4; ++index)
    {
        object_request_removal(owner->contacts.children[index]);
    }
    return 0;
}

uint32 effect_record_hit(GAME_OBJECT *owner, GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80028A88, "SCUS_942.49");
    for (HIT_TARGET *node = owner->contacts.hits; node; node = node->next)
    {
        if (node->vehicle == vehicle)
            return 0;
    }
    HIT_TARGET *node = heap_allocate(8, sizeof(*node));
    if (!node)
        return 0;
    node->vehicle = vehicle;
    node->next = owner->contacts.hits;
    owner->contacts.hits = node;
    return 1;
}

uint32 proxy_collide(GAME_OBJECT *object, GAME_OBJECT *proxy)
{
    FUNCTION_MARKER(0x8004B384, "SCUS_942.49");
    GAME_OBJECT *owner = proxy->proxy_owner;
    uint32 radius_sum = object->radius + owner->radius;
    sint32 radius_squared = radius_sum * radius_sum;
    VECTOR delta = {0};
    VECTOR squared;
    delta.vx = object->position[0] - owner->position[0];
    delta.vy = object->position[1] - owner->position[1];
    delta.vz = object->position[2] - owner->position[2];
    Square0(&delta, &squared);
    if ((sint32)(squared.vx + (uint32)squared.vy + squared.vz) < radius_squared)
        objects_collide(object, owner);
    return 1;
}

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
        packet[3] = texture->first | (uint32)texture->clut << 16;
        packet[5] = texture->second | (uint32)texture->page << 16;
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
            packet[7] = packet[7] & 0xFFFF0000 | texture->third;
            packet[9] = packet[9] & 0xFFFF0000 | texture->fourth;
            xport_gte_execute(0x4B400006);
            uint32 sum = depths[index0] + depths[index1];
            sum += depths[index2];
            sum += depths[index3];
            depth = (sint32)sum >> 4;
            sint32 second_area = xport_gte_read_data(24);
            if (!double_sided && second_area > 0 && first_area <= 0 || depth < 41)
            {
                continue;
            }
            uint32 gray = primitive->gray;
            setRGB0(packet, gray, gray, gray);
            setcode(packet, opcode);
            packet[8] = screen3;
            size = 40;
        }
        else
        {
            uint32 depth0 = depths[index0];
            depth = (sint32)(depth0 + depths[index1] + depths[index2] + depth0) >> 4;
            sint32 area = xport_gte_read_data(24);
            packet[7] = packet[7] & 0xFFFF0000 | texture->third;
            if (!double_sided && area <= 0 || depth < 41)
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
        if (depth >= (sint32)frame_render.ordering_count)
            depth = frame_render.ordering_count - 1;
        uint32 *bucket = ordering_table + depth;
        setlen(packet, size == 40 ? 9 : 7);
        AddPrim(bucket, packet);
        packet += size / 4;
        *packet_pointer = packet;
    }
    return 1;
}

uint32 effect_draw_tinted_mesh(const EFFECT_MESH *mesh, uint32 color, uint32 *ordering_table, uint32 **packet_pointer, uint32 *packet_end)
{
    FUNCTION_MARKER(0x80029AB0, "SCUS_942.49");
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
        packet[3] = texture->first | (uint32)texture->clut << 16;
        packet[5] = texture->second | (uint32)texture->page << 16;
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
            packet[7] = packet[7] & 0xFFFF0000 | texture->third;
            packet[9] = packet[9] & 0xFFFF0000 | texture->fourth;
            xport_gte_execute(0x4B400006);
            uint32 sum = depths[index0] + depths[index1];
            sum += depths[index2];
            sum += depths[index3];
            depth = (sint32)sum >> 4;
            sint32 second_area = xport_gte_read_data(24);
            if (!double_sided && second_area > 0 && first_area <= 0 || depth < 41)
            {
                continue;
            }
            packet[1] = color;
            uint32 last_screen = screen3;
            setcode(packet, opcode);
            packet[8] = last_screen;
            size = 40;
        }
        else
        {
            uint32 depth0 = depths[index0];
            depth = (sint32)(depth0 + depths[index1] + depths[index2] + depth0) >> 4;
            sint32 area = xport_gte_read_data(24);
            packet[7] = packet[7] & 0xFFFF0000 | texture->third;
            if (!double_sided && area <= 0 || depth < 41)
            {
                continue;
            }
            packet[2] = screen0;
            packet[4] = screen1;
            uint32 last_screen = screen2;
            packet[1] = color;
            setcode(packet, opcode);
            packet[6] = last_screen;
            size = 32;
        }
        if (depth >= (sint32)frame_render.ordering_count)
            depth = frame_render.ordering_count - 1;
        uint32 *bucket = ordering_table + depth;
        setlen(packet, size == 40 ? 9 : 7);
        AddPrim(bucket, packet);
        packet += size / 4;
        *packet_pointer = packet;
    }
    return 1;
}

uint32 billboard_draw_sprite(const SVECTOR *position, uint32 width, uint32 height, uint32 color, const WORLD_UV *texture, uint32 *ordering_table, uint32 **cursor, uint32 blend, uint32 *end)
{
    FUNCTION_MARKER(0x8002A190, "SCUS_942.49");
    if (end - *cursor <= 12)
        return 0;
    PushMatrix();
    MATRIX matrix = {0};
    SVECTOR vertices[4] = {
        {0},
    };
    VECTOR output;
    sint32 projection_flags;
    sint32 projection_parameter, projection_status;
    SVECTOR point = *position;
    RotTrans(&point, &output, &projection_flags);
    for (uint32 i = 0; i < 3; ++i)
    {
        matrix.t[i] = xport_gte_read_data(25 + i);
    }
    uint32 negative_width = 0 - width;
    uint32 negative_height = 0 - height;
    sint16 left = (sint16)((sint32)(negative_width + (negative_width >> 31)) >> 1);
    sint16 right = (sint16)((sint32)(width + (width >> 31)) >> 1);
    sint16 top = (sint16)((sint32)(negative_height + (negative_height >> 31)) >> 1);
    sint16 bottom = (sint16)((sint32)(height + (height >> 31)) >> 1);
    vertices[0].vx = left;
    vertices[0].vy = top;
    vertices[1].vx = right;
    vertices[1].vy = top;
    vertices[2].vx = left;
    vertices[2].vy = bottom;
    vertices[3].vx = right;
    vertices[3].vy = bottom;
    matrix.m[0][0] = 4096;
    matrix.m[1][1] = 4096;
    matrix.m[2][2] = 4096;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    uint32 *packet = *cursor;
    sint32 xy[4];
    sint32 depth = RotTransPers4(vertices, vertices + 1, vertices + 2, vertices + 3, &xy[0], &xy[1], &xy[2], &xy[3], &projection_parameter, &projection_status);
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[2 + 2 * i] = xy[i];
    }
    uint32 result = 96;
    if (depth >= 9)
    {
        sint32 bucket_index = depth > 96 ? depth - 96 : 0;
        if (bucket_index >= (sint32)frame_render.ordering_count)
            bucket_index = (sint32)frame_render.ordering_count - 1;
        packet[1] = color;
        packet[3] = texture->first | (uint32)texture->clut << 16;
        packet[5] = texture->second | (uint32)texture->page << 16;
        packet[7] = packet[7] & 0xFFFF0000 | texture->third;
        packet[9] = packet[9] & 0xFFFF0000 | texture->fourth;
        setlen(packet, 9);
        setcode(packet, 0x2C);
        if (blend)
        {
            packet[5] &= 0xFF9FFFFF;
            if (blend != 4)
                packet[5] |= blend << 21;
            setSemiTrans(packet, 1);
        }
        AddPrim(ordering_table + bucket_index, packet);
        *cursor = packet + 10;
        result = gpu_packet_link((uintptr)*cursor);
    }
    PopMatrix();
    return result;
}

uint32 billboard_draw_ordered_sprite(SVECTOR *position, uint32 width, uint32 height, uint32 color, const WORLD_UV *texture, uint32 *ordering, uint32 **cursor, uint32 blend, uint32 *limit)
{
    FUNCTION_MARKER(0x8002A47C, "SCUS_942.49");
    if (limit - *cursor <= 12)
        return 0;
    PushMatrix();
    MATRIX matrix = {0};
    VECTOR translated;
    sint32 flags;
    RotTrans(position, &translated, &flags);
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
        packet[2 + 2 * i] = xy[i];
    }
    uint32 result = 1;
    if (depth >= 9)
    {
        packet[1] = color;
        packet[3] = texture->first | (uint32)texture->clut << 16;
        packet[5] = texture->second | (uint32)texture->page << 16;
        packet[7] = packet[7] & 0xFFFF0000 | texture->third;
        packet[9] = packet[9] & 0xFFFF0000 | texture->fourth;
        setlen(packet, 9);
        setcode(packet, 0x2C);
        if (blend)
        {
            packet[5] &= 0xFF9FFFFF;
            if (blend != 4)
                packet[5] |= blend << 21;
            setSemiTrans(packet, 1);
        }
        AddPrim(ordering, packet);
        *cursor = packet + 10;
        result = gpu_packet_link((uintptr)*cursor);
    }
    PopMatrix();
    return result;
}

uint32 billboard_draw_quad(const SVECTOR *vertices, uint32 color, const WORLD_UV *texture, uint32 *ordering_table, uint32 **cursor, uint32 blend, uint32 *end, uint32 depth_bias)
{
    FUNCTION_MARKER(0x8002A72C, "SCUS_942.49");
    if (end - *cursor <= 12)
        return 0;
    sint32 projection, flags;
    uint32 *packet = *cursor;
    sint32 xy[4];
    sint32 depth = RotTransPers4(vertices, vertices + 1, vertices + 2, vertices + 3, &xy[0], &xy[1], &xy[2], &xy[3], &projection, &flags);
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[2 + 2 * i] = xy[i];
    }
    if (depth < 9)
        return 1;
    uint32 difference = depth_bias - depth;
    sint32 bucket_index = 0 - (difference & (sint32)difference >> 31);
    if (bucket_index >= (sint32)frame_render.ordering_count)
        bucket_index = (sint32)frame_render.ordering_count - 1;
    packet[1] = color;
    packet[3] = texture->first | (uint32)texture->clut << 16;
    packet[5] = texture->second | (uint32)texture->page << 16;
    packet[7] = packet[7] & 0xFFFF0000 | texture->third;
    packet[9] = packet[9] & 0xFFFF0000 | texture->fourth;
    setlen(packet, 9);
    setcode(packet, 0x2C);
    if (blend)
    {
        packet[5] &= 0xFF9FFFFF;
        if (blend != 4)
            packet[5] |= blend << 21;
        setSemiTrans(packet, 1);
    }
    AddPrim(ordering_table + bucket_index, packet);
    *cursor = packet + 10;
    return gpu_packet_link((uintptr)*cursor);
}

uint32 draw_gouraud_quad(const SVECTOR *vertices, const uint32 *colors, uint32 *ordering_table, uint32 **cursor, uint32 semitransparent, uint32 *packet_end, uint32 depth_bias)
{
    FUNCTION_MARKER(0x8002A940, "SCUS_942.49");
    if (packet_end - *cursor <= 11)
        return 0;
    sint32 projection, flags;
    uint32 *packet = *cursor;
    sint32 xy[4];
    sint32 depth = RotTransPers4(vertices, vertices + 1, vertices + 2, vertices + 3, &xy[0], &xy[1], &xy[2], &xy[3], &projection, &flags);
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[2 + 2 * i] = xy[i];
    }
    if (depth < 9)
        return 1;
    uint32 delta = depth_bias - depth;
    uint32 bucket_word = 0 - (delta & (sint32)delta >> 31);
    if ((sint32)bucket_word >= (sint32)frame_render.ordering_count)
        bucket_word = frame_render.ordering_count - 1;
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[1 + 2 * i] = colors[i];
    }
    setlen(packet, 8);
    setcode(packet, 0x38);
    uint32 *bucket = ordering_table + bucket_word;
    setSemiTrans(packet, semitransparent);
    AddPrim(bucket, packet);
    packet += 9;
    if (semitransparent)
    {
        SetDrawMode1(packet, 0, match_settings.options.dither, 32);
        AddPrim(bucket, packet);
        packet += 2;
    }
    *cursor = packet;
    return gpu_packet_link((uintptr)packet);
}

uint32 draw_flat_quad(const SVECTOR *vertices, uint32 color, uint32 *ordering_table, uint32 **cursor, uint32 blend, uint32 *packet_end, uint32 depth_bias)
{
    FUNCTION_MARKER(0x8002ADAC, "SCUS_942.49");
    if (packet_end - *cursor <= 8)
        return 0;
    sint32 projection, flags;
    uint32 *packet = *cursor;
    sint32 xy[4];
    sint32 depth = RotTransPers4(vertices, vertices + 1, vertices + 2, vertices + 3, &xy[0], &xy[1], &xy[2], &xy[3], &projection, &flags);
    for (uint32 i = 0; i < 4; ++i)
    {
        packet[2 + i] = xy[i];
    }
    if (depth < 9)
        return 1;
    uint32 delta = depth_bias - depth;
    uint32 bucket_word = 0 - (delta & (sint32)delta >> 31);
    if ((sint32)bucket_word >= (sint32)frame_render.ordering_count)
        bucket_word = frame_render.ordering_count - 1;
    packet[1] = color;
    setlen(packet, 5);
    setcode(packet, 0x28);
    uint32 *bucket = ordering_table + bucket_word;
    setSemiTrans(packet, blend);
    AddPrim(bucket, packet);
    packet += 6;
    if (blend)
    {
        SetDrawMode1(packet, 0, match_settings.options.dither, blend == 4 ? 0 : (blend & 3) << 5);
        AddPrim(bucket, packet);
        packet += 2;
    }
    *cursor = packet;
    return gpu_packet_link((uintptr)packet);
}

uint32 draw_split_strip(const SVECTOR *corners, uint32 *ordering_table, uint32 **cursor, uint32 *end, const WORLD_UV *texture)
{
    FUNCTION_MARKER(0x80038118, "SCUS_942.49");
    SVECTOR segment[4] = {corners[0], corners[1], corners[2], corners[3]};
    uint32 vector[4] = {(uint32)(segment[0].vx - segment[1].vx), (uint32)(segment[0].vy - segment[1].vy), (uint32)(segment[0].vz - segment[1].vz), 0};
    if ((sint32)gte_vector_length(vector) / 2 < 513)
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
