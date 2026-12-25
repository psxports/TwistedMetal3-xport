#include "batch.h"

/* callback words at 0x8007E0A8 in pickup type order */
typedef uint32 (*PICKUP_HANDLER)(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
static const PICKUP_HANDLER handlers[] = {
    sub_8002BF14, sub_8002C0F8, sub_8002C118, sub_8002C138,
    sub_8002C158, sub_8002C294, sub_8002C180, sub_8002C1A0,
    sub_8002C1D4, sub_8002C1F4, sub_8002C214, sub_8002C234,
    sub_8002C254, sub_8002C274, sub_8002C1C0, sub_8002BF14,
    sub_8002C178
};

uint32 pickup_initialize(GAME_OBJECT *object, const PICKUP_RECORD *record)
{
    FUNCTION_MARKER(0x8002B914, "SCUS_942.49");
    GAME_PICKUP *pickup = &object->pickup;
    pickup->sector = record->sector;
    pickup->kind = record->kind;
    pickup->base_delay = record->delay;
    pickup->delay = record->delay;
    if (cheat_enabled(28))
        return 0;
    uint32 health = record->kind == 0 || record->kind == 15;
    if (pickup->delay != 255)
    {
        if (health)
            pickup->delay = 0;
        else
        {
            sint32 scale = terrain.environment.pickup_delay_scale;
            sint32 rounded = (scale * pickup->delay + 2048) >> 12;
            pickup->delay = (uint16)((uint16)rounded * 30);
        }
    }
    if (health)
    {
        if (cheat_enabled(26))
            return 0;
        if (cheat_enabled(25) && menu_settings.game_type == 1)
            pickup->delay = 255;
    }
    else
    {
        uint8 options[4];
        sint32 count = 0;
        if (cheat_enabled(17))
            options[count++] = 6;
        if (cheat_enabled(18))
            options[count++] = 2;
        if (cheat_enabled(19))
            options[count++] = 3;
        if (cheat_enabled(20))
            options[count++] = 7;
        if (count)
            pickup->kind = options[match_random() % count];
    }

    if (pickup->sector < 0)
        pickup->state = PICKUP_ACTIVE;
    else
    {
        if ((uint32)pickup->sector >= terrain.sector_count)
            draft_unimplemented("Invalid pickup sector");
        GAME_OBJECT **previous = terrain.sectors[pickup->sector].pickups;
        uint32 count = 0;
        while (previous && previous[count])
        {
            ++count;
        }
        GAME_OBJECT **items = heap_allocate((count + 2) * 4, (count + 2) * sizeof(*items));
        if (items)
        {
            for (uint32 i = 0; i < count; ++i)
            {
                items[i] = previous[i];
            }
            items[count] = object;
            items[count + 1] = NULL;
            if (previous)
                heap_release(previous);
            terrain.sectors[pickup->sector].pickups = items;
            pickup->state = PICKUP_LOCKED;
        }
    }
    pickup->elapsed = 0;
    pickup->units = record->units ? record->units : 1;
    pickup->transform = (MATRIX){0};
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        pickup->transform.m[axis][axis] = 4096;
        object->position[axis] = record->position[axis];
        pickup->transform.t[axis] = record->position[axis];
    }
    pickup->angle = match_random() % 1024;
    object->radius = 40;
    if (pickup->kind >= sizeof(terrain.pickup_meshes) / sizeof(terrain.pickup_meshes[0]))
        draft_unimplemented("Invalid pickup mesh");
    pickup->geometry = &terrain.pickup_meshes[pickup->kind];
    if (health && !cheat_enabled(27))
        pickup_register_health(object);
    return 1;
}

void pickup_release(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002BCE4, "SCUS_942.49");
    sint32 index = object->pickup.sector;
    if (index >= 0 && terrain.sectors[index].pickups)
    {
        heap_release(terrain.sectors[index].pickups);
        terrain.sectors[index].pickups = NULL;
    }
}

void pickup_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8002BD84u, "SCUS_942.49");
    GAME_PICKUP *pickup = &object->pickup;
    if (pickup->state == PICKUP_WAITING)
    {
        uint16 previous = pickup->elapsed++;
        if (previous >= pickup->delay && pickup->delay != 255)
        {
            pickup->state = PICKUP_ACTIVE;
            pickup->elapsed = 0;
        }
    }
    else
        pickup->angle = (pickup->angle + 200) & 0xFFF;
}

uint32 pickup_collect(GAME_OBJECT *vehicle, GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8004B468, "SCUS_942.49");
    GAME_PICKUP *pickup = &object->pickup;
    if (pickup->state != PICKUP_ACTIVE)
        return 0;
    if (pickup->kind >= sizeof(handlers) / sizeof(handlers[0]))
        draft_unimplemented("Invalid pickup type");
    if (handlers[pickup->kind](vehicle, object))
    {
        object_create(22, &(const SOUND_SPAWN){.sample = 5, .flags = 5, .owner = vehicle, .pitch = 2000});
        pickup->state = PICKUP_WAITING;
        pickup->elapsed = 0;
    }
    return 1;
}

uint32 pickup_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **packets, uint32 *packet_end, MATRIX *camera)
{
    FUNCTION_MARKER(0x8002BDF0, "SCUS_942.49");
    GAME_PICKUP *pickup = &object->pickup;
    if (pickup->state != PICKUP_ACTIVE)
        return pickup->state;
    w_u16(0x1F800000, pickup->transform.t[0]);
    w_u16(0x1F800002, pickup->transform.t[1]);
    w_u16(0x1F800004, pickup->transform.t[2]);
    xport_gte_write_data(0, r_u32(0x1F800000));
    xport_gte_write_data(1, r_u32(0x1F800004));
    xport_gte_execute(0x480012);
    sint32 depth = (sint32)xport_gte_read_data(27);
    if (depth < 21)
        return 1;
    uint32 bucket = depth >> 2;
    if ((sint32)bucket >= (sint32)frame_render.ordering_count)
        bucket = frame_render.ordering_count - 1;
    PushMatrix();
    MATRIX matrix;
    sub_8001434C(pickup->angle, &pickup->transform);
    CompMatrix(camera, &pickup->transform, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    uint32 result = pickup_draw_mesh(pickup->geometry, ordering_table + bucket, packets, packet_end);
    PopMatrix();
    return result;
}
