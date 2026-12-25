#include "batch.h"

OBJECT_LISTS object_lists;

/* display names at 0x8007fe8c and weapon labels at 0x8007e130 */
const char *const vehicle_names[17] = {
    "AUGER", "AXEL", "CLUB KID", "FIRESTARTER", "FLOWER POWER", "MR. GRIMM",
    "HAMMERHEAD", "MINION", "OUTLAW", "ROADKILL", "SPECTRE", "SWEET TOOTH",
    "THUMPER", "WARTHOG", "DARKSIDE", "PRIMEVAL", "CREAM PUFF"
};

const char *const weapon_names[16] = {
    "FIRE", "HOMING", "POWER", "FREEZE", "NAPALM", "REMOTE", "RICOCHET", "SPEED",
    "RAIN", "MORTAR", "RADAR", "EYE", "SPACESHIP", "LIGHTNING", "DUMMY2", "SPECIAL"
};

const char *const weapon_descriptions[16] = {
    "FIRE MISSILE", "HOMING MISSILE", "POWER MISSILE", "FREEZE MISSILE",
    "NAPALM", "REMOTE BOMB", "RICOCHET", "SPEED MISSILE", "RAIN MISSILE", "MORTAR",
    "ENERGY BEAM", "ENERGY BEAM", "ENERGY BEAM", "LIGHTNING", "DUMMY", "SPECIAL"
};

typedef uint32 (*COLLISION_HANDLER)(GAME_OBJECT *first, GAME_OBJECT *second);

typedef struct
{
    uint32 size;
    uint32 (*construct)(GAME_OBJECT *object, const uint32 *arguments);
    uint32 (*construct_world)(GAME_OBJECT *object, const WORLD_OBJECT *record);
    uint32 (*construct_debris)(GAME_OBJECT *object, const DEBRIS_SPAWN *spawn);
    uint32 (*construct_vehicle)(GAME_OBJECT *object, const VEHICLE_SPAWN *spawn);
    uint32 (*construct_skid)(GAME_OBJECT *object, const SKID_SPAWN *spawn);
    uint32 (*construct_sound)(GAME_OBJECT *object, const SOUND_SPAWN *spawn);
    uint32 (*construct_proxy)(GAME_OBJECT *object, const PROXY_SPAWN *spawn);
    uint32 (*construct_pickup)(GAME_OBJECT *object, const PICKUP_RECORD *record);
    uint32 (*update)(GAME_OBJECT *object);
    void (*update_void)(GAME_OBJECT *object);
    uint32 (*draw)(GAME_OBJECT *object, uint32 *ordering, uint32 **cursor, uint32 *end);
    void (*draw_void)(GAME_OBJECT *object, uint32 *ordering, uint32 **cursor, uint32 *end);
    uint32 (*draw_view)(GAME_OBJECT *object, uint32 *ordering, uint32 **cursor, uint32 *end, MATRIX *view);
    void (*draw_view_void)(GAME_OBJECT *object, uint32 *ordering, uint32 **cursor, uint32 *end, MATRIX *view);
    uint32 (*release)(GAME_OBJECT *object);
    void (*release_void)(GAME_OBJECT *object);
    uint32 (*finish)(void);
    void (*finish_void)(void);
} OBJECT_TYPE;

enum { OBJECT_KIND_COUNT = 31, SOUND_KIND = 22 };

/* SCUS_942.49 object kinds at 0x8007f2a0 */
static const OBJECT_TYPE object_types[OBJECT_KIND_COUNT] = {
    [0] = {.size = 4404, .construct_vehicle = vehicle_initialize, .update = vehicle_update, .draw_view_void = sub_800254A0, .release_void = vehicle_release},
    [1] = {.size = 104, .construct = sub_80026E28, .update = sub_800272E8, .draw = sub_80027358},
    [2] = {.size = 52, .construct_pickup = pickup_initialize, .update_void = pickup_update, .draw_view = pickup_draw, .release_void = pickup_release},
    [3] = {.size = 92, .construct = sector_motion_initialize, .update = sector_motion_update, .draw_view_void = sector_motion_draw},
    [4] = {.size = 32, .construct = sub_800277CC, .update = sub_80027A58, .draw = sub_80027B00, .finish_void = sub_80027A50},
    [5] = {.size = 584, .construct = sub_80027B74, .update = sub_80027CDC, .draw_view = sub_80027E00},
    [6] = {.size = 28, .construct = sub_80028C74, .update = sub_80028D80, .draw = sub_80028E84},
    [7] = {.size = 16, .construct_world = sub_8002C2B4, .update_void = sub_8002C32C},
    [8] = {.size = 344, .construct = sub_8002D624, .update_void = sub_8002E668, .draw_view_void = sub_8002E698, .release = sub_8002DE34},
    [9] = {.size = 308, .construct = sub_80027FE0, .update_void = sub_80028354, .draw_view = sub_800284D0, .release_void = sub_800284C8},
    [10] = {.size = 44, .construct = sub_8002F584, .update = sub_8002F774, .draw_view = sub_8002F7B0, .release = sub_8002F650},
    [11] = {.size = 24, .construct_world = sub_80035D74, .draw = sub_80035F60},
    [12] = {.size = 44, .construct = timer_initialize, .update = timer_update},
    [13] = {.size = 116, .construct = sub_80036374, .update = sub_800365E8, .draw_view = sub_8003680C},
    [14] = {.size = 192, .construct_debris = debris_initialize, .update_void = debris_update, .draw_view_void = debris_draw},
    [15] = {.size = 88, .construct = sub_8002F9F8, .update = sub_8002FAF8, .draw_view_void = sub_8002FD9C, .release = sub_8002F938},
    [16] = {.size = 8, .construct_proxy = proxy_initialize},
    [17] = {.size = 68, .construct = sub_800312F0, .update = sub_8003138C, .draw_view = sub_8003163C, .release_void = sub_80031774},
    [18] = {.size = 52, .construct = sub_80028F40, .update = sub_80029088, .draw = sub_800292D4, .finish_void = sub_800293B4},
    [19] = {.size = 40, .construct = sub_800293BC, .update = sub_80029428, .finish_void = sub_800294B0},
    [20] = {.size = 80, .construct = sub_800379E0, .update = sub_80037BFC, .draw = sub_80037F30, .finish = sub_80037BBC},
    [21] = {.size = 40, .construct_skid = skid_initialize, .draw_void = skid_draw},
    [22] = {.size = 44, .construct_sound = sound_initialize, .update = sound_update, .release_void = sound_release},
    [23] = {.size = 56, .construct_world = sub_800354BC, .update = sub_8003564C, .draw_view_void = sub_80035B68, .release = sub_80035C00},
    [24] = {.size = 224, .construct = sub_8003431C, .update = sub_80034388, .draw_view_void = sub_800343BC},
    [25] = {.size = 168, .construct = sub_80034560, .update = sub_80034890, .draw_void = sub_80034BEC, .release = sub_80034750},
    [26] = {.size = 32, .construct = sub_80038C00, .update = sub_80038E30, .draw_view = sub_80038F24},
    [27] = {.size = 40, .construct = sub_800392C8, .update = sub_80039490, .draw_void = sub_80039634},
    [28] = {.size = 44, .construct = sub_8003992C, .update = sub_80039BA8, .draw_void = sub_80039CCC},
    [29] = {.size = 88, .construct = sub_8002FE44, .update = sub_8002FFAC, .draw_view_void = sub_80030184, .finish_void = sub_800302C4},
    [30] = {.size = 80, .construct = sub_800302CC, .update = sub_80030348, .finish_void = sub_80030558},
};

/* lower triangle from 0x8007f50c */
static const COLLISION_HANDLER collisions[OBJECT_KIND_COUNT * (OBJECT_KIND_COUNT + 1) / 2] = {
    [0] = vehicles_collide,
    [1] = sub_8004AAD4,
    [3] = pickup_collect,
    [21] = sub_8004B500,
    [28] = sub_8004B75C,
    [36] = sub_8004AF28,
    [45] = sub_8004AFA8,
    [55] = sub_8004B16C,
    [120] = sub_8004B1AC,
    [136] = proxy_collide,
    [171] = sub_8004B5DC,
    [210] = sub_8004B6E0,
    [277] = sub_8004B9CC,
    [284] = sub_8004B8D8,
    [300] = sub_8004B730,
    [435] = sub_8004B638,
};

static uint32 object_has_renderer(const OBJECT_TYPE *type)
{
    return type->draw || type->draw_void || type->draw_view || type->draw_view_void;
}

void object_render(GAME_OBJECT *node, uint32 *ordering, uint32 **cursor, uint32 *end, MATRIX *view)
{
    const OBJECT_TYPE *type = &object_types[node->kind];
    GAME_OBJECT *object = node;
    if (type->draw_view)
        type->draw_view(object, ordering, cursor, end, view);
    else if (type->draw_view_void)
        type->draw_view_void(object, ordering, cursor, end, view);
    else if (type->draw)
        type->draw(object, ordering, cursor, end);
    else if (type->draw_void)
        type->draw_void(object, ordering, cursor, end);
}

static GAME_OBJECT *object_link(GAME_OBJECT *node, GAME_OBJECT **list)
{
    FUNCTION_MARKER(0x8004A1CC, "SCUS_942.49");
    GAME_OBJECT *head;
    node->previous = 0;
    head = *list;
    node->next = head;
    if (head != 0)
        head->previous = node;
    *list = node;
    return head;
}

static GAME_OBJECT *object_unlink(GAME_OBJECT *node, GAME_OBJECT **list)
{
    FUNCTION_MARKER(0x8004A1EC, "SCUS_942.49");
    GAME_OBJECT *previous = node->previous;
    GAME_OBJECT *next, *value, *head;
    if (previous != 0)
    {
        next = node->next;
        previous->next = next;
    }
    next = node->next;
    if (next != 0)
    {
        value = node->previous;
        next->previous = value;
    }
    head = *list;
    if (head == node)
    {
        head = node->next;
        *list = head;
    }
    return head;
}

static COLLISION_HANDLER collision_handler(uint32 left, uint32 right)
{
    FUNCTION_MARKER(0x8004A248, "SCUS_942.49");
    uint32 product, index;
    sint32 half;
    if (right < left)
    {
        uint32 temporary = left;
        left = right;
        right = temporary;
    }
    product = right * (right + 1);
    half = (sint32)product / 2;
    index = left + half;
    XASSERT(left < OBJECT_KIND_COUNT && right < OBJECT_KIND_COUNT);
    return collisions[index];
}

GAME_OBJECT *object_create(uint32 kind, const void *parameters)
{
    FUNCTION_MARKER(0x8004A294, "SCUS_942.49");
    if (kind >= OBJECT_KIND_COUNT)
        draft_unimplemented("Invalid object kind");
    const OBJECT_TYPE *type = &object_types[kind];
    GAME_OBJECT *header = heap_allocate(type->size + 48, sizeof(*header));
    if (!header)
        return 0;

    header->render_next = 0;
    header->collision_next = 0;
    header->removed = 0;
    header->kind = kind;
    header->radius = 0xFFFFFFFF;
    header->position[0] = 0;
    header->position[1] = 0;
    header->position[2] = 0;
    header->collidable = 0;
    for (uint32 index = 0; index < OBJECT_KIND_COUNT; ++index)
    {
        if (collision_handler(header->kind, index))
        {
            header->collidable = 1;
            break;
        }
    }

    uint32 initialized;
    if (type->construct_world)
        initialized = type->construct_world(header, parameters);
    else if (type->construct_debris)
        initialized = type->construct_debris(header, parameters);
    else if (type->construct_vehicle)
        initialized = type->construct_vehicle(header, parameters);
    else if (type->construct_skid)
        initialized = type->construct_skid(header, parameters);
    else if (type->construct_sound)
        initialized = type->construct_sound(header, parameters);
    else if (type->construct_proxy)
        initialized = type->construct_proxy(header, parameters);
    else if (type->construct_pickup)
        initialized = type->construct_pickup(header, parameters);
    else
        initialized = type->construct(header, parameters);
    if (!initialized)
    {
        heap_release(header);
        return 0;
    }
    object_link(header, kind == SOUND_KIND ? &object_lists.sounds : &object_lists.active);
    return header;
}

static uint32 object_list_contains(GAME_OBJECT *header, GAME_OBJECT *node)
{
    FUNCTION_MARKER(0x8004A4E4, "SCUS_942.49");
    while (node != 0)
    {
        if (node == header)
            return 1;
        node = node->next;
    }
    return 0;
}

static uint32 object_is_linked(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8004A514, "SCUS_942.49");
    GAME_OBJECT *header = object;

    if (object_list_contains(header, object_lists.active))
        return 1;
    if (object_list_contains(header, object_lists.sounds))
        return 1;
    return 0;
}

uint32 object_request_removal(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8004A570, "SCUS_942.49");
    if (object_is_linked(object))
        object->removed = 1;
    return 1;
}

static void object_destroy(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8004A410, "SCUS_942.49");
    uint32 kind = object->kind;
    const OBJECT_TYPE *type = &object_types[kind];
    if (type->release)
        type->release(object);
    else if (type->release_void)
        type->release_void(object);
    else if (type->finish)
        type->finish();
    else if (type->finish_void)
        type->finish_void();
    if (object->kind == SOUND_KIND)
        object_unlink(object, &object_lists.sounds);
    else
    {
        object_unlink(object, &object_lists.active);
        GAME_OBJECT *sound = object_lists.sounds;
        while (sound)
        {
            GAME_OBJECT *owner = sound->sound.owner;
            GAME_OBJECT *next = sound->next;
            if (owner == object)
                object_destroy(sound);
            sound = next;
        }
    }
    heap_release(object);
}

static void objects_clear_cells(void)
{
    FUNCTION_MARKER(0x8004A5A0, "SCUS_942.49");
    WORLD_CELL *cell = object_lists.cells;
    while (cell)
    {
        WORLD_CELL *next = cell->next;
        cell->render_head = 0;
        cell->collision_head = 0;
        cell->next = NULL;
        cell = next;
    }
    object_lists.cells = NULL;
}

static GAME_OBJECT *object_list_clear(GAME_OBJECT **list)
{
    FUNCTION_MARKER(0x8004A5D8, "SCUS_942.49");
    GAME_OBJECT *head = *list;
    uint32 pass = 0;

    if (head == 0)
        return head;
    while (pass != 4)
    {
        GAME_OBJECT *node = *list;
        while (node != 0)
        {
            GAME_OBJECT *next = node->next;
            object_destroy(node);
            node = next;
        }
        head = *list;
        ++pass;
        if (head == 0)
            return head;
    }
    *list = 0;
    return head;
}

GAME_OBJECT *objects_clear(void)
{
    FUNCTION_MARKER(0x8004A66C, "SCUS_942.49");
    objects_clear_cells();
    object_list_clear(&object_lists.active);
    return object_list_clear(&object_lists.sounds);
}

uint32 objects_collide(GAME_OBJECT *first, GAME_OBJECT *second)
{
    FUNCTION_MARKER(0x8004A6AC, "SCUS_942.49");
    uint32 first_kind = first->kind;
    uint32 second_kind = second->kind;
    if (second_kind < first_kind)
    {
        GAME_OBJECT *swap = first;
        first = second;
        second = swap;
    }
    COLLISION_HANDLER handler = collision_handler(first_kind, second_kind);
    if (handler)
        return handler(first, second);
    return 0;
}

static void objects_check_collisions(void)
{
    FUNCTION_MARKER(0x8004A734, "SCUS_942.49");
    WORLD_CELL *cell = object_lists.cells;

    while (cell != 0)
    {
        GAME_OBJECT *first = cell->collision_head;
        while (first != 0)
        {
            GAME_OBJECT *second = first->collision_next;
            uint32 neighbor = 0;
            for (;;)
            {
                while (second != 0)
                {
                    sint32 first_x = first->position[0];
                    sint32 first_y = first->position[1];
                    sint32 first_z = first->position[2];
                    sint32 second_x = second->position[0];
                    sint32 second_y = second->position[1];
                    uint32 second_radius = second->radius;
                    sint32 delta_x = first_x - second_x;
                    sint32 delta_y = first_y - second_y;
                    sint32 second_z = second->position[2];
                    uint32 first_radius = first->radius;
                    sint32 delta_z = first_z - second_z;
                    uint32 radius_sum = first_radius + second_radius;
                    uint32 radius_squared = radius_sum * radius_sum;

                    xport_gte_write_data(9, delta_x);
                    xport_gte_write_data(10, delta_y);
                    xport_gte_write_data(11, delta_z);
                    xport_gte_execute(0xA00428);
                    if ((sint32)first_radius >= 0 && (sint32)second_radius >= 0)
                    {
                        uint32 square_x = xport_gte_read_data(25);
                        uint32 square_y = xport_gte_read_data(26);
                        uint32 square_z = xport_gte_read_data(27);
                        uint32 distance_squared = square_x + square_y + square_z;
                        if ((sint32)distance_squared < (sint32)radius_squared)
                            objects_collide(first, second);
                    }
                    second = second->collision_next;
                }
                if (neighbor >= 4)
                    break;
                {
                    WORLD_CELL *adjacent = cell->neighbors[neighbor];
                    second = 0;
                    if (adjacent != 0)
                        second = adjacent->collision_head;
                }
                ++neighbor;
            }
            first = first->collision_next;
        }
        cell = cell->next;
    }
}

static WORLD_CELL *object_find_cell(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8004A874, "SCUS_942.49");
    sint16 raw_x = object->position[0];
    sint16 raw_z = object->position[2];
    uint32 cell_x = ((sint16)raw_x >> 10) + 32;
    sint32 cell_z = ((sint16)raw_z >> 10) + 32;

    if (cell_x >= 64 || cell_z < 0 || cell_z >= 64)
        return NULL;
    return terrain.grid[cell_z][cell_x];
}

uint32 object_outside_world(GAME_OBJECT *effect)
{
    FUNCTION_MARKER(0x8004A8F4, "SCUS_942.49");
    return object_find_cell(effect) == 0;
}

static void object_link_cell(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x8004A914, "SCUS_942.49");
    WORLD_CELL *cell = object_find_cell(object);
    if (!cell)
        return;
    if (!cell->render_head && !cell->collision_head)
    {
        WORLD_CELL *head = object_lists.cells;
        object_lists.cells = cell;
        cell->next = head;
    }
    if (object_has_renderer(&object_types[object->kind]))
    {
        object->render_next = cell->render_head;
        cell->render_head = object;
    }
    if (object->collidable)
    {
        object->collision_next = cell->collision_head;
        cell->collision_head = object;
    }
}

static void object_list_update(GAME_OBJECT *head)
{
    FUNCTION_MARKER(0x8004A9B0, "SCUS_942.49");
    GAME_OBJECT *node = head;
    while (node)
    {
        if (!node->removed)
        {
            const OBJECT_TYPE *type = &object_types[node->kind];
            if (type->update)
                type->update(node);
            else if (type->update_void)
                type->update_void(node);
        }
        node = node->next;
    }
    node = head;
    while (node)
    {
        uint32 removed = node->removed;
        GAME_OBJECT *next = node->next;
        if (removed)
            object_destroy(node);
        else if (object_has_renderer(&object_types[node->kind]) || node->collidable)
            object_link_cell(node);
        node = next;
    }
}

void objects_update(void)
{
    FUNCTION_MARKER(0x8004AA74, "SCUS_942.49");
    objects_check_collisions();
    objects_clear_cells();
    object_list_update(object_lists.active);
    object_list_update(object_lists.sounds);
}
