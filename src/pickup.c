#include "game.h"
#include "psx_spu.h"

/* callback words at 0x8007E0A8 in pickup type order */
typedef uint32 (*PICKUP_HANDLER)(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
static const PICKUP_HANDLER handlers[] = {vehicle_collect_health, pickup_ammo_fire, pickup_ammo_power, pickup_ammo_homing, pickup_ammo_ricochet, pickup_ammo_lightning, pickup_ammo_napalm, pickup_ammo_remote, pickup_ammo_speed, pickup_ammo_rain, pickup_ammo_mortar, pickup_ammo_radar, pickup_ammo_eye, pickup_ammo_spaceship, pickup_refill_turbo, vehicle_collect_health, pickup_reject};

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
            pickup->delay = (uint16)((uint16)((terrain.environment.pickup_delay_scale * pickup->delay + 2048) >> 12) * 30);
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
            game_fail("Invalid pickup sector");
        GAME_OBJECT **previous = terrain.sectors[pickup->sector].pickups;
        uint32 count = 0;
        while (previous && previous[count])
        {
            ++count;
        }
        pickup->state = PICKUP_LOCKED;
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
        game_fail("Invalid pickup mesh");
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
    FUNCTION_MARKER(0x8002BD84, "SCUS_942.49");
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
        pickup->angle = pickup->angle + 200 & 0xFFF;
}

uint32 pickup_collect(GAME_OBJECT *vehicle, GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8004B468, "SCUS_942.49");
    GAME_PICKUP *pickup = &object->pickup;
    if (pickup->state != PICKUP_ACTIVE)
        return 0;
    if (pickup->kind >= sizeof(handlers) / sizeof(handlers[0]))
        game_fail("Invalid pickup type");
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
    xport_gte_write_data(0, (uint16)pickup->transform.t[0] | (uint32)pickup->transform.t[1] << 16);
    xport_gte_write_data(1, (uint16)pickup->transform.t[2]);
    xport_gte_execute(0x480012);
    sint32 depth = xport_gte_read_data(27);
    if (depth < 21)
        return 1;
    uint32 bucket = depth >> 2;
    if ((sint32)bucket >= (sint32)frame_render.ordering_count)
        bucket = frame_render.ordering_count - 1;
    PushMatrix();
    MATRIX matrix;
    matrix_yaw(pickup->angle, &pickup->transform);
    CompMatrix(camera, &pickup->transform, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    uint32 result = pickup_draw_mesh(pickup->geometry, ordering_table + bucket, packets, packet_end);
    PopMatrix();
    return result;
}

void pickup_register_health(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80017A48, "SCUS_942.49");
    if (!terrain.ai_enabled)
        return;
    sint32 selected = -1;
    sint32 minimum = 999999;
    for (sint32 index = terrain.navigation.point_count - 1; index >= 0; --index)
    {
        const NAV_POINT *point = &terrain.navigation.points[index];
        const NAV_LAYER *layer = &terrain.navigation.layers[point->layer];
        if (object->pickup.transform.t[1] >= layer->lower && object->pickup.transform.t[1] < layer->upper)
        {
            uint32 dx = (uint32)point->x - object->pickup.transform.t[0];
            uint32 dz = (uint32)point->z - object->pickup.transform.t[2];
            sint32 distance = SquareRoot0(dx * dx + dz * dz);
            if (distance < minimum)
            {
                minimum = distance;
                selected = index;
            }
        }
    }
    if (selected < 0)
        return;
    if (terrain.health_count >= sizeof(terrain.health) / sizeof(terrain.health[0]))
        game_fail("Too many health locations");
    terrain.health[terrain.health_count++] = (HEALTH_LOCATION){object, (sint16)selected};
}

uint32 pickup_draw_mesh(const PICKUP_MESH *mesh, uint32 *ordering, uint32 **cursor, uint32 *limit)
{
    FUNCTION_MARKER(0x80029ED8, "SCUS_942.49");
    uint32 face_count = mesh->face_count;
    uint32 *packet = *cursor;
    if (limit - packet <= (sint32)(face_count * 13))
        return 0;
    sint32 remaining = mesh->vertex_count;
    const PICKUP_FACE *primitive = mesh->faces;
    const SVECTOR *vertex = mesh->vertices;
    uint32 projected[36];
    uint32 output = 0;
    while (remaining > 0)
    {
        uint32 words[6];
        memcpy(words, vertex, sizeof(words));
        for (uint32 reg = 0; reg < 6; ++reg)
        {
            xport_gte_write_data(reg, words[reg]);
        }
        xport_gte_execute(0x4A280030);
        for (uint32 index = 0; index < 3; ++index)
        {
            projected[output++] = xport_gte_read_data(12 + index);
        }
        remaining -= 3;
        vertex += 3;
    }
    if (!mesh->face_count)
        return 1;
    uint32 face = 0;
    do
    {
        uint32 opcode = primitive->color >> 24;
        uint32 two_sided = primitive->other_colors[1] >> 24;
        uint32 first = projected[primitive->indices[0]];
        uint32 second = projected[primitive->indices[1]];
        uint32 third = projected[primitive->indices[2]];
        xport_gte_write_data(12, first);
        xport_gte_write_data(13, second);
        xport_gte_write_data(14, third);
        if (opcode != 0x30 && opcode != 0x38)
            return 0;
        packet[2] = first;
        xport_gte_execute(0x4B400006);
        sint32 area = xport_gte_read_data(24);
        if (!two_sided && area <= 0)
        {
            ++primitive;
            ++face;
            continue;
        }
        uint32 words = opcode == 0x38 ? 8 : 6;
        if (opcode == 0x38)
        {
            uint32 fourth = projected[primitive->indices[3]];
            xport_gte_write_data(12, fourth);
            packet[8] = fourth;
        }
        packet[4] = second;
        packet[6] = third;
        for (uint32 index = 0; index < words / 2; ++index)
        {
            packet[1 + index * 2] = index ? primitive->other_colors[index - 1] : primitive->color;
        }
        setlen(packet, words);
        AddPrim(ordering, packet);
        packet += words + 1;
        *cursor = packet;
        ++primitive;
        ++face;
    } while (face < mesh->face_count);
    return 1;
}

uint32 vehicle_collect_health(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002BF14, "SCUS_942.49");
    sint32 product = vehicle->vehicle.max_health * (uint32)pickup->pickup.units;
    uint32 amount = ((sint32)(((sint64)product * 0x51EB851F) >> 32) >> 5) - (product >> 31);
    uint32 difference = 1 - match_settings.registry.count;
    sint32 divisor = 1 - (difference & (sint32)difference >> 31);
    sint32 scaled = (match_settings.difficulty == 2 ? terrain.environment.hard_health_delay_scale : terrain.environment.health_delay_scale) * pickup->pickup.base_delay;
    scaled *= match_settings.participant_count;
    uint32 quotient;
    /* Preserve the original unguarded MIPS signed DIV results */
    if (divisor == 0)
        quotient = scaled < 0 ? 1 : 0xFFFFFFFF;
    else if (scaled == -2147483647 - 1 && divisor == -1)
        quotient = 0x80000000;
    else
        quotient = scaled / divisor;
    uint32 duration = (sint32)(quotient + 2048) >> 12;
    duration &= 0xFFFF;
    pickup->pickup.delay = (uint16)(duration * 30);
    vehicle_apply_damage(vehicle, 0, 0 - amount, 0, 0);
    return 1;
}

uint32 vehicle_collect_ammo(GAME_OBJECT *vehicle, GAME_OBJECT *pickup, uint32 kind)
{
    FUNCTION_MARKER(0x8002C050, "SCUS_942.49");
    if (vehicle->vehicle.role != 1)
        return 1;
    WEAPON_SLOT *slot = &vehicle->vehicle.weapons[kind];
    sint32 missing = weapon_specs[kind].maximum - slot->ammo;
    if (missing <= 0)
        return 0;
    vehicle_select_if_empty(vehicle, kind);
    sint32 amount = pickup->pickup.units;
    if (amount > missing)
        amount = missing;
    slot->ammo = (sint16)((uint16)slot->ammo + amount);
    return 1;
}

uint32 pickup_ammo_fire(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C0F8, "SCUS_942.49");
    return vehicle_collect_ammo(vehicle, pickup, 0);
}

uint32 pickup_ammo_homing(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C138, "SCUS_942.49");
    return vehicle_collect_ammo(vehicle, pickup, 1);
}

uint32 pickup_ammo_napalm(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C180, "SCUS_942.49");
    return vehicle_collect_ammo(vehicle, pickup, 4);
}

/* Original pickup callbacks, complete MIPS and pseudocode reviewed */

uint32 pickup_ammo_power(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C118, "SCUS_942.49");
    return vehicle_collect_ammo(vehicle, pickup, 2);
}

uint32 pickup_ammo_ricochet(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C158, "SCUS_942.49");
    return vehicle_collect_ammo(vehicle, pickup, 6);
}

uint32 pickup_ammo_remote(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C1A0, "SCUS_942.49");
    return vehicle_collect_ammo(vehicle, pickup, 5);
}

uint32 pickup_ammo_speed(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C1D4, "SCUS_942.49");
    return vehicle_collect_ammo(vehicle, pickup, 7);
}

uint32 pickup_ammo_rain(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C1F4, "SCUS_942.49");
    return vehicle_collect_ammo(vehicle, pickup, 8);
}

uint32 pickup_ammo_mortar(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C214, "SCUS_942.49");
    return vehicle_collect_ammo(vehicle, pickup, 9);
}

uint32 pickup_ammo_radar(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C234, "SCUS_942.49");
    return vehicle_collect_ammo(vehicle, pickup, 10);
}

uint32 pickup_ammo_eye(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C254, "SCUS_942.49");
    return vehicle_collect_ammo(vehicle, pickup, 11);
}

uint32 pickup_ammo_spaceship(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C274, "SCUS_942.49");
    return vehicle_collect_ammo(vehicle, pickup, 12);
}

/* Original category intentionally rejects this pickup */
uint32 pickup_reject(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C178, "SCUS_942.49");
    return 0;
}

/* Refill the vehicle field from its original capacity */
uint32 pickup_refill_turbo(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C1C0, "SCUS_942.49");
    vehicle->vehicle.turbo_energy = vehicle->vehicle.turbo_capacity;
    return 1;
}

/* Grant pickup category thirteen */
uint32 pickup_ammo_lightning(GAME_OBJECT *vehicle, GAME_OBJECT *pickup)
{
    FUNCTION_MARKER(0x8002C294, "SCUS_942.49");
    return vehicle_collect_ammo(vehicle, pickup, 13);
}
