#include "game.h"
#include "hd.h"

OBJECT_LISTS object_lists;
VEHICLE_PHYSICS vehicle_physics;

/* display names at 0x8007fe8c and weapon labels at 0x8007e130 */
const char *const vehicle_names[17] = {"AUGER", "AXEL", "CLUB KID", "FIRESTARTER", "FLOWER POWER", "MR. GRIMM", "HAMMERHEAD", "MINION", "OUTLAW", "ROADKILL", "SPECTRE", "SWEET TOOTH", "THUMPER", "WARTHOG", "DARKSIDE", "PRIMEVAL", "CREAM PUFF"};

/* sound and handlers from the 24 records at 0x8007e270 */
PROJECTILE_BEHAVIOR projectile_behaviors[24] = {
    {15, 1880, 128, projectile_update_guided,      NULL,                       projectile_draw_standard,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {15, 1560, 128, projectile_update_guided,      NULL,                       projectile_draw_standard,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {15, 1180, 160, projectile_update_guided,      NULL,                       projectile_draw_standard,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {7,  1180, 128, projectile_update_guided,      NULL,                       projectile_draw_freeze,                NULL,                           projectile_freeze_vehicle,   projectile_freeze_surface  },
    {13, 2000, 128, projectile_update_animated,    NULL,                       projectile_draw_napalm,                NULL,                           projectile_ignite_vehicle,   projectile_ignite_surface  },
    {15, 1180, 128, NULL,                          projectile_update_ricochet, projectile_draw_ricochet,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {14, 1280, 128, projectile_update_guided,      NULL,                       projectile_draw_standard,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {15, 880,  128, projectile_update_rain,        NULL,                       projectile_draw_standard,              projectile_release_rain,        projectile_hit_vehicle,      projectile_hit_surface     },
    {22, 1180, 160, projectile_update_animated,    NULL,                       projectile_draw_mortar,                NULL,                           projectile_mortar_vehicle,   projectile_mortar_surface  },
    {15, 1180, 128, projectile_update_guided,      NULL,                       projectile_draw_standard,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {15, 1180, 128, projectile_update_guided,      NULL,                       projectile_draw_standard,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {15, 1180, 128, projectile_update_guided,      NULL,                       projectile_draw_standard,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {15, 1880, 128, projectile_update_guided,      NULL,                       projectile_draw_standard,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {15, 1880, 128, projectile_update_guided,      NULL,                       projectile_draw_standard,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {15, 1200, 128, projectile_update_warthog,     NULL,                       projectile_draw_standard,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {15, 1200, 128, projectile_update_spectre,     NULL,                       projectile_draw_standard,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {15, 1200, 128, projectile_update_sweet_tooth, NULL,                       projectile_draw_sweet_tooth,           projectile_release_sweet_tooth, projectile_hit_vehicle,      projectile_hit_surface     },
    {0,  1880, 128, projectile_update_animated,    NULL,                       projectile_draw_roadkill_and_primeval, NULL,                           projectile_roadkill_vehicle, projectile_roadkill_surface},
    {15, 1400, 128, projectile_update_guided,      NULL,                       projectile_draw_grimm_and_primeval,    NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {15, 1080, 160, projectile_update_guided,      NULL,                       projectile_draw_standard,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {15, 1280, 128, projectile_update_guided,      NULL,                       projectile_draw_standard,              NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {-1, 1280, 128, projectile_update_guided,      NULL,                       projectile_draw_flower_power,          NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {15, 1080, 128, projectile_update_guided,      NULL,                       projectile_draw_roadkill_and_primeval, NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
    {0,  1280, 128, projectile_update_guided,      NULL,                       projectile_draw_grimm_and_primeval,    NULL,                           projectile_hit_vehicle,      projectile_hit_surface     },
};

uint32 impact_thresholds[6];

/* projectile defaults from 0x8002c334, mutable for cheats and firing effects */
PROJECTILE_SPEC projectile_specs[24] = {
    {8192,  6000,  1200, 400,  0,    300,  0,  800,  0, 0,   0, 0,     0, 256, 0,   0,   0,   1, 8, 2, 10,  255, 255, 32 },
    {8192,  6000,  1090, 200,  0,    400,  0,  2000, 0, 0,   0, 0,     0, 256, 0,   0,   0,   1, 8, 2, 10,  192, 0,   192},
    {8192,  6000,  1780, 600,  0,    800,  0,  0,    0, 0,   0, 0,     0, 384, 0,   0,   0,   1, 8, 2, 10,  0,   0,   240},
    {8192,  4600,  400,  200,  0,    200,  0,  1000, 0, 0,   0, 0,     0, 256, 0,   0,   0,   1, 8, 2, 10,  0,   0,   208},
    {16384, 5466,  512,  300,  0,    600,  0,  100,  0, 0,   0, -2048, 0, 256, 0,   0,   0,   1, 8, 2, 10,  255, 128, 32 },
    {0,     5000,  0,    500,  1800, 400,  80, 0,    0, 0,   0, 0,     0, 256, 0,   0,   0,   0, 0, 0, 0,   0,   0,   0  },
    {8192,  10000, 400,  164,  0,    80,   0,  140,  0, 0,   0, 0,     0, 256, 0,   0,   0,   1, 4, 2, 8,   80,  0,   0  },
    {8192,  6000,  1024, 200,  0,    200,  0,  0,    0, 0,   0, -1600, 0, 512, 100, 8,   180, 2, 8, 2, 128, 0,   120, 0  },
    {8192,  4363,  1240, 639,  0,    500,  0,  800,  0, 0,   0, -3320, 0, 256, 0,   0,   0,   1, 8, 2, 18,  64,  64,  64 },
    {8192,  5000,  3000, 0,    0,    0,    0,  0,    0, 0,   0, 0,     0, 256, 0,   0,   0,   1, 8, 2, 10,  0,   120, 0  },
    {8192,  7000,  3000, 0,    0,    0,    0,  0,    0, 0,   0, 0,     0, 256, 0,   0,   0,   1, 8, 2, 10,  0,   120, 0  },
    {8192,  5000,  3000, 0,    0,    0,    0,  0,    0, 0,   0, 0,     0, 256, 0,   0,   0,   1, 8, 2, 10,  0,   120, 0  },
    {8192,  5000,  3000, 0,    0,    0,    0,  0,    0, 0,   0, 0,     0, 256, 0,   0,   0,   1, 8, 2, 10,  0,   120, 0  },
    {8192,  5000,  3000, 0,    0,    0,    0,  0,    0, 0,   0, 0,     0, 256, 0,   0,   0,   1, 8, 2, 10,  0,   120, 0  },
    {8192,  5000,  1300, 100,  0,    130,  0,  1600, 0, 90,  0, 0,     0, 256, 0,   0,   0,   1, 8, 2, 10,  0,   120, 0  },
    {8192,  5000,  1000, 100,  0,    400,  0,  2400, 1, 180, 0, 0,     0, 256, 0,   0,   0,   1, 8, 2, 10,  0,   120, 0  },
    {8192,  5000,  3222, 200,  0,    200,  0,  800,  0, 0,   0, 0,     0, 256, 128, 128, 128, 3, 0, 0, 128, 0,   0,   0  },
    {8192,  5000,  2048, 1000, 0,    700,  0,  100,  0, 0,   0, -1760, 0, 256, 0,   0,   0,   1, 8, 2, 10,  0,   120, 0  },
    {8192,  5000,  3700, 200,  0,    1000, 0,  0,    0, 0,   0, 0,     0, 256, 0,   0,   0,   0, 0, 0, 0,   0,   0,   0  },
    {8192,  4096,  1400, 196,  0,    600,  0,  1024, 0, 120, 0, 0,     0, 256, 0,   0,   0,   1, 8, 2, 10,  120, 0,   0  },
    {10000, 5000,  1200, 100,  100,  300,  0,  2000, 1, 160, 0, 0,     0, 512, 0,   0,   0,   1, 8, 2, 10,  0,   0,   200},
    {8192,  4000,  2048, 100,  100,  340,  0,  2000, 1, 160, 0, -512,  0, 512, 0,   0,   0,   0, 0, 0, 0,   0,   0,   0  },
    {8192,  5000,  1024, 100,  100,  600,  0,  2000, 0, 160, 0, 0,     0, 512, 0,   0,   0,   1, 8, 2, 12,  120, 0,   0  },
    {8192,  6000,  3222, 100,  100,  340,  0,  2000, 1, 180, 0, -512,  0, 512, 0,   0,   0,   2, 8, 2, 128, 0,   0,   0  },
};

uint32 special_recharge_period[16];

/* weapon descriptors at 0x8007e130 and timing defaults from setup */
const WEAPON_SPEC weapon_specs[15] = {
    {2, 10, 8,  0,  4096, weapon_fire_selected_projectile},
    {0, 10, 8,  1,  4096, weapon_fire_selected_projectile},
    {0, 5,  8,  2,  4096, weapon_fire_selected_projectile},
    {0, 10, 8,  3,  4096, weapon_fire_selected_projectile},
    {1, 10, 8,  4,  4096, weapon_fire_selected_projectile},
    {0, 5,  10, 0,  4096, weapon_fire_remote             },
    {0, 3,  8,  5,  4096, weapon_fire_selected_projectile},
    {0, 30, 8,  6,  820,  weapon_fire_selected_projectile},
    {0, 10, 8,  7,  4096, weapon_fire_rain               },
    {0, 10, 8,  8,  4096, weapon_fire_selected_projectile},
    {0, 10, 10, 1,  4096, weapon_fire_radar              },
    {0, 10, 10, 1,  4096, weapon_fire_eye                },
    {0, 10, 10, 1,  4096, weapon_fire_spaceship          },
    {0, 10, 25, 0,  4096, weapon_fire_lightning          },
    {0, 10, 8,  13, 4096, weapon_fire_selected_projectile},
};

const SPECIAL_SPEC special_specs[16] = {
    {2, 3, 184320, 4096,  weapon_fire_auger_special       },
    {2, 5, 245760, 4096,  weapon_fire_axel_special        },
    {2, 5, 204800, 4096,  weapon_fire_club_kid_special    },
    {2, 4, 184320, 4096,  weapon_fire_firestarter_special },
    {2, 5, 122880, 4096,  weapon_fire_flower_power_special},
    {2, 3, 245760, 4096,  weapon_fire_mr_grimm_special    },
    {2, 4, 143360, 4096,  weapon_fire_hammerhead_special  },
    {2, 5, 122880, 4096,  weapon_fire_minion_special      },
    {2, 5, 184320, 16384, weapon_fire_outlaw_special      },
    {2, 5, 184320, 4096,  weapon_fire_roadkill_special    },
    {2, 5, 184320, 4096,  weapon_fire_spectre_special     },
    {2, 5, 245760, 4096,  weapon_fire_sweet_tooth_special },
    {2, 4, 245760, 4096,  weapon_fire_thumper_special     },
    {2, 5, 245760, 4096,  weapon_fire_warthog_special     },
    {2, 5, 245760, 4096,  weapon_fire_darkside_special    },
    {2, 5, 245760, 4096,  weapon_fire_primeval_special    },
};

const char *const weapon_names[16] = {"FIRE", "HOMING", "POWER", "FREEZE", "NAPALM", "REMOTE", "RICOCHET", "SPEED", "RAIN", "MORTAR", "RADAR", "EYE", "SPACESHIP", "LIGHTNING", "DUMMY2", "SPECIAL"};

const char *const weapon_descriptions[16] = {"FIRE MISSILE", "HOMING MISSILE", "POWER MISSILE", "FREEZE MISSILE", "NAPALM", "REMOTE BOMB", "RICOCHET", "SPEED MISSILE", "RAIN MISSILE", "MORTAR", "ENERGY BEAM", "ENERGY BEAM", "ENERGY BEAM", "LIGHTNING", "DUMMY", "SPECIAL"};

typedef uint32 (*COLLISION_HANDLER)(GAME_OBJECT *first, GAME_OBJECT *second);

typedef struct
{
    uint32 size;
    uint32 (*construct)(GAME_OBJECT *object, const uint32 *arguments);
    uint32 (*construct_world)(GAME_OBJECT *object, const WORLD_OBJECT *record);
    uint32 (*construct_debris)(GAME_OBJECT *object, const DEBRIS_SPAWN *spawn);
    uint32 (*construct_vehicle)(GAME_OBJECT *object, const VEHICLE_SPAWN *spawn);
    uint32 (*construct_bullet)(GAME_OBJECT *object, const BULLET_SPAWN *spawn);
    uint32 (*construct_projectile)(GAME_OBJECT *object, const PROJECTILE_SPAWN *spawn);
    uint32 (*construct_charge)(GAME_OBJECT *object, const CHARGE_SPAWN *spawn);
    uint32 (*construct_sparks)(GAME_OBJECT *object, const SPARK_SPAWN *spawn);
    uint32 (*construct_impact)(GAME_OBJECT *object, const IMPACT_SPAWN *spawn);
    uint32 (*construct_emitter)(GAME_OBJECT *object, GAME_OBJECT *const *owner);
    uint32 (*construct_flame)(GAME_OBJECT *object, const FLAME_EMITTER *emitter);
    uint32 (*construct_rain)(GAME_OBJECT *object, const RAIN_SPAWN *spawn);
    uint32 (*construct_beam)(GAME_OBJECT *object, const BEAM_SPAWN *spawn);
    uint32 (*construct_ring)(GAME_OBJECT *object, const RING_SPAWN *spawn);
    uint32 (*construct_vortex)(GAME_OBJECT *object, const VORTEX_SPAWN *spawn);
    uint32 (*construct_pulse_emitter)(GAME_OBJECT *object, GAME_OBJECT *const *owner);
    uint32 (*construct_pulse)(GAME_OBJECT *object, const PULSE_EMITTER *emitter);
    uint32 (*construct_bolt)(GAME_OBJECT *object, const BOLT_SPAWN *spawn);
    uint32 (*construct_lightning)(GAME_OBJECT *object, const LIGHTNING_SPAWN *spawn);
    uint32 (*construct_wreck)(GAME_OBJECT *object, const WRECK_SPAWN *spawn);
    uint32 (*construct_surface)(GAME_OBJECT *object, const SURFACE_SPAWN *spawn);
    uint32 (*construct_fire)(GAME_OBJECT *object, const FIRE_SPAWN *spawn);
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

enum
{
    OBJECT_KIND_COUNT = 31,
    SOUND_KIND = 22
};

/* SCUS_942.49 object kinds at 0x8007f2a0 */
static const OBJECT_TYPE object_types[OBJECT_KIND_COUNT] = {
    [0] = {.size = 4404, .construct_vehicle = vehicle_initialize, .update = vehicle_update, .draw_view_void = vehicle_draw, .release_void = vehicle_release},
    [1] = {.size = 104, .construct_bullet = bullet_initialize, .update = bullet_update, .draw = bullet_draw},
    [2] = {.size = 52, .construct_pickup = pickup_initialize, .update_void = pickup_update, .draw_view = pickup_draw, .release_void = pickup_release},
    [3] = {.size = 92, .construct = sector_motion_initialize, .update = sector_motion_update, .draw_view_void = sector_motion_draw},
    [4] = {.size = 32, .construct_impact = impact_initialize, .update = impact_update, .draw = impact_draw, .finish_void = impact_finish},
    [5] = {.size = 584, .construct_sparks = sparks_initialize, .update = sparks_update, .draw_view = sparks_draw},
    [6] = {.size = 28, .construct_fire = fire_initialize, .update = fire_update, .draw = fire_draw},
    [7] = {.size = 16, .construct_world = portal_initialize, .update_void = portal_update},
    [8] = {.size = 344, .construct_projectile = projectile_initialize, .update_void = projectile_update, .draw_view_void = projectile_draw, .release = projectile_release},
    [9] = {.size = 308, .construct_ring = ring_initialize, .update_void = ring_update, .draw_view = ring_draw, .release_void = ring_release},
    [10] = {.size = 44, .construct_charge = charge_initialize, .update = charge_update, .draw_view = charge_draw, .release = charge_release},
    [11] = {.size = 24, .construct_world = billboard_initialize, .draw = billboard_draw},
    [12] = {.size = 44, .construct = timer_initialize, .update = timer_update},
    [13] = {.size = 116, .construct_wreck = wreck_initialize, .update = wreck_update, .draw_view_void = wreck_draw},
    [14] = {.size = 192, .construct_debris = debris_initialize, .update_void = debris_update, .draw_view_void = debris_draw},
    [15] = {.size = 88, .construct_vortex = vortex_initialize, .update = vortex_update, .draw_view_void = vortex_draw, .release = vortex_release},
    [16] = {.size = 8, .construct_proxy = proxy_initialize},
    [17] = {.size = 68, .construct_rain = rain_initialize, .update = rain_update, .draw_view = rain_draw, .release_void = rain_release},
    [18] = {.size = 52, .construct_flame = flame_initialize, .update = flame_update, .draw = flame_draw, .finish_void = flame_finish},
    [19] = {.size = 40, .construct_emitter = emitter_initialize, .update = emitter_update, .finish_void = emitter_finish},
    [20] = {.size = 80, .construct_beam = beam_initialize, .update = beam_update, .draw = beam_draw, .finish = beam_finish},
    [21] = {.size = 40, .construct_skid = skid_initialize, .draw_void = skid_draw},
    [22] = {.size = 44, .construct_sound = sound_initialize, .update = sound_update, .release_void = sound_release},
    [23] = {.size = 56, .construct_world = prop_initialize, .update = prop_update, .draw_view_void = prop_draw, .release = prop_release},
    [24] = {.size = 224, .construct_bolt = bolt_initialize, .update = bolt_update, .draw_view_void = bolt_draw},
    [25] = {.size = 168, .construct_lightning = lightning_initialize, .update = lightning_update, .draw_void = lightning_draw, .release = lightning_release},
    [26] = {.size = 32, .construct_surface = expanding_initialize, .update = expanding_update, .draw_view = expanding_draw},
    [27] = {.size = 40, .construct_surface = spray_initialize, .update = spray_update, .draw_void = spray_draw},
    [28] = {.size = 44, .construct_surface = falling_initialize, .update = falling_update, .draw_void = falling_draw},
    [29] = {.size = 88, .construct_pulse = pulse_initialize, .update = pulse_update, .draw_view_void = pulse_draw, .finish_void = pulse_finish},
    [30] = {.size = 80, .construct_pulse_emitter = pulse_emitter_initialize, .update = pulse_emitter_update, .finish_void = pulse_emitter_finish},
};

/* lower triangle from 0x8007f50c */
static const COLLISION_HANDLER collisions[OBJECT_KIND_COUNT * (OBJECT_KIND_COUNT + 1) / 2] = {
    [0] = vehicles_collide,
    [1] = vehicle_intersect_bullet,
    [3] = pickup_collect,
    [21] = vehicle_ignite,
    [28] = portal_teleport,
    [36] = vehicle_intersect_projectile,
    [45] = ring_hit_vehicle,
    [55] = vehicle_touch_charge,
    [120] = vortex_pull_vehicle,
    [136] = proxy_collide,
    [171] = flame_hit_vehicle,
    [210] = beam_hit_vehicle,
    [277] = bullet_hit_prop,
    [284] = projectile_hit_prop,
    [300] = bolt_hit_vehicle,
    [435] = pulse_hit_vehicle,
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
    GAME_OBJECT *next, *head;
    if (previous != 0)
    {
        previous->next = node->next;
    }
    next = node->next;
    if (next != 0)
    {
        next->previous = node->previous;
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
    uint32 index;
    if (right < left)
    {
        uint32 temporary = left;
        left = right;
        right = temporary;
    }
    index = left + (sint32)(right * (right + 1)) / 2;
    XASSERT(left < OBJECT_KIND_COUNT && right < OBJECT_KIND_COUNT);
    return collisions[index];
}

GAME_OBJECT *object_create(uint32 kind, const void *parameters)
{
    FUNCTION_MARKER(0x8004A294, "SCUS_942.49");
    if (kind >= OBJECT_KIND_COUNT)
        game_fail("Invalid object kind");
    const OBJECT_TYPE *type = &object_types[kind];
    GAME_OBJECT *header = heap_allocate(type->size + 48, sizeof(*header));
    if (!header)
        return 0;

    hd_forget_object(header);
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
    else if (type->construct_bullet)
        initialized = type->construct_bullet(header, parameters);
    else if (type->construct_projectile)
        initialized = type->construct_projectile(header, parameters);
    else if (type->construct_charge)
        initialized = type->construct_charge(header, parameters);
    else if (type->construct_sparks)
        initialized = type->construct_sparks(header, parameters);
    else if (type->construct_impact)
        initialized = type->construct_impact(header, parameters);
    else if (type->construct_emitter)
        initialized = type->construct_emitter(header, parameters);
    else if (type->construct_flame)
        initialized = type->construct_flame(header, parameters);
    else if (type->construct_rain)
        initialized = type->construct_rain(header, parameters);
    else if (type->construct_beam)
        initialized = type->construct_beam(header, parameters);
    else if (type->construct_ring)
        initialized = type->construct_ring(header, parameters);
    else if (type->construct_vortex)
        initialized = type->construct_vortex(header, parameters);
    else if (type->construct_pulse_emitter)
        initialized = type->construct_pulse_emitter(header, parameters);
    else if (type->construct_pulse)
        initialized = type->construct_pulse(header, parameters);
    else if (type->construct_bolt)
        initialized = type->construct_bolt(header, parameters);
    else if (type->construct_lightning)
        initialized = type->construct_lightning(header, parameters);
    else if (type->construct_wreck)
        initialized = type->construct_wreck(header, parameters);
    else if (type->construct_surface)
        initialized = type->construct_surface(header, parameters);
    else if (type->construct_fire)
        initialized = type->construct_fire(header, parameters);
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

    if (object_list_contains(header, object_lists.active) || object_list_contains(header, object_lists.sounds))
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
    {
        for (GAME_OBJECT *node = object_lists.active; node; node = node->next)
        {
            if (node->kind == 25 && node->lightning.voice == object)
                node->lightning.voice = NULL;
        }
        object_unlink(object, &object_lists.sounds);
    }
    else
    {
        object_unlink(object, &object_lists.active);
        if (kind == 24 && object->bolt.source)
        {
            LIGHTNING *source = &object->bolt.source->lightning;
            for (uint32 i = 0; i < 16; ++i)
            {
                if (source->bolts[i] == object)
                    source->bolts[i] = NULL;
            }
        }
        if (kind == 0 || kind == 6 || kind == 25)
        {
            for (GAME_OBJECT *node = object_lists.active; node; node = node->next)
            {
                if (kind == 6 && node->kind == 0 && node->vehicle.fire == object)
                    node->vehicle.fire = NULL;
                if (kind == 0 && node->kind == 0)
                {
                    VEHICLE_STATE *vehicle = &node->vehicle;
                    if (vehicle->target == object)
                    {
                        vehicle->target = NULL;
                        vehicle->selected = NULL;
                    }
                    TARGET_RECORD **link = &vehicle->nearest;
                    while (*link)
                    {
                        TARGET_RECORD *record = *link;
                        if (record->vehicle == object)
                        {
                            if (vehicle->selected == record)
                                vehicle->selected = NULL;
                            *link = record->next;
                            record->vehicle = NULL;
                            break;
                        }
                        link = &record->next;
                    }
                }
                if (kind == 0 && node->kind == 9 && node->ring.owner == object)
                    node->ring.owner = NULL;
                if (kind == 0 && node->kind == 15 && node->vortex.owner == object)
                {
                    node->vortex.owner_role = object->vehicle.role;
                    node->vortex.owner = NULL;
                }
                if (kind == 0 && node->kind == 18 && node->flame.owner == object)
                    node->flame.owner = NULL;
                if (kind == 0 && node->kind == 19 && node->emitter.owner == object)
                    node->emitter.owner = NULL;
                if (kind == 0 && node->kind == 20 && node->beam.owner == object)
                    node->beam.owner = NULL;
                if (kind == 25 && node->kind == 24 && node->bolt.source == object)
                    node->bolt.source = NULL;
                if (kind == 0 && node->kind == 24 && node->bolt.target == object)
                {
                    node->bolt.target = NULL;
                    node->bolt.lost_target = 1;
                }
                if (kind == 0 && node->kind == 25 && node->lightning.owner == object)
                {
                    for (uint32 axis = 0; axis < 3; ++axis)
                    {
                        node->position[axis] = object->position[axis];
                    }
                    node->lightning.owner = NULL;
                }
                if (kind == 0 && node->kind == 29 && node->pulse.owner == object)
                    node->pulse.owner = NULL;
                if (kind == 0 && node->kind == 30 && node->pulse_emitter.owner == object)
                    node->pulse_emitter.owner = NULL;
            }
        }
        GAME_OBJECT *sound = object_lists.sounds;
        while (sound)
        {
            GAME_OBJECT *next = sound->next;
            if (sound->sound.owner == object)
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
                    uint32 second_radius = second->radius;
                    sint32 delta_y = first->position[1] - second->position[1];
                    uint32 first_radius = first->radius;
                    sint32 delta_z = first->position[2] - second->position[2];
                    uint32 radius_sum = first_radius + second_radius;

                    xport_gte_write_data(9, first->position[0] - second->position[0]);
                    xport_gte_write_data(10, delta_y);
                    xport_gte_write_data(11, delta_z);
                    xport_gte_execute(0xA00428);
                    if ((sint32)first_radius >= 0 && (sint32)second_radius >= 0)
                    {
                        uint32 square_x = xport_gte_read_data(25);
                        uint32 square_y = xport_gte_read_data(26);
                        if ((sint32)(square_x + square_y + xport_gte_read_data(27)) < (sint32)(radius_sum * radius_sum))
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
    uint32 cell_x = (object->position[0] >> 10) + 32;
    sint32 cell_z = (object->position[2] >> 10) + 32;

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
        GAME_OBJECT *next = node->next;
        if (node->removed)
            object_destroy(node);
        else if (object_has_renderer(&object_types[node->kind]) || node->collidable)
            object_link_cell(node);
        node = next;
    }
}

/* rebuild spatial links after applying a checkpoint without advancing physics */
void objects_refresh_cells(void)
{
    objects_clear_cells();
    for (GAME_OBJECT *node = object_lists.active, *next; node; node = next)
    {
        next = node->next;
        if (node->removed)
            object_destroy(node);
        else if (object_has_renderer(&object_types[node->kind]) || node->collidable)
            object_link_cell(node);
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
