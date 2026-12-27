#include "game.h"
#include "psx_spu.h"

uint32 vehicle_update_drill(GAME_OBJECT *vehicle);

/* command records from SCUS_942.49 at 0x8007dea0 */
const VEHICLE_COMMAND vehicle_commands[COMMAND_COUNT] = {
    [COMMAND_JUMP] = {"JUMP",         400,  23, 3, {4096, 4096, 32768}       },
    [COMMAND_FREEZE] = {"FREEZE",       1600, 23, 3, {32768, 8192, 4096}       },
    [COMMAND_REAR_ATTACK] = {"REAR ATTACK",  200,  23, 3, {32768, 8192, 16384}      },
    [COMMAND_INVISIBILITY] = {"INVISIBILITY", 1638, 23, 4, {4096, 16384, 32768, 8192}}
};

uint32 vehicle_initialize(GAME_OBJECT *object, const VEHICLE_SPAWN *spawn)
{
    FUNCTION_MARKER(0x80017C30, "SCUS_942.49");
    uint32 resource_id = spawn->type;
    uint32 parameter_1 = spawn->actor;
    uint32 variant = spawn->player;
    uint32 mode = spawn->role;
    object->vehicle = (VEHICLE_STATE){0};
    object->vehicle.actor = parameter_1;
    object->vehicle.player = variant;
    object->vehicle.type = resource_id;
    static const VEHICLE_PROFILE default_profile = {
        .radar = {255, 255, 255},
        .drive_mode = 0,
        .particle_size = 128,
        .wheel_size = 256,
        .extent = {15027, 0, -19024, -10793, -7945, -5866},
        .base_force = 0,
        .drive_force = 6553600,
        .mass = 18570,
        .brake_base = 524288,
        .brake_gain = 20971520,
        .scale_y = 3072,
        .scale_x = 4096,
        .scale_z = 4096,
        .pitch_base = 1700,
        .pitch_gain = 8192,
        .engine_sample = 1,
        .special_sample = 0,
        .volume_base = 0,
        .volume_gain = 0,
        .attack = 2048,
        .defense = 2048,
        .material = 0,
        .health = {4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096},
        .acceleration = 15,
        .braking = 11,
        .route_speed = 6000,
        .prediction = 20,
        .avoidance_radius = 300,
        .sight_range = 8192,
        .pursuit_range = 1000,
        .close_range = 3000,
        .delay_scale = {10, 5, 1},
        .attack_angle = {228, 456, 3868, 3640},
        .attack_range = {500, 4000, 6000},
        .damage_threshold = 1000,
        .groups =
            {
                  {9, {30, 10, 25, 5, 0, 0, 5, 10, 0, 0, 0, 0, 0, 0, 0, 15}},
                  {9, {30, 10, 25, 5, 0, 0, 5, 10, 0, 0, 0, 0, 0, 0, 0, 15}},
                  {9, {10, 10, 10, 5, 10, 0, 10, 10, 10, 10, 0, 0, 0, 0, 0, 15}},
                  {9, {40, 10, 30, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15}},
                  {8, {10, 40, 20, 5, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 15}},
                  {8, {10, 15, 10, 5, 15, 0, 10, 0, 10, 10, 0, 0, 0, 0, 0, 15}},
                  {8, {30, 10, 30, 5, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 15}},
                  {8, {10, 20, 20, 5, 0, 20, 0, 10, 0, 0, 0, 0, 0, 0, 0, 15}},
                  {8, {10, 10, 10, 5, 15, 15, 0, 10, 0, 10, 0, 0, 0, 0, 0, 15}},
                  {8, {40, 10, 30, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15}},
                  {8, {20, 20, 10, 5, 0, 30, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15}},
                  {8, {10, 10, 10, 5, 20, 20, 0, 0, 0, 10, 0, 0, 0, 0, 0, 15}},
                  },
        .attack_zone = {1500, 500, 1500, 500, 1500, 500},
        .turbo_gain = 5735,
    };
    const VEHICLE_PROFILE *profile = assets_vehicle_profile(resource_id);
    object->vehicle.profile = profile ? profile : &default_profile;
    object->vehicle.input.gear = 2;
    object->vehicle.input.command = 0xFFFFFFFF;
    object->vehicle.input.pad_type = 65;
    object->vehicle.input.brake = 15;
    object->vehicle.input.weapon = 15;
    object->vehicle.input.axis_flags = 192;
    object->vehicle.input.steering = 0;
    object->vehicle.input.throttle = 0;
    object->vehicle.input.fire_guns = 0;
    object->vehicle.input.fire_weapon = 0;
    object->vehicle.input.turbo = 0;
    object->vehicle.input.handbrake = 0;
    object->vehicle.gun_side = 0;
    object->vehicle.gun_cooldown = 0;
    uint32 difficulty = match_settings.difficulty;
    object->vehicle.turbo_capacity = 4096;
    object->vehicle.turbo_energy = object->vehicle.turbo_capacity;
    object->vehicle.command_capacity = 4096;
    object->vehicle.command_energy = object->vehicle.command_capacity;
    sint32 initial_value = object->vehicle.profile->health[mode * 3 + difficulty];
    object->vehicle.max_health = initial_value;
    object->vehicle.health = initial_value;
    if (mode == 1)
    {
        variant = object->vehicle.player;
        XASSERT(variant < 8);
        const PLAYER_CONTROLS *controls = &match_settings.players[variant].controls;
        const CONTROL_PROFILE *twist = &controls->profiles[1];
        const CONTROL_PROFILE *analog = &controls->profiles[2];
        sint32 denominator = twist->axes[0].limit - twist->axes[0].deadzone;
        object->vehicle.input.twist_steering = (sint16)(denominator ? 65536 / denominator : -1);
        denominator = analog->axes[2].limit - analog->axes[2].deadzone;
        object->vehicle.input.stick_steering = (sint16)(denominator ? 65536 / denominator : -1);
        uint32 pedal = twist->swap_pedals == 1 ? 2 : 1;
        denominator = twist->axes[pedal].limit - twist->axes[pedal].deadzone;
        object->vehicle.input.twist_throttle = (sint16)(denominator ? 61440 / denominator : -1);
        denominator = analog->axes[0].limit - analog->axes[0].deadzone;
        object->vehicle.input.stick_throttle_x = (sint16)(denominator ? 61440 / denominator : -1);
        denominator = analog->axes[1].limit - analog->axes[1].deadzone;
        object->vehicle.input.stick_throttle_y = (sint16)(denominator ? 61440 / denominator : -1);
        pedal = twist->swap_pedals == 1 ? 1 : 2;
        denominator = twist->axes[pedal].limit - twist->axes[pedal].deadzone;
        object->vehicle.input.twist_brake = (sint16)(denominator ? 61440 / denominator : -1);
        denominator = analog->axes[0].limit - analog->axes[0].deadzone;
        object->vehicle.input.stick_brake_x = (sint16)(denominator ? 61440 / denominator : -1);
        denominator = analog->axes[1].limit - analog->axes[1].deadzone;
        object->vehicle.input.stick_brake_y = (sint16)(denominator ? 61440 / denominator : -1);
    }
    vehicle_init_physics(object, spawn->position, spawn->heading);
    vehicle_initialize_ai(object, mode);
    vehicle_bind_models(object);
    vehicle_init_chassis(object, 0);
    vehicle_initialize_weapons(object);
    object->position[0] = (sint16)object->vehicle.body_center[0];
    object->position[1] = (sint16)object->vehicle.body_center[1];
    object->position[2] = (sint16)object->vehicle.body_center[2];
    uint32 sound_id = object->vehicle.profile->engine_sample;
    uint32 sound_mode = 1;
    object->vehicle.engine_sound = object_create(22, &(const SOUND_SPAWN){.sample = sound_id, .flags = sound_mode, .owner = object});
    vehicle_register(object);
    return 1;
}

uint32 vehicle_update_drill(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80018054, "SCUS_942.49");
    GAME_OBJECT *target;
    uint32 amplitude;
    if ((sint32)vehicle->vehicle.drill.remaining > 0)
    {
        vehicle->vehicle.drill.amplitude = 682;
        uint32 remaining = vehicle->vehicle.drill.remaining;
        target = vehicle->vehicle.drill_target;
        vehicle->vehicle.input.fire_weapon = 0;
        vehicle->vehicle.drill.remaining = remaining - 1;
        if (target && vehicle_is_registered(target))
        {
            target = vehicle->vehicle.drill_target;
            if ((sint32)approximate_length_3d(target->vehicle.pose.t[0] - ((uint32)vehicle->vehicle.pose.t[0]), target->vehicle.pose.t[1] - ((uint32)vehicle->vehicle.pose.t[1]), target->vehicle.pose.t[2] - ((uint32)vehicle->vehicle.pose.t[2])) >= 1025)
                vehicle->vehicle.drill_target = NULL;
            else
            {
                const char *damage_argument = vehicle_names[vehicle->vehicle.type];
                target = vehicle->vehicle.drill_target;
                if (!vehicle_apply_damage(target, vehicle, 15, 0, "KILLED BY %s'S DRILL", damage_argument))
                    vehicle->vehicle.drill_target = NULL;
                else
                {
                    uint32 position[4] = {0};
                    MATRIX matrix = {0};
                    sint16 axis[4] = {0};
                    sint16 target_axis[4] = {0};
                    sint32 flags;
                    sint32 sine = rsin((sint32)(((vehicle->vehicle.drill.phase * 3) << 11) + 2048) >> 12);
                    vehicle->vehicle.drill.amplitude = vehicle->vehicle.drill.amplitude - 204 + ((sint32)((((uint32)sine * 51) << 2) + 2048) >> 12);
                    /* The callee overwrites a3 before reading it */
                    const VEHICLE_GROUP *node = vehicle_find_group(vehicle->vehicle.models[0], 4);
                    if (!node)
                        game_fail("Missing drill mesh");
                    SetRotMatrix(&vehicle->vehicle.pose);
                    SetTransMatrix(&vehicle->vehicle.pose);
                    SVECTOR center = {node->center[0], node->center[1], node->center[2]};
                    VECTOR transformed;
                    RotTrans(&center, &transformed, &flags);
                    position[0] = xport_gte_read_data(25);
                    position[1] = xport_gte_read_data(26);
                    position[2] = xport_gte_read_data(27);
                    axis[0] = vehicle->vehicle.pose.m[0][2];
                    axis[1] = vehicle->vehicle.pose.m[1][2];
                    axis[2] = vehicle->vehicle.pose.m[2][2];
                    matrix_rotate_about_point(position, axis, vehicle->vehicle.drill.amplitude, &matrix);
                    target = vehicle->vehicle.drill_target;
                    MulMatrix0(&matrix, &target->vehicle.pose, &target->vehicle.pose);
                    matrix_orthonormalize_forward(&target->vehicle.pose);
                    target = vehicle->vehicle.drill_target;
                    sint16 target_y_axis = target->vehicle.pose.m[1][1];
                    sint16 target_z_axis = target->vehicle.pose.m[2][1];
                    target_axis[0] = target->vehicle.pose.m[0][1];
                    target_axis[1] = target_y_axis;
                    target_axis[2] = target_z_axis;
                    target = vehicle->vehicle.drill_target;
                    gte_add_scaled_vector((uint32 *)target->vehicle.pose.t, target->vehicle.bounds.extent[1] / 2, target_axis, position);
                    vehicle_transform_particles(vehicle->vehicle.drill_target);
                    vehicle_check_surfaces(vehicle->vehicle.drill_target);
                }
            }
        }
        sound_set_pitch(vehicle->vehicle.special_sound, ((sint32)(((vehicle->vehicle.drill.amplitude * 3) << 10) + 2048) >> 12) + 1536);
    }
    else
    {
        if (vehicle->vehicle.drill_target)
            vehicle->vehicle.drill_target = NULL;
        amplitude = vehicle->vehicle.drill.amplitude;
        if ((sint32)amplitude > 0)
        {
            sound_set_pitch(vehicle->vehicle.special_sound, ((sint32)(((amplitude * 3) << 10) + 2048) >> 12) + 1536);
            uint32 difference = 8 - vehicle->vehicle.drill.amplitude;
            vehicle->vehicle.drill.amplitude = 0 - (difference & (sint32)difference >> 31);
        }
        else
        {
            GAME_OBJECT *sound = vehicle->vehicle.special_sound;
            if (sound)
            {
                object_request_removal(sound);
                vehicle->vehicle.special_sound = NULL;
            }
        }
    }
    uint32 phase = vehicle->vehicle.drill.phase;
    phase = phase + vehicle->vehicle.drill.amplitude & 4095;
    vehicle->vehicle.drill.phase = phase;
    return phase;
}

uint32 vehicle_update(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80018338, "SCUS_942.49");
    vehicle_update_controller(vehicle);
    if (vehicle->vehicle.freeze_timer)
    {
        vehicle->vehicle.freeze_timer -= 1;
        vehicle->vehicle.input.brake = 15;
        vehicle->vehicle.input.steering = 0;
        vehicle->vehicle.input.throttle = 0;
        vehicle->vehicle.input.fire_guns = 0;
        vehicle->vehicle.input.fire_weapon = 0;
        vehicle->vehicle.input.turbo = 0;
        vehicle->vehicle.input.handbrake = 0;
        vehicle->vehicle.input.command = 0xFFFFFFFF;
        vehicle->vehicle.wheels[0].phase = 0;
        vehicle->vehicle.wheels[1].phase = 0;
        vehicle->vehicle.wheels[3].phase = 0;
        vehicle->vehicle.wheels[2].phase = 0;
    }
    if (vehicle->vehicle.invisibility)
        vehicle->vehicle.invisibility -= 1;
    uint32 command = vehicle->vehicle.input.command;
    if (command != 0xFFFFFFFF)
    {
        uint32 player = vehicle->vehicle.player;
        hud_message(player, "%s!", vehicle_commands[command].name);
    }
    vehicle_update_motion(vehicle);
    for (uint32 i = 0; i < 8; ++i)
    {
        const VEHICLE_PARTICLE *contact = &vehicle->vehicle.particles[i];
        if (contact->contact)
        {
            uint32 surface_id = contact->surface;
            if (surface_id >= terrain.material_count)
                game_fail("Invalid surface material");
            sint32 surface_kind = terrain.materials[surface_id].kind;
            if (surface_kind == 7)
                return vehicle_apply_damage(vehicle, 0, (uint32)vehicle->vehicle.health, 0, "FELL TO DEATH");
            if (surface_kind == 8)
            {
                vehicle_apply_damage(vehicle, 0, 3, 0, "MELTED TO DEATH");
                break;
            }
        }
    }
    switch (vehicle->vehicle.type)
    {
        case 0:
            vehicle_update_drill(vehicle);
            break;
        case 1:
            vehicle->vehicle.steering_angle = vehicle->vehicle.wheels[0].steering;
            break;
        case 3:
        case 5:
            vehicle->vehicle.steering_angle = vehicle->vehicle.wheels[0].steering * 2;
            break;
        case 6:
        {
            uint32 time = vehicle->vehicle.ram.remaining;
            if ((sint32)time > 0)
            {
                vehicle->vehicle.input.fire_weapon = 0;
                vehicle->vehicle.ram.remaining = time - 1;
            }
            else
            {
                HIT_TARGET *item = vehicle->vehicle.hits;
                while (item)
                {
                    HIT_TARGET *next = item->next;
                    heap_release(item);
                    item = next;
                }
                vehicle->vehicle.hits = NULL;
            }
            break;
        }
        case 8:
        {
            uint32 time = vehicle->vehicle.lights.delay - 1;
            vehicle->vehicle.lights.delay = time;
            if ((sint32)time <= 0)
            {
                uint32 frame = vehicle->vehicle.lights.frame;
                vehicle->vehicle.lights.delay = 3;
                frame += 1;
                vehicle->vehicle.lights.frame = frame;
                if ((sint32)frame >= 2)
                    vehicle->vehicle.lights.frame = 0;
            }
            break;
        }
        case 11:
        {
            uint32 time = vehicle->vehicle.beacon.delay - 1;
            vehicle->vehicle.beacon.angle = vehicle->vehicle.beacon.angle + 17 & 4095;
            vehicle->vehicle.beacon.delay = time;
            if ((sint32)time <= 0)
            {
                uint32 frame = vehicle->vehicle.beacon.frame;
                vehicle->vehicle.beacon.delay = 3;
                frame += 1;
                vehicle->vehicle.beacon.frame = frame;
                if ((sint32)frame >= 2)
                    vehicle->vehicle.beacon.frame = 0;
            }
            break;
        }
        default:
            break;
    }
    if (vehicle->vehicle.input.turbo && (sint32)vehicle->vehicle.turbo_energy > 0)
    {
        uint32 x = vehicle->vehicle.pose.t[0];
        uint32 y = vehicle->vehicle.pose.t[1];
        uint32 z = vehicle->vehicle.pose.t[2];
        SVECTOR position = {x, y, z, 0};

        impact_spawn(&position, 2, 100, 0, 0, -2);
    }
    uint32 firing = vehicle->vehicle.input.fire_guns;
    vehicle->vehicle.gun_position.pad = 0;
    if (!firing)
        vehicle->vehicle.gun_cooldown = 0;
    else
    {
        uint32 cooldown_bits = (uint16)vehicle->vehicle.gun_cooldown;
        if (vehicle->vehicle.gun_cooldown > 0)
            vehicle->vehicle.gun_cooldown = cooldown_bits - 1;
        else
        {
            sint32 side = vehicle->vehicle.gun_side;
            vehicle->vehicle.gun_position.pad = 1;
            uint32 gun;
            if (!side)
            {
                gun = 7;
                vehicle_muzzle_position(vehicle, 0, &vehicle->vehicle.gun_position);
                vehicle->vehicle.gun_side = 1;
            }
            else
            {
                gun = 6;
                vehicle_muzzle_position(vehicle, 1, &vehicle->vehicle.gun_position);
                vehicle->vehicle.gun_side = 0;
            }
            sint16 direction[4] = {0};
            sint16 x = vehicle->vehicle.pose.m[0][2];
            sint16 y = vehicle->vehicle.pose.m[1][2];
            sint16 z = vehicle->vehicle.pose.m[2][2];
            vehicle->vehicle.gun_cooldown = 3;
            direction[0] = x;
            direction[1] = y;
            direction[2] = z;
            uint32 projection = vector_dot_normal(vehicle->vehicle.particles[gun].velocity, (const uint16 *)direction);
            uint32 speed_bits = ((sint32)(projection + 2048) >> 12) + 6144;
            object_create(1, &(const BULLET_SPAWN){vehicle, &vehicle->vehicle.gun_position, direction, speed_bits});
            GAME_OBJECT *sound = sound_find(vehicle, 8);
            if (sound)
                object_request_removal(sound);
            uint32 sound_x = vehicle->vehicle.gun_position.vx;
            uint32 sound_y = vehicle->vehicle.gun_position.vy;
            uint32 sound_z = vehicle->vehicle.gun_position.vz;
            object_create(22,
                          &(const SOUND_SPAWN){
                              .sample = 8, .flags = 15, .owner = vehicle, .position = {sound_x, sound_y, sound_z},
                                         .pitch = 1780, .volume = 132
            });
            if (vehicle->vehicle.role == 1)
                pad_player_feedback(vehicle->vehicle.player, 0);
        }
    }
    if (vehicle->vehicle.weapons[vehicle->vehicle.input.weapon].cooldown > 0 && !vehicle_weapon_is_active(vehicle))
    {
        --vehicle->vehicle.weapons[vehicle->vehicle.input.weapon].cooldown;
    }
    else if (vehicle->vehicle.input.fire_weapon)
    {
        if (vehicle->vehicle.weapons[vehicle->vehicle.input.weapon].fire)
        {
            if (vehicle->vehicle.role == 1 && !vehicle->vehicle.weapons[vehicle->vehicle.input.weapon].ammo)
                hud_message(vehicle->vehicle.player, "EMPTY INVENTORY");
            else
                vehicle_fire_weapon(vehicle, 0);
            vehicle->vehicle.input.fire_weapon = 0;
        }
    }
    command = vehicle->vehicle.input.command;
    if (command != 0xFFFFFFFF)
    {
        if (command == COMMAND_FREEZE)
        {
            weapon_spawn_projectile(vehicle, 3, 0);
            command = vehicle->vehicle.input.command;
        }
        if (command == COMMAND_REAR_ATTACK)
        {
            if (!vehicle->vehicle.weapons[vehicle->vehicle.input.weapon].fire)
                hud_message(vehicle->vehicle.player, "WEAPON DOESN'T FIRE");
            else if (!vehicle->vehicle.weapons[vehicle->vehicle.input.weapon].ammo)
                hud_message(vehicle->vehicle.player, "NONE IN INVENTORY");
            else
                vehicle_fire_weapon(vehicle, 1);
        }
        if (vehicle->vehicle.input.command == COMMAND_INVISIBILITY)
            vehicle->vehicle.invisibility = 180;
        vehicle->vehicle.input.command = 0xFFFFFFFF;
    }
    uint32 recharge = vehicle->vehicle.command_energy;
    sint32 maximum_recharge = vehicle->vehicle.command_capacity;
    recharge += 2;
    vehicle->vehicle.command_energy = recharge;
    if (maximum_recharge < (sint32)recharge)
        vehicle->vehicle.command_energy = maximum_recharge;
    if (vehicle->vehicle.burning)
    {
        uint32 result = vehicle_apply_damage(vehicle, 0, 5, 0, "BURNED TO DEATH");
        if (!result)
            return result;
        GAME_OBJECT *fire = vehicle->vehicle.fire;
        if (fire)
        {
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                fire->position[axis] = (sint16)vehicle->vehicle.body_center[axis];
            }
        }
        vehicle->vehicle.burning = 0;
    }
    else
        vehicle->vehicle.fire = NULL;
    vehicle_recharge_special(vehicle);
    while ((sint32)vehicle->vehicle.skid_count >= 33)
    {
        GAME_OBJECT *item = vehicle->vehicle.skid_head;
        GAME_OBJECT *next = item->skid.next;
        object_request_removal(item);
        --vehicle->vehicle.skid_count;
        vehicle->vehicle.skid_head = next;
    }
    VEHICLE_CONTACT **link = &vehicle->vehicle.contacts;
    while (*link)
    {
        VEHICLE_CONTACT *item = *link;
        if (item->iteration == match_get_iteration())
            link = &item->next;
        else
        {
            *link = item->next;
            heap_release(item);
        }
    }
    vehicle->position[0] = (sint16)vehicle->vehicle.body_center[0];
    vehicle->position[1] = (sint16)vehicle->vehicle.body_center[1];
    vehicle->position[2] = (sint16)vehicle->vehicle.body_center[2];
    sound_set_pitch(vehicle->vehicle.engine_sound, vehicle->vehicle.profile->pitch_base + ((sint32)(vehicle->vehicle.travel * vehicle->vehicle.profile->pitch_gain + 2048) >> 12));
    return sound_set_volume(vehicle->vehicle.engine_sound, vehicle->vehicle.profile->volume_base + ((sint32)(vehicle->vehicle.travel * vehicle->vehicle.profile->volume_gain + 2048) >> 12));
}

uint32 vehicle_extinguish(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80018C38, "SCUS_942.49");
    GAME_OBJECT *fire = vehicle->vehicle.fire;
    if (!fire)
        return 0;
    vehicle->vehicle.burning = 0;
    object_request_removal(fire);
    uint32 x = vehicle->vehicle.pose.t[0];
    uint32 y = vehicle->vehicle.pose.t[1];
    uint32 z = vehicle->vehicle.pose.t[2];
    SVECTOR position = {x, y, z, 0};

    return impact_spawn(&position, 2, 200, 0, 0, -2);
}

void vehicle_release(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80018CAC, "SCUS_942.49");
    vehicle_release_ai(vehicle);
    vehicle_release_noop();
    if (vehicle->vehicle.type == 6)
    {
        HIT_TARGET *item = vehicle->vehicle.hits;
        while (item)
        {
            HIT_TARGET *next = item->next;
            heap_release(item);
            item = next;
        }
    }
    VEHICLE_CONTACT *item = vehicle->vehicle.contacts;
    while (item)
    {
        VEHICLE_CONTACT *next = item->next;
        heap_release(item);
        item = next;
    }
    if (vehicle->vehicle.fire)
        object_request_removal(vehicle->vehicle.fire);
    vehicle_unregister(vehicle);
}

GAME_OBJECT *vehicle_read_controls(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80018D60, "SCUS_942.49");
    uint32 player = vehicle->vehicle.player;
    XASSERT(player < 8);
    const PAD_INPUT *input = &pad_inputs[player];
    uint32 profile = input->profile;
    XASSERT(profile < 3);
    const CONTROL_PROFILE *settings = &match_settings.players[player].controls.profiles[profile];
    uint32 kind = input->type;
    VEHICLE_INPUT *control = &vehicle->vehicle.input;
    if (kind == 35)
    {
        sint32 offset = input->axes[0] - settings->axes[0].center;
        offset = (offset < 0 ? -offset : offset) <= settings->axes[0].deadzone ? 0 : offset - (offset > 0 ? (sint32)settings->axes[0].deadzone : -settings->axes[0].deadzone);
        sint32 steering = (offset * control->twist_steering + 2048) >> 12;
        control->steering = steering;
        steering = steering < -16 ? -16 : steering > 16 ? 16 : steering;
        control->steering = steering;
        sint32 throttle_axis;
        sint32 brake_axis;
        if (settings->swap_pedals == 1)
        {
            throttle_axis = input->axes[2];
            brake_axis = input->axes[1];
        }
        else
        {
            throttle_axis = input->axes[1];
            brake_axis = input->axes[2];
        }
        if (!(control->axis_flags & 4))
        {
            sint32 throttle = (throttle_axis * control->twist_throttle + 2048) >> 12;
            control->throttle = throttle;
            if (throttle >= 16)
                control->throttle = 15;
            uint32 flags = control->axis_flags & 243;
            uint32 value = control->throttle;
            control->axis_flags = (uint8)flags;
            if (value)
                control->axis_flags = (uint8)(flags | 8);
        }
        sint32 brake = (brake_axis * control->twist_brake + 2048) >> 12;
        control->brake = brake;
        if (brake >= 16)
            control->brake = 15;
    }
    else if (kind == 115)
    {
        if (!(control->axis_flags & 1))
        {
            sint32 offset = input->axes[2] - settings->axes[2].center;
            offset = (offset < 0 ? -offset : offset) <= settings->axes[2].deadzone ? 0 : offset - (offset > 0 ? (sint32)settings->axes[2].deadzone : -settings->axes[2].deadzone);
            sint32 steering = (offset * control->stick_steering + 2048) >> 12;
            control->steering = steering;
            steering = steering < -16 ? -16 : steering > 16 ? 16 : steering;
            uint32 flags = control->axis_flags;
            control->steering = steering;
            flags &= 252;
            control->axis_flags = (uint8)flags;
            if (steering)
                control->axis_flags = (uint8)(flags | 2);
        }
        if (!(control->axis_flags & 4))
        {
            sint32 x = settings->axes[0].center - input->axes[0] - settings->axes[0].deadzone;
            sint32 y = settings->axes[1].center - input->axes[1] - settings->axes[1].deadzone;
            sint32 coefficient;
            sint32 value;
            if (x < y)
            {
                coefficient = control->stick_throttle_y;
                value = y;
            }
            else
            {
                coefficient = control->stick_throttle_x;
                value = x;
            }
            control->throttle = (value * coefficient + 2048) >> 12;
            sint32 throttle = control->throttle;
            throttle = throttle < 0 ? 0 : throttle >= 16 ? 15 : throttle;
            uint32 flags = control->axis_flags;
            control->throttle = throttle;
            flags &= 243;
            control->axis_flags = (uint8)flags;
            if (throttle)
                control->axis_flags = (uint8)(flags | 8);
        }
        if (!(control->axis_flags & 16))
        {
            sint32 x = input->axes[0] - settings->axes[0].center - settings->axes[0].deadzone;
            sint32 y = input->axes[1] - settings->axes[1].center - settings->axes[1].deadzone;
            sint32 coefficient;
            sint32 value;
            if (x < y)
            {
                coefficient = control->stick_brake_y;
                value = y;
            }
            else
            {
                coefficient = control->stick_brake_x;
                value = x;
            }
            control->brake = (value * coefficient + 2048) >> 12;
            sint32 brake = control->brake;
            brake = brake < 0 ? 0 : brake >= 16 ? 15 : brake;
            uint32 flags = control->axis_flags;
            control->brake = brake;
            flags &= 207;
            control->axis_flags = (uint8)flags;
            if (brake)
                control->axis_flags = (uint8)(flags | 32);
        }
    }
    profile = input->profile;
    settings = &match_settings.players[player].controls.profiles[profile];
    uint32 held;
    uint32 mask;
    uint32 reverse = (input->buttons & (uint32)settings->buttons[5]) != 0;
    control->reverse = reverse;
    kind = input->type;
    if (kind == 35)
    {
        if (!(control->axis_flags & 8))
        {
            control->throttle = reverse ? 15 : 0;
            uint32 flags = control->axis_flags & 243;
            uint32 value = control->throttle;
            control->axis_flags = (uint8)flags;
            if (value)
                control->axis_flags = (uint8)(flags | 4);
        }
    }
    else
    {
        if (kind == 65 || kind == 115 && !(control->axis_flags & 2))
        {
            uint32 steering;
            uint32 difference;
            uint32 rate;
            uint32 direction;
            held = input->buttons;
            mask = settings->buttons[0];
            if (held & mask && (sint32)(steering = control->steering) <= 0)
            {
                difference = 0xFFFFFFF0 - steering;
                if ((sint32)steering > -16)
                {
                    rate = 1;
                    direction = -1;
                }
                else
                {
                    rate = 2;
                    direction = 1;
                }
            }
            else
            {
                held = input->buttons;
                mask = settings->buttons[1];
                if (held & mask && (sint32)(steering = control->steering) >= 0)
                {
                    difference = 16 - steering;
                    if ((sint32)steering < 16)
                    {
                        rate = 1;
                        direction = 1;
                    }
                    else
                    {
                        rate = 2;
                        direction = -1;
                    }
                }
                else
                {
                    steering = control->steering;
                    difference = 0 - steering;
                    direction = ((sint32)difference > 0) - ((sint32)difference < 0);
                    rate = 2;
                }
            }
            /* Preserve the original word masks even at INT_MIN */
            uint32 sign_mask = (sint32)difference >> 31;
            uint32 magnitude = (difference ^ sign_mask) - sign_mask;
            uint32 gap = rate - magnitude;
            control->steering = steering + direction * ((gap & (sint32)gap >> 31) + magnitude);
            uint32 flags = control->axis_flags & 252;
            uint32 value = control->steering;
            control->axis_flags = (uint8)flags;
            if (value)
                control->axis_flags = (uint8)(flags | 1);
            kind = input->type;
        }
        if (kind == 65 || kind == 115 && !(control->axis_flags & 8))
        {
            uint32 throttle = 15;
            if (!(input->buttons & settings->buttons[4]) && !control->reverse)
                throttle = 0;
            control->throttle = throttle;
            uint32 flags = control->axis_flags & 243;
            uint32 value = control->throttle;
            control->axis_flags = (uint8)flags;
            if (value)
                control->axis_flags = (uint8)(flags | 4);
        }
        if ((uint32)input->type == 65 || (uint32)input->type == 115 && !(control->axis_flags & 32))
        {
            if (input->buttons & settings->buttons[2])
            {
                uint32 brake = control->brake + 1;
                control->brake = brake;
                if ((sint32)brake >= 16)
                    control->brake = 15;
            }
            else
                control->brake = 0;
            uint32 flags = control->axis_flags & 207;
            uint32 value = control->brake;
            control->axis_flags = (uint8)flags;
            if (value)
                control->axis_flags = (uint8)(flags | 16);
        }
    }
    if (input->pressed & settings->buttons[5])
        control->gear = 0;
    if (control->reverse)
        control->gear = 0;
    else if (!control->gear)
        control->gear = 2;
    control->fire_guns = (input->buttons & (uint32)settings->buttons[8]) != 0;
    control->fire_weapon = (input->pressed & (uint32)settings->buttons[9]) != 0;
    held = input->buttons;
    mask = settings->buttons[10];
    if (held & mask && (sint32)vehicle->vehicle.turbo_energy > 0)
        control->turbo = 1;
    else
    {
        if (held & mask)
        {
            if (input->pressed & mask)
                hud_message(vehicle->vehicle.player, "NO TURBO ENERGY LEFT");
        }
        control->turbo = 0;
    }
    control->handbrake = (input->buttons & (uint32)settings->buttons[3]) != 0;
    if (input->pressed & settings->buttons[6])
        vehicle_cycle_weapon(vehicle, 1);
    if (input->pressed & settings->buttons[7])
        vehicle_cycle_weapon(vehicle, -1);
    control->command = 0xFFFFFFFF;
    if (input->pressed && !vehicle->vehicle.freeze_timer)
    {
        for (uint32 i = 0; i < 4; ++i)
        {
            control->history[i] = control->history[i + 1];
        }
        control->history[4].buttons = input->pressed;
        control->history[4].tick = match_get_iteration();
        for (uint32 pattern = 0; pattern < COMMAND_COUNT; ++pattern)
        {
            const VEHICLE_COMMAND *command = &vehicle_commands[pattern];
            for (uint32 first = 0; first + command->length <= 5; ++first)
            {
                uint32 matched = 0;
                while (matched < command->length && control->history[first + matched].buttons == command->buttons[matched])
                {
                    ++matched;
                }
                if (matched != command->length)
                    continue;
                if (control->history[first + matched - 1].tick - control->history[first].tick <= command->window)
                {
                    control->command = pattern;
                    break;
                }
            }
            if (control->command != 0xFFFFFFFF)
                break;
        }
        if (control->command != 0xFFFFFFFF)
        {
            for (sint32 i = 4; i >= 0; --i)
            {
                control->history[i].buttons = 0;
            }
            const VEHICLE_COMMAND *command = &vehicle_commands[control->command];
            if ((sint32)vehicle->vehicle.command_energy < command->cost)
            {
                control->command = 0xFFFFFFFF;
                hud_message(player, "NOT ENOUGH ENERGY FOR %s", command->name);
            }
            else
                vehicle->vehicle.command_energy -= command->cost;
        }
    }
    GAME_OBJECT *result = vehicle_choose_target(vehicle, &vehicle->vehicle.pose);
    vehicle->vehicle.target = result;
    return result;
}

uint32 vehicle_apply_force_and_feedback(GAME_OBJECT *vehicle, uint32 *force)
{
    FUNCTION_MARKER(0x80033D4C, "SCUS_942.49");
    if (cheat_enabled(15))
    {
        uint32 z = force[2];
        force[0] <<= 1;
        uint32 y = force[1];
        force[2] = z << 1;
        force[1] = y << 1;
    }
    for (uint32 index = 0; index < 8; ++index)
    {
        VEHICLE_PARTICLE *node = &vehicle->vehicle.particles[index];
        uint32 force_z = force[2];
        uint32 force_y = force[1];
        node->external_force[0] += force[0];
        node->external_force[2] += force_z;
        node->external_force[1] += force_y;
    }
    sint32 rounded_force[3];
    rounded_force[0] = (sint32)(force[0] + 2048) >> 12;
    rounded_force[1] = (sint32)(force[1] + 2048) >> 12;
    rounded_force[2] = (sint32)(force[2] + 2048) >> 12;
    sint32 magnitude = gte_vector_length((const uint32 *)rounded_force);
    uint32 feedback = 1;
    for (uint32 index = 0; index < 6; ++index)
    {
        if (magnitude < (sint32)impact_thresholds[index])
        {
            feedback += index;
            break;
        }
    }
    if (vehicle->vehicle.role == 1)
        return pad_player_feedback(vehicle->vehicle.player, feedback);
    return 1;
}
