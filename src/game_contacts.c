#include "batch.h"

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
    uint32 radius_squared = radius_sum * radius_sum;
    VECTOR delta = {0};
    VECTOR squared;
    delta.vx = object->position[0] - owner->position[0];
    delta.vy = object->position[1] - owner->position[1];
    delta.vz = object->position[2] - owner->position[2];
    Square0(&delta, &squared);
    uint32 distance_squared = (uint32)squared.vx + (uint32)squared.vy + (uint32)squared.vz;
    if ((sint32)distance_squared < (sint32)radius_squared)
        objects_collide(object, owner);
    return 1;
}
