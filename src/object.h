#ifndef OBJECT_H
#define OBJECT_H

#include "psx.h"
#include "world.h"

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

typedef struct
{
    uint16 mode;
    GAME_OBJECT *owner;
    const sint16 *position;
} CHARGE_SPAWN;

typedef struct
{
    MATRIX transform;
    GAME_OBJECT *owner;
    uint16 mode;
} PLACED_CHARGE;

typedef struct
{
    uint32 lifetime;
    uint32 speed;
    uint32 impact_force;
    uint32 recoil;
    uint32 vertical_impulse;
    uint16 radius;
    uint16 damage;
    uint16 homing_strength;
    uint16 full_homing;
    uint16 spread_period;
    sint16 offset_x;
    sint16 offset_y;
    sint16 offset_z;
    uint16 explosion_size;
    uint8 rear_width;
    uint8 front_width;
    uint16 length;
    uint8 trail_type;
    uint16 trail_count;
    uint16 trail_interval;
    uint16 trail_size;
    uint8 red;
    uint8 green;
    uint8 blue;
} PROJECTILE_SPEC;

typedef struct
{
    GAME_OBJECT *owner;
    const SVECTOR *position;
    const sint16 *axis;
    uint32 speed;
} BULLET_SPAWN;

typedef struct
{
    uint32 weapon, variant;
    GAME_OBJECT *owner, *target;
    const SVECTOR *position;
    MATRIX *aim;
    uint32 suppress_recoil;
} PROJECTILE_SPAWN;

typedef struct
{
    sint16 sample, pitch, volume;
    uint32 (*update)(GAME_OBJECT *);
    void (*update_void)(GAME_OBJECT *);
    uint32 (*draw)(GAME_OBJECT *, uint32 *, uint32 **, uint32 *, MATRIX *);
    uint32 (*release)(GAME_OBJECT *);
    uint32 (*hit_vehicle)(GAME_OBJECT *, GAME_OBJECT *);
    uint32 (*hit_surface)(GAME_OBJECT *, uint32);
} PROJECTILE_BEHAVIOR;

extern PROJECTILE_BEHAVIOR projectile_behaviors[24];
extern PROJECTILE_SPEC projectile_specs[24];
extern uint32 impact_thresholds[6];

typedef void (*WEAPON_FIRE)(GAME_OBJECT *vehicle, uint32 mode);

typedef struct
{
    uint8 initial, maximum, object_type, variant;
    uint32 fire_period;
    WEAPON_FIRE fire;
} WEAPON_SPEC;

typedef struct
{
    uint32 initial, maximum, recharge_period, fire_period;
    WEAPON_FIRE fire;
} SPECIAL_SPEC;

typedef struct
{
    sint16 ammo, object_type, variant, cooldown;
    GAME_OBJECT *active;
    WEAPON_FIRE fire;
} WEAPON_SLOT;

extern const WEAPON_SPEC weapon_specs[15];
extern const SPECIAL_SPEC special_specs[16];
extern uint32 special_recharge_period[16];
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
    uint32 mass;
    sint16 previous[3], position[3];
    uint32 fixed_position[3], velocity[3];
    uint32 force[3], spring_force[3], external_force[3];
    sint16 normal[3];
    uint16 contact;
    uint8 surface;
    uint32 slip_speed, gravity, inverse_mass, mass_scale;
} VEHICLE_PARTICLE;

typedef struct
{
    uint32 steering_static, steering_sliding;
    uint32 wheel_static, wheel_sliding;
    uint32 body_static, body_sliding, drag;
} SURFACE_FRICTION;

typedef struct
{
    uint32 gravity, stiffness, damping, friction;
    SURFACE_FRICTION surfaces[9];
    uint8 initialized;
} VEHICLE_PHYSICS;

extern VEHICLE_PHYSICS vehicle_physics;

typedef struct
{
    VEHICLE_PARTICLE *first, *second;
    uint32 rest_length;
    uint8 suspension;
    SVECTOR direction;
} VEHICLE_SPRING;

typedef struct
{
    const SVECTOR *first, *second;
    sint32 minimum, maximum;
} VEHICLE_JOINT;

typedef struct
{
    MATRIX *(*transform)(GAME_OBJECT *object, const VEHICLE_GROUP *group, MATRIX *base, MATRIX extra[2]);
    uint32 damaged, brightness, invisibility;

    union
    {
        struct
        {
            uint32 phase, amplitude, remaining;
        } drill;

        struct
        {
            uint32 remaining, direction;
        } ram;

        struct
        {
            uint32 frame, delay;
        } lights;

        struct
        {
            uint32 angle, frame, delay;
        } beacon;

        uint32 steering_angle;
    };

    const VEHICLE_PROFILE *profile;
    VEHICLE_BOX bounds, suspension;
    MATRIX pose;
    uint32 previous_origin[3], body_center[3];
    VEHICLE_WHEEL wheels[4];
    VEHICLE_PARTICLE particles[8];
    VEHICLE_SPRING springs[28];
    VEHICLE_JOINT joints[4];
    uint32 stationary_frames, flip_timer;
    uint16 reset_cooldown;
    uint8 body_contacts, impact_cooldown;
    GAME_OBJECT *skid_head, *skid_tail;
    uint32 skid_count;
    GAME_OBJECT *fire;
    uint32 burning;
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
    WEAPON_SLOT weapons[16];
    SVECTOR gun_position;
    sint16 gun_side, gun_cooldown;
    uint32 freeze_timer;
    sint32 health, max_health;
    uint32 damage_brightness;
    sint16 recharge_timer, recharge_interval;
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

enum
{
    PICKUP_LOCKED,
    PICKUP_WAITING,
    PICKUP_ACTIVE
};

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

typedef struct
{
    const SVECTOR *position;
    uint8 size;
    uint32 color;
} SPARK_SPAWN;

typedef struct
{
    MATRIX transform;
    uint32 velocity[3];
    uint16 spin, angle;
} SPARK;

typedef struct
{
    SPARK particles[12];
    uint32 color;
    uint16 ground;
    uint8 size;
} SPARK_BURST;

typedef struct
{
    const SVECTOR *position, *axis;
    uint32 kind, size, material, volume, rate;
} IMPACT_SPAWN;

typedef struct
{
    const EFFECT_ANIMATION *animation;
    SVECTOR position, velocity;
    uint32 color;
    sint16 size;
    uint16 interval, timer;
    uint8 frame;
} IMPACT;

typedef struct
{
    SVECTOR position;
    sint16 width, height;
    uint8 cycle_limit, smoke_mask;
} FIRE_SPAWN;

typedef struct
{
    const EFFECT_ANIMATION *animation;
    sint16 width, height;
    uint8 cycle_limit, smoke_mask;
    uint8 frame_timer, frame, tick, cycles;
} FIRE_EFFECT;

typedef struct
{
    GAME_OBJECT *owner;
    SVECTOR position, velocity;
    uint32 age;
} FLAME_EMITTER;

typedef struct
{
    GAME_OBJECT *owner;
    SVECTOR position, velocity;
    uint32 age;
    uint16 frame, timer, interval, size;
} FLAME;

enum
{
    PROJECTILE_GRAVITY = 222,
    BEAM_DAMAGE = 800,
    BEAM_DURATION = (6144 * 30 + 2048) >> 12,
    BEAM_SPEED = 30000,
    BEAM_RING_SCALE = 3072
};

typedef struct
{
    SVECTOR position, velocity;
} RAIN_SPAWN;

typedef struct
{
    MATRIX transform;
    SVECTOR position, velocity;
    uint16 frame, timer;
} RAIN_FRAGMENT;

typedef struct
{
    GAME_OBJECT *owner;
    const MATRIX *matrix;
    SVECTOR origin;
} BEAM_SPAWN;

typedef struct
{
    GAME_OBJECT *owner;
    MATRIX transform;
    SVECTOR origin, current, velocity;
    uint32 age;
} BEAM;

typedef struct
{
    SVECTOR position;
    uint32 color;
    sint16 height, inner_scale, expansion;
    sint32 lifetime;
    GAME_OBJECT *owner;
    uint32 sprite, push, lift;
    const SVECTOR *velocity;
    const MATRIX *pose;
    uint32 exclude_owner;
} RING_SPAWN;

typedef struct
{
    MATRIX transform;
    GAME_OBJECT *owner;
    const WORLD_UV *texture;
    SVECTOR velocity;
    uint32 moving, exclude_owner;
    uint32 color, fade, push, lift, damage;
    sint32 lifetime;
    sint16 height, inner_scale, expansion, slow_expansion;
    sint16 age, radius;
    uint8 hit[16];
} SHOCK_RING;

typedef struct
{
    GAME_OBJECT *owner;
    SVECTOR position;
} VORTEX_SPAWN;

typedef struct
{
    MATRIX transform;
    GAME_OBJECT *owner;
    sint8 owner_role;
    uint32 scale, angular_speed, color;
    uint16 angle, age;
    sint16 pitch;
} VORTEX;

typedef struct
{
    GAME_OBJECT *owner;
    MATRIX transform;
    SVECTOR position, velocity;
    uint32 age, frame;
} PULSE_EMITTER;

typedef struct
{
    GAME_OBJECT *owner;
    MATRIX transform;
    SVECTOR position, velocity;
    const WORLD_UV *texture;
    uint32 age, color;
    uint16 width;
} THUMPER_PULSE;

enum
{
    PULSE_DAMAGE = (65536 + 2048) >> 12,
    PULSE_WIDTH = 100,
    PULSE_HEIGHT = 40,
    PULSE_LIFETIME = 15,
    PULSE_COUNT = 15
};

typedef struct
{
    GAME_OBJECT *owner;
    SVECTOR position;
    sint32 radius, force_y;
    uint16 damage;
} LIGHTNING_SPAWN;

typedef struct
{
    GAME_OBJECT *owner, *voice, *bolts[16];
    MATRIX transform;
    sint32 radius, force_y;
    uint32 age;
    uint16 damage, attached, phase, frame, timer;
    uint8 mobile;
} LIGHTNING;

typedef struct
{
    GAME_OBJECT *source, *target;
} BOLT_SPAWN;

typedef struct
{
    GAME_OBJECT *source, *target;
    MATRIX transform;
    SVECTOR points[15];
    uint32 frame;
    uint16 count, damage;
    uint8 lost_target;
} LIGHTNING_BOLT;

typedef struct
{
    const VECTOR *point;
    const VECTOR *motion;
    sint32 speed;
    uint32 material;
} SURFACE_SPAWN;

typedef struct
{
    const SURFACE_EFFECT *type;
    SVECTOR position;
    uint16 velocity[3];
    sint16 width, height, growth;
    uint8 frame, timer, flipped, growing;
    uint32 color;
    WORLD_UV uv;
} SURFACE_PARTICLE;

typedef struct
{
    const uint32 *position, *velocity;
    const MATRIX *pose;
    const VEHICLE_MODEL *model;
    const VEHICLE_GROUP *group;
} WRECK_SPAWN;

typedef struct
{
    sint16 previous[3];
    uint32 position[3], velocity[3], gravity, trace_delay;
    MATRIX pose, spin;
    const VEHICLE_MODEL *model;
    const VEHICLE_GROUP *group;
} WRECK_PIECE;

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
        SPARK_BURST sparks;
        IMPACT impact;
        PLACED_CHARGE charge;
        VEHICLE_STATE vehicle;

        struct
        {
            EFFECT_CONTACTS contacts;

            union
            {
                SHOCK_RING ring;
                VORTEX vortex;
            };
        };

        FIRE_EFFECT fire;
        FLAME_EMITTER emitter;
        FLAME flame;
        RAIN_FRAGMENT rain;
        BEAM beam;
        PULSE_EMITTER pulse_emitter;
        THUMPER_PULSE pulse;
        SURFACE_PARTICLE surface;
        WRECK_PIECE wreck;
        LIGHTNING lightning;
        LIGHTNING_BOLT bolt;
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
            const PROJECTILE_BEHAVIOR *behavior;
            GAME_OBJECT *owner, *target, *victim;
            uint8 variant, weapon, frame_timer, frame;
            uint8 full_homing, shadow, damage_count, initial_damage_count;
            const VEHICLE_MODEL *model;
            sint16 sample, pitch, model_group;
            SVECTOR previous, current, velocity;
            uint32 surface_hit, collide_world;
            uint32 impact[3];
            uint16 hit_damage, collision_radius, homing_strength, fade_timer;
            uint16 speed, impact_force, spread_period;
            uint32 age, lifetime;
            MATRIX transform;
            SVECTOR trail[3][8];
            uint16 trail_index, trail_size;
            uint8 trail_type, trail_count, trail_interval;
            uint8 trail_red, trail_green, trail_blue;
            WORLD_HIT surface;
            char shooter_name[16];
            const char *weapon_name;
        } projectile;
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
void objects_refresh_cells(void);
void object_render(GAME_OBJECT *node, uint32 *ordering, uint32 **cursor, uint32 *end, MATRIX *view);

#endif
