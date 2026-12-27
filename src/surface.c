#include "game.h"
#include "psx_spu.h"

uint32 expanding_set_texture(GAME_OBJECT *object);
uint32 falling_set_texture(GAME_OBJECT *object);
uint32 skid_offset_vertex(SVECTOR *output, const SVECTOR *input, sint32 scale, uint32 shift);
uint32 skid_set_edge(SVECTOR *first, SVECTOR *second, const VECTOR *position, const SVECTOR *axis, uint32 width);
uint32 skid_set_start(GAME_OBJECT *object, const VECTOR *position, const SVECTOR *axis, uint32 width);
uint32 spray_set_texture(GAME_OBJECT *object);

uint32 skid_offset_vertex(SVECTOR *output, const SVECTOR *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x8001477C, "SCUS_942.49");
    sint32 components[3] = {input->vx, input->vy, input->vz};
    sint16 *values[3] = {&output->vx, &output->vy, &output->vz};
    uint32 high_shift = 32 - shift;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> (shift - 1 & 31);
        uint32 rounded = (low >> 1 | (uint32)(product >> 32) << (high_shift & 31)) + (low & 1);
        *values[index] = (sint16)(*values[index] + rounded);
    }
    return high_shift;
}

uint32 vehicle_queue_skid(GAME_OBJECT *vehicle, GAME_OBJECT *item)
{
    FUNCTION_MARKER(0x80018BF8, "SCUS_942.49");
    VEHICLE_STATE *state = &vehicle->vehicle;
    if (!state->skid_head)
        state->skid_head = item;
    else
        state->skid_tail->skid.next = item;
    state->skid_tail = item;
    item->skid.next = NULL;
    return ++state->skid_count;
}

uint32 skid_set_edge(SVECTOR *first, SVECTOR *second, const VECTOR *position, const SVECTOR *axis, uint32 width)
{
    FUNCTION_MARKER(0x80038398, "SCUS_942.49");
    SVECTOR center = {(sint16)position->vx, (sint16)position->vy, (sint16)position->vz};
    *first = center;
    skid_offset_vertex(first, axis, (sint32)width / 2, 12);
    *second = center;
    return skid_offset_vertex(second, axis, (sint32)(0 - width) / 2, 12);
}

uint32 skid_set_start(GAME_OBJECT *object, const VECTOR *position, const SVECTOR *axis, uint32 width)
{
    FUNCTION_MARKER(0x80038444, "SCUS_942.49");
    return skid_set_edge(&object->skid.vertices[0], &object->skid.vertices[1], position, axis, width);
}

uint32 skid_set_end(GAME_OBJECT *object, const VECTOR *position, const SVECTOR *axis, uint32 width)
{
    FUNCTION_MARKER(0x80038480, "SCUS_942.49");
    return skid_set_edge(&object->skid.vertices[2], &object->skid.vertices[3], position, axis, width);
}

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
    return position->vx;
}

void skid_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x8003858C, "SCUS_942.49");
    uint32 *packet = *cursor;
    if (end - packet <= 13)
        return;
    const SKID_MARK *mark = &object->skid;
    uint32 words[8];
    _Static_assert(sizeof(mark->vertices) == sizeof(words), "skid GTE input");
    memcpy(words, mark->vertices, sizeof(words));
    for (uint32 index = 0; index < 6; ++index)
    {
        xport_gte_write_data(index, words[index]);
    }
    setlen(packet, 12u);
    setcode(packet, 60u);
    xport_gte_execute(0x280030);
    uint32 resource_index = mark->surface;
    if (resource_index >= terrain.material_count)
        game_fail("Invalid surface material");
    sint32 slot = terrain.first_effect + terrain.materials[resource_index].trail_texture;
    if ((uint32)slot >= terrain.texture_count)
        game_fail("Invalid terrain effect texture");
    const WORLD_TEXTURE *texture = &terrain.textures[slot];
    packet[3] = texture->left | (uint32)texture->top << 8 | (uint32)texture->clut << 16;
    packet[6] = texture->right | (uint32)texture->top << 8 | (uint32)texture->page << 16;
    packet[9] = packet[9] & 0xFFFF0000 | texture->left | (uint32)texture->bottom << 8;
    packet[12] = packet[12] & 0xFFFF0000 | texture->right | (uint32)texture->bottom << 8;
    for (uint32 vertex = 0; vertex < 4; ++vertex)
    {
        uint32 shade = mark->shade[vertex / 2];
        uint32 *color = &packet[1 + 3 * vertex];
        *color = *color & 0xFF000000 | shade * 0x010101;
    }
    packet[2] = xport_gte_read_data(12);
    packet[5] = xport_gte_read_data(13);
    packet[8] = xport_gte_read_data(14);
    uint32 near_depth = xport_gte_read_data(17);
    uint32 far_depth = xport_gte_read_data(19);
    xport_gte_write_data(0, words[6]);
    xport_gte_write_data(1, words[7]);
    xport_gte_execute(0x180001);
    sint32 depth = ((sint32)(near_depth < far_depth ? near_depth : far_depth) - 64) >> 2;
    if (depth <= 0)
        return;
    if (depth >= (sint32)frame_render.ordering_count)
        depth = (sint32)frame_render.ordering_count - 1;
    packet[11] = xport_gte_read_data(14);
    AddPrim(ordering_table + depth, packet);
    *cursor = packet + 13;
}

uint32 expanding_set_texture(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80038B10, "SCUS_942.49");
    SURFACE_PARTICLE *particle = &object->surface;
    sint32 slot = terrain.first_effect + particle->type->first_frame + (sint8)particle->frame;
    if ((uint32)slot >= terrain.texture_count)
        game_fail("Invalid terrain effect texture");
    const WORLD_TEXTURE *texture = &terrain.textures[slot];
    uint32 page = texture->page;
    uint32 left = particle->flipped ? texture->right : texture->left;
    uint32 right = particle->flipped ? texture->left : texture->right;
    uint32 top = (uint32)texture->top << 8;
    uint32 bottom = (uint32)texture->bottom << 8;
    particle->uv = (WORLD_UV){left | top, texture->clut, right | top, page, left | bottom, right | bottom};
    return texture->bottom;
}

uint32 expanding_initialize(GAME_OBJECT *object, const SURFACE_SPAWN *spawn)
{
    FUNCTION_MARKER(0x80038C00, "SCUS_942.49");
    if (spawn->material >= terrain.material_count)
        game_fail("Invalid surface material");
    const SURFACE_EFFECT *type = &terrain.materials[spawn->material].expanding;
    const VECTOR *point = spawn->point;
    SURFACE_PARTICLE *particle = &object->surface;
    particle->type = type;
    particle->position = (SVECTOR){point->vx, point->vy, point->vz, 0};
    uint8 intensity = world_sample_light(point->vx, point->vz) * 17;
    particle->color = intensity * 0x010101 | 0x2C000000;
    particle->width = (sint16)spawn->speed;
    particle->height = (sint16)(spawn->speed / 4);
    if (particle->width < 128)
        particle->width = 128;
    if (particle->height < 512)
        particle->height = 512;
    if (particle->width > 768)
        particle->width = 768;
    if (particle->height > 1280)
        particle->height = 1280;
    particle->growth = (sint16)(spawn->speed / 8 + 40);
    if (particle->growth > 160)
        particle->growth = 160;
    sint32 random = match_random();
    sint32 count = type->frame_count;
    particle->frame = count ? random % count : random;
    particle->timer = count >= 2 ? type->delay : 255;
    particle->flipped = (sint32)match_random() % 2;
    expanding_set_texture(object);
    if (type->sound_count > 0)
    {
        sint32 sample = type->first_sound + (sint32)match_random() % type->sound_count;
        object_create(22,
                      &(const SOUND_SPAWN){
                          .sample = sample, .flags = 2, .position = {point->vx, point->vy, point->vz}
        });
    }
    object->position[0] = particle->position.vx;
    object->position[1] = particle->position.vy;
    object->position[2] = particle->position.vz;
    return 1;
}

uint32 expanding_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80038E30, "SCUS_942.49");
    SURFACE_PARTICLE *particle = &object->surface;
    particle->height += particle->growth;
    if (particle->growth >= 0)
        particle->width += 129;
    else if (particle->height < 0)
        return object_request_removal(object);
    particle->growth -= 16;
    uint32 result = particle->timer - 1;
    if (particle->timer == 255)
        return result;
    particle->timer = result;
    result <<= 24;
    if ((sint32)result >= 0)
        return result;
    particle->timer = particle->type->delay;
    ++particle->frame;
    if ((sint8)particle->frame >= particle->type->frame_count)
        particle->frame = 0;
    return expanding_set_texture(object);
}

uint32 expanding_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x80038F24, "SCUS_942.49");
    if (end - *cursor <= 10)
        return 0;
    SURFACE_PARTICLE *particle = &object->surface;
    SVECTOR direction = {0};
    SVECTOR vertices[4] = {
        {0},
    };
    direction.vx = view->m[0][0];
    direction.vz = view->m[0][2];
    VectorNormalSS(&direction, &direction);
    sint32 width = particle->width / 32;
    sint32 offset_x = (direction.vx * width) >> 12;
    sint32 offset_z = (direction.vz * width) >> 12;
    vertices[0].vx = vertices[2].vx = (sint16)(particle->position.vx - offset_x);
    vertices[1].vx = vertices[3].vx = (sint16)(particle->position.vx + offset_x);
    sint32 height = particle->height / 16;
    vertices[0].vy = vertices[1].vy = (sint16)(particle->position.vy - height);
    vertices[2].vy = vertices[3].vy = particle->position.vy;
    vertices[0].vz = vertices[2].vz = (sint16)(particle->position.vz - offset_z);
    vertices[1].vz = vertices[3].vz = (sint16)(particle->position.vz + offset_z);
    uint32 *packet = *cursor;
    for (uint32 index = 0; index < 3; ++index)
    {
        xport_gte_write_data(2 * index, (uint16)vertices[index].vx | (uint32)(uint16)vertices[index].vy << 16);
        xport_gte_write_data(2 * index + 1, (uint16)vertices[index].vz);
    }
    xport_gte_execute(0x280030);
    packet[3] = particle->uv.first | (uint32)particle->uv.clut << 16;
    packet[5] = particle->uv.second | (uint32)particle->uv.page << 16;
    packet[2] = xport_gte_read_data(12);
    packet[4] = xport_gte_read_data(13);
    packet[6] = xport_gte_read_data(14);
    sint32 depth = xport_gte_read_data(19);
    xport_gte_write_data(0, (uint16)vertices[3].vx | (uint32)(uint16)vertices[3].vy << 16);
    xport_gte_write_data(1, (uint16)vertices[3].vz);
    xport_gte_execute(0x180001);
    packet[7] = packet[7] & 0xFFFF0000 | particle->uv.third;
    uint32 result = particle->uv.fourth;
    packet[9] = packet[9] & 0xFFFF0000 | (uint16)result;
    if (depth > 0)
    {
        packet[8] = xport_gte_read_data(14);
        sint32 bucket_index = (depth >> 2) - 24;
        if (bucket_index < 0)
            bucket_index = 0;
        result = bucket_index < (sint32)frame_render.ordering_count;
        if (result != 0)
        {
            uint32 color = particle->color;
            setlen(packet, 9u);
            uint32 *bucket = ordering_table + bucket_index;
            packet[1] = color;
            setcode(packet, 44u);
            AddPrim(bucket, packet);
            result = packet[0];
            packet += 10;
        }
    }
    *cursor = packet;
    return result;
}

uint32 spray_set_texture(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80039154, "SCUS_942.49");
    SURFACE_PARTICLE *particle = &object->surface;
    sint32 slot = terrain.first_effect + particle->type->first_frame + (sint8)particle->frame;
    if ((uint32)slot >= terrain.texture_count)
        game_fail("Invalid terrain effect texture");
    const WORLD_TEXTURE *texture = &terrain.textures[slot];
    uint32 page = texture->page;
    if (!particle->type->mode)
        page = page & 0x180 | page & 0x1F | 0x20 | page & 0x800;
    uint32 left = particle->flipped ? texture->right : texture->left;
    uint32 right = particle->flipped ? texture->left : texture->right;
    uint32 top = (uint32)texture->top << 8;
    uint32 bottom = (uint32)texture->bottom << 8;
    particle->uv = (WORLD_UV){left | top, texture->clut, right | top, page, left | bottom, right | bottom};
    return texture->bottom;
}

uint32 spray_initialize(GAME_OBJECT *object, const SURFACE_SPAWN *spawn)
{
    FUNCTION_MARKER(0x800392C8, "SCUS_942.49");
    if (spawn->material >= terrain.material_count)
        game_fail("Invalid surface material");
    const SURFACE_EFFECT *type = &terrain.materials[spawn->material].spray;
    const VECTOR *point = spawn->point;
    SURFACE_PARTICLE *particle = &object->surface;
    particle->type = type;
    particle->position = (SVECTOR){point->vx, point->vy, point->vz, 0};
    const uint32 *motion = (const uint32 *)&spawn->motion->vx;
    vector_scale_to_short(particle->velocity, motion, 8738, 18);
    vector_scale_short(particle->velocity, particle->velocity, 1365, 12);
    sint32 length = gte_vector_length(motion);
    particle->width = length / 16;
    particle->height = length / 32;
    particle->growing = 1;
    sint32 random = match_random();
    sint32 count = type->frame_count;
    particle->frame = count ? random % count : random;
    particle->timer = count >= 2 ? type->delay : 255;
    particle->flipped = (sint32)match_random() % 2;
    spray_set_texture(object);
    uint8 intensity = world_sample_light(point->vx, point->vz) * 17;
    particle->color = intensity * 0x010101 | (type->mode ? 0x2C000000 : 0x2E000000);
    object->position[0] = particle->position.vx;
    object->position[1] = particle->position.vy;
    object->position[2] = particle->position.vz;
    return 1;
}

uint32 spray_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80039490, "SCUS_942.49");
    SURFACE_PARTICLE *particle = &object->surface;
    particle->position.vx += particle->velocity[0];
    particle->position.vy += particle->velocity[1];
    particle->position.vz += particle->velocity[2];
    if (particle->growing)
    {
        particle->height += 129;
        particle->width += 257;
        if (particle->height >= 1280)
            particle->growing = 0;
    }
    else if (!particle->type->mode)
    {
        if ((particle->color & 255) <= 14)
            return object_request_removal(object);
        particle->color -= 0x0E0E0E;
    }
    else
    {
        particle->height >>= 2;
        particle->width >>= 2;
        if (!particle->height || !particle->width)
            return object_request_removal(object);
    }
    uint32 result = particle->timer - 1;
    if (particle->timer == 255)
        return result;
    particle->timer = result;
    result <<= 24;
    if ((sint32)result >= 0)
        return result;
    particle->timer = particle->type->delay;
    ++particle->frame;
    if ((sint8)particle->frame >= particle->type->frame_count)
        particle->frame = 0;
    return spray_set_texture(object);
}

void spray_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80039634, "SCUS_942.49");
    if (end - *cursor <= 10)
        return;
    SURFACE_PARTICLE *particle = &object->surface;
    PushMatrix();
    MATRIX matrix = {0};
    SVECTOR corners[4] = {0};
    sint32 flags;
    VECTOR transformed;
    corners[2].vx = corners[0].vx = -particle->width / 32;
    corners[3].vx = corners[1].vx = particle->width / 32;
    corners[1].vy = corners[0].vy = -particle->height / 16;
    matrix_identity_rotation(&matrix);
    RotTrans(&particle->position, &transformed, &flags);
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        matrix.t[axis] = xport_gte_read_data(25 + axis);
    }
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    uint32 *packet = *cursor;
    for (uint32 word = 0; word < 6; ++word)
    {
        uint32 packed;
        memcpy(&packed, (const uint8 *)corners + word * 4, sizeof(packed));
        xport_gte_write_data(word, packed);
    }
    xport_gte_execute(0x4A280030);
    packet[3] = particle->uv.first | (uint32)particle->uv.clut << 16;
    packet[5] = particle->uv.second | (uint32)particle->uv.page << 16;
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
    packet[7] = packet[7] & 0xFFFF0000 | particle->uv.third;
    packet[9] = packet[9] & 0xFFFF0000 | particle->uv.fourth;
    if (depth > 0)
    {
        packet[8] = xport_gte_read_data(14);
        sint32 bucket = (depth >> 2) - 24;
        if (bucket < 0)
            bucket = 0;
        if (bucket < (sint32)frame_render.ordering_count)
        {
            uint32 *entry = ordering_table + bucket;
            packet[1] = particle->color;
            setlen(packet, 9);
            AddPrim(entry, packet);
            packet += 10;
        }
    }
    PopMatrix();
    *cursor = packet;
}

uint32 falling_set_texture(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8003983C, "SCUS_942.49");
    SURFACE_PARTICLE *particle = &object->surface;
    sint32 slot = terrain.first_effect + particle->type->first_frame + (sint8)particle->frame;
    if ((uint32)slot >= terrain.texture_count)
        game_fail("Invalid terrain effect texture");
    const WORLD_TEXTURE *texture = &terrain.textures[slot];
    uint32 page = texture->page;
    uint32 left = particle->flipped ? texture->right : texture->left;
    uint32 right = particle->flipped ? texture->left : texture->right;
    uint32 top = (uint32)texture->top << 8;
    uint32 bottom = (uint32)texture->bottom << 8;
    particle->uv = (WORLD_UV){left | top, texture->clut, right | top, page, left | bottom, right | bottom};
    return texture->bottom;
}

uint32 falling_initialize(GAME_OBJECT *object, const SURFACE_SPAWN *spawn)
{
    FUNCTION_MARKER(0x8003992C, "SCUS_942.49");
    if (spawn->material >= terrain.material_count)
        game_fail("Invalid surface material");
    const SURFACE_EFFECT *type = &terrain.materials[spawn->material].falling;
    const VECTOR *point = spawn->point;
    SURFACE_PARTICLE *particle = &object->surface;
    particle->type = type;
    particle->position = (SVECTOR){point->vx, point->vy, point->vz, 0};
    sint32 random = match_random();
    sint32 count = type->frame_count;
    particle->frame = count ? random % count : random;
    particle->timer = count >= 2 ? type->delay : 255;
    particle->flipped = (sint32)match_random() % 2;
    falling_set_texture(object);
    const uint32 *motion = (const uint32 *)&spawn->motion->vx;
    vector_scale_to_short(particle->velocity, motion, 8738, 18);
    vector_scale_short(particle->velocity, particle->velocity, 2048, 12);
    uint32 length = gte_vector_length(motion);
    sint16 rise = -((sint32)(136 * (uint32)((sint32)(1365 * length + 2048) >> 12) + 2048) >> 12);
    particle->velocity[1] = rise < -24 ? -24 : rise;
    sint32 base_size = (sint32)((length << 6) + 2048) >> 12;
    sint16 width = base_size + (sint32)match_random() % 16 - 8;
    particle->width = width < 16 ? 16 : width > 32 ? 32 : width;
    sint16 height = base_size + (sint32)match_random() % 16 - 8;
    particle->height = height < 16 ? 16 : height > 32 ? 32 : height;
    uint8 intensity = world_sample_light(point->vx, point->vz) * 17;
    particle->color = intensity * 0x010101 | 0x2C000000;
    object->position[0] = particle->position.vx;
    object->position[1] = particle->position.vy;
    object->position[2] = particle->position.vz;
    return 1;
}

uint32 falling_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80039BA8, "SCUS_942.49");
    WORLD_HIT collision;
    SURFACE_PARTICLE *particle = &object->surface;
    SVECTOR previous = particle->position;
    particle->velocity[1] += 2;
    particle->position.vx += particle->velocity[0];
    particle->position.vy += particle->velocity[1];
    particle->position.vz += particle->velocity[2];
    if (world_trace_segment(&previous.vx, &particle->position.vx, 3, &collision) == 1)
        object_request_removal(object);
    uint32 result = particle->timer - 1;
    if (particle->timer == 255)
        return result;
    particle->timer = result;
    result <<= 24;
    if ((sint32)result >= 0)
        return result;
    particle->timer = particle->type->delay;
    ++particle->frame;
    if ((sint8)particle->frame >= particle->type->frame_count)
        particle->frame = 0;
    return falling_set_texture(object);
}

void falling_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x80039CCC, "SCUS_942.49");
    if (end - *cursor <= 10)
        return;
    SURFACE_PARTICLE *particle = &object->surface;
    PushMatrix();
    MATRIX matrix = {0};
    SVECTOR vertices[4] = {0};
    sint32 flags;
    VECTOR transformed;
    vertices[2].vx = vertices[0].vx = -particle->width / 2;
    vertices[3].vx = vertices[1].vx = particle->width / 2;
    vertices[1].vy = vertices[0].vy = -particle->height;
    matrix_identity_rotation(&matrix);
    RotTrans(&particle->position, &transformed, &flags);
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        matrix.t[axis] = xport_gte_read_data(25 + axis);
    }
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    uint32 *packet = *cursor;
    for (uint32 index = 0; index < 3; ++index)
    {
        xport_gte_write_data(2 * index, (uint16)vertices[index].vx | (uint32)(uint16)vertices[index].vy << 16);
        xport_gte_write_data(2 * index + 1, (uint16)vertices[index].vz);
    }
    xport_gte_execute(0x280030);
    packet[3] = particle->uv.first | (uint32)particle->uv.clut << 16;
    packet[5] = particle->uv.second | (uint32)particle->uv.page << 16;
    packet[2] = xport_gte_read_data(12);
    packet[4] = xport_gte_read_data(13);
    packet[6] = xport_gte_read_data(14);
    sint32 depth = xport_gte_read_data(19);
    xport_gte_write_data(0, (uint16)vertices[3].vx | (uint32)(uint16)vertices[3].vy << 16);
    xport_gte_write_data(1, (uint16)vertices[3].vz);
    xport_gte_execute(0x180001);
    packet[7] = packet[7] & 0xFFFF0000 | particle->uv.third;
    packet[9] = packet[9] & 0xFFFF0000 | particle->uv.fourth;
    if (depth > 0)
    {
        packet[8] = xport_gte_read_data(14);
        depth = (depth >> 2) - 24;
        if (depth < 0)
            depth = 0;
        if (depth < (sint32)frame_render.ordering_count)
        {
            uint32 *bucket = ordering_table + depth;
            packet[1] = particle->color;
            setlen(packet, 9);
            AddPrim(bucket, packet);
            packet += 10;
        }
    }
    PopMatrix();
    *cursor = packet;
}
