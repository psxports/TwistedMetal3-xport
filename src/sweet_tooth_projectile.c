#include "game.h"

/* Original SCUS_942.49 0x8003231C, complete MIPS and pseudocode reviewed */
uint32 projectile_update_sweet_tooth(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8003231C, "SCUS_942.49");
    if (object->projectile.fade_timer)
    {
        if (object->projectile.trail_type == 1)
            projectile_update_trail(object);
        uint32 age = object->projectile.age + 1;
        uint16 remaining = object->projectile.fade_timer - 1;
        object->projectile.fade_timer = remaining;
        object->projectile.age = age;
        return remaining ? age : object_request_removal(object);
    }
    if (object->projectile.victim && !object->projectile.victim->kind)
        projectile_detonate(object);
    sint32 x = object->projectile.current.vx;
    sint32 y = object->projectile.current.vy;
    sint32 z;
    object->projectile.previous.vz = object->projectile.current.vz;
    object->projectile.previous.vx = (sint16)x;
    object->projectile.previous.vy = (sint16)y;
    gte_add_scaled_short(&object->projectile.current.vx, 136, &object->projectile.velocity.vx, &object->projectile.current.vx);
    x = object->projectile.current.vx;
    y = object->projectile.current.vy;
    z = object->projectile.current.vz;
    sint32 delta[3];
    delta[0] = x - object->projectile.previous.vx;
    delta[2] = z - object->projectile.previous.vz;
    delta[1] = y - object->projectile.previous.vy;
    gte_vector_length((const uint32 *)delta);
    object->position[0] = (sint16)((object->projectile.previous.vx + object->projectile.current.vx) / 2);
    object->position[1] = (sint16)((object->projectile.previous.vy + object->projectile.current.vy) / 2);
    object->position[2] = (sint16)((object->projectile.previous.vz + object->projectile.current.vz) / 2);
    y = object->projectile.current.vy;
    z = object->projectile.current.vz;
    uint32 trail = object->projectile.trail_type;
    object->projectile.transform.t[0] = object->projectile.current.vx;
    object->projectile.transform.t[1] = y;
    object->projectile.transform.t[2] = z;
    if (trail)
        projectile_update_trail(object);
    uint32 age = object->projectile.age + 1;
    uint32 lifetime = object->projectile.lifetime;
    object->projectile.age = age;
    if (lifetime < age)
    {
        object->projectile.surface.material = 0;
        return projectile_detonate(object);
    }
    return age;
}

uint32 projectile_draw_sweet_tooth(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view)
{
    FUNCTION_MARKER(0x800324D0, "SCUS_942.49");
    uint32 result = object->projectile.fade_timer;
    if (result)
        return result;
    xport_gte_write_data(0, (uint16)object->projectile.current.vx | (uint32)object->projectile.current.vy << 16);
    xport_gte_write_data(1, (uint16)object->projectile.current.vz);
    xport_gte_execute(0x480012);
    sint32 depth = xport_gte_read_data(27);
    PushMatrix();
    MATRIX composed;
    CompMatrix(view, &object->projectile.transform, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    if (depth > 0)
    {
        sint32 bucket = depth >> 2;
        sint32 limit = frame_render.ordering_count;
        projectile_draw_model_group(object->projectile.model, object->projectile.model_group, (ordering_table + (bucket < limit ? bucket : (uint32)limit - 1)), cursor, end);
    }
    PopMatrix();
    result = object->projectile.shadow;
    if (result)
        return projectile_draw_shadow(object, ordering_table, cursor, end);
    return result;
}

/* Original SCUS_942.49 0x800325E0, complete MIPS and pseudocode reviewed */
uint32 projectile_release_sweet_tooth(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x800325E0, "SCUS_942.49");
    SVECTOR position = {0};
    position.vx = object->position[0];
    position.vy = object->position[1];
    position.vz = object->position[2];
    uint32 color = 0x104060;
    GAME_OBJECT *owner = object->projectile.owner;
    object_create(9, &(const RING_SPAWN){position, color, 80, 1024, 384, 20, owner, 0, 2048, 2000});
    position.vy -= 200;
    impact_detonate(&position);
    owner = object->projectile.owner;
    uint32 result = vehicle_is_registered(owner);
    if (result)
        return vehicle_consume_ammo(owner, object->projectile.weapon);
    return result;
}

/* Original SCUS_942.49 0x8002B00C, complete MIPS and pseudocode reviewed */
uint32 projectile_draw_model_group(const VEHICLE_MODEL *model, uint32 group_index, uint32 *bucket, uint32 **cursor, uint32 *end)
{
    FUNCTION_MARKER(0x8002B00C, "SCUS_942.49");
    if (!model || group_index >= model->geometry->group_count)
        game_fail("Invalid projectile model group");
    const VEHICLE_MESH_RANGE *range = &model->groups[group_index].ranges[0];
    if ((uint32)range->face_count * 10 >= (uint32)(end - *cursor))
        return 0;
    uint32 projected[63];
    const uint8 *vertices = (const uint8 *)model->vertices;
    for (sint32 i = 0; i < range->vertex_count; i += 3)
    {
        uint32 triple[6];
        memcpy(triple, vertices + (range->first_vertex + i) * sizeof(SVECTOR), sizeof(triple));
        for (uint32 reg = 0; reg < 6; ++reg)
        {
            xport_gte_write_data(reg, triple[reg]);
        }
        xport_gte_execute(0x4A280030);
        for (uint32 reg = 0; reg < 3; ++reg)
        {
            projected[i + reg] = xport_gte_read_data(12 + reg);
        }
    }
    for (sint32 index = 0; index < range->face_count; ++index)
    {
        const VEHICLE_FACE *face = &model->faces[range->first_face + index];
        uint32 opcode = face->color >> 24;
        uint32 kind = opcode & 0x7F;
        if (kind == 0x24 || kind == 0x2C)
        {
            uint32 emit = 1;
            if (!(opcode & 0x80))
            {
                uint32 index1 = face->vertices[1];
                uint32 index2 = face->vertices[2];
                xport_gte_write_data(12, projected[face->vertices[0]]);
                xport_gte_write_data(13, projected[index1]);
                xport_gte_write_data(14, projected[index2]);
                xport_gte_execute(0x4B400006);
                sint32 area = xport_gte_read_data(24);
                if (kind == 0x24)
                    emit = area > 0;
                else if (area <= 0)
                {
                    xport_gte_write_data(12, projected[face->vertices[3]]);
                    xport_gte_execute(0x4B400006);
                    emit = (sint32)xport_gte_read_data(24) <= 0;
                }
            }
            if (emit)
            {
                uint32 corners = kind == 0x24 ? 3 : 4;
                uint32 *packet = *cursor;
                for (uint32 i = 0; i < corners; ++i)
                {
                    packet[2 + 2 * i] = projected[face->vertices[i]];
                }
                uint32 uv1 = face->u1 | face->v1 << 8 | (uint32)face->page << 16;
                uint16 uv2 = face->u2 | face->v2 << 8;
                uint16 uv3 = face->u3 | face->v3 << 8;
                packet[3] = face->u0 | face->v0 << 8 | (uint32)face->clut << 16;
                packet[5] = uv1;
                packet[7] = packet[7] & 0xFFFF0000 | uv2;
                if (corners == 4)
                    packet[9] = packet[9] & 0xFFFF0000 | uv3;
                setlen(packet, corners == 4 ? 9 : 7);
                AddPrim(bucket, packet);
                packet[1] = kind << 24 | 0x00808080;
                *cursor = packet + (corners == 4 ? 10 : 8);
            }
        }
    }
    return 1;
}
