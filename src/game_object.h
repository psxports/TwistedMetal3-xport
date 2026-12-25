#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "psx.h"
#include "game_world.h"

typedef enum
{
    TIMER_REQUEST_MODE,
    TIMER_SET_FLAG,
    TIMER_GROUP_VISIBILITY,
    TIMER_PLAY_MUSIC,
    TIMER_SPAWN_EFFECTS,
    TIMER_SPAWN_VEHICLE
} TIMER_ACTION;

typedef struct
{
    uint32 type;
    uint32 actor;
    uint32 player;
    uint32 role;
    const sint16 *position;
    const sint16 *heading;
} VEHICLE_SPAWN;

typedef struct GAME_OBJECT GAME_OBJECT;

typedef struct
{
    uint32 sample;
    uint32 flags;
    GAME_OBJECT *owner;
    uint32 position[3];
    uint32 pitch;
    uint32 volume;
} SOUND_SPAWN;

typedef struct
{
    uint32 remaining;
    TIMER_ACTION action;
    uint32 count;
    uint32 arguments[8];
} GAME_TIMER;

typedef struct
{
    uint32 sample;
    GAME_OBJECT *owner;
    sint32 voice;
    uint32 flags;
    sint16 previous[3];
    sint16 position[3];
    uint32 age;
    sint32 duration;
    sint16 pitch;
    uint16 volume;
} GAME_SOUND;

typedef struct VEHICLE_CONTACT
{
    GAME_OBJECT *other;
    uint32 iteration;
    struct VEHICLE_CONTACT *next;
} VEHICLE_CONTACT;

#define RING_UNTEXTURED 0xFFFFFFFFu

typedef struct HIT_TARGET
{
    GAME_OBJECT *vehicle;
    struct HIT_TARGET *next;
} HIT_TARGET;

typedef struct
{
    HIT_TARGET *hits;
    GAME_OBJECT *children[4];
    const WORLD_UV *ring_texture;
} EFFECT_CONTACTS;

typedef struct
{
    GAME_OBJECT *owner;
    sint16 position[3];
    uint32 radius;
} PROXY_SPAWN;

typedef struct TARGET_RECORD
{
    GAME_OBJECT *vehicle;
    sint16 distance;
    sint16 angle;
    sint16 target_angle;
    struct TARGET_RECORD *next;
} TARGET_RECORD;

typedef enum
{
    CONTROL_NONE,
    CONTROL_PLAYER,
    CONTROL_AI,
    CONTROL_COAST
} VEHICLE_CONTROLLER;

typedef enum
{
    AI_STAY,
    AI_FOLLOW_ROUTE,
    AI_PURSUE,
    AI_CLOSE_RANGE,
    AI_OFF_ROUTE,
    AI_RECOVER
} AI_STATE;

typedef struct
{
    const char *name;
    sint32 cost;
    uint32 window, length;
    uint16 buttons[5];
} VEHICLE_COMMAND;

enum
{
    COMMAND_JUMP,
    COMMAND_FREEZE,
    COMMAND_REAR_ATTACK,
    COMMAND_INVISIBILITY,
    COMMAND_COUNT
};

extern const char *const vehicle_names[17];
extern const char *const weapon_names[16];
extern const char *const weapon_descriptions[16];
extern const VEHICLE_COMMAND vehicle_commands[COMMAND_COUNT];

typedef struct
{
    uint16 buttons;
    uint32 tick;
} BUTTON_EVENT;

typedef struct
{
    uint32 steering, throttle, brake, reverse, gear;
    uint32 fire_weapon, fire_guns, turbo, handbrake;
    uint32 weapon, command;
    uint8 pad_type, axis_flags;
    sint16 twist_steering, stick_steering;
    sint16 twist_throttle, stick_throttle_x, stick_throttle_y;
    sint16 twist_brake, stick_brake_x, stick_brake_y;
    BUTTON_EVENT history[5];
} VEHICLE_INPUT;

typedef struct
{
    sint16 minimum[3], maximum[3], extent[3];
    SVECTOR corners[8];
    CollisionPolygon faces[6];
} VEHICLE_BOX;

extern const uint8 vehicle_face_corners[6][4];

typedef struct
{
    const VEHICLE_GROUP *group;
    GAME_OBJECT *trail;
    sint16 direction[3];
    sint8 compression;
    sint16 radius, width;
    uint32 force, travel, brake, torque, rotation;
    uint16 phase;
    sint16 steering;
    uint32 inertia, gear_inertia[6];
    uint8 steered, driven, effect_timer[3];
} VEHICLE_WHEEL;

typedef struct
{
    const VEHICLE_PROFILE *profile;
    VEHICLE_BOX bounds, suspension;
    VEHICLE_WHEEL wheels[4];
    GAME_OBJECT *skid_head, *skid_tail;
    uint32 skid_count;
    uint32 gear_damping[6];
    uint32 traction, brake_force, travel_scale, rotation_scale;
    uint32 travel, wheel_speed;
    GAME_OBJECT *drill_target;
    sint16 center[3], face_center[6][3];
    const VEHICLE_MODEL *models[3];
    uint32 actor, player, type;
    sint8 role;
    sint16 reverse_timer;
    VEHICLE_INPUT input;
    uint32 turbo_energy, turbo_capacity;
    uint32 command_energy, command_capacity;
    VEHICLE_CONTROLLER controller;
    AI_STATE ai_state, saved_state;
    sint8 objective, desired_steering, desired_acceleration, desired_brake;
    sint16 assigned_phase, current_phase;
    sint16 recovery_timer, recovery_phase;
    AI_ACTION_GROUP action_groups[12];
    sint16 health_ratio, health_threshold;
    uint8 attackers, attacker_limit;
    sint16 turbo_time;
    uint16 action_delay, alternate_delay, action_timer;
    sint16 remote_timer, turbo_delay_range, turbo_delay;
    sint16 command_range, command_timer, alternate_range, alternate_timer;
    uint16 route_delay, route_timer;
    sint16 predicted_location[2], predicted_speed;
    sint16 point_direction[2], point_distance;
    sint16 nearest_point, previous_point, next_point, target_point;
    sint16 route[100], health_index;
    uint8 route_count, route_index;
    uint8 jump_triggered, turbo_triggered, braking_started;
    sint16 turn_score, route_speed, braking_speed, lookahead_distance;
    const NAV_LAYER *layer, *remote_layer;
    const NAV_REGION *region;
    sint16 location[2], remote_location[2], forward_probe[2], left_probe[2], right_probe[2];
    sint16 predicted_direction[2], barrier_hit[2], route_probe[2];
    uint32 capacity;
    uint32 *damage;
    GAME_OBJECT *target;
    TARGET_RECORD *records;
    TARGET_RECORD *nearest;
    TARGET_RECORD *selected;
    VEHICLE_CONTACT *contacts;
    HIT_TARGET *hits;
    GAME_OBJECT *travel_sound;
    GAME_OBJECT *engine_sound;
    GAME_OBJECT *special_sound;
} VEHICLE_STATE;

enum { PICKUP_LOCKED, PICKUP_WAITING, PICKUP_ACTIVE };

typedef struct
{
    MATRIX transform;
    const PICKUP_MESH *geometry;
    sint32 sector;
    uint16 units;
    uint16 elapsed;
    uint16 angle;
    uint16 delay;
    uint8 kind;
    uint8 state;
    uint8 base_delay;
} GAME_PICKUP;

typedef struct
{
    WORLD_SECTOR *sector;
    const SECTOR_STAGE *stage;
    MATRIX transform;
    uint32 age;
    uint32 angular_speed;
    uint32 speed;
    uint16 period;
    uint16 angle;
    uint16 particle_index;
    uint8 rotating;
    uint8 translating;
} SECTOR_MOTION;

typedef struct
{
    const WORLD_FACE *face;
    const SVECTOR *vertices;
    uint32 center[3];
    uint32 velocity[3];
} DEBRIS_SPAWN;

typedef struct
{
    sint16 previous[3];
    uint32 position[3];
    uint32 velocity[3];
    uint32 gravity;
    MATRIX rotation;
    MATRIX transform;
    uint32 timer;
    sint32 radius;
    SVECTOR vertices[4];
    uint32 packet[13];
} DEBRIS;

typedef struct
{
    const VECTOR *position;
    const SVECTOR *axis;
    uint32 width, surface;
} SKID_SPAWN;

typedef struct
{
    GAME_OBJECT *next;
    SVECTOR vertices[4];
    uint8 shade[2], surface;
} SKID_MARK;

struct GAME_OBJECT
{
    uint32 kind;
    GAME_OBJECT *previous;
    GAME_OBJECT *next;
    GAME_OBJECT *render_next;
    GAME_OBJECT *collision_next;
    uint32 removed;
    uint32 radius;
    sint16 position[3];
    uint32 collidable;
    union
    {
        GAME_TIMER timer;
        GAME_SOUND sound;
        SKID_MARK skid;
        VEHICLE_STATE vehicle;
        EFFECT_CONTACTS contacts;
        const EFFECT_ANIMATION *animation;
        const WORLD_UV *trail_texture;
        GAME_OBJECT *proxy_owner;
        GAME_PICKUP pickup;
        DEBRIS debris;
        const PORTAL_RECORD *portal;
        struct
        {
            const BILLBOARD_RECORD *record;
            sint16 width, height, angle;
        } billboard;
        struct
        {
            MATRIX transform;
            const PROP_RECORD *record;
            uint32 age;
            sint16 velocity[3], minimum_y;
            uint16 health;
        } prop;
        SECTOR_MOTION motion;
        struct
        {
            WORLD_HIT projectile_hit;
            char shooter_name[16];
            const char *weapon_name;
        };
    };
};

typedef struct
{
    GAME_OBJECT *active;
    GAME_OBJECT *sounds;
    struct WORLD_CELL *cells;
} OBJECT_LISTS;

extern OBJECT_LISTS object_lists;

uint32 pickup_initialize(GAME_OBJECT *object, const PICKUP_RECORD *record);
void pickup_release(GAME_OBJECT *object);
void pickup_update(GAME_OBJECT *object);
uint32 pickup_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **packets, uint32 *packet_end, MATRIX *camera);
uint32 pickup_collect(GAME_OBJECT *vehicle, GAME_OBJECT *object);
void pickup_register_health(GAME_OBJECT *object);

uint32 proxy_initialize(GAME_OBJECT *object, const PROXY_SPAWN *spawn);
uint32 proxy_collide(GAME_OBJECT *object, GAME_OBJECT *proxy);
uint32 effect_create_proxies(GAME_OBJECT *owner, const sint16 *position);
uint32 effect_remove_proxies(GAME_OBJECT *owner);
uint32 effect_record_hit(GAME_OBJECT *owner, GAME_OBJECT *vehicle);
void effect_clear_hits(GAME_OBJECT *owner);

GAME_OBJECT *object_create(uint32 kind, const void *parameters);
uint32 object_request_removal(GAME_OBJECT *object);
uint32 object_outside_world(GAME_OBJECT *effect);
uint32 objects_collide(GAME_OBJECT *first, GAME_OBJECT *second);
GAME_OBJECT *objects_clear(void);
void objects_update(void);
void object_render(GAME_OBJECT *node, uint32 *ordering, uint32 **cursor, uint32 *end, MATRIX *view);

#endif
