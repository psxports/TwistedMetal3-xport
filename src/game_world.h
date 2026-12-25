#ifndef GAME_WORLD_H
#define GAME_WORLD_H

#include "psx.h"

typedef struct
{
    SVECTOR position;
    SVECTOR direction;
} WORLD_SPAWN;

typedef struct
{
    sint16 x, y, z;
    uint8 kind;
    uint8 sector;
} WORLD_MARKER;

typedef struct
{
    uint16 first, clut, second, page, third, fourth;
} WORLD_UV;

typedef struct
{
    uint16 count;
    sint16 width, height;
    const WORLD_UV *frames[24];
} EFFECT_ANIMATION;

typedef struct
{
    uint8 gray, double_sided, opcode, indices[4];
    const WORLD_UV *uv;
} EFFECT_FACE;

typedef struct
{
    uint8 vertex_count, face_count;
    const SVECTOR *vertices;
    const EFFECT_FACE *faces;
} EFFECT_MESH;

typedef struct
{
    uint8 header[4];
    sint16 position[3];
    uint16 stride;
    uint8 kind;
    uint8 delay;
    uint8 units;
    uint8 reserved;
    sint32 sector;
} PICKUP_RECORD;

typedef struct
{
    uint32 color;
    uint8 indices[4];
    uint32 other_colors[3];
} PICKUP_FACE;

typedef struct
{
    const PICKUP_FACE *faces;
    const SVECTOR *vertices;
    uint8 face_count, vertex_count;
} PICKUP_MESH;

typedef struct
{
    SVECTOR vertices[4];
    uint32 colors[4];
    const WORLD_UV *uv;
} WORLD_PRIMITIVE;

typedef struct
{
    sint16 position[3];
    uint16 radius;
    SVECTOR destination, direction;
} PORTAL_RECORD;

typedef struct
{
    sint16 position[3];
    SVECTOR vertices[4];
    sint16 blend;
    uint8 mode, speed;
    uint32 color;
    const WORLD_UV *uv;
} BILLBOARD_RECORD;

typedef struct
{
    sint16 position[3];
    uint16 range, health, speed, size;
    sint16 rotation[3];
    uint8 mode, count;
    const WORLD_PRIMITIVE *primitives;
} PROP_RECORD;

typedef struct
{
    uint8 kind;
    union
    {
        PICKUP_RECORD pickup;
        PORTAL_RECORD portal;
        BILLBOARD_RECORD billboard;
        PROP_RECORD prop;
    };
} WORLD_OBJECT;

typedef struct
{
    uint32 colors[4];
    uint8 vertex[4];
    uint8 bias, two_sided, visible;
    const WORLD_UV *uv;
} WORLD_FACE;

typedef struct
{
    const WORLD_FACE *faces;
    const SVECTOR *vertices;
    uint8 vertex_count;
    uint8 face_count;
} CELL_MESH;

typedef struct
{
    sint32 normal[3];
    SVECTOR vertices[4];
    SVECTOR edges[4];
} CollisionPolygon;

typedef struct
{
    uint32 position[3];
    uint16 normal[3];
    uint32 material;
    uint32 sector;
    const CollisionPolygon *face;
} WORLD_HIT;

typedef struct WORLD_CELL
{
    uint16 lighting[4];
    uint8 collision_count;
    const CollisionPolygon **collisions;
    CELL_MESH meshes[2];
    struct WORLD_CELL *neighbors[4];
    struct WORLD_CELL *next;
    struct GAME_OBJECT *render_head;
    struct GAME_OBJECT *collision_head;
} WORLD_CELL;

typedef struct
{
    PSX_RECT rectangle;
    uint32 frame_count;
    uint32 *pixels[32];
} WORLD_TEXTURE_ANIMATION;

typedef struct
{
    sint16 threshold;
    uint16 reserved;
    uint8 scatter;
    uint8 reserved5[3];
    uint8 motion;
    uint8 reserved9;
    uint8 primitive_count;
    uint8 frequency;
    uint16 first_primitive;
    uint16 delay;
    SVECTOR origin;
    MATRIX target;
    uint32 first_face, face_count;
    uint32 first_collision, collision_count;
} SECTOR_STAGE;

typedef struct
{
    uint8 stage_count;
    uint8 current;
    uint8 moving;
    uint16 damage;
    sint16 resource;
    SECTOR_STAGE stages[4];
    char name[16];
    struct GAME_OBJECT **pickups;
} WORLD_SECTOR;

typedef struct
{
    struct GAME_OBJECT *object;
    sint16 node;
} HEALTH_LOCATION;

typedef struct
{
    uint8 left, top;
    uint16 clut;
    uint8 right, bottom;
    uint16 page;
} WORLD_TEXTURE;

typedef struct
{
    uint8 enabled;
    uint8 mode;
    sint8 first_frame;
    sint8 frame_count;
    uint8 delay;
    sint8 first_sound;
    sint8 sound_count;
} SURFACE_EFFECT;

typedef struct
{
    sint8 kind;
    uint8 reserved[3];
    uint8 leaves_trail;
    uint8 reserved5;
    sint8 trail_texture;
    uint8 reserved7[2];
    sint8 first_travel_sound;
    sint8 travel_sound_count;
    SURFACE_EFFECT spray;
    SURFACE_EFFECT expanding;
    SURFACE_EFFECT falling;
} WORLD_MATERIAL;

typedef struct
{
    uint32 weight;
    uint8 actions[16];
} AI_ACTION_GROUP;

typedef struct
{
    uint8 radar[3];
    sint8 drive_mode;
    uint16 particle_size;
    uint16 wheel_size;
    sint16 extent[6];
    uint32 base_force;
    sint32 drive_force;
    sint32 mass;
    uint32 brake_base;
    uint32 brake_gain;
    sint16 scale_y;
    sint16 scale_x;
    sint16 scale_z;
    uint16 pitch_base;
    sint16 pitch_gain;
    uint8 engine_sample;
    uint8 special_sample;
    uint16 volume_base;
    sint16 volume_gain;
    sint16 attack;
    sint16 defense;
    sint16 material;
    sint16 health[9];
    uint8 acceleration;
    uint8 braking;
    sint16 route_speed;
    sint16 prediction;
    sint16 avoidance_radius;
    sint16 sight_range;
    sint16 pursuit_range;
    sint16 close_range;
    sint16 delay_scale[3];
    sint16 attack_angle[4];
    sint16 attack_range[3];
    sint16 damage_threshold;
    AI_ACTION_GROUP groups[12];
    sint16 attack_zone[6];
    sint16 turbo_gain;
} VEHICLE_PROFILE;

typedef struct
{
    sint16 first_face, face_count, first_vertex, vertex_count;
} VEHICLE_MESH_RANGE;

typedef struct
{
    VEHICLE_MESH_RANGE ranges[2];
    sint16 center[3];
    uint8 translated;
    sint8 kind;
} VEHICLE_GROUP;

typedef struct
{
    uint32 color;
    uint8 u0, v0;
    uint16 clut;
    uint8 u1, v1;
    uint16 page;
    uint8 u2, v2, u3, v3;
    uint8 vertices[4];
} VEHICLE_FACE;

typedef struct
{
    uint32 group_count, face_count, vertex_count;
    SVECTOR points[3];
} VEHICLE_GEOMETRY;

typedef struct
{
    const VEHICLE_GEOMETRY *geometry;
    VEHICLE_GROUP *groups;
    VEHICLE_FACE *faces;
    const SVECTOR *vertices;
    const uint8 *order;
} VEHICLE_MODEL;

typedef struct
{
    uint8 red, green, blue;
} WORLD_COLOR;

typedef struct
{
    sint16 minimum, maximum;
} FACE_BUDGET;

typedef struct
{
    WORLD_COLOR overlay, text, title, gradient[4], flash;
    AI_ACTION_GROUP groups[12];
    sint16 action_delay_scale, alternate_delay_divisor;
    sint16 health_delay_scale, pickup_delay_scale, hard_health_delay_scale;
    uint16 reserved[2];
    uint16 route_delay[3];
    uint16 attacker_limit[3];
    sint16 health_threshold[3];
    uint16 reserved_wave;
    uint8 wave_capacity, wave_threshold;
    FACE_BUDGET face_budget[2];
} WORLD_ENVIRONMENT;

typedef struct
{
    SVECTOR vertices[4];
    union
    {
        POLY_FT4 textured[4];
        POLY_G4 shaded[4];
        POLY_F4 flat[4];
    };
} BACKDROP_QUAD;

typedef struct
{
    WORLD_COLOR clear;
    uint8 shaded_count, flat_count, textured_count;
    BACKDROP_QUAD shaded[32];
    BACKDROP_QUAD flat[33];
    BACKDROP_QUAD textured[162];
} WORLD_BACKDROP;

typedef struct
{
    sint16 x, z;
} NAV_VERTEX;

typedef struct
{
    uint8 enabled;
    uint8 reserved[3];
    uint16 first, second;
} NAV_BARRIER;

typedef struct
{
    uint8 barrier_count, point_count, split, depth;
    sint16 x, z, point_region, parent, children[4];
    uint16 *barriers, *points;
} NAV_REGION;

typedef struct
{
    sint16 upper, lower;
    uint16 id, vertex_count, barrier_count, region_count;
    NAV_VERTEX vertices[205];
    NAV_BARRIER barriers[212];
    NAV_REGION regions[1069];
} NAV_LAYER;

typedef struct
{
    uint16 cost, target;
} NAV_LINK;

typedef struct
{
    sint16 x, z;
    NAV_LINK *links;
    uint8 link_count, kind, layer, enabled;
    uint16 threshold, cost, reserved, generation;
    uint8 length, status;
    sint16 predecessor, previous, next;
} NAV_POINT;

typedef struct
{
    char name[16];
    sint16 id;
    uint16 frames, barrier_count, point_count;
    NAV_BARRIER *barriers[99];
    NAV_POINT *points[9];
    uint8 barrier_values[4][99], point_values[4][9];
} NAV_SECTOR;

typedef struct
{
    uint16 layer_count, point_count, sector_count;
    uint16 target_generation, random_generation, health_generation;
    NAV_LAYER layers[3];
    NAV_POINT points[92];
    NAV_LINK links[265];
    NAV_SECTOR sectors[22];
    uint16 barrier_indices[757], point_indices[92];
} WORLD_NAVIGATION;

typedef struct
{
    uint8 *data;
    WORLD_BACKDROP backdrop;
    EFFECT_MESH effect_meshes[9];
    EFFECT_FACE effect_faces[113];
    SVECTOR effect_vertices[165];
    WORLD_UV effect_uv[93];
    WORLD_UV animation_uv[53];
    EFFECT_ANIMATION effect_animations[6], effect_sprites[8];
    WORLD_NAVIGATION navigation;
    uint32 ai_enabled;
    WORLD_ENVIRONMENT environment;
    PICKUP_MESH pickup_meshes[17];
    PICKUP_FACE pickup_faces[211];
    SVECTOR pickup_vertices[341];
    CollisionPolygon polygons[813];
    const CollisionPolygon *collision_links[4430];
    uint32 polygon_count;
    WORLD_MATERIAL materials[6];
    WORLD_TEXTURE textures[33];
    uint32 texture_count;
    sint32 first_effect;
    WORLD_CELL *grid[64][64];
    WORLD_CELL cells[64 * 64];
    WORLD_SPAWN spawns[64];
    WORLD_MARKER markers[128];
    uint32 object_count;
    WORLD_OBJECT objects[62];
    struct GAME_OBJECT *aiming_prop;
    uint32 sector_count;
    WORLD_SECTOR sectors[22];
    WORLD_FACE *sector_faces[1539];
    WORLD_FACE faces[9144];
    SVECTOR vertices[19036];
    WORLD_PRIMITIVE primitives[83];
    const WORLD_PRIMITIVE *motion_records;
    SVECTOR motion_tail;
    uint32 motion_count;
    HEALTH_LOCATION health[32];
    uint32 health_count;
    uint16 material_count;
    uint16 animation_count;
    WORLD_TEXTURE_ANIMATION animations[8];
    uint8 frames[8];
    uint8 next_animation;
} WORLD_STATE;

enum { NAV_OPEN = 1, NAV_CLOSED = 2 };

extern WORLD_STATE terrain;
extern const sint16 navigation_angles[4097];
uint32 world_find_target_path(sint16 *path, sint16 start, sint16 target);
uint32 world_find_random_path(sint16 *path, sint16 start, sint16 limit);
uint32 world_find_health_path(sint16 *path, sint16 *health_index, sint16 start);
const NAV_LAYER *world_navigation_layer(sint32 height);
const NAV_REGION *world_find_region(const NAV_LAYER *layer, const NAV_REGION *node, const sint16 *position, const NAV_REGION *excluded, uint32 ascend);
const NAV_BARRIER *world_trace_barriers(const NAV_LAYER *layer, const NAV_REGION *region, const sint16 *origin, const sint16 *delta, sint16 *hit);

uint32 world_load_navigation(const uint8 *data, uint32 bytes);
void world_set_navigation_frame(sint16 resource, sint16 frame);
void world_init_navigation(void);

uint32 world_load_terrain(uint8 *data, uint32 bytes, uint32 available);
WORLD_CELL *world_find_cell(sint32 x, sint32 z);
uint32 world_sample_light(uint32 x, uint32 z);
void world_animate_texture(void);

#endif
