#ifndef BATCH_H
#define BATCH_H

#include "game_draft_support.h"
#include "game_sdk_bindings.h"
#include "game_frame.h"
#include "game_heap.h"
#include "game_object.h"
#include "game_music.h"
#include "game_world.h"
#include "game_file_catalog.h"
#include "game_settings.h"
#include "game_match.h"
#include "game_pad.h"
#include "game_serial_control.h"

uint32 sound_reset_vehicle_samples(void);
uint32 sound_append_vehicle_bank(const uint8 *bank, uint32 bytes);
uint32 assets_load_sound(const uint8 *bank, uint32 bytes);
void sound_set_effects_volume(uint32 volume);
uint32 sound_sample_pitch(uint32 sample);
uint32 sound_sample_loops(uint32 sample);
uint32 sound_sample_units(uint32 sample);
uint32 sound_play_at_offset(uint32 sample, uint32 position, uint32 channel, uint32 pitch, uint32 left, uint32 right);
uint32 sound_play_with_pitch(uint32 sample, uint32 channel, uint32 pitch, uint32 left, uint32 right);
uint32 sound_play_sample(uint32 sample, uint32 channel, uint32 left, uint32 right);
uint32 sound_set_voice_pitch(uint32 voice, uint32 pitch);
uint32 sound_set_voice_volume(uint32 voice, uint32 left, uint32 right);
uint32 sound_play_pair_with_pitch(sint32 sample, uint32 channel, uint16 pitch, sint32 left_first, sint32 right_first, sint32 left_second, sint32 right_second);
uint32 sound_play_pair(sint32 sample, uint32 channel, sint32 left_first, sint32 right_first, sint32 left_second, sint32 right_second);
uint32 sound_update_voice(uint32 voice, uint32 pitch, uint32 left, uint32 right);

uint32 sound_initialize(GAME_OBJECT *object, const SOUND_SPAWN *spawn);
uint32 sound_update(GAME_OBJECT *object);
void sound_release(GAME_OBJECT *object);
GAME_OBJECT *sound_find_range(GAME_OBJECT *owner, sint32 minimum, sint32 maximum);
GAME_OBJECT *sound_find(GAME_OBJECT *owner, sint32 sample);
uint32 sound_stop_voice(uint32 voice);
uint32 sound_stop_all(void);
uint32 sound_set_pitch(GAME_OBJECT *object, uint32 pitch);
uint32 sound_set_volume(GAME_OBJECT *object, uint32 volume);

typedef struct
{
    uint8 kind, flags;
    uint16 scale;
    sint16 x, y, z;
    uint16 lifetime;
    uint8 material, sound, appearance, padding;
    uint16 radius, height;
} EFFECT_DESCRIPTOR;

typedef char EFFECT_DESCRIPTOR_SIZE[sizeof(EFFECT_DESCRIPTOR) == 20 ? 1 : -1];

uint32 draw_split_strip(const SVECTOR *corners, uint32 *ordering_table, uint32 **cursor, uint32 *end, const WORLD_UV *texture);

void sub_80010000(uint32 list, uint32 *ordering_entry, uint32 **packet_cursor, uint32 *packet_end, uint32 model, uint32 part);
void sub_800103A4(uint32 list, uint32 *ordering_entry, uint32 **packet_cursor, uint32 *packet_end, uint32 model, uint32 part);
void sub_80010764(uint32 list, uint32 *ordering_entry, uint32 **packet_cursor, uint32 *packet_end, uint32 model, uint32 part);

uint32 world_set_stage_visibility(const WORLD_SECTOR *sector, uint32 group, uint8 visible);
uint32 world_set_sector_collision(const WORLD_SECTOR *sector, uint16 value);

uint32 sub_80013C84(const uint32 *vector);
sint16 *sub_80013FF0(sint16 *output, uint32 scale, const sint16 *input);
uint32 sub_80014710(const uint32 *input, uint16 *output);
uint32 sub_80014C9C(const uint32 *input, uint16 *output, uint32 *length_output);

uint32 sub_80015014(uint32 origin, uint32 vector, uint32 output);
uint32 sub_80015064(uint32 origin, uint32 target, uint32 angle, uint32 output);
uint32 sub_800152BC(uint32 a, uint32 b, uint32 c, uint32 d, uint32 *first_output, uint32 *second_output, uint32 *denominator_output);
uint32 sub_80015468(uint32 a, uint32 b, uint32 c, uint32 d);

uint32 world_health_available(void);


uint32 vehicle_drive_without_ai(GAME_OBJECT *object);
uint32 sub_80026760(uint32 object, uint32 kind, uint32 position);
uint32 sub_8002E8B8(uint32 matrix, uint32 point);
uint32 sub_80030E34(uint32 object, uint32 handle);

uint32 vehicle_route_to_health(GAME_OBJECT *vehicle);
uint32 sub_800276F0(sint16 x, sint16 y, sint16 z, uint32 mode, uint32 amount);

uint32 world_face_indices(const WORLD_FACE *face, uint32 indices[4]);
uint32 world_face_center(const WORLD_FACE *face, const SVECTOR *vertices, uint32 output[3]);
const SVECTOR *world_cell_face_vertices(const WORLD_FACE *face, const WORLD_CELL *cell, uint32 side);
const SVECTOR *world_find_face_vertices(const WORLD_FACE *face, sint32 x, sint32 z);
uint32 world_scatter_sector(const WORLD_SECTOR *sector, uint32 position);
uint32 world_damage_sector(sint16 ticks, uint32 group, uint32 position);

uint32 sub_8002AB90(uint32 position, sint32 width, sint32 height, uint32 color, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 sub_800309D4(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 sub_80032EA0(GAME_OBJECT *object, uint32 mode);
uint32 sub_800328F4(GAME_OBJECT *object, uint32 mode);
uint32 sub_80032F60(void);
uint32 sub_8003302C(void);
uint32 sub_80024DF0(uint32 list, uint32 *ordering_entry, uint32 **cursor, uint32 *end, uint32 model, uint32 part);
void world_draw_primitives(const WORLD_PRIMITIVE *records, sint32 count, uint32 *ordering_table, uint32 **cursor, uint32 *end);
void sub_8002B66C(uint32 records, sint32 count, uint32 *ordering_table, uint32 **cursor, uint32 *end);
void sub_80030560(GAME_OBJECT *object);
uint32 sub_80033150(uint32 object);
uint32 sub_800333A4(uint32 object, const WORLD_MARKER *markers);
GAME_OBJECT *prop_get_aiming(void);
uint32 sector_motion_update(GAME_OBJECT *object);
void sector_motion_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 prop_random_direction(SVECTOR *output);
uint32 prop_update(GAME_OBJECT *object);
void prop_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 prop_release(GAME_OBJECT *object);
uint32 debris_initialize(GAME_OBJECT *object, const DEBRIS_SPAWN *spawn);
void debris_update(GAME_OBJECT *object);
void debris_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 sub_800379E0(uint32 object, const uint32 *arguments);
uint32 sub_80037F30(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 sub_80037BFC(uint32 object);
uint32 sub_80039154(uint32 object);
uint32 sub_800392C8(uint32 object, const uint32 *arguments);
uint32 sub_80039490(uint32 object);
void sub_80039634(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 sub_8003E698(void);
void sub_8003E6B8(void);
void sub_80040870(void);
uint32 sub_80041484(void);
uint32 sub_80041518(void);
void hud_draw_compact(uint32 *ordering_table, uint32 player_index);
uint32 hud_draw_score_lines(const HUD_FONT *font, const char *const *lines, sint32 count, uint32 x, uint32 y, uint32 flags);
uint32 sub_8004689C(uint32 owner);
uint32 serial_transfer_tournament_settings(void);
uint32 serial_transfer_battle_settings(void);
uint32 serial_transfer_game_type_settings(void);
uint32 password_matches(const uint16 *first, const uint16 *second);
void cheat_disable(uint32 index);
void cheat_enable(uint32 index);
uint32 cheat_activate(const uint16 *text);
uint32 sub_8004835C(uint32 image);
uint32 tim_upload_and_copy(TIM_VIEW state);
uint32 sub_800491F8(uint32 output, const HUD_FONT *font, const char *text, uint32 right);
uint32 sub_8004B6E0(uint32 effect, uint32 parameters);
void prop_on_destroyed(GAME_OBJECT *trigger, GAME_OBJECT *vehicle);
uint32 projectile_hit_prop(GAME_OBJECT *projectile, GAME_OBJECT *trigger);
uint32 effect_hit_prop(GAME_OBJECT *effect, GAME_OBJECT *trigger);
uint32 sub_8004D1A8(uint32 source, uint32 destination, uint32 x_offset, uint32 y_offset);
uint32 menu_make_shadow(const POLY_G4 *source, POLY_F4 *destination, uint32 x_offset, uint32 y_offset);
uint32 sub_8004EC18(uint32 controller, uint32 selection, uint32 item_count, sint32 layout);
uint32 menu_show_image(uint32 index, const MENU_HELP *text);
void menu_show_credits(void);
void menu_show_portrait(void);
void menu_set_back_enabled(uint32 action);
sint32 controls_icon_character(uint16 buttons, uint32 mode);
uint32 controls_draw_bindings(void);
uint32 controls_toggle_vibration(void);
uint32 controls_toggle_compact_hud(void);
void controls_draw_vibration(uint32 unused, uint32 y);
void controls_draw_compact_hud(uint32 unused, uint32 y);
uint32 sub_8005006C(uint32 text);
uint32 sub_80050098(uint32 text, uint32 x, uint32 y);
void menu_enter_password(sint32 entered, MENU_PAGE *menu);
uint32 menu_draw_password(void);
void menu_wait_for_link(void);
void menu_wait_for_start(void);
uint32 sub_80052540(void);
void menu_draw_remote_players(uint32 unused, uint32 y);
uint32 sub_80052A4C(void);
uint32 menu_draw_mesh(const MENU_MESH *mesh, FRAME_PACKETS *packets);
void menu_draw_stage_preview(uint32 angle);
void menu_draw_stage(uint32 unused, uint32 y);
uint32 sub_800534E0(void);
void menu_draw_stage_rotation(uint32 unused, uint32 y);
uint32 sub_8005356C(void);
void menu_draw_match_limit(uint32 unused, uint32 y);
uint32 sub_8005370C(void);
void menu_draw_scoring(uint32 unused, uint32 y);
uint32 sub_800537C4(void);
void menu_draw_opponent_count(uint32 unused, uint32 y);
uint32 sub_80053994(void);
uint32 sub_80053B1C(void);
uint32 sub_80053BF8(void);
uint32 menu_draw_opponent(uint32 context, uint32 y);
uint32 menu_draw_ally(uint32 context, uint32 y);
uint32 sub_80053EB4(void);

uint32 menu_configure_opponent(uint32 index);
uint32 sub_800541A4(void);
uint32 sub_800541C4(void);
uint32 sub_800541E4(void);
uint32 sub_80054204(void);
uint32 sub_80054224(void);
uint32 sub_80054244(void);
uint32 sub_80054264(void);

MENU_PAGE *sub_80054334(void);
MENU_PAGE *sub_80054354(void);
MENU_PAGE *sub_80054374(void);
uint32 sub_80055EEC(uint8 character);
uint32 sub_80055FF4(uint32 character);
uint32 sub_800560B0(uint32 text);
uint32 sub_80056198(uint32 source, uint32 destination);
uint32 sub_80056234(uint32 source, uint32 destination);
void sub_800625F4(void);


/* TODO: Bind these reviewed SDK entries to the existing shared GTE APIs */
/* TODO: Bind Krom2RawAdd with its original failure sentinel and pointer domain */
/* TODO: Bind the existing SDK display-environment reader at integration */
/* TODO: Resolve the shutdown callee at integration */
uint32 sub_800619E8(uint32 status);

/* Unverified selected-function signatures */
uint32 sub_80023628(GAME_OBJECT *object, uint32 origin);
uint32 sub_80036374(uint32 object, const uint32 *payload);
uint32 sub_800365E8(uint32 object);
uint32 sub_8002612C(uint32 descriptor, uint32 vertices);
uint32 hud_remove_message(uint32 player);
uint32 hud_draw_status_lines(const HUD_FONT *font, const char *const *lines, sint32 count);
uint32 hud_draw_centered_lines(const HUD_FONT *font, const char *const *strings, sint32 count, uint32 center_y);
uint32 password_generate(uint32 seed, uint32 level, uint32 vehicle, uint16 *output);
void password_generate_buttons(uint16 *output, uint32 seed);
uint32 password_is_cheat(const uint16 *input);
uint32 cheat_matches(const uint16 *input, const uint16 *expected);
const char *controls_icon_label(uint32 buttons, uint32 mode);
const BUTTON_ICON *controls_find_icon(uint32 buttons, uint32 mode);
uint32 timer_initialize(GAME_OBJECT *object, const uint32 *payload);
uint32 timer_update(GAME_OBJECT *object);
uint32 sub_8003680C(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view_matrix);
void sub_8003A070(void);
void sub_80056A24(void);
uint32 sub_80056A14(void);
uint32 sub_80060794(uint32 value);
uint32 sub_80039F84(uint32 x, uint32 y, uint32 width, uint32 height, uint32 red, uint32 green, uint32 blue);
uint32 sub_80056EB4(uint32 mode);
uint32 sub_80056EC4(void);
uint32 sub_80040028(void);
uint32 sub_8005DAB4(void);
uint32 sub_800408A4(uint32 a1);
uint32 sub_80062474(uint32 a1, uint32 a2);
uint32 sub_800562C0(uint32 a1, uint32 a2);
uint32 sub_8005DA34(uint32 a1);
uint32 sub_8005D8AC(uint32 a1, uint32 a2);
uint32 sub_80056350(uint32 a1, uint32 a2);
uint32 sub_800607A8(void);
uint32 assets_draw_progress(uint32 a1);
uint32 sub_80015684(sint32 left, sint32 right, uint32 shift);
uint32 sub_800481A8(void);
uint32 sub_8005AEB4(uint32 a1);
uint32 sub_800607C4(void);
uint32 sub_80061764(uint32 a1, uint32 a2);
uint32 assets_load_vehicle(uint8 *buffer, uint32 bytes);
uint32 vehicle_load_models(VEHICLE_RESOURCE *car, uint32 bytes, uint32 old_x, uint32 old_y, uint32 new_x, uint32 new_y);
uint32 assets_upload_rectangle(uint8 *image, uint32 bytes);
uint32 assets_load_images(uint8 *images, uint32 bytes);
uint32 assets_load_terrain(uint32 logical_base, uint8 *buffer, uint32 bytes);
uint32 cheat_enabled(uint32 a1);
uint32 world_load_backdrop(const uint8 *data, uint32 bytes);
uint32 assets_load_menu(uint8 *data, uint32 bytes);
void sub_8005BE34(uint32 a1);
void sub_8005BE14(uint32 a1, uint32 a2);
uint32 sub_8005AE94(uint32 a1);
uint32 sub_8005ADC4(uint32 a1, uint32 a2);
uint32 pause_init_packets(FRAME_PACKETS *packets);
uint32 sub_8005AD94(uint32 a1, uint32 a2);
uint32 sub_8005AE54(uint32 a1);
uint32 menu_init_packets(MENU_PACKETS *packets);
uint32 sub_8005AE74(uint32 a1);
uint32 sub_8005AE34(uint32 a1);
uint32 sub_8005AED4(uint32 a1);
uint32 hud_reset_messages(void);
uint32 sub_8002C334(void);
uint32 sub_8002D110(void);
uint32 world_spawn_objects(void);
uint32 world_reset_sectors(void);
uint32 billboard_initialize(GAME_OBJECT *object, const WORLD_OBJECT *record);
uint32 sub_80013D64(const uint32 *vector);
uint32 sub_800452C4(void);
uint32 sub_800133FC(uint32 a1, uint32 a2);
uint32 sub_80013420(uint32 a1, uint32 a2, uint32 a3);
uint32 world_trace_segment(const sint16 *start, const sint16 *end, uint32 mode, WORLD_HIT *output);
uint32 collision_intersect_segment(const CollisionPolygon *polygon, const uint32 *segment, uint32 mode, uint32 *output);
uint32 collision_intersection_fraction(const CollisionPolygon *polygon, const uint32 *segment);
uint32 sub_800146A4(const uint32 *input, uint16 *output);
uint32 sub_80013D08(const uint32 *vector);
uint32 sub_80014AD4(uint16 *output, const uint32 *input, sint32 scale, uint32 shift);
uint32 vehicle_initialize(GAME_OBJECT *object, const VEHICLE_SPAWN *spawn);
const VEHICLE_PROFILE *assets_vehicle_profile(uint32 kind);
uint32 sub_8001E430(GAME_OBJECT *vehicle, const sint16 *position, const sint16 *heading);
uint32 vehicle_initialize_ai(GAME_OBJECT *vehicle, uint32 mode);
uint32 vehicle_bind_models(GAME_OBJECT *vehicle);
uint32 vehicle_init_chassis(GAME_OBJECT *vehicle, uint32 preserve);
uint32 vehicle_measure_wheel(const VEHICLE_MODEL *model, uint32 tag, VEHICLE_WHEEL *wheel);
const VEHICLE_GROUP *vehicle_find_group(const VEHICLE_MODEL *model, uint32 kind);
uint32 vehicle_measure_bounds(const VEHICLE_MODEL *model, VEHICLE_BOX *box);
uint32 vehicle_build_box(VEHICLE_BOX *box);
void gte_add_scaled_vector(uint32 *output, uint32 scale, const sint16 *vector, const uint32 *base);
uint32 vehicle_transform_particles(GAME_OBJECT *vehicle);
uint32 sub_80013BA0(uint32 a1);
uint32 vehicle_initialize_weapons(GAME_OBJECT *vehicle);
uint32 sub_80015764(uint32 a1, uint32 a2, uint32 a3);
uint32 vehicle_update(GAME_OBJECT *vehicle);
uint32 vehicle_update_controller(GAME_OBJECT *vehicle);
uint32 vehicle_drive_ai(GAME_OBJECT *vehicle);
uint32 vehicle_is_registered(GAME_OBJECT *vehicle);
uint32 vehicle_update_motion(GAME_OBJECT *vehicle);
uint32 vehicle_apply_drive_forces(GAME_OBJECT *vehicle);
uint32 sub_8001FA88(uint32 vehicle);
uint32 sub_80013A90(const uint32 *vector, const uint16 *normal);
uint32 sub_80014B6C(uint32 *output, const uint16 *input, sint32 scale, uint32 shift);
uint32 sub_800155A4(const uint32 *vector, const uint16 *normal, uint32 *output);
uint32 sub_800154EC(const uint32 *vector, const uint16 *normal, uint32 *output);
uint32 sub_800148DC(uint32 *output, const uint16 *input, sint32 scale, uint32 shift);
uint32 vehicle_apply_wheel_friction(GAME_OBJECT *vehicle, VEHICLE_WHEEL *component, uint32 particle, uint32 normal_impulse, uint32 normal, sint32 surface);
uint32 sub_8001560C(const uint16 *vector, const uint16 *normal, uint16 *output);
uint32 sub_80015538(const uint16 *vector, const uint16 *normal, uint16 *output);
uint32 sub_80014A3C(uint16 *output, const uint16 *input, sint32 scale, uint32 shift);
void sub_80013EC8(const sint16 *left, const sint16 *right, sint16 *output);
uint32 sub_800203D8(uint32 particle, uint32 normal, uint32 impulse, uint32 static_friction, uint32 sliding_friction);
uint32 vehicle_update_suspension(GAME_OBJECT *vehicle);
uint32 sub_80020FDC(uint32 particle);
uint32 sub_8001498C(uint32 *output, const uint32 *input, sint32 scale, uint32 shift);
uint32 sub_8001F668(uint32 a1);
uint32 sub_80014C04(uint32 *output, const uint32 *input, sint32 scale, uint32 shift);
uint32 sub_80013E20(const SVECTOR *vector, const SVECTOR *coefficients);
uint32 vehicle_recharge_special(GAME_OBJECT *vehicle);
uint32 vehicle_update_navigation(GAME_OBJECT *vehicle);
uint32 vehicle_find_route_point(GAME_OBJECT *vehicle, uint32 fallback);
void vehicle_rank_targets(GAME_OBJECT *vehicle);
uint32 sub_80015724(uint32 x, uint32 y);
uint32 vehicle_choose_attack(GAME_OBJECT *vehicle);
uint32 vehicle_tick_turbo_delay(GAME_OBJECT *vehicle);
uint32 vehicle_trigger_route_action(GAME_OBJECT *vehicle);
AI_STATE vehicle_pursue_target(GAME_OBJECT *vehicle);
AI_STATE vehicle_check_stalled(GAME_OBJECT *vehicle);
AI_STATE vehicle_return_to_route(GAME_OBJECT *vehicle);
AI_STATE vehicle_check_route_loss(GAME_OBJECT *vehicle);
AI_STATE vehicle_check_health_route(GAME_OBJECT *vehicle);
AI_STATE vehicle_try_random_route(GAME_OBJECT *vehicle);
uint32 vehicle_choose_route(GAME_OBJECT *vehicle);
GAME_OBJECT *vehicle_choose_opponent(void);
uint32 vehicle_route_randomly(GAME_OBJECT *object, uint32 max_length);
uint32 vehicle_plan_route_speed(GAME_OBJECT *vehicle);
uint32 vehicle_set_target(GAME_OBJECT *vehicle, GAME_OBJECT *target, TARGET_RECORD *metadata);
AI_STATE vehicle_follow_route(GAME_OBJECT *vehicle);
uint32 vehicle_fire_weapon(GAME_OBJECT *object, uint32 firing_mode);
uint32 sub_8003372C(GAME_OBJECT *vehicle, uint32 mode);
uint32 sub_80033754(uint32 vehicle, uint32 weapon, uint32 mode);
GAME_OBJECT *vehicle_aim_weapon(uint32 mode, GAME_OBJECT *vehicle, MATRIX *output);
uint32 sub_80026B88(uint32 vehicle, uint32 muzzle_index, SVECTOR *position);
uint32 sub_8002D624(GAME_OBJECT *object, const uint32 *parameters);
uint32 sub_800150FC(MATRIX *matrix, uint32 fixed_column, uint32 other_column);
uint32 *sub_80013F78(uint32 *output, uint32 scale, const sint16 *vector);
uint32 sub_80033D4C(GAME_OBJECT *vehicle, uint32 *force);
uint32 *sub_80013FB4(uint32 *output, uint32 scale, const sint16 *vector);
uint32 sub_80026F64(GAME_OBJECT *object, uint32 owner, uint32 position, uint32 axis, uint32 length);
uint32 sub_80026E28(GAME_OBJECT *object, const uint32 *parameters);
uint32 sub_80033CB4(GAME_OBJECT *vehicle);
uint32 vehicle_consume_ammo(GAME_OBJECT *vehicle, uint32 weapon);
uint32 hud_message(uint32 player, const char *format, ...);
uint32 hud_message_args(sint32 player, const char *format, va_list *arguments);
uint32 sub_80031C30(GAME_OBJECT *vehicle, uint32 mode);
uint32 sub_80018054(uint32 a1);
void camera_update(GAME_CAMERA *camera, const PAD_INPUT *input);
uint32 sound_mix_voices(void);
uint32 sub_80040C04(sint32 distance, uint16 scale, sint32 lateral, sint32 forward, sint16 *left_output, sint16 *right_output);
uint32 sound_listener_pitch(const GAME_CAMERA *listener, const GAME_OBJECT *sound);
uint32 sub_80013E5C(const SVECTOR *vector, const SVECTOR *coefficients);
uint32 hud_tick_messages(void);
uint32 menu_draw(void);
uint32 menu_draw_help(const MENU_HELP *help);
uint32 hud_text_width(const HUD_FONT *font, const char *text);
uint32 hud_draw_text(const char *text, const HUD_FONT *font, uint32 x, uint32 y, uint32 *ordering_table, uint32 flags, ...);
uint32 hud_set_grid_glyph(SPRT *sprite, const HUD_FONT *font, uint32 a3);
uint32 hud_set_proportional_glyph(SPRT *sprite, const HUD_FONT *font, uint32 a3);
uint32 sub_80049238(uint32 *output_x, const HUD_FONT *font, const char *text, uint32 target_width);
uint32 menu_draw_label(const char *text, uint32 a2, uint32 a3, uint32 a4, uint32 a5, uint32 a6, uint32 a7, const HUD_FONT *font);
uint32 menu_vehicle_category(const MENU_PAGE *page);
void hud_draw_player(uint32 *ordering_table, uint32 player_index);
uint32 world_draw_cells(uint32 *ordering_table, uint32 *packet_begin, uint32 ordering_count, uint32 *packet_end, sint32 face_budget, GAME_CAMERA *view);
void sub_800254A0(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 billboard_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 billboard_draw_quad(const SVECTOR *vertices, uint32 color, const WORLD_UV *texture, uint32 *ordering_table, uint32 **cursor, uint32 blend, uint32 *end, uint32 depth_bias);
uint32 world_draw_backdrop(uint32 *ordering_table, const MATRIX *camera_matrix, uint32 variant);
void sub_80056424(void);
void sub_80056444(void);
uint32 sub_8004C73C(void);
MENU_PAGE *menu_route_new_game(void);
void camera_look_at(GAME_CAMERA *basis, const uint32 *position, const uint32 *target);
void sub_8002E668(uint32 object);
uint32 sub_8002EAE0(GAME_OBJECT *object);
uint32 sub_80026F98(GAME_OBJECT *projectile, GAME_OBJECT *shape, uint32 ticks, uint32 damage);
sint16 *sub_800140C8(sint16 *output, uint32 scale, const sint16 *vector, const sint16 *base);
uint32 sub_80031B90(uint32 vector, uint32 angle);
uint32 sub_800272E8(GAME_OBJECT *projectile);
uint32 sub_80030A74(uint32 object);
uint32 sub_8002EE68(GAME_OBJECT *object);
uint32 sub_8002DF70(uint32 object);
uint32 sub_80028B60(uint32 position, uint32 size);
uint32 sub_800277CC(GAME_OBJECT *effect, const uint32 *parameters);
uint32 sub_8002F880(uint32 a1);
uint32 sub_8002F584(GAME_OBJECT *effect, const uint32 *parameters);
uint32 sub_80033CFC(GAME_OBJECT *vehicle);
uint32 *world_split_gouraud_quad(const WORLD_FACE *face, const SVECTOR *vertices, const uint32 *projected, uint32 *packet, uint32 *ordering_slot);
uint32 sub_80023F94(uint32 groups, uint32 *ordering, uint32 **cursor, uint32 *limit, uint32 model, uint32 level);
uint32 sub_8001441C(uint32 pitch, uint32 yaw, uint32 matrix);
uint32 sub_800142E4(uint32 a1, uint32 a2);
uint32 sub_80025AC0(uint32 object, uint32 *ordering, uint32 **cursor, uint32 *end, MATRIX *view);
void sub_8002E698(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *matrix);
uint32 sub_80030AFC(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 sub_8002E2D4(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *packet_end);
uint32 sub_8002A940(const SVECTOR *vertices, const uint32 *colors, uint32 *ordering_table, uint32 **cursor, uint32 semitransparent, uint32 *packet_end, uint32 depth_bias);
uint32 billboard_draw_sprite(uint32 position, uint32 width, uint32 height, uint32 color, const WORLD_UV *texture, uint32 *ordering_table, uint32 **cursor, uint32 blend, uint32 *end);
uint32 *world_split_flat_quad(const WORLD_FACE *face, const SVECTOR *vertices, const uint32 *projected, uint32 *packet, uint32 *ordering_slot);
uint32 sub_80027358(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 sub_80031CDC(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 effect_draw_mesh(const EFFECT_MESH *mesh, uint32 *ordering_table, uint32 **packet_pointer, uint32 *packet_end);
uint32 sub_8004AF28(uint32 a1, uint32 a2);
uint32 sub_8004AAD4(GAME_OBJECT *vehicle, GAME_OBJECT *projectile);
uint32 sub_8002F774(uint32 object);
uint32 sub_80027A58(GAME_OBJECT *effect);
uint32 sub_8002062C(uint32 position, uint32 offset, uint32 drift, uint32 base, sint32 factor, sint32 duration);
uint32 sub_800205A4(sint32 left, uint32 offset, sint32 factor);
uint32 sub_80020608(uint32 base, uint32 offset, uint32 addend, sint32 factor);
uint32 sub_80027B00(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 sub_8002F1C0(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view_matrix);
uint32 sub_8002F7B0(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 sub_80032720(GAME_OBJECT *a1, uint32 a2);
uint32 sub_8004B16C(uint32 a1, uint32 a2);
uint32 billboard_draw_ordered_sprite(uint32 position, uint32 width, uint32 height, uint32 color, const WORLD_UV *texture, uint32 *ordering, uint32 **cursor, uint32 blend, uint32 *limit);
uint32 sub_80030F2C(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
void sub_80027A50(void);
sint32 *sub_80013DC4(const SVECTOR *vector, sint32 *output);
uint32 sub_8002DEA4(GAME_OBJECT *a1);
uint32 sub_80030E80(uint32 object, uint32 mode);
uint32 sub_80030CD8(uint32 a1, uint32 a2);
uint32 sub_800274E0(uint32 position, uint32 kind, uint32 scale, uint32 color, uint32 count, uint32 size, uint32 material, uint32 axis, uint32 sound);
uint32 sub_80028C74(GAME_OBJECT *effect, const uint32 *parameters);
uint32 sub_800276AC(uint32 position, uint32 kind, uint32 size, uint32 material, uint32 axis, uint32 sound);
uint32 sub_80027FE0(GAME_OBJECT *effect, const uint32 *parameters);
void sub_800284C8(uint32 object);
uint32 portal_initialize(GAME_OBJECT *object, const WORLD_OBJECT *record);
void sub_80028354(GAME_OBJECT *effect);
uint32 sub_80028D80(GAME_OBJECT *effect);
uint32 vehicle_apply_damage(GAME_OBJECT *vehicle, uint32 attacker, uint32 damage, uint32 impact, const char *format, ...);
uint32 sub_80025F14(uint32 vehicle);
void sub_80025F0C(uint32 vehicle, uint32 damaged);
uint32 vehicle_record_damage(GAME_OBJECT *vehicle, GAME_OBJECT *other, uint32 amount);
uint32 sub_8002E560(uint32 object, uint32 target);
uint32 sub_8002DE34(uint32 a1);
uint32 sub_80028E84(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 sub_800284D0(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view_matrix);
uint32 vehicle_adjust_route_speed(GAME_OBJECT *vehicle, uint32 distance);
uint32 sub_8004AFA8(GAME_OBJECT *vehicle, GAME_OBJECT *effect);
AI_STATE vehicle_drive_close_range(GAME_OBJECT *vehicle);
uint32 sub_8001C91C(GAME_OBJECT *vehicle);
uint32 sub_800266D8(uint32 a1, uint32 a2, uint32 a3);
MATRIX *sub_8001434C(uint32 angle, MATRIX *matrix);
uint32 sub_8002E61C(uint32 object, uint32 mode);
uint32 vehicles_collide(GAME_OBJECT *first_vehicle, GAME_OBJECT *second_vehicle);
uint32 vehicle_intersect_box(const sint16 *origin, const uint32 *vector, const sint16 *minimum, const sint16 *maximum, uint32 *output);
uint32 vehicle_near_opponent(GAME_OBJECT *vehicle, const NAV_LAYER *model, const sint16 *point, sint32 radius);
uint32 sub_800266B4(uint32 vehicle, uint32 selector);
uint32 sub_80030EF4(uint32 a1, uint32 a2);
uint32 sub_8004B500(uint32 a1, uint32 a2);
uint32 vehicle_schedule_turbo(GAME_OBJECT *vehicle);
uint32 sub_8002647C(uint32 a1, uint32 a2, uint32 a3);
uint32 sub_800143B0(uint32 a1, uint32 a2);
uint32 sub_800222C4(GAME_OBJECT *vehicle, GAME_OBJECT *target);
uint32 vehicle_try_drill_contact(GAME_OBJECT *vehicle, GAME_OBJECT *target);
uint32 sub_80013E98(const VECTOR *vector);
uint32 sub_80023CB8(uint32 vehicle);
uint32 sub_80023BFC(uint32 vehicle);
uint32 sub_8003177C(GAME_OBJECT *vehicle, uint32 mode);
uint32 sub_800317D0(GAME_OBJECT *a1);
uint32 sub_80023E54(uint32 vehicle);
uint32 sub_80014EDC(const uint32 *origin, const sint16 *axis, uint32 angle, MATRIX *matrix);
uint32 sub_80014EA8(const sint16 *axis, uint32 angle, MATRIX *matrix);
uint32 sub_80014CC4(const sint16 *axis, uint32 angle, uint32 *quaternion);
uint32 sub_80014D6C(const uint32 *quaternion, MATRIX *matrix);
uint32 sub_8004EE48(void);
uint32 menu_draw_game_type(uint32 a2, uint32 a3);
uint32 menu_draw_option(uint32 y, const MENU_DETAIL *callback, uint32 a4, const char *const *strings, uint32 a6, uint32 a7, uint32 a8);
uint32 menu_is_selected_detail(const MENU_DETAIL *callback);
uint32 menu_draw_choices(uint32 *ordering, const HUD_FONT *font, uint32 a4, uint32 a5, const char *const *strings, uint32 a7, uint32 a8);
uint32 menu_draw_player_count(uint32 unused, uint32 y);
uint32 menu_player_capacity(void);
uint32 game_format(char *output, uint32 capacity, const char *format, ...);
uint32 game_format_args(char *output, uint32 capacity, const char *format, va_list *arguments);
uint32 menu_draw_difficulty(uint32 a2, uint32 a3);
uint32 sub_800265C0(uint32 a1, uint32 a2, uint32 a3);
uint32 sub_8002E6CC(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 sub_8002ADAC(const SVECTOR *vertices, uint32 color, uint32 *ordering_table, uint32 **cursor, uint32 blend, uint32 *packet_end, uint32 depth_bias);
uint32 menu_configure_players(void);
uint32 sub_80051C04(void);
uint32 sub_80052280(void);
uint32 sub_80052388(void);
uint32 sub_800524B8(void);
uint32 sub_800529A0(void);
uint32 menu_adjust_value(uint32 a1, uint32 a2, uint32 a3, uint32 a4);
uint32 sub_80052874(void);
uint32 menu_draw_allies(uint32 a2, uint32 a3);
uint32 sub_80052978(void);
uint32 menu_draw_shared_lives(uint32 a2, uint32 a3);
uint32 menu_configure_tournament(void);
uint32 sub_800528CC(void);
uint32 sub_80031A10(uint32 a1);
uint32 sub_8003138C(uint32 a1);
uint32 sub_80018B0C(GAME_OBJECT *vehicle, uint32 direction_mode);
uint32 sub_80053E94(uint32 a2, uint32 a3, uint32 a4);
uint32 menu_draw_player_vehicle(uint32 x, uint32 y);
uint32 menu_draw_vehicle(uint32 a2, uint32 a3, uint32 a4);
MENU_PAGE *sub_80054314(void);
MENU_PAGE *menu_configure_player(uint32 a1);
uint32 sub_80053E14(void);
uint32 sub_80053A3C(uint32 a1, uint32 a2);
uint32 sub_80018C38(uint32 vehicle);
uint32 sub_80018AB4(GAME_OBJECT *vehicle);
GAME_OBJECT *vehicle_choose_target(GAME_OBJECT *object, const MATRIX *matrix);
uint32 sub_80031104(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 sub_80032D5C(GAME_OBJECT *vehicle);
uint32 sub_80032C64(uint32 vehicle, uint32 output);
uint32 sub_800264E8(uint32 a1, uint32 a2, uint32 a3);
uint32 sub_8002662C(uint32 a1, uint32 a2, uint32 a3);
uint32 sub_8003163C(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 sub_80032C20(uint32 vehicle);
uint32 sub_8002F9F8(GAME_OBJECT *effect, const uint32 *parameters);
uint32 sub_80026554(uint32 a1, uint32 a2, uint32 a3);
uint32 sub_8002FAF8(GAME_OBJECT *object);
void sub_8002FD9C(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 effect_draw_tinted_mesh(const EFFECT_MESH *mesh, uint32 color, uint32 *ordering_table, uint32 **packet_pointer, uint32 *packet_end);
uint32 sub_8004B1AC(GAME_OBJECT *vehicle, GAME_OBJECT *source);
uint32 sub_80032E4C(GAME_OBJECT *vehicle);
uint32 sub_800293BC(uint32 effect, const uint32 *parameters);
uint32 sub_800294B8(uint32 effect);
uint32 sub_80029428(uint32 effect);
uint32 sub_80029088(uint32 a1);
uint32 sub_800292D4(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 sub_8004B5DC(uint32 a1, uint32 a2);
uint32 sub_80031210(uint32 a1, uint32 a2);
void vehicle_select_reverse(GAME_OBJECT *vehicle);
uint32 sub_80032B74(GAME_OBJECT *a1, uint32 a2);
uint32 sub_80032AA4(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
void sub_800294B0(void);
uint32 sub_800330F8(uint32 vehicle);
uint32 sub_80034560(uint32 object, const uint32 *payload);
uint32 sub_8003431C(uint32 object, const uint32 *payload);
uint32 sub_80033F18(uint32 object);
uint32 sub_80034890(uint32 object);
uint32 sub_80034844(uint32 object, uint32 target, uint32 index_output);
uint32 sub_80034388(uint32 object);
void sub_800343BC(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
void sub_80034BEC(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 sub_80031DFC(GAME_OBJECT *a1, uint32 a2);
uint32 sub_80031EA8(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 sub_80031FE8(uint32 a1, uint32 a2);
uint32 vehicle_select_forward(GAME_OBJECT *vehicle);
uint32 sub_80032118(GAME_OBJECT *a1, uint32 a2);
uint32 sub_800321CC(uint32 object);
uint32 sub_800347F8(uint32 object);
uint32 sub_8004B730(uint32 a1, uint32 a2);
uint32 sub_800326CC(GAME_OBJECT *vehicle);
uint32 sub_800302CC(uint32 object, const uint32 *parameters);
uint32 sub_80030410(uint32 object);
uint32 sub_80030348(uint32 object);
uint32 sub_8002FFAC(uint32 a1);
void sub_80030184(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 sub_8004B638(uint32 a1, uint32 a2);
uint32 sub_800320F8(uint32 object);
uint32 sub_80033534(GAME_OBJECT *a1, uint32 a2);
uint32 sub_800336B4(uint32 object);
void sub_80030558(void);
uint32 sub_8002F650(uint32 a1);
uint32 sub_8002F2A8(uint32 position);
uint32 sub_80027B74(uint32 effect, const uint32 *parameters);
uint32 sub_8002F36C(uint32 object);
uint32 sub_80027CDC(uint32 effect);
uint32 sub_80027E00(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
void sub_80015904(void);
uint32 sub_80034750(uint32 object);
uint32 sub_8002F938(uint32 object);
void vehicle_release(GAME_OBJECT *vehicle);
void vehicle_release_ai(GAME_OBJECT *vehicle);
uint32 vehicle_reassign_phases(GAME_OBJECT *excluded_vehicle);
void sub_800267E8(void);
uint32 sub_80046ECC(uint32 a1, uint32 a2);
GAME_OBJECT *vehicle_read_controls(GAME_OBJECT *vehicle);
uint32 hud_draw_messages(sint32 player, uint32 *head);
uint32 sub_80056844(uint32 a1);
uint32 hud_draw_pickup(const PICKUP_MESH *mesh, uint32 *ordering_table, PLAYER_HUD *hud);
uint32 hud_draw_radar(GAME_OBJECT *player, GAME_OBJECT *target, PLAYER_HUD *hud, uint32 *ordering_table);
uint32 sub_800468F4(uint32 a1);
uint32 sub_80046840(void);
uint32 pickup_draw_mesh(const PICKUP_MESH *mesh, uint32 *ordering, uint32 **cursor, uint32 *limit);
void sub_8002C32C(GAME_OBJECT *object);
uint32 vehicle_route_to_point(GAME_OBJECT *vehicle, uint32 target);
void vehicle_refresh_target_route(GAME_OBJECT *vehicle);
uint32 skid_initialize(GAME_OBJECT *object, const SKID_SPAWN *spawn);
uint32 skid_set_start(GAME_OBJECT *object, const VECTOR *position, const SVECTOR *axis, uint32 width);
uint32 skid_set_edge(SVECTOR *first, SVECTOR *second, const VECTOR *position, const SVECTOR *axis, uint32 width);
uint32 skid_offset_vertex(SVECTOR *output, const SVECTOR *input, sint32 scale, uint32 shift);
uint32 skid_set_end(GAME_OBJECT *object, const VECTOR *position, const SVECTOR *axis, uint32 width);
uint32 vehicle_queue_skid(GAME_OBJECT *vehicle, GAME_OBJECT *item);
uint32 portal_teleport(GAME_OBJECT *vehicle, GAME_OBJECT *source);
uint32 sub_80023EC0(GAME_OBJECT *vehicle, const MATRIX *matrix);
uint32 vehicle_refresh_portal_route(GAME_OBJECT *vehicle);
uint32 sub_8002C180(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_8002C050(GAME_OBJECT *vehicle, GAME_OBJECT *pickup, uint32 kind);
uint32 billboard_advance_angle(GAME_OBJECT *object, const SVECTOR *position);
void skid_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 sub_8002BF14(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_8002C138(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 vehicle_select_if_empty(GAME_OBJECT *vehicle, uint32 weapon);
uint32 vehicle_cycle_weapon(GAME_OBJECT *vehicle, uint32 step);
uint32 vehicle_step_weapon(GAME_OBJECT *vehicle, uint32 step);
uint32 sub_8002C0F8(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_80030EA0(uint32 a1, uint32 a2);
uint32 sub_80024648(uint32 groups, uint32 *ordering, uint32 **cursor, uint32 *limit, uint32 model, uint32 level);
uint32 sub_80038C00(uint32 object, const uint32 *payload);
uint32 sub_80038B10(uint32 object);
uint32 sub_8003992C(uint32 object, const uint32 *payload);
uint32 sub_8003983C(uint32 a1);
uint32 sub_80039BA8(uint32 a1);
uint32 sub_80038E30(uint32 object);
uint32 sub_80038F24(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
void sub_80039CCC(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
void sub_80014128(MATRIX *matrix);
uint32 sub_80015298(MATRIX *matrix);
uint32 pause_run(uint32 options);
uint32 pause_menu(uint32 a2, uint32 a3);
uint32 sub_800438D4(void);
uint32 sub_80043858(uint32 a1);
uint32 sub_800438B4(void);
uint32 sub_800311F0(uint32 object);

/* Original selected symbol aliases */
#define nullsub_8 sub_80027A50
#define nullsub_9 sub_800294B0
#define nullsub_10 sub_80030558
#define nullsub_6 sub_80015904
#define nullsub_7 sub_800267E8

uint32 sub_800321F4(GAME_OBJECT *vehicle, uint32 mode);

uint32 sub_8003231C(GAME_OBJECT *object);
uint32 sub_800324D0(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 sub_800325E0(uint32 object);
uint32 sub_8002B00C(uint32 model, uint32 group_index, uint32 *bucket, uint32 **cursor, uint32 *end);

/* Original pickup callback ABI */
uint32 sub_8002C118(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_8002C158(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_8002C178(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_8002C1A0(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_8002C1C0(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_8002C1D4(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_8002C1F4(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_8002C214(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_8002C234(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_8002C254(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_8002C274(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 sub_8002C294(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);

/* src/draft_gpu_001.c */

/* src/draft_pad_7.c */

/* src/draft_main_000.c */

/* src/draft_main_005.c */
uint32 sub_800312F0(uint32 object, const uint32 *parameters);

/* src/draft_gpu_006.c */
void sub_80031774(uint32 object);

/* src/draft_gpu_005.c */
uint32 sub_80037BBC(void);

/* src/game_native_adapters.c */
#if defined(_WIN32)
__declspec(dllexport) __declspec(noinline)
#endif
void native_input_override(sint32 enabled, uint32 buttons);
void bind_native_bios_callback(void);
uint32 draft_indirect(uint32 target, uint32 argument_count, ...);
void draft_unimplemented(const char *operation);
uint32 draft_local_address(const void *buffer, uint32 size);
uint32 native_pointer_address(const void *buffer);
void draft_gte_write_control(uint32 index, uint32 value);
void draft_gte_write_data(uint32 index, uint32 value);
uint32 draft_gte_read_data(uint32 index);
void draft_gte_command(uint32 instruction);
uint32 draft_gte_read_control(uint32 index);

/* src/batch_4.c */
uint32 sub_8002FE44(GAME_OBJECT *object, const uint32 *payload);
uint32 prop_initialize(GAME_OBJECT *object, const WORLD_OBJECT *record);

/* src/batch_5.c */
uint32 sub_80028F40(uint32 object, const uint32 *payload);
uint32 sector_motion_initialize(GAME_OBJECT *object, const uint32 *payload);

/* src/batch_6.c */
void sub_800293B4(void);
void sub_800302C4(void);

/* src/batch_3.c */
uint32 sub_80053984(void);
uint32 menu_draw_opponent_selection(uint32 unused, uint32 y);

/* src/batch_7.c */
uint32 menu_draw_screen_adjustment(void);

/* src/batch_8.c */
uint32 menu_configure_ally(void);

/* src/batch_9.c */
void controls_edit_binding(void);
void menu_update_password(void);
uint32 menu_configure_opponents(void);

/* src/game_ai_callbacks.c */
AI_STATE vehicle_recover_motion(GAME_OBJECT *vehicle);

#endif
