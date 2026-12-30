#ifndef GAME_H
#define GAME_H

#include "support.h"
#include "sdk_bindings.h"
#include "frame.h"
#include "heap.h"
#include "object.h"
#include "music.h"
#include "world.h"
#include "assets.h"
#include "settings.h"
#include "match.h"
#include "pad.h"
#include "serial.h"

extern const SVECTOR special_muzzle_offset;

#if defined(_WIN32)
__declspec(dllexport) __declspec(noinline)
#endif
void native_input_override(sint32 enabled, uint32 buttons);

/* ai recovery */
AI_STATE vehicle_recover_motion(GAME_OBJECT *vehicle);
AI_STATE vehicle_return_to_route(GAME_OBJECT *vehicle);

/* camera */
void camera_look_at(GAME_CAMERA *basis, const uint32 *position, const uint32 *target);
void camera_update(GAME_CAMERA *camera, const PAD_INPUT *input);

/* chassis */
uint32 vehicle_apply_damage(GAME_OBJECT *vehicle, GAME_OBJECT *attacker, uint32 damage, const uint32 *impact, const char *format, ...);
uint32 vehicle_check_surfaces(GAME_OBJECT *vehicle);
uint32 vehicle_init_physics(GAME_OBJECT *vehicle, const sint16 *position, const sint16 *heading);
uint32 vehicle_set_pose(GAME_OBJECT *vehicle, const MATRIX *matrix);
uint32 vehicle_transform_particles(GAME_OBJECT *vehicle);
uint32 vehicle_update_motion(GAME_OBJECT *vehicle);
uint32 vehicles_collide(GAME_OBJECT *first_vehicle, GAME_OBJECT *second_vehicle);
void vehicle_init_chassis(GAME_OBJECT *vehicle, uint32 preserve);

/* passwords */
uint32 cheat_activate(const uint16 *text);
uint32 cheat_enabled(uint32 index);
uint32 password_generate(uint32 seed, uint32 level, uint32 vehicle, uint16 *output);
uint32 password_matches(const uint16 *first, const uint16 *second);
void cheat_disable(uint32 index);
void cheat_enable(uint32 index);

/* controls */
const char *controls_icon_label(uint32 buttons, uint32 mode);
uint32 controls_draw_bindings(void);
uint32 controls_toggle_compact_hud(void);
uint32 controls_toggle_vibration(void);
void controls_draw_compact_hud(uint32 unused, uint32 y);
void controls_draw_vibration(uint32 unused, uint32 y);
void controls_edit_binding(void);

/* disc */
uint32 disc_initialize(void);
uint32 disc_pause(void);
uint32 disc_play(void);
void music_set_volume(uint32 level);

/* driving */
GAME_OBJECT *vehicle_read_controls(GAME_OBJECT *vehicle);
uint32 vehicle_apply_force_and_feedback(GAME_OBJECT *vehicle, uint32 *force);
uint32 vehicle_extinguish(GAME_OBJECT *vehicle);
uint32 vehicle_initialize(GAME_OBJECT *object, const VEHICLE_SPAWN *spawn);
uint32 vehicle_update(GAME_OBJECT *vehicle);
void vehicle_release(GAME_OBJECT *vehicle);

/* driving ai */
AI_STATE vehicle_check_stalled(GAME_OBJECT *vehicle);
uint32 vehicle_initialize_ai(GAME_OBJECT *vehicle, uint32 mode);
void vehicle_record_damage(GAME_OBJECT *vehicle, GAME_OBJECT *other, uint32 amount);
void vehicle_refresh_portal_route(GAME_OBJECT *vehicle);
uint32 vehicle_schedule_turbo(GAME_OBJECT *vehicle);
uint32 vehicle_select_forward(GAME_OBJECT *vehicle);
uint32 vehicle_update_controller(GAME_OBJECT *vehicle);
void vehicle_release_ai(GAME_OBJECT *vehicle);
void vehicle_select_reverse(GAME_OBJECT *vehicle);

/* effects */
uint32 billboard_draw_ordered_sprite(SVECTOR *position, uint32 width, uint32 height, uint32 color, const WORLD_UV *texture, uint32 *ordering, uint32 **cursor, uint32 blend, uint32 *limit);
uint32 billboard_draw_quad(const SVECTOR *vertices, uint32 color, const WORLD_UV *texture, uint32 *ordering_table, uint32 **cursor, uint32 blend, uint32 *end, uint32 depth_bias);
uint32 billboard_draw_sprite(const SVECTOR *position, uint32 width, uint32 height, uint32 color, const WORLD_UV *texture, uint32 *ordering_table, uint32 **cursor, uint32 blend, uint32 *end);
uint32 draw_flat_quad(const SVECTOR *vertices, uint32 color, uint32 *ordering_table, uint32 **cursor, uint32 blend, uint32 *packet_end, uint32 depth_bias);
uint32 draw_gouraud_quad(const SVECTOR *vertices, const uint32 *colors, uint32 *ordering_table, uint32 **cursor, uint32 semitransparent, uint32 *packet_end, uint32 depth_bias);
uint32 draw_split_strip(const SVECTOR *corners, uint32 *ordering_table, uint32 **cursor, uint32 *end, const WORLD_UV *texture);
uint32 effect_draw_mesh(const EFFECT_MESH *mesh, uint32 *ordering_table, uint32 **packet_pointer, uint32 *packet_end);
uint32 effect_draw_tinted_mesh(const EFFECT_MESH *mesh, uint32 color, uint32 *ordering_table, uint32 **packet_pointer, uint32 *packet_end);

/* fire */
uint32 emitter_initialize(GAME_OBJECT *effect, GAME_OBJECT *const *owner);
uint32 emitter_update(GAME_OBJECT *effect);
uint32 fire_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 fire_initialize(GAME_OBJECT *effect, const FIRE_SPAWN *spawn);
uint32 fire_update(GAME_OBJECT *effect);
uint32 flame_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 flame_hit_vehicle(GAME_OBJECT *vehicle, GAME_OBJECT *effect);
uint32 flame_initialize(GAME_OBJECT *object, const FLAME_EMITTER *emitter);
uint32 flame_update(GAME_OBJECT *object);
uint32 smoke_spawn(const SVECTOR *position, uint32 size);
void emitter_finish(void);
void flame_finish(void);

/* game */
void game_run(void);

/* geometry */
MATRIX *matrix_pitch(uint32 angle, MATRIX *matrix);
MATRIX *matrix_pitch_yaw(uint32 pitch, uint32 yaw, MATRIX *matrix);
MATRIX *matrix_roll(uint32 angle, MATRIX *matrix);
MATRIX *matrix_yaw(uint32 angle, MATRIX *matrix);
sint16 *gte_add_scaled_short(sint16 *output, uint32 scale, const sint16 *vector, const sint16 *base);
sint16 *gte_scale_short_q12(sint16 *output, uint32 scale, const sint16 *input);
sint32 *gte_rotate_vector(const SVECTOR *vector, sint32 *output);
uint32 *gte_scale_q12(uint32 *output, uint32 scale, const sint16 *vector);
uint32 *gte_scale_raw(uint32 *output, uint32 scale, const sint16 *vector);
uint32 approximate_length_2d(uint32 x, uint32 y);
uint32 approximate_length_3d(uint32 delta_x, uint32 delta_y, uint32 delta_z);
uint32 fixed_multiply_rounded(sint32 left, sint32 right, uint32 shift);
uint32 fixed_sqrt_q12(uint32 input);
uint32 gte_dot_q12(const SVECTOR *vector, const SVECTOR *coefficients);
uint32 gte_dot_raw(const SVECTOR *vector, const SVECTOR *coefficients);
uint32 gte_length_squared(const VECTOR *vector);
uint32 gte_vector_length(const uint32 *vector);
uint32 matrix_from_axis_angle(const sint16 *axis, uint32 angle, MATRIX *matrix);
uint32 matrix_orthonormalize(MATRIX *matrix, uint32 fixed_column, uint32 other_column);
uint32 matrix_orthonormalize_forward(MATRIX *matrix);
uint32 matrix_rotate_about_point(const uint32 *origin, const sint16 *axis, uint32 angle, MATRIX *matrix);
uint32 vector_add_scaled_short(uint32 *output, const uint16 *input, sint32 scale, uint32 shift);
uint32 vector_add_scaled_wide(uint32 *output, const uint32 *input, sint32 scale, uint32 shift);
uint32 vector_dot_normal(const uint32 *vector, const uint16 *normal);
uint32 vector_length_wide(const uint32 *vector);
uint32 vector_normalize_wide(const uint32 *input, uint16 *output);
uint32 vector_remove_normal(const uint32 *vector, const uint16 *normal, uint32 *output);
uint32 vector_remove_normal_short(const uint16 *vector, const uint16 *normal, uint16 *output);
uint32 vector_scale_short(uint16 *output, const uint16 *input, sint32 scale, uint32 shift);
uint32 vector_scale_to_short(uint16 *output, const uint32 *input, sint32 scale, uint32 shift);
uint32 vector_scale_to_wide(uint32 *output, const uint16 *input, sint32 scale, uint32 shift);
uint32 vector_scale_wide(uint32 *output, const uint32 *input, sint32 scale, uint32 shift);
void gte_add_scaled_vector(uint32 *output, uint32 scale, const sint16 *vector, const uint32 *base);
void gte_cross_q12(const sint16 *left, const sint16 *right, sint16 *output);
void matrix_identity_rotation(MATRIX *matrix);

/* hud */
uint32 game_format(char *output, uint32 capacity, const char *format, ...);
uint32 hud_draw_score_lines(const HUD_FONT *font, const char *const *lines, sint32 count, uint32 x, uint32 y, uint32 flags);
uint32 hud_draw_status_lines(const HUD_FONT *font, const char *const *lines, sint32 count);
uint32 hud_draw_text(const char *text, const HUD_FONT *font, uint32 x, uint32 y, uint32 *ordering_table, uint32 flags, ...);
uint32 hud_measure_centered_text(uint32 *output_x, const HUD_FONT *font, const char *text, uint32 target_width);
void hud_message(uint32 player, const char *format, ...);
void hud_message_args(sint32 player, const char *format, va_list *arguments);
void hud_notify_match_loss(uint32 index, uint32 context);
uint32 hud_reset_messages(void);
uint32 hud_text_width(const HUD_FONT *font, const char *text);
uint32 hud_tick_messages(void);
void hud_draw_player(uint32 *ordering_table, uint32 player_index);

/* impact */
uint32 debris_initialize(GAME_OBJECT *object, const DEBRIS_SPAWN *spawn);
uint32 impact_burst(sint16 x, sint16 y, sint16 z, uint32 mode, uint32 amount);
uint32 impact_detonate(const SVECTOR *position);
uint32 impact_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 impact_ignite(const SVECTOR *position, uint32 kind, uint32 scale, uint32 cycles, uint32 count, uint32 size, uint32 material, const SVECTOR *axis, uint32 sound);
uint32 impact_initialize(GAME_OBJECT *effect, const IMPACT_SPAWN *spawn);
uint32 impact_spawn(const SVECTOR *position, uint32 kind, uint32 size, uint32 material, const SVECTOR *axis, uint32 sound);
uint32 impact_update(GAME_OBJECT *effect);
uint32 sparks_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 sparks_initialize(GAME_OBJECT *effect, const SPARK_SPAWN *spawn);
uint32 sparks_update(GAME_OBJECT *effect);
uint32 wreck_initialize(GAME_OBJECT *object, const WRECK_SPAWN *spawn);
uint32 wreck_update(GAME_OBJECT *object);
void debris_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
void debris_update(GAME_OBJECT *object);
void impact_finish(void);
void wreck_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view_matrix);

/* loading */
uint32 assets_draw_progress(uint32 input);
uint32 assets_load_images(uint8 *images, uint32 bytes);
uint32 assets_load_menu(uint8 *data, uint32 bytes);
uint32 assets_load_terrain(uint32 logical_base, uint8 *buffer, uint32 bytes, uint32 stage);
uint32 assets_load_vehicle(uint8 *buffer, uint32 bytes);

/* match flow */
uint32 match_count_cpu_opponents(void);
uint32 match_count_opponents(uint32 player);
uint32 match_spawn_by_mode(void);
uint32 serial_transfer_game_type_settings(void);
uint32 timer_initialize(GAME_OBJECT *object, const uint32 *payload);
uint32 timer_update(GAME_OBJECT *object);
uint32 vehicle_is_registered(GAME_OBJECT *vehicle);
void match_end_noop(void);

/* menu */
uint32 menu_adjust_value(uint32 value, uint32 minimum, uint32 maximum, uint32 wrap);
uint32 menu_can_edit_match_rules(void);
uint32 menu_draw(void);
uint32 menu_init_packets(MENU_PACKETS *packets);
uint32 menu_is_selected_detail(const MENU_DETAIL *callback);
uint32 menu_make_shadow(const POLY_G4 *source, POLY_F4 *destination, uint32 x_offset, uint32 y_offset);
uint32 menu_update(void);
uint32 menu_vehicle_category(const MENU_PAGE *page);
void menu_enter_password(sint32 entered, MENU_PAGE *menu);
void menu_set_back_enabled(uint32 action);

/* menu draw */
uint32 menu_draw_allies(uint32 unused, uint32 y);
uint32 menu_draw_ally(uint32 context, uint32 y);
uint32 menu_draw_difficulty(uint32 unused, uint32 y);
uint32 menu_draw_game_type(uint32 unused, uint32 y);
uint32 menu_draw_help(const MENU_HELP *help);
uint32 menu_draw_choices(uint32 *ordering, const HUD_FONT *font, uint32 y, uint32 count, const char *const *strings, uint32 selected, uint32 flags);
uint32 menu_draw_choices_at(uint32 center, uint32 *ordering, const HUD_FONT *font, uint32 y, uint32 count, const char *const *strings, uint32 selected, uint32 flags);
uint32 menu_draw_label_at(uint32 *ordering, const char *text, uint32 x, uint32 y, uint32 item, uint32 selected, uint32 button_mask, uint32 enabled, const HUD_FONT *font);
uint32 menu_draw_label(const char *text, uint32 x, uint32 y, uint32 item, uint32 selected, uint32 button_mask, uint32 enabled, const HUD_FONT *font);
uint32 menu_draw_opponent(uint32 context, uint32 y);
uint32 menu_draw_opponent_selection(uint32 unused, uint32 y);
uint32 menu_draw_option(uint32 y, const MENU_DETAIL *callback, uint32 count, const char *const *strings, uint32 selected, uint32 box_flags, uint32 text_flags);
uint32 menu_draw_password(void);
uint32 menu_draw_player_count(uint32 unused, uint32 y);
uint32 menu_draw_player_vehicle(uint32 x, uint32 y);
uint32 menu_draw_screen_adjustment(void);
uint32 menu_draw_shared_lives(uint32 unused, uint32 y);
void menu_draw_match_limit(uint32 unused, uint32 y);
void menu_draw_opponent_count(uint32 unused, uint32 y);
void menu_draw_remote_players(uint32 unused, uint32 y);
void menu_draw_scoring(uint32 unused, uint32 y);
void menu_draw_stage(uint32 unused, uint32 y);
void menu_draw_stage_rotation(uint32 unused, uint32 y);
void menu_show_credits(void);
void menu_show_portrait(void);

/* menu options */
MENU_PAGE *menu_configure_player_1(void);
MENU_PAGE *menu_configure_player_2(void);
MENU_PAGE *menu_configure_player_3(void);
MENU_PAGE *menu_configure_player_4(void);
MENU_PAGE *menu_route_new_game(void);
uint32 menu_adjust_allies(void);
uint32 menu_adjust_battle_limit(void);
uint32 menu_adjust_difficulty(void);
uint32 menu_adjust_game_type(void);
uint32 menu_adjust_local_players(void);
uint32 menu_adjust_opponent_count(void);
uint32 menu_adjust_opponent_selection(void);
uint32 menu_adjust_shared_lives(void);
uint32 menu_adjust_stage(void);
uint32 menu_adjust_stage_rotation(void);
uint32 menu_adjust_win_counting(void);
uint32 menu_allows_allies(void);
uint32 menu_allows_shared_lives(void);
uint32 menu_configure_ally(void);
uint32 menu_configure_opponent_1(void);
uint32 menu_configure_opponent_2(void);
uint32 menu_configure_opponent_3(void);
uint32 menu_configure_opponent_4(void);
uint32 menu_configure_opponent_5(void);
uint32 menu_configure_opponent_6(void);
uint32 menu_configure_opponent_7(void);
uint32 menu_configure_opponents(void);
uint32 menu_configure_players(void);
uint32 menu_configure_tournament(void);
uint32 menu_cycle_opponent_vehicle(void);
uint32 menu_has_opponents(void);
uint32 menu_player_capacity(void);
uint32 menu_select_opponent_vehicle(void);
uint32 menu_select_player_vehicle(void);
void menu_update_password(void);
void menu_wait_for_link(void);
void menu_wait_for_start(void);

/* pause */
uint32 pause_init_packets(FRAME_PACKETS *packets);
uint32 pause_run(uint32 options);

/* pickup */
uint32 pickup_ammo_fire(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 pickup_ammo_homing(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 pickup_ammo_napalm(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 pickup_draw_mesh(const PICKUP_MESH *mesh, uint32 *ordering, uint32 **cursor, uint32 *limit);
uint32 vehicle_collect_ammo(GAME_OBJECT *vehicle, GAME_OBJECT *pickup, uint32 kind);
uint32 vehicle_collect_health(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);

uint32 pickup_ammo_eye(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 pickup_ammo_mortar(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 pickup_ammo_power(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 pickup_ammo_radar(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 pickup_ammo_rain(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 pickup_ammo_remote(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 pickup_ammo_ricochet(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 pickup_ammo_spaceship(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 pickup_ammo_speed(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);

uint32 pickup_ammo_lightning(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 pickup_refill_turbo(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);
uint32 pickup_reject(GAME_OBJECT *vehicle, GAME_OBJECT *pickup);

/* projectile */
uint32 bullet_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 bullet_hit_prop(GAME_OBJECT *bullet, GAME_OBJECT *trigger);
uint32 bullet_initialize(GAME_OBJECT *object, const BULLET_SPAWN *spawn);
uint32 bullet_update(GAME_OBJECT *projectile);
uint32 charge_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 charge_initialize(GAME_OBJECT *effect, const CHARGE_SPAWN *spawn);
uint32 charge_release(GAME_OBJECT *object);
uint32 charge_update(GAME_OBJECT *object);
uint32 projectile_detonate(GAME_OBJECT *object);
uint32 projectile_draw_flower_power(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 projectile_draw_freeze(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 projectile_draw_grimm_and_primeval(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 projectile_draw_mortar(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 projectile_draw_napalm(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 projectile_draw_ricochet(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 projectile_draw_roadkill_and_primeval(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 projectile_draw_shadow(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 projectile_draw_standard(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view_matrix);
uint32 projectile_freeze_surface(GAME_OBJECT *object, uint32 mode);
uint32 projectile_freeze_vehicle(GAME_OBJECT *object, GAME_OBJECT *state);
uint32 projectile_hit_prop(GAME_OBJECT *projectile, GAME_OBJECT *trigger);
uint32 projectile_hit_surface(GAME_OBJECT *object, uint32 mode);
uint32 projectile_hit_vehicle(GAME_OBJECT *object, GAME_OBJECT *target);
uint32 projectile_ignite_surface(GAME_OBJECT *object, uint32 mode);
uint32 projectile_ignite_vehicle(GAME_OBJECT *object, GAME_OBJECT *handle);
uint32 projectile_initialize(GAME_OBJECT *object, const PROJECTILE_SPAWN *spawn);
uint32 projectile_mortar_surface(GAME_OBJECT *object, uint32 mode);
uint32 projectile_mortar_vehicle(GAME_OBJECT *object, GAME_OBJECT *target);
uint32 projectile_release(GAME_OBJECT *object);
uint32 projectile_release_rain(GAME_OBJECT *object);
uint32 projectile_roadkill_surface(GAME_OBJECT *object, uint32 mode);
uint32 projectile_roadkill_vehicle(GAME_OBJECT *object, GAME_OBJECT *target);
uint32 projectile_update_animated(GAME_OBJECT *object);
uint32 projectile_update_guided(GAME_OBJECT *object);
uint32 projectile_update_rain(GAME_OBJECT *object);
uint32 projectile_update_spectre(GAME_OBJECT *object);
uint32 projectile_update_warthog(GAME_OBJECT *object);
void projectile_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *matrix);
void projectile_update(GAME_OBJECT *object);
void projectile_update_ricochet(GAME_OBJECT *object);
void projectile_update_trail(GAME_OBJECT *object);

/* sound */
GAME_OBJECT *sound_find(GAME_OBJECT *owner, sint32 sample);
GAME_OBJECT *sound_find_range(GAME_OBJECT *owner, sint32 minimum, sint32 maximum);
uint32 assets_load_sound(const uint8 *bank, uint32 bytes);
uint32 sound_append_vehicle_bank(const uint8 *bank, uint32 bytes);
uint32 sound_initialize(GAME_OBJECT *object, const SOUND_SPAWN *spawn);
uint32 sound_play_at_offset(uint32 sample, uint32 position, uint32 channel, uint32 pitch, uint32 left, uint32 right);
uint32 sound_play_pair(sint32 sample, uint32 channel, sint32 left_first, sint32 right_first, sint32 left_second, sint32 right_second);
uint32 sound_play_pair_with_pitch(sint32 sample, uint32 channel, uint16 pitch, sint32 left_first, sint32 right_first, sint32 left_second, sint32 right_second);
uint32 sound_play_sample(uint32 sample, uint32 channel, uint32 left, uint32 right);
uint32 sound_play_with_pitch(uint32 sample, uint32 channel, uint32 pitch, uint32 left, uint32 right);
uint32 sound_reset_vehicle_samples(void);
uint32 sound_sample_loops(uint32 sample);
uint32 sound_sample_pitch(uint32 sample);
uint32 sound_sample_units(uint32 sample);
uint32 sound_set_pitch(GAME_OBJECT *object, uint32 pitch);
uint32 sound_set_voice_pitch(uint32 voice, uint32 pitch);
uint32 sound_set_voice_volume(uint32 voice, uint32 left, uint32 right);
uint32 sound_set_volume(GAME_OBJECT *object, uint32 volume);
uint32 sound_stop_all(void);
uint32 sound_stop_voice(uint32 voice);
uint32 sound_update(GAME_OBJECT *object);
uint32 sound_update_voice(uint32 voice, uint32 pitch, uint32 left, uint32 right);
void sound_release(GAME_OBJECT *object);
void sound_set_effects_volume(uint32 volume);

/* sound mix */
uint32 sound_mix_voices(void);

/* surface */
uint32 expanding_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 expanding_initialize(GAME_OBJECT *object, const SURFACE_SPAWN *spawn);
uint32 expanding_update(GAME_OBJECT *object);
uint32 falling_initialize(GAME_OBJECT *object, const SURFACE_SPAWN *spawn);
uint32 falling_update(GAME_OBJECT *object);
uint32 skid_initialize(GAME_OBJECT *object, const SKID_SPAWN *spawn);
uint32 skid_set_end(GAME_OBJECT *object, const VECTOR *position, const SVECTOR *axis, uint32 width);
uint32 spray_initialize(GAME_OBJECT *object, const SURFACE_SPAWN *spawn);
uint32 spray_update(GAME_OBJECT *object);
uint32 vehicle_queue_skid(GAME_OBJECT *vehicle, GAME_OBJECT *item);
void falling_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
void skid_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
void spray_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);

/* vehicle collision */
uint32 vehicle_ignite(GAME_OBJECT *vehicle, GAME_OBJECT *effect);
uint32 vehicle_intersect_bullet(GAME_OBJECT *vehicle, GAME_OBJECT *projectile);
uint32 vehicle_intersect_projectile(GAME_OBJECT *vehicle, GAME_OBJECT *projectile);
uint32 vehicle_touch_charge(GAME_OBJECT *vehicle, GAME_OBJECT *effect);

/* vehicle model */
const VEHICLE_GROUP *vehicle_find_group(const VEHICLE_MODEL *model, uint32 kind);
const VEHICLE_PROFILE *assets_vehicle_profile(uint32 kind);
uint32 vehicle_bind_models(GAME_OBJECT *vehicle);
uint32 vehicle_load_models(VEHICLE_RESOURCE *car, uint32 bytes, uint32 old_x, uint32 old_y, uint32 new_x, uint32 new_y);
uint32 vehicle_measure_bounds(const VEHICLE_MODEL *model, VEHICLE_BOX *box);
uint32 vehicle_measure_wheel(const VEHICLE_MODEL *model, uint32 tag, VEHICLE_WHEEL *wheel);
uint32 vehicle_muzzle_position(GAME_OBJECT *vehicle, uint32 muzzle_index, SVECTOR *position);
uint32 vehicle_update_damage_appearance(GAME_OBJECT *vehicle);
void vehicle_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
void vehicle_release_noop(void);

/* weapon */
GAME_OBJECT *vehicle_choose_target(GAME_OBJECT *object, const MATRIX *matrix);
GAME_OBJECT *weapon_spawn_projectile(GAME_OBJECT *vehicle, uint32 weapon, uint32 mode);
uint32 vehicle_consume_ammo(GAME_OBJECT *vehicle, uint32 weapon);
uint32 vehicle_cycle_weapon(GAME_OBJECT *vehicle, uint32 step);
uint32 vehicle_fire_weapon(GAME_OBJECT *object, uint32 firing_mode);
uint32 vehicle_initialize_weapons(GAME_OBJECT *vehicle);
void vehicle_recharge_special(GAME_OBJECT *vehicle);
uint32 vehicle_select_if_empty(GAME_OBJECT *vehicle, uint32 weapon);
uint32 vehicle_weapon_is_active(GAME_OBJECT *vehicle);
uint32 weapon_initialize_tables(void);
void weapon_fire_auger_special(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_axel_special(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_club_kid_special(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_darkside_special(GAME_OBJECT *object, uint32 mode);
void weapon_fire_eye(GAME_OBJECT *object, uint32 mode);
void weapon_fire_firestarter_special(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_flower_power_special(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_hammerhead_special(GAME_OBJECT *vehicle, uint32 direction_mode);
void weapon_fire_lightning(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_minion_special(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_mr_grimm_special(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_outlaw_special(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_primeval_special(GAME_OBJECT *object, uint32 mode);
void weapon_fire_radar(GAME_OBJECT *object, uint32 mode);
void weapon_fire_rain(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_remote(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_roadkill_special(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_selected_projectile(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_spaceship(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_spectre_special(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_sweet_tooth_special(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_thumper_special(GAME_OBJECT *vehicle, uint32 mode);
void weapon_fire_warthog_special(GAME_OBJECT *vehicle, uint32 mode);

/* sweet tooth projectile */
uint32 projectile_draw_model_group(const VEHICLE_MODEL *model, uint32 group_index, uint32 *bucket, uint32 **cursor, uint32 *end);
uint32 projectile_draw_sweet_tooth(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 projectile_release_sweet_tooth(GAME_OBJECT *object);
uint32 projectile_update_sweet_tooth(GAME_OBJECT *object);

/* weapon effects */
SVECTOR *ring_project_velocity(GAME_OBJECT *vehicle, SVECTOR *output);
uint32 beam_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 beam_finish(void);
uint32 beam_hit_vehicle(GAME_OBJECT *vehicle, GAME_OBJECT *object);
uint32 beam_initialize(GAME_OBJECT *object, const BEAM_SPAWN *spawn);
uint32 beam_update(GAME_OBJECT *object);
uint32 bolt_hit_vehicle(GAME_OBJECT *vehicle, GAME_OBJECT *effect);
uint32 bolt_initialize(GAME_OBJECT *object, const BOLT_SPAWN *spawn);
uint32 bolt_update(GAME_OBJECT *object);
uint32 lightning_initialize(GAME_OBJECT *object, const LIGHTNING_SPAWN *spawn);
uint32 lightning_release(GAME_OBJECT *object);
uint32 lightning_update(GAME_OBJECT *object);
uint32 pulse_emitter_initialize(GAME_OBJECT *object, GAME_OBJECT *const *owner);
uint32 pulse_emitter_update(GAME_OBJECT *object);
uint32 pulse_hit_vehicle(GAME_OBJECT *vehicle, GAME_OBJECT *effect);
uint32 pulse_initialize(GAME_OBJECT *object, const PULSE_EMITTER *emitter);
uint32 pulse_update(GAME_OBJECT *object);
uint32 rain_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
uint32 rain_initialize(GAME_OBJECT *object, const RAIN_SPAWN *spawn);
uint32 rain_update(GAME_OBJECT *object);
uint32 ring_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view_matrix);
uint32 ring_hit_vehicle(GAME_OBJECT *vehicle, GAME_OBJECT *effect);
uint32 ring_initialize(GAME_OBJECT *effect, const RING_SPAWN *spawn);
uint32 vortex_initialize(GAME_OBJECT *effect, const VORTEX_SPAWN *spawn);
uint32 vortex_pull_vehicle(GAME_OBJECT *vehicle, GAME_OBJECT *source);
uint32 vortex_release(GAME_OBJECT *object);
uint32 vortex_update(GAME_OBJECT *object);
void bolt_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
void lightning_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
void pulse_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
void pulse_emitter_finish(void);
void pulse_finish(void);
void rain_release(GAME_OBJECT *object);
void ring_release(GAME_OBJECT *object);
void ring_update(GAME_OBJECT *effect);
void vortex_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);

/* world */
uint32 *world_split_flat_quad(const WORLD_FACE *face, const SVECTOR *vertices, const uint32 *projected, uint32 *packet, uint32 *ordering_slot);
uint32 *world_split_gouraud_quad(const WORLD_FACE *face, const SVECTOR *vertices, const uint32 *projected, uint32 *packet, uint32 *ordering_slot);
uint32 world_draw_backdrop(uint32 *ordering_table, const MATRIX *camera_matrix, uint32 variant);
uint32 world_draw_cells(uint32 *ordering_table, uint32 *packet_begin, uint32 ordering_count, uint32 *packet_end, sint32 face_budget, GAME_CAMERA *view);
uint32 world_load_backdrop(const uint8 *data, uint32 bytes);

/* world collision */
uint32 collision_intersect_segment(const CollisionPolygon *polygon, const uint32 *segment, uint32 mode, uint32 *output);
uint32 world_ground_height(uint32 x, uint32 z);
uint32 world_ground_height_from(uint32 x, uint32 y, uint32 z);
uint32 world_trace_segment(const sint16 *start, const sint16 *end, uint32 mode, WORLD_HIT *output);

/* world props */
GAME_OBJECT *prop_get_aiming(void);
uint32 billboard_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end);
uint32 billboard_initialize(GAME_OBJECT *object, const WORLD_OBJECT *record);
uint32 portal_initialize(GAME_OBJECT *object, const WORLD_OBJECT *record);
uint32 portal_teleport(GAME_OBJECT *vehicle, GAME_OBJECT *source);
uint32 prop_initialize(GAME_OBJECT *object, const WORLD_OBJECT *record);
uint32 prop_release(GAME_OBJECT *object);
uint32 prop_update(GAME_OBJECT *object);
void portal_update(GAME_OBJECT *object);
void prop_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
void prop_on_destroyed(GAME_OBJECT *trigger, GAME_OBJECT *vehicle);

/* world sectors */
uint32 sector_motion_initialize(GAME_OBJECT *object, const uint32 *payload);
uint32 sector_motion_update(GAME_OBJECT *object);
uint32 world_damage_sector(sint16 ticks, uint32 group, const SVECTOR *position);
uint32 world_face_indices(const WORLD_FACE *face, uint32 indices[4]);
uint32 world_health_available(void);
uint32 world_set_sector_collision(const WORLD_SECTOR *sector, uint16 value);
uint32 world_set_stage_visibility(const WORLD_SECTOR *sector, uint32 group, uint8 visible);
uint32 world_spawn_objects(void);
void sector_motion_draw(GAME_OBJECT *object, uint32 *ordering_table, uint32 **cursor, uint32 *end, MATRIX *view);
void world_draw_primitives(const WORLD_PRIMITIVE *records, sint32 count, uint32 *ordering_table, uint32 **cursor, uint32 *end);

#endif
