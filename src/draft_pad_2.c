#include "game_draft_support.h"
#include "game_draft_signatures.h"

/* Original SCUS_942.49 0x8001CA04, complete MIPS and pseudocode reviewed */
AI_STATE vehicle_follow_route(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x8001CA04, "SCUS_942.49");
    AI_STATE transition = vehicle_check_stalled(vehicle);
    if (transition)
        return transition;
    transition = vehicle_check_route_loss(vehicle);
    if (transition)
        return transition;
    transition = vehicle_check_health_route(vehicle);
    if (transition)
        return transition;
    sint32 state = vehicle->vehicle.objective;
    if (state == 1 || state == 3)
    {
        GAME_OBJECT *target = vehicle->vehicle.target;
        if (!target)
            return vehicle_choose_route(vehicle) ? AI_FOLLOW_ROUTE : AI_STAY;
        if (vehicle->vehicle.selected)
            return AI_PURSUE;
        if (state == 3)
            vehicle_refresh_target_route(vehicle);
    }
    else if (state == 4)
    {
        TARGET_RECORD *record = vehicle->vehicle.nearest;
        while (record)
        {
            sint32 distance = record->distance;
            sint32 threshold = vehicle->vehicle.profile->pursuit_range;
            if (threshold < distance)
            {
                GAME_OBJECT *target = record->vehicle;
                sint32 kind = target->vehicle.role;
                if (kind == 0 || kind == 1)
                {
                    if (vehicle->vehicle.role == 2)
                    {
                        uint32 users = target->vehicle.attackers;
                        uint32 available;
                        if (kind == 1)
                            available = users < target->vehicle.attacker_limit;
                        else
                            available = !users;
                        if (available)
                        {
                            vehicle_set_target(vehicle, target, record);
                            vehicle->vehicle.objective = 3;
                            return AI_PURSUE;
                        }
                    }
                }
                else if (kind == 2)
                {
                    sint32 own_kind = vehicle->vehicle.role;
                    if (!target->vehicle.attackers)
                    {
                        if (own_kind != 2)
                        {
                            TARGET_RECORD *head = vehicle->vehicle.nearest;
                            GAME_OBJECT *first_target = head->vehicle;
                            vehicle_set_target(vehicle, first_target, head);
                            target = record->vehicle;
                        }
                        vehicle_set_target(vehicle, target, record);
                        vehicle->vehicle.objective = 1;
                        return AI_PURSUE;
                    }
                }
            }
            record = record->next;
        }
    }
    const NAV_POINT *nodes = terrain.navigation.points;
    const NAV_POINT *target_node = &nodes[vehicle->vehicle.next_point];
    uint32 node_x = (uint16)target_node->x;
    uint32 own_x = (uint16)vehicle->vehicle.location[0];
    vehicle->vehicle.route_probe[0] = (sint16)(node_x - own_x);
    sint32 dx = vehicle->vehicle.route_probe[0];
    uint32 squared_x = dx * dx;
    uint32 node_z = (uint16)target_node->z;
    uint32 own_z = (uint16)vehicle->vehicle.location[1];
    uint32 delta_z = node_z - own_z;
    sint32 dz = (sint16)delta_z;
    uint32 squared_z = dz * dz;
    vehicle->vehicle.route_probe[1] = (sint16)(delta_z);
    sint32 length = sub_8005B124(squared_x + squared_z);
    sint16 direction_x;
    sint16 direction_z;
    if (length)
    {
        dx = vehicle->vehicle.route_probe[0];
        direction_x = dx * 4096 / length;
        dz = vehicle->vehicle.route_probe[1];
        direction_z = dz * 4096 / length;
    }
    else
    {
        direction_x = 0;
        direction_z = 0;
    }
    sint32 capped_distance = length;
    if (length >= 8193)
    {
        vehicle->vehicle.route_probe[0] = (sint16)(direction_x * 2);
        vehicle->vehicle.route_probe[1] = (sint16)(direction_z * 2);
        capped_distance = 8192;
    }
    const NAV_LAYER *model = vehicle->vehicle.layer;
    const NAV_REGION *node = vehicle->vehicle.region;
    if (world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.route_probe, NULL))
    {
        /* empty routes read the preceding braking flag at 0x8001cd68 */
        uint32 count = vehicle->vehicle.route_count;
        sint32 last_node = count ? vehicle->vehicle.route[count - 1] : vehicle->vehicle.braking_started;
        return vehicle_route_to_point(vehicle, last_node) ? AI_FOLLOW_ROUTE : AI_STAY;
    }
    sint32 node_radius = target_node->threshold;
    if (node_radius >= capped_distance)
    {
        uint32 selected = vehicle->vehicle.route_index;
        uint32 count = vehicle->vehicle.route_count;
        uint32 next = selected + 1;
        if (next >= count)
        {
            vehicle_choose_route(vehicle);
            return AI_STAY;
        }
        uint32 kind = target_node->kind;
        uint32 advance = 1;
        if (kind == 1)
        {
            uint32 next_node = vehicle->vehicle.route[next];
            advance = nodes[next_node].kind != 1;
        }
        if (advance)
        {
            vehicle->vehicle.route_index = (uint8)(next);
            uint32 next_node = vehicle->vehicle.route[next];
            vehicle->vehicle.next_point = (sint16)(next_node);
            vehicle_plan_route_speed(vehicle);
            return AI_STAY;
        }
    }
    sint32 forward_x = r_s16(vehicle + 1540);
    sint32 forward_z = r_s16(vehicle + 1552);
    uint32 cross_x = direction_x * forward_z;
    uint32 cross_z = direction_z * forward_x;
    sint32 cross = (sint32)(cross_x - cross_z) / 4096;
    if (cross < -4096)
        cross = -4096;
    else if (cross > 4096)
        cross = 4096;
    sint32 steering;
    if (cross < 0)
        steering = -navigation_angles[-cross];
    else
        steering = navigation_angles[cross];
    if (vehicle->vehicle.input.gear)
    {
        sint32 speed = vehicle->vehicle.predicted_speed;
        sint32 axis_x = r_s16(vehicle + 1540);
        sint32 velocity_x = speed * axis_x / 4096;
        sint32 axis_z = r_s16(vehicle + 1552);
        sint32 velocity_z = speed * axis_z / 4096;
        vehicle->vehicle.forward_probe[0] = (sint16)(velocity_x);
        vehicle->vehicle.forward_probe[1] = (sint16)(velocity_z);
        axis_x = r_s16(vehicle + 1540);
        axis_z = r_s16(vehicle + 1552);
        sint32 radius = vehicle->vehicle.profile->avoidance_radius;
        uint32 probe = (uint32)radius * (axis_x - axis_z);
        vehicle->vehicle.left_probe[0] = (sint16)((sint32)probe / 4096);
        axis_z = r_s16(vehicle + 1552);
        axis_x = r_s16(vehicle + 1540);
        radius = vehicle->vehicle.profile->avoidance_radius;
        probe = (uint32)radius * (axis_z + axis_x);
        vehicle->vehicle.left_probe[1] = (sint16)((sint32)probe / 4096);
        axis_x = r_s16(vehicle + 1540);
        axis_z = r_s16(vehicle + 1552);
        radius = vehicle->vehicle.profile->avoidance_radius;
        probe = (uint32)radius * (axis_x + axis_z);
        vehicle->vehicle.right_probe[0] = (sint16)((sint32)probe / 4096);
        axis_z = r_s16(vehicle + 1552);
        axis_x = r_s16(vehicle + 1540);
        radius = vehicle->vehicle.profile->avoidance_radius;
        probe = (uint32)radius * (axis_z - axis_x);
        vehicle->vehicle.right_probe[1] = (sint16)((sint32)probe / 4096);
        model = vehicle->vehicle.layer;
        node = vehicle->vehicle.region;
        const NAV_BARRIER *main_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.forward_probe, vehicle->vehicle.barrier_hit);
        model = vehicle->vehicle.layer;
        node = vehicle->vehicle.region;
        const NAV_BARRIER *left_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.left_probe, NULL);
        model = vehicle->vehicle.layer;
        node = vehicle->vehicle.region;
        const NAV_BARRIER *right_blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.right_probe, NULL);
        uint32 obstructed = left_blocked && right_blocked;
        if (!obstructed && main_blocked)
        {
            speed = vehicle->vehicle.predicted_speed;
            radius = vehicle->vehicle.profile->avoidance_radius;
            obstructed = speed < radius;
        }
        if (obstructed)
        {
            if (vehicle->vehicle.predicted_speed < 201)
            {
                uint32 acceleration = vehicle->vehicle.profile->braking;
                vehicle->vehicle.desired_brake = 0;
                vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
                vehicle->vehicle.desired_steering = (sint8)(steering < 0 ? 16 : -16);
                vehicle_select_reverse(vehicle);
                return AI_STAY;
            }
        }
        else
        {
            uint32 dot_x = direction_x * forward_x;
            uint32 dot_z = direction_z * forward_z;
            sint32 dot = (sint32)(dot_x + dot_z) / 4096;
            if (dot < -4096)
                dot = -4096;
            else if (dot > 4096)
                dot = 4096;
            if (dot > 0)
            {
        vehicle->vehicle.desired_steering = (sint8)(steering / 128);
        uint32 radius_bits = target_node->threshold;
                uint32 remaining = (uint32)capped_distance - radius_bits;
                vehicle_adjust_route_speed(vehicle, (sint16)remaining);
                return AI_STAY;
            }
            if ((uint32)(steering + 682) >= 1365)
            {
                vehicle->vehicle.desired_steering = (sint8)(steering < 0 ? -16 : 16);
                uint32 acceleration = vehicle->vehicle.profile->acceleration;
                vehicle->vehicle.desired_brake = 0;
                vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
                return AI_STAY;
            }
            if (vehicle->vehicle.predicted_speed < 201)
            {
                uint32 acceleration = vehicle->vehicle.profile->braking;
                vehicle->vehicle.desired_brake = 0;
                vehicle->vehicle.desired_acceleration = (sint8)(acceleration);
                vehicle->vehicle.desired_steering = (sint8)(steering < 0 ? -16 : 16);
                vehicle_select_reverse(vehicle);
                return AI_STAY;
            }
        }
        vehicle->vehicle.desired_acceleration = 0;
        vehicle->vehicle.desired_brake = 15;
        vehicle->vehicle.desired_steering = 0;
        return AI_STAY;
    }
    sint32 speed = vehicle->vehicle.predicted_speed;
    sint32 axis_x = r_s16(vehicle + 1540);
    sint32 velocity_x = speed * axis_x;
    uint32 timer = (uint16)vehicle->vehicle.reverse_timer + 1;
    vehicle->vehicle.reverse_timer = (sint16)(timer);
    sint32 reverse_x = (velocity_x / 4096) * -2048 / 4096;
    speed = vehicle->vehicle.predicted_speed;
    sint32 axis_z = r_s16(vehicle + 1552);
    sint32 velocity_z = speed * axis_z;
    vehicle->vehicle.forward_probe[0] = (sint16)(reverse_x);
    sint32 reverse_z = (velocity_z / 4096) * -2048 / 4096;
    vehicle->vehicle.forward_probe[1] = (sint16)(reverse_z);
    vehicle->vehicle.left_probe[0] = (sint16)(0);
    vehicle->vehicle.left_probe[1] = (sint16)(0);
    vehicle->vehicle.right_probe[0] = (sint16)(0);
    vehicle->vehicle.right_probe[1] = (sint16)(0);
    model = vehicle->vehicle.layer;
    node = vehicle->vehicle.region;
    const NAV_BARRIER *blocked = world_trace_barriers(model, node, vehicle->vehicle.location, vehicle->vehicle.forward_probe, vehicle->vehicle.barrier_hit);
    uint32 dot_x = direction_x * forward_x;
    uint32 dot_z = direction_z * forward_z;
    sint32 dot = (sint32)(dot_x + dot_z) / 4096;
    if (dot < -4096)
        dot = -4096;
    else if (dot > 4096)
        dot = 4096;
    if (vehicle->vehicle.reverse_timer >= 41 || blocked || (dot > 0 && steering >= -682 && steering < 683))
        vehicle_select_forward(vehicle);
    return AI_STAY;
}


/* Original SCUS_942.49 0x8002D624, complete MIPS and pseudocode reviewed */
uint32 sub_8002D624(GAME_OBJECT *object, const uint32 *parameters)
{
    FUNCTION_MARKER(0x8002D624, "SCUS_942.49");
    uint32 category = parameters[0];
    uint32 kind = parameters[1];
    uint32 owner = parameters[2];
    uint32 context = parameters[3];
    uint32 position_address = parameters[4];
    const SVECTOR *position = (const SVECTOR *)psx_addr(position_address, sizeof(SVECTOR));
    MATRIX *matrix = (MATRIX *)psx_addr(parameters[5], sizeof(MATRIX));
    uint32 suppress_recoil = parameters[6];
    w_u32(object + 164, context);
    w_u8(object + 327, category);
    w_u32(object + 160, owner);
    w_u8(object + 326, kind);
    w_u32(object + 156, 0x8007E270 + kind * 28);
    SVECTOR direction = {0};
    direction.vx = matrix->m[0][2];
    direction.vy = matrix->m[1][2];
    direction.vz = matrix->m[2][2];
    SVECTOR offset = {0};
    offset.vx = r_s16(0x8008AAD8 + kind * 2);
    offset.vy = r_s16(0x8008AB08 + kind * 2);
    offset.vz = r_s16(0x8008AB38 + kind * 2);
    SVECTOR rotated;
    ApplyMatrixSV(matrix, &offset, &rotated);
    sint32 sum[3];
    sum[0] = direction.vx + rotated.vx;
    sum[1] = direction.vy + rotated.vy;
    sum[2] = direction.vz + rotated.vz;
    uint32 direction_address = draft_local_address(&direction, sizeof(direction));
    VectorNormalS((VECTOR *)sum, &direction);
    w_u16(object + 120, direction.vx);
    w_u16(object + 126, direction.vy);
    w_u16(object + 132, direction.vz);
    if (direction.vx && direction.vz)
    {
        w_u16(object + 116, direction.vz);
        w_u16(object + 122, 0);
        w_u16(object + 128, -direction.vx);
    }
    sub_800150FC((MATRIX *)psx_addr(object + 116, 18), 2, 0);
    w_u32(object + 148, 0);
    w_u16(object + 104, r_u16(0x8008A980 + kind * 2));
    w_u16(object + 108, r_u16(0x8008A9B0 + kind * 2));
    uint32 lifetime = r_u32(0x8008ABF0 + kind * 4);
    w_u8(object + 328, 0);
    w_u32(object + 152, (lifetime * 30 + 2048) >> 12);
    uint32 speed;
    if (cheat_enabled(10))
        speed = r_u32(0x8008AC50 + kind * 4) << 1;
    else
        speed = r_u16(0x8008AC50 + kind * 4);
    w_u16(object + 112, speed);
    uint32 force;
    if (cheat_enabled(15))
        force = r_u32(0x8008A6A8 + kind * 4) << 1;
    else
        force = r_u16(0x8008A6A8 + kind * 4);
    w_u16(object + 114, force);
    w_u8(object + 334, r_u8(0x8008AA68 + kind * 2));
    w_u16(object + 322, r_u16(0x8008AB80 + kind * 2));
    if (!suppress_recoil)
    {
        SVECTOR opposite = {0};
        opposite.vx = -direction.vx;
        opposite.vz = -direction.vz;
        opposite.vy = -direction.vy;
        uint32 recoil[3];
        sub_80013F78(recoil, r_u32(0x8008A920 + kind * 4), &opposite.vx);
        sub_80033D4C(owner, recoil);
    }
    SVECTOR axis = direction;
    sint32 velocity[3];
    for (uint32 i = 0; i < 3; ++i)
    {
        uint32 total = r_u32(owner + 2408 + i * 4);
        total += r_u32(owner + 2296 + i * 4);
        velocity[i] = (sint32)(total + (total >> 31)) >> 1;
    }
    uint32 projection = sub_80013A90((const uint32 *)velocity, (const uint16 *)&axis.vx);
    uint32 added_speed = (sint32)(projection + 2048) >> 12;
    uint16 launch_speed = r_u16(object + 112) + added_speed;
    w_u16(object + 112, launch_speed);
    sub_80013FB4((uint32 *)velocity, launch_speed, &axis.vx);
    w_u16(object + 16, velocity[0]);
    w_u16(object + 18, velocity[1]);
    w_u16(object + 20, velocity[2]);
    uint32 length = r_u16(object + 112);
    uint32 current_owner = r_u32(object + 160);
    sub_80026F64(object, current_owner, position_address, direction_address, length);
    uint32 damage;
    if (cheat_enabled(14))
        damage = (uint32)r_s16(0x8008A760 + kind * 2) << 1;
    else
        damage = r_u16(0x8008A760 + kind * 2);
    w_u16(object + 106, damage);
    uint32 current_damage = r_u16(object + 106);
    sint32 x = r_s16(object + 8);
    sint32 y = r_s16(object + 10);
    uint32 ordinary_category = r_u8(object + 327) < 15;
    sint32 z = r_s16(object + 12);
    w_u32(object - 24, current_damage);
    w_u32(object + 136, x);
    w_u32(object + 140, y);
    w_u32(object + 144, z);
    object->weapon_name = ordinary_category ? weapon_descriptions[r_u8(object + 327)] : "SPECIAL";
    uint32 trail = r_u8(0x8008A748 + kind);
    w_u8(object + 321, trail);
    if (trail == 1)
    {
        if (r_u16(0x8008A8F0 + kind * 2) && (r_u8(0x8008AB68 + kind) || r_u8(0x8008A7C0 + kind) || r_u8(0x8008ACB0 + kind)))
        {
            w_u8(object + 316, r_u8(0x8008A8F0 + kind * 2));
            w_u8(object + 317, r_u8(0x8008A790 + kind * 2));
            w_u16(object + 266, r_u16(0x8008A820 + kind * 2));
            uint32 red = r_u8(0x8008AB68 + kind);
            uint32 divisor = r_u8(object + 316);
            red = divisor ? red / divisor : 0xFFFFFFFF;
            uint32 green = r_u8(0x8008A7C0 + kind);
            divisor = r_u8(object + 316);
            green = divisor ? green / divisor : 0xFFFFFFFF;
            uint32 blue = r_u8(0x8008ACB0 + kind);
            divisor = r_u8(object + 316);
            blue = divisor ? blue / divisor : 0xFFFFFFFF;
            uint32 count = r_u8(object + 316);
            w_u8(object + 318, red);
            w_u8(object + 319, green);
            w_u8(object + 320, blue);
            if (count)
            {
                uint32 entry = object;
                uint32 i = 0;
                do
                {
                    w_u16(entry + 168, (uint16)position->vx);
                    w_u16(entry + 170, (uint16)position->vy);
                    w_u16(entry + 172, (uint16)position->vz);
                    w_u16(entry + 218, (uint16)position->vx);
                    w_u16(entry + 220, (uint16)position->vy);
                    w_u16(entry + 222, (uint16)position->vz);
                    w_u16(entry + 268, (uint16)position->vx);
                    w_u16(entry + 270, (uint16)position->vy);
                    w_u16(entry + 272, (uint16)position->vz);
                    ++i;
                    count = r_u8(object + 316);
                    entry += 6;
                } while (i < count);
            }
            w_u16(object + 216, r_u8(object + 316) - 1);
        }
        else
            w_u8(object + 321, 0);
    }
    else
    {
        w_u8(object + 316, r_u8(0x8008A8F0 + kind * 2));
        w_u8(object + 317, r_u8(0x8008A790 + kind * 2));
        w_u16(object + 266, r_u16(0x8008A820 + kind * 2));
    }
    x = position->vx;
    y = position->vy;
    z = position->vz;
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    uint32 sound = r_u16(r_u32(object + 156));
    w_u16(object + 330, sound);
    if (!(sound & 0x8000))
    {
        uint32 descriptor = r_u32(object + 156);
        sint32 sound_id = r_s16(object + 330);
        uint32 sound_parameter = r_u16(descriptor + 2);
        w_u16(object + 332, sound_parameter);
        descriptor = r_u32(object + 156);
        sint32 sound_length = r_s16(descriptor + 4);
        object_create(22, &(const SOUND_SPAWN){.sample = (uint32)sound_id, .flags = 13, .owner = object, .pitch = (uint32)(sint16)sound_parameter, .volume = (uint32)sound_length});
    }
    uint32 sound_count_address = 0x8008A760 + kind * 2;
    w_u8(object + 336, r_u8(sound_count_address));
    w_u8(object + 337, r_u8(sound_count_address));
    w_u16(object + 110, 0);
    w_u8(object + 329, 0);
    uint32 active_effect = r_u8(0x8008A808 + kind) && r_u8(0x8008A9E0 + kind) && r_u16(0x8008A9F8 + kind * 2);
    w_u8(object + 335, active_effect);
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80024648(uint32 groups, uint32 *ordering, uint32 **cursor, uint32 *limit, uint32 model, uint32 level)
{
    uint32 model_slot = model + (level << 2);
    uint32 geometry = r_u32(model_slot);
    uint32 face_capacity = r_u32(geometry + 4);
    uint32 *packet = *cursor;
    uint32 records, primitives, vertices, color, triangle_color, semitransparent, variant;
    uint32 remaining_groups, last_matrix = 0, result;
    FUNCTION_MARKER(0x80024648, "SCUS_942.49");
    if ((uint32)(limit - packet) <= face_capacity * 19 + 2)
        return 0;
    result = r_u32(model + 56);
    records = geometry + 36;
    color = (result << 16) | (result << 8) | result;
    uint32 brightness_delta = result - 127;
    uint32 negative_mask = (sint32)brightness_delta >> 31;
    uint32 glow = ((brightness_delta & negative_mask) + 127) << 1;
    primitives = r_u32(model_slot + 12);
    vertices = r_u32(model_slot + 24);
    semitransparent = r_u32(model + 64);
    if (semitransparent)
        color |= 0x02000000;
    remaining_groups = r_u8(groups);
    variant = r_u32(model + 52);
    triangle_color = color | 0x24000000;
    ++groups;
    while (remaining_groups != 0)
    {
        uint32 record = records + 24 * r_u8(groups);
        sint32 kind = r_s8(record + 23);
        uint32 descriptor = record + (variant << 3);
        uint32 matrix = 0x1F800080;
        if (kind >= 0 && kind < 4)
        {
            uint32 part, destination;
            sint32 x, y, z, y_offset, angle, other_angle;
            if (kind == 0)
            {
                part = model + 68;
                destination = 0x1F800040;
            }
            else if (kind == 1)
            {
                part = model + 148;
                destination = 0x1F800000;
            }
            else if (kind == 2)
            {
                part = model + 308;
                destination = 0x1F800060;
            }
            else
            {
                part = model + 228;
                destination = 0x1F800020;
            }
            x = r_s16(record + 16);
            y = r_s16(record + 18);
            y_offset = r_s8(part + 19);
            z = r_s16(record + 20);
            w_u32(destination + 20, x);
            w_u32(destination + 24, y + y_offset);
            w_u32(destination + 28, z);
            angle = r_s16(part + 44);
            if (kind == 2)
                sub_800142E4(angle, destination);
            else
            {
                if (kind == 0 || kind == 1)
                {
                    other_angle = r_s16(part + 46);
                    if (kind == 1)
                    {
                        angle = -angle;
                        other_angle += 2048;
                    }
                }
                else
                {
                    angle = -angle;
                    other_angle = 2048;
                }
                sub_8001441C(angle, other_angle, destination);
            }
            sub_8005B614(0x1F800080, destination, destination);
            matrix = destination;
        }
        else if (kind >= 4)
        {
            uint32 callback = r_u32(model + 48);
            if (callback)
            {
                matrix = draft_indirect(callback, 3, model, (uint32)kind, record);
                if (!matrix)
                    goto next_group;
            }
        }
        if (matrix != last_matrix)
        {
            uint32 words[4];
            for (uint32 block = 0; block < 2; ++block)
            {
                for (uint32 i = 0; i < 4; ++i)
                {
                    words[i] = r_u32(matrix + block * 16 + i * 4);
                }
                for (uint32 i = 0; i < 4; ++i)
                {
                    xport_gte_write_control(block * 4 + i, words[i]);
                }
            }
            last_matrix = matrix;
        }
        sint32 first_vertex = r_s16(descriptor + 4);
        sint32 remaining_vertices = r_s16(descriptor + 6);
        uint32 vertex = vertices + (uint32)first_vertex * 8;
        uint32 projected = 0x1F8000E0;
        while (remaining_vertices > 0)
        {
            for (uint32 i = 0; i < 6; ++i)
            {
                xport_gte_write_data(i, r_u32(vertex + i * 4));
            }
            xport_gte_execute(0x4A280030);
            for (uint32 i = 0; i < 3; ++i)
            {
                w_u32(projected + i * 4, xport_gte_read_data(12 + i));
            }
            remaining_vertices -= 3;
            vertex += 24;
            projected += 12;
        }
        sint32 first_face = r_s16(descriptor);
        sint32 remaining_faces = r_s16(descriptor + 2);
        uint32 face = primitives + (uint32)first_face * 20;
        while (remaining_faces > 0)
        {
            uint32 code = r_u8(face + 3);
            uint32 command = code & 0x7F;
            if (command == 0x24 || command == 0x2C)
            {
                if (!(code & 0x80))
                {
                    uint32 indices[3];
                    for (uint32 i = 0; i < 3; ++i)
                    {
                        indices[i] = r_u8(face + 16 + i);
                    }
                    for (uint32 i = 0; i < 3; ++i)
                    {
                        xport_gte_write_data(12 + i, r_u32(0x1F8000E0 + 4 * indices[i]));
                    }
                    xport_gte_execute(0x4B400006);
                    sint32 area = xport_gte_read_data(24);
                    if (area <= 0)
                    {
                        if (command == 0x24)
                            goto next_face;
                        uint32 fourth = r_u8(face + 19);
                        xport_gte_write_data(12, r_u32(0x1F8000E0 + 4 * fourth));
                        xport_gte_execute(0x4B400006);
                        area = xport_gte_read_data(24);
                        if (area > 0)
                            goto next_face;
                    }
                }
                uint32 indices[4], xy[4];
                uint32 count = command == 0x24 ? 3 : 4;
                uint32 *current_packet = packet;
                for (uint32 i = 0; i < count; ++i)
                {
                    indices[i] = r_u8(face + 16 + i);
                }
                for (uint32 i = 0; i < count; ++i)
                {
                    xy[i] = r_u32(0x1F8000E0 + 4 * indices[i]);
                }
                for (uint32 i = 0; i < count; ++i)
                {
                    current_packet[2 + 2 * i] = xy[i];
                }
                uint32 uv0 = r_u32(face + 4);
                uint32 uv1 = r_u32(face + 8);
                sint16 uv2 = r_s16(face + 12);
                sint16 uv3;
                if (count == 4)
                    uv3 = r_s16(face + 14);
                current_packet[1] = count == 3 ? triangle_color : color | (command << 24);
                current_packet[3] = uv0;
                current_packet[5] = uv1;
                current_packet[7] = (current_packet[7] & 0xFFFF0000u) | (uint16)uv2;
                if (count == 4)
                    current_packet[9] = (current_packet[9] & 0xFFFF0000u) | (uint16)uv3;
                uint32 *overlay = current_packet + (count == 3 ? 8 : 10);
                for (uint32 i = 0; i < count; ++i)
                {
                    overlay[2 + 2 * i] = xy[i];
                }
                if (count == 3)
                {
                    setlen(overlay, 6);
                    setcode(overlay, 0x32);
                    setRGB0(overlay, glow, glow, glow);
                    setRGB1((POLY_G3 *)overlay, 0, glow, glow);
                    setRGB2((POLY_G3 *)overlay, 0, 0, glow);
                }
                else
                {
                    setlen(overlay, 8);
                    setcode(overlay, 0x3A);
                    setRGB0(overlay, 0, glow, glow);
                    setRGB1((POLY_G4 *)overlay, 0, 0, glow);
                    setRGB2((POLY_G4 *)overlay, 0, glow, glow);
                    setRGB3((POLY_G4 *)overlay, glow, glow, glow);
                }
                AddPrim(ordering, overlay);
                setlen(current_packet, count == 3 ? 7 : 9);
                AddPrim(ordering, current_packet);
                packet = overlay + (count == 3 ? 7 : 9);
            }
        next_face:
            face += 20;
            --remaining_faces;
        }
    next_group:
        --remaining_groups;
        result = remaining_groups;
        ++groups;
    }
    setlen(packet, 1);
    result = match_settings.options.dither;
    packet[1] = result ? 0xE1000220 : 0xE1000020;
    *cursor = packet + 2;
    return result;
}

/* Original SCUS_942.49 0x8001978C, complete MIPS and pseudocode reviewed */
uint32 vehicle_initialize_ai(GAME_OBJECT *vehicle, uint32 mode)
{
    FUNCTION_MARKER(0x8001978C, "SCUS_942.49");
    VEHICLE_STATE *state = &vehicle->vehicle;
    if (mode == 1)
        state->controller = CONTROL_PLAYER;
    else if (mode == 0 || mode == 2)
        state->controller = terrain.ai_enabled ? CONTROL_AI : CONTROL_COAST;
    uint32 count = match_settings.participant_count;
    if (count > VEHICLE_CAPACITY)
        draft_unimplemented("Invalid participant count");
    state->capacity = count;
    state->damage = heap_allocate(count * 4, count * sizeof(*state->damage));
    state->records = heap_allocate(count * 16, count * sizeof(*state->records));
    if (count && (!state->damage || !state->records))
        draft_unimplemented("Vehicle target allocation failed");
    sint32 actor_id = (sint32)vehicle->vehicle.actor;
    vehicle->vehicle.role = (sint8)(mode);
    sint32 phase = actor_id % 4;
    uint32 x = r_u16(vehicle + 1556);
    uint32 z = r_u16(vehicle + 1564);
    vehicle->vehicle.assigned_phase = (sint16)(phase);
    vehicle->vehicle.current_phase = (sint16)(phase);
    vehicle->vehicle.recovery_timer = 40;
    vehicle->vehicle.recovery_phase = 0;
    vehicle->vehicle.predicted_location[0] = 0;
    vehicle->vehicle.predicted_location[1] = 0;
    vehicle->vehicle.predicted_speed = 0;
    vehicle->vehicle.route_speed = 1000;
    vehicle->vehicle.lookahead_distance = 1000;
    vehicle->vehicle.location[0] = (sint16)(x);
    vehicle->vehicle.location[1] = (sint16)(z);
    state->layer = world_navigation_layer(0);
    vehicle->vehicle.next_point = 0;
    vehicle->vehicle.nearest_point = -1;
    vehicle->vehicle.previous_point = -1;
    state->action_timer = 0;
    state->remote_timer = -1;
    state->turbo_delay = -1;
    vehicle->vehicle.jump_triggered = 0;
    vehicle->vehicle.turbo_triggered = 0;
    state->turbo_time = -1;
    state->region = state->layer->regions;
    for (uint32 index = 0; index < count; ++index)
    {
        state->damage[index] = 0;
    }
    uint32 total_weight = 0;
    state->target = NULL;
    state->selected = NULL;
    state->nearest = NULL;
    state->attackers = 0;
    for (uint32 group = 0; group < 12; ++group)
    {
        const AI_ACTION_GROUP *tuning = &terrain.environment.groups[group];
        AI_ACTION_GROUP *choices = &state->action_groups[group];
        const AI_ACTION_GROUP *base = &vehicle->vehicle.profile->groups[group];
        uint32 resource_weight = base->weight;
        uint32 tuning_weight = tuning->weight;
        sint32 product = resource_weight * tuning_weight;
        sint32 weight = product / 100;
        total_weight += weight;
        choices->weight = weight;
        uint32 byte_total = 0;
        for (uint32 i = 0; i < 16; ++i)
        {
            uint32 resource_byte = base->actions[i];
            uint32 tuning_byte = tuning->actions[i];
            uint32 scaled = resource_byte * tuning_byte / 100;
            choices->actions[i] = (uint8)scaled;
            byte_total += scaled & 255;
        }
        for (uint32 i = 0; i < 16; ++i)
        {
            uint32 value = choices->actions[i];
            uint32 normalized = byte_total ? value * 100 / byte_total : 0xFFFFFFFF;
            choices->actions[i] = (uint8)normalized;
        }
    }
    for (uint32 i = 0; i < 12; ++i)
    {
        uint32 weight = state->action_groups[i].weight;
        sint32 numerator = weight * 100;
        sint32 denominator = total_weight;
        uint32 normalized;
        if (!denominator)
            normalized = numerator < 0 ? 1 : 0xFFFFFFFF;
        else if (numerator == (-2147483647 - 1) && denominator == -1)
            normalized = 0x80000000;
        else
            normalized = numerator / denominator;
        state->action_groups[i].weight = normalized;
    }
    uint32 current_health = r_u32(vehicle + 4092);
    sint32 maximum_health = r_s32(vehicle + 4096);
    sint32 health_numerator = current_health << 12;
    uint32 health_ratio;
    if (!maximum_health)
        health_ratio = health_numerator < 0 ? 1 : 0xFFFFFFFF;
    else if (health_numerator == (-2147483647 - 1) && maximum_health == -1)
        health_ratio = 0x80000000;
    else
        health_ratio = health_numerator / maximum_health;
    vehicle->vehicle.objective = 1;
    state->saved_state = AI_STAY;
    state->ai_state = AI_PURSUE;
    state->health_ratio = (sint16)health_ratio;
    uint32 difficulty = match_settings.difficulty;
    uint32 difficulty_case = difficulty == 0 ? 0 : difficulty == 1 ? 1 : 2;
    if (!match_settings.game_type)
    {
        state->health_threshold = terrain.environment.health_threshold[difficulty_case];
        state->attacker_limit = (uint8)terrain.environment.attacker_limit[difficulty_case];
    }
    else
    {
        state->health_threshold = (sint16)(difficulty_case == 0 ? 0 : difficulty_case == 1 ? 819 : 1229);
        state->attacker_limit = (uint8)(difficulty_case == 2 ? 2 : 1);
    }
    sint32 resource_factor = vehicle->vehicle.profile->delay_scale[difficulty_case];
    sint32 tuning_factor = terrain.environment.action_delay_scale;
    sint32 factor = resource_factor * tuning_factor / 4096;
    state->action_delay = (uint16)factor;
    sint32 divisor = terrain.environment.alternate_delay_divisor;
    sint32 numerator = (sint16)factor * 4096;
    sint32 scaled_factor = divisor ? numerator / divisor : numerator < 0 ? 1 : -1;
    state->turbo_delay_range = (sint16)(difficulty_case == 0 ? 22 : difficulty_case == 1 ? 15 : 4);
    state->command_range = (sint16)(difficulty_case == 0 ? 0xFFFF : difficulty_case == 1 ? 225 : 150);
    uint32 timing;
    if (difficulty_case == 0)
    {
        state->alternate_range = -1;
        state->alternate_delay = (uint16)scaled_factor;
        timing = terrain.environment.route_delay[0];
    }
    else
    {
        state->alternate_delay = (uint16)scaled_factor;
        sint32 random = match_random();
        divisor = state->command_range;
        sint32 remainder = divisor ? random % divisor : random;
        state->alternate_range = (sint16)(difficulty_case == 1 ? 675 : 337);
        state->command_timer = (sint16)remainder;
        random = match_random();
        divisor = state->alternate_range;
        remainder = divisor ? random % divisor : random;
        state->alternate_timer = (sint16)((uint32)remainder + 225);
        timing = terrain.environment.route_delay[difficulty_case];
    }
    state->route_delay = (uint16)timing;
    sint32 random = match_random();
    sint32 jitter = random % 300 / 4;
    uint32 base_timing = state->route_delay;
    state->route_timer = (uint16)(base_timing + jitter);
    if (cheat_enabled(11))
        state->attacker_limit = 8;
    return 8;
}
