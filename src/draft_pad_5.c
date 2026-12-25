#include "game_draft_support.h"
#include "game_draft_signatures.h"

/* Original SCUS_942.49 0x80019E68, complete MIPS and pseudocode reviewed */
uint32 vehicle_find_route_point(GAME_OBJECT *vehicle, uint32 fallback)
{
    FUNCTION_MARKER(0x80019E68, "SCUS_942.49");
    const NAV_REGION *node = vehicle->vehicle.region;
    if (node->point_region >= 0)
        node = &vehicle->vehicle.layer->regions[node->point_region];
    sint32 minimum = 9999999;
    uint32 selected = 0xFFFFFFFF;
    if (node->point_count == 1)
        selected = node->points[0];
    else
    {
        for (uint32 i = 0; i < node->point_count; ++i)
        {
            const NAV_POINT *point = &terrain.navigation.points[node->points[i]];
            sint32 distance = sub_80015724(point->x - vehicle->vehicle.location[0], point->z - vehicle->vehicle.location[1]);
            if (distance < minimum)
            {
                minimum = distance;
                selected = node->points[i];
            }
        }
    }
    for (uint32 attempt = 0; attempt < 2; ++attempt)
    {
        if (attempt == 0)
        {
            if ((sint16)selected < 0)
                continue;
        }
        else
        {
            if ((sint16)fallback < 0)
                break;
            selected = fallback;
        }
        const NAV_POINT *point = &terrain.navigation.points[(sint16)selected];
        uint32 point_x = (uint16)point->x;
        uint32 vehicle_x = (uint16)vehicle->vehicle.location[0];
        sint16 dx = point_x - vehicle_x;
        uint32 point_y = (uint16)point->z;
        uint32 vehicle_y = (uint16)vehicle->vehicle.location[1];
        sint16 dy = point_y - vehicle_y;
        sint16 delta[2];
        delta[0] = dx;
        delta[1] = dy;
        uint32 square_x = dx * dx;
        uint32 square_y = dy * dy;
        sint32 distance = sub_8005B124(square_x + square_y);
        if (distance)
        {
            vehicle->vehicle.point_direction[0] = (sint16)(dx * 4096 / distance);
            vehicle->vehicle.point_direction[1] = (sint16)(dy * 4096 / distance);
        }
        else
        {
            vehicle->vehicle.point_direction[0] = 0;
            vehicle->vehicle.point_direction[1] = 0;
        }
        vehicle->vehicle.point_distance = (sint16)(distance);
        if ((sint16)distance < 8193)
        {
            const NAV_LAYER *model = vehicle->vehicle.layer;
            const NAV_REGION *current_node = vehicle->vehicle.region;
            const NAV_BARRIER *blocked = world_trace_barriers(model, current_node, vehicle->vehicle.location, delta, NULL);
            if (!blocked)
                return (sint16)selected;
        }
        selected = 0xFFFFFFFF;
    }
    return (sint16)selected;
}

/* Apply spring and damping forces to connected particles */
uint32 sub_8001FA88(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001FA88, "SCUS_942.49");
    uint32 end = r_u32(vehicle + 3164);
    uint32 edge = vehicle + 2492;
    if (edge >= end)
        return 0;
    VECTOR separation = {0};
    VECTOR velocity = {0};
    VECTOR impulse = {0};
    VECTOR lateral = {0};
    SVECTOR normal = {0};
    do
    {
        uint32 second = r_u32(edge + 4);
        uint32 second_x = r_u32(second + 20);
        uint32 first = r_u32(edge);
        uint32 second_y = r_u32(second + 24);
        uint32 first_x = r_u32(first + 20);
        uint32 second_z = r_u32(second + 28);
        uint32 first_y = r_u32(first + 24);
        uint32 first_z = r_u32(first + 28);
        separation.vx = second_x - first_x;
        separation.vy = second_y - first_y;
        separation.vz = second_z - first_z;
        second_x = r_u32(second + 32);
        second_y = r_u32(second + 36);
        first_x = r_u32(first + 32);
        second_z = r_u32(second + 40);
        first_y = r_u32(first + 36);
        first_z = r_u32(first + 40);
        velocity.vx = second_x - first_x;
        velocity.vy = second_y - first_y;
        velocity.vz = second_z - first_z;
        uint32 special = r_u8(edge + 12);
        uint32 edge_normal = edge + 16;
        if (!special)
        {
            uint32 length = sub_800146A4((const uint32 *)&separation.vx, (uint16 *)psx_addr(edge_normal, 6));
            uint32 rest_length = r_u32(edge + 8);
            uint32 stretch = length - rest_length;
            sint32 relative_speed = sub_80013A90((const uint32 *)&velocity.vx, (const uint16 *)psx_addr(edge_normal, 6));
            uint32 damping = sub_80015684(512, relative_speed, 12);
            sint32 force = 0 - ((stretch << 3) + damping);
            sub_80014B6C((uint32 *)&impulse.vx, (const uint16 *)psx_addr(edge_normal, 6), force, 12);
        }
        else
        {
            sub_800146A4((const uint32 *)&separation.vx, (uint16 *)psx_addr(edge_normal, 6));
            sint32 x = r_s16(vehicle + 1538);
            sint32 y = r_s16(vehicle + 1544);
            sint32 z = r_s16(vehicle + 1550);
            normal.vx = x;
            normal.vy = y;
            normal.vz = z;
            uint32 projection = sub_80013A90((const uint32 *)&separation.vx, (const uint16 *)&normal.vx);
            uint32 rest_length = r_u32(edge + 8);
            uint32 stretch = projection - rest_length;
            sint32 relative_speed = sub_80013A90((const uint32 *)&velocity.vx, (const uint16 *)&normal.vx);
            uint32 damping = sub_80015684(1024, relative_speed, 12);
            sint32 force = 0 - ((stretch << 3) + damping);
            sub_80014B6C((uint32 *)&impulse.vx, (const uint16 *)&normal.vx, force, 12);
            sub_800155A4((const uint32 *)&separation.vx, (const uint16 *)&normal.vx, (uint32 *)&lateral.vx);
            sub_800155A4((const uint32 *)&velocity.vx, (const uint16 *)&normal.vx, (uint32 *)&velocity.vx);
            uint32 lateral_length = sub_800146A4((const uint32 *)&lateral.vx, (uint16 *)&normal.vx);
            sint32 lateral_force = 0 - (lateral_length << 3);
            sub_800148DC((uint32 *)&impulse.vx, (const uint16 *)&normal.vx, lateral_force, 12);
            sint32 lateral_speed = sub_800146A4((const uint32 *)&velocity.vx, (uint16 *)&normal.vx);
            uint32 lateral_damping = sub_80015684(512, lateral_speed, 12);
            sint32 damping_force = 0 - lateral_damping;
            sub_800148DC((uint32 *)&impulse.vx, (const uint16 *)&normal.vx, damping_force, 12);
        }
        uint32 x = r_u32(first + 44);
        uint32 y = r_u32(first + 48);
        uint32 z = r_u32(first + 52);
        w_u32(first + 44, x - impulse.vx);
        w_u32(first + 52, z - impulse.vz);
        w_u32(first + 48, y - impulse.vy);
        x = r_u32(first + 56);
        y = r_u32(first + 60);
        z = r_u32(first + 64);
        w_u32(first + 56, x - impulse.vx);
        w_u32(first + 64, z - impulse.vz);
        w_u32(first + 60, y - impulse.vy);
        x = r_u32(second + 44);
        y = r_u32(second + 48);
        z = r_u32(second + 52);
        w_u32(second + 44, x + impulse.vx);
        w_u32(second + 52, z + impulse.vz);
        w_u32(second + 48, y + impulse.vy);
        x = r_u32(second + 56);
        y = r_u32(second + 60);
        z = r_u32(second + 64);
        w_u32(second + 56, x + impulse.vx);
        w_u32(second + 64, z + impulse.vz);
        w_u32(second + 60, y + impulse.vy);
        end = r_u32(vehicle + 3164);
        edge += 24;
    } while (edge < end);
    return 0;
}

/* Original SCUS_942.49 0x80026F98, complete MIPS and Ghidra pseudocode reviewed */
uint32 sub_80026F98(GAME_OBJECT *projectile, GAME_OBJECT *shape, uint32 ticks, uint32 damage)
{
    FUNCTION_MARKER(0x80026F98, "SCUS_942.49");
    if (r_u32(projectile + 88) && r_u32(projectile + 80))
    {
        uint32 target_x = r_u32(projectile + 92) - r_s16(projectile);
        uint32 target_y = r_u32(projectile + 96);
        sint32 previous_z = r_s16(projectile + 4);
        uint32 target_z = r_u32(projectile + 100);
        sint32 previous_y = r_s16(projectile + 2);
        target_y -= previous_y;
        target_z -= previous_z;
        uint32 target_distance = target_x * target_x + target_y * target_y + target_z * target_z;
        uint32 surface_x = projectile->projectile_hit.position[0] - r_s16(projectile);
        previous_y = r_s16(projectile + 2);
        previous_z = r_s16(projectile + 4);
        uint32 surface_y = projectile->projectile_hit.position[1] - previous_y;
        uint32 surface_z = projectile->projectile_hit.position[2] - previous_z;
        uint32 surface_distance = surface_x * surface_x + surface_y * surface_y + surface_z * surface_z;
        if ((sint32)target_distance < (sint32)surface_distance)
            w_u32(projectile + 80, 0);
        else
            w_u32(projectile + 88, 0);
    }
    if (r_u32(projectile + 80))
    {
        uint32 group = projectile->projectile_hit.sector;
        if (group != 0xFFFFFFFF)
            world_damage_sector(ticks, group, projectile + 8);
        return 0;
    }
    if (r_u32(projectile + 88))
    {
        uint32 x = r_u32(projectile + 92);
        uint32 y = r_u32(projectile + 96);
        uint32 z = r_u32(projectile + 100);
        w_u16(projectile + 8, x);
        w_u16(projectile + 10, y);
        w_u16(projectile + 12, z);
        uint32 target = r_u32(projectile + 88);
        projectile->projectile_hit.material = 0;
        if (!r_u32(target - 48))
        {
            const char *weapon_name = projectile->weapon_name;
            target = r_u32(projectile + 88);
            uint32 attacker = r_u32(projectile + 24);
            vehicle_apply_damage(target, attacker, damage, projectile + 92, "KILLED BY %s'S %s", projectile->shooter_name, weapon_name);
        }
        return 0;
    }
    sint32 previous_x = r_s16(projectile + 8);
    sint32 previous_y = r_s16(projectile + 10);
    sint32 previous_z = r_s16(projectile + 12);
    w_u16(projectile, previous_x);
    w_u16(projectile + 2, previous_y);
    w_u16(projectile + 4, previous_z);
    sub_800140C8((sint16 *)psx_addr(projectile + 8, 6), 136, (const sint16 *)psx_addr(projectile + 16, 6), (const sint16 *)psx_addr(projectile + 8, 6));
    uint32 collision = world_trace_segment((const sint16 *)psx_addr(projectile, 6), (const sint16 *)psx_addr(projectile + 8, 6), 0, &projectile->projectile_hit);
    if (collision == 1 && r_u32(projectile + 84))
    {
        uint32 x = projectile->projectile_hit.position[0];
        w_u32(projectile + 80, 1);
        uint32 y = projectile->projectile_hit.position[1];
        sint32 rounded_x = (sint32)(x + 2048) >> 12;
        sint32 rounded_y = (sint32)(y + 2048) >> 12;
        w_u16(projectile + 8, rounded_x);
        uint32 z = projectile->projectile_hit.position[2];
        w_u16(projectile + 10, rounded_y);
        sint32 clipped_y = r_s16(projectile + 10);
        sint32 rounded_z = (sint32)(z + 2048) >> 12;
        w_u16(projectile + 12, rounded_z);
        sint32 clipped_x = r_s16(projectile + 8);
        sint16 clipped_z = rounded_z;
        projectile->projectile_hit.position[0] = clipped_x;
        projectile->projectile_hit.position[1] = clipped_y;
        projectile->projectile_hit.position[2] = clipped_z;
    }
    sint32 current_x = r_s16(projectile + 8);
    sint32 current_y = r_s16(projectile + 10);
    previous_x = r_s16(projectile);
    sint32 current_z = r_s16(projectile + 12);
    previous_z = r_s16(projectile + 4);
    previous_y = r_s16(projectile + 2);
    sint32 delta[3];
    delta[0] = current_x - previous_x;
    delta[2] = current_z - previous_z;
    delta[1] = current_y - previous_y;
    uint32 length = sub_80013D64((const uint32 *)delta);
    shape->radius = (sint32)length / 2;
    previous_x = r_s16(projectile);
    current_x = r_s16(projectile + 8);
    current_y = r_s16(projectile + 10);
    previous_z = r_s16(projectile + 4);
    current_z = r_s16(projectile + 12);
    previous_y = r_s16(projectile + 2);
    shape->position[0] = (previous_x + current_x) / 2;
    shape->position[1] = (previous_y + current_y) / 2;
    shape->position[2] = (previous_z + current_z) / 2;
    return 1;
}


/* Original SCUS_942.49 0x80018054, complete MIPS and pseudocode reviewed */
uint32 sub_80018054(GAME_OBJECT *vehicle)
{
    FUNCTION_MARKER(0x80018054, "SCUS_942.49");
    GAME_OBJECT *target;
    uint32 amplitude;
    if (r_s32(vehicle + 4392) > 0)
    {
        w_u32(vehicle + 4388, 682);
        uint32 remaining = r_u32(vehicle + 4392);
        target = vehicle->vehicle.drill_target;
        vehicle->vehicle.input.fire_weapon = 0;
        w_u32(vehicle + 4392, remaining - 1);
        if (target && vehicle_is_registered(target))
        {
            target = vehicle->vehicle.drill_target;
            uint32 vehicle_x = r_u32(vehicle + 1556);
            uint32 vehicle_y = r_u32(vehicle + 1560);
            uint32 target_x = r_u32(target + 1556);
            uint32 vehicle_z = r_u32(vehicle + 1564);
            uint32 target_y = r_u32(target + 1560);
            uint32 target_z = r_u32(target + 1564);
            sint32 distance = sub_80015764(target_x - vehicle_x, target_y - vehicle_y, target_z - vehicle_z);
            if (distance >= 1025)
                vehicle->vehicle.drill_target = NULL;
            else
            {
                uint32 resource_id = vehicle->vehicle.type;
                const char *damage_argument = vehicle_names[resource_id];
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
                    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
                    uint32 phase = r_u32(vehicle + 4384);
                    sint32 angle = (sint32)(((phase * 3) << 11) + 2048) >> 12;
                    uint32 sine = sub_8005AF24(angle);
                    sint32 modulation = (sint32)((sine * 51 << 2) + 2048) >> 12;
                    amplitude = r_u32(vehicle + 4388) - 204 + modulation;
                    w_u32(vehicle + 4388, amplitude);
                    /* The callee overwrites a3 before reading it */
                    const VEHICLE_GROUP *node = vehicle_find_group(vehicle->vehicle.models[0], 4);
                    if (!node)
                        draft_unimplemented("Missing drill mesh");
                    sub_8005BD24(vehicle + 1536);
                    sub_8005BDB4(vehicle + 1536);
                    SVECTOR center = {node->center[0], node->center[1], node->center[2]};
                    VECTOR transformed;
                    RotTrans(&center, &transformed, &flags);
                    position[0] = xport_gte_read_data(25);
                    position[1] = xport_gte_read_data(26);
                    position[2] = xport_gte_read_data(27);
                    sint16 axis_x = r_s16(vehicle + 1540);
                    sint16 axis_y = r_s16(vehicle + 1546);
                    sint16 axis_z = r_s16(vehicle + 1552);
                    axis[0] = axis_x;
                    axis[1] = axis_y;
                    axis[2] = axis_z;
                    sub_80014EDC(position, axis, r_u32(vehicle + 4388), &matrix);
                    target = vehicle->vehicle.drill_target;
                    sub_8005B504(matrix_address, target + 1536, target + 1536);
                    sub_80015298((MATRIX *)psx_addr(vehicle->vehicle.drill_target + 1536, 18));
                    target = vehicle->vehicle.drill_target;
                    sint16 target_x_axis = r_s16(target + 1538);
                    sint16 target_y_axis = r_s16(target + 1544);
                    sint16 target_z_axis = r_s16(target + 1550);
                    target_axis[0] = target_x_axis;
                    target_axis[1] = target_y_axis;
                    target_axis[2] = target_z_axis;
                    target = vehicle->vehicle.drill_target;
                    sint32 extent = target->vehicle.bounds.extent[1];
                    gte_add_scaled_vector(target + 1556, extent / 2, target_axis, position);
                    vehicle_transform_particles(vehicle->vehicle.drill_target);
                    sub_80023BFC(vehicle->vehicle.drill_target);
                }
            }
        }
        amplitude = r_u32(vehicle + 4388);
        GAME_OBJECT *sound = vehicle->vehicle.special_sound;
        sint32 pitch = (sint32)(((amplitude * 3) << 10) + 2048) >> 12;
        sound_set_pitch(sound, pitch + 1536);
    }
    else
    {
        if (vehicle->vehicle.drill_target)
            vehicle->vehicle.drill_target = NULL;
        amplitude = r_u32(vehicle + 4388);
        if ((sint32)amplitude > 0)
        {
            sint32 pitch = (sint32)(((amplitude * 3) << 10) + 2048) >> 12;
            sound_set_pitch(vehicle->vehicle.special_sound, pitch + 1536);
            uint32 difference = 8 - r_u32(vehicle + 4388);
            uint32 negative_mask = (sint32)difference >> 31;
            w_u32(vehicle + 4388, 0 - (difference & negative_mask));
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
    uint32 phase = r_u32(vehicle + 4384);
    amplitude = r_u32(vehicle + 4388);
    phase = (phase + amplitude) & 4095;
    w_u32(vehicle + 4384, phase);
    return phase;
}

/* Select a box face and project the other two coordinates */
uint32 vehicle_intersect_box(const sint16 *origin, const uint32 *vector, const sint16 *minimum, const sint16 *maximum, uint32 *output)
{
    FUNCTION_MARKER(0x80021E44, "SCUS_942.49");
    uint32 point[3];
    point[0] = vector[0];
    point[1] = vector[1];
    point[2] = vector[2];
    sint16 plane[3] = {0};
    sint32 fraction[3] = {-1, -1, -1};
    if (origin)
    {
        point[0] += origin[0];
        point[1] += origin[1];
        point[2] += origin[2];
    }
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        if (!vector[axis])
            continue;
        const sint16 *boundary_address = minimum + axis;
        sint32 boundary = *boundary_address;
        sint32 coordinate = point[axis];
        if (coordinate < boundary)
        {
            output[axis] = boundary;
            plane[axis] = axis + 3;
        }
        else
        {
            boundary_address = maximum + axis;
            boundary = *boundary_address;
            if (boundary >= coordinate)
                continue;
            output[axis] = boundary;
            plane[axis] = axis;
        }
        boundary = *boundary_address;
        uint32 distance = point[axis] - boundary;
        sint32 numerator = distance << 18;
        sint32 denominator = (sint32)vector[axis];
        if (!denominator)
            fraction[axis] = numerator < 0 ? 1 : -1;
        else if (numerator == (-2147483647 - 1) && denominator == -1)
            fraction[axis] = numerator;
        else
            fraction[axis] = numerator / denominator;
    }
    uint32 selected = fraction[1] >= fraction[0] ? 1 : 0;
    if (fraction[2] >= fraction[selected])
        selected = 2;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        if (axis != selected)
        {
            uint32 selected_fraction = fraction[selected];
            uint32 direction = vector[axis];
            uint32 product = selected_fraction * direction;
            sint32 displacement = (sint32)(product + 0x20000) >> 18;
            output[axis] = point[axis] - displacement;
        }
    }
    return plane[selected];
}

/* Original SCUS_942.49 0x8002E2D4, complete MIPS and pseudocode reviewed */
uint32 sub_8002E2D4(uint32 object, uint32 *ordering_table, uint32 **cursor, uint32 *packet_end)
{
    FUNCTION_MARKER(0x8002E2D4, "SCUS_942.49");
    uint32 colors[4] = {0};
    sint32 index = r_s16(object + 216) + 1;
    sint32 count = r_u8(object + 316);
    if (index >= count)
        index = 0;
    uint32 blue = r_u8(object + 320);
    uint32 green = r_u8(object + 319);
    uint32 red = r_u8(object + 318);
    uint32 increment = (blue << 16) | (green << 8) | red;
    sint32 limit = count - 1;
    if (limit <= 0)
        return limit;
    uint32 node = object + index * 6;
    SVECTOR first_quad[4] = {0};
    SVECTOR second_quad[4] = {0};
    sint32 drawn = 0;
    do
    {
        for (uint32 endpoint = 0; endpoint < 2; ++endpoint)
        {
            if (endpoint)
            {
                ++index;
                count = r_u8(object + 316);
                node += 6;
                if (index >= count)
                {
                    node = object;
                    index = 0;
                }
            }
            SVECTOR *vertices[4] = {&first_quad[endpoint], &first_quad[endpoint + 2], &second_quad[endpoint], &second_quad[endpoint + 2]};
            const uint32 offsets[4] = {168, 268, 268, 218};
            for (uint32 i = 0; i < 4; ++i)
            {
                uint32 source = node + offsets[i];
                vertices[i]->vx = r_u16(source);
                vertices[i]->vy = r_u16(source + 2);
                vertices[i]->vz = r_u16(source + 4);
            }
        }
        colors[1] += increment;
        colors[3] = colors[1];
        sub_8002A940(second_quad, colors, ordering_table, cursor, 1, packet_end, 64);
        sub_8002A940(first_quad, colors, ordering_table, cursor, 1, packet_end, 64);
        colors[0] += increment;
        colors[2] = colors[0];
        count = r_u8(object + 316);
        ++drawn;
        limit = count - 1;
    } while (drawn < limit);
    return 0;
}

/* Unverified draft; TODO items require later review */
uint32 hud_draw_pickup(const PICKUP_MESH *mesh, uint32 *ordering_table, PLAYER_HUD *hud)
{
    FUNCTION_MARKER(0x80041FA4, "SCUS_942.49");
    POLY_G4 *cursor = hud->icon;
    uint32 available = sizeof(hud->icon) / sizeof(hud->icon[0]);
    sint32 remaining = mesh->vertex_count;
    uint32 face_count;
    uint32 difference;
    uint32 result;
    uint32 projected[36];
    uint32 output = 0;
    uint32 index;
    const PICKUP_FACE *polygons = mesh->faces;
    const SVECTOR *vertices = mesh->vertices;
    face_count = mesh->face_count;
    difference = face_count - available;
    result = (sint32)difference < 0 ? difference : 0;
    face_count = available + result;
    while (remaining > 0)
    {
        SVECTOR input[3];
        sint32 screen[3];
        sint32 depth[3];
        memcpy(input, vertices, sizeof(input));
        for (index = 0; index < 3; ++index)
        {
            input[index].pad = 0;
        }
        gte_project3_full_depth(input, screen, depth, NULL);
        remaining -= 3;
        vertices += 3;
        for (index = 0; index < 3; ++index)
        {
            projected[output++] = screen[index];
        }
    }
    for (index = 0; index < face_count; ++index, ++polygons)
    {
        uint32 first_index = polygons->indices[0];
        uint32 second_index = polygons->indices[1];
        uint32 third_index = polygons->indices[2];
        uint32 double_sided = polygons->other_colors[1] >> 24;
        uint32 type = polygons->color >> 24;
        uint32 first = projected[first_index];
        uint32 second = projected[second_index];
        uint32 third = projected[third_index];
        sint32 first_clip;
        sint32 second_clip;
        /* canonical icon resources contain only triangles and quads */
        XASSERT(type == 0x30 || type == 0x38);
        if (type == 0x38)
        {
            first_clip = NormalClip(first, second, third);
            uint32 fourth = projected[polygons->indices[3]];
            second_clip = NormalClip(fourth, second, third);
            if (!double_sided && second_clip > 0 && first_clip <= 0)
                continue;
            cursor->p[3].xy.xy = fourth;
            cursor->p[3].rgbc.rgbc = polygons->other_colors[2];
            setlen(cursor, 8);
        }
        else
        {
            first_clip = NormalClip(first, second, third);
            if (!double_sided && first_clip <= 0)
                continue;
            setlen(cursor, 6);
        }
        cursor->p[0].xy.xy = first;
        cursor->p[1].xy.xy = second;
        cursor->p[2].xy.xy = third;
        cursor->p[0].rgbc.rgbc = polygons->color;
        cursor->p[1].rgbc.rgbc = polygons->other_colors[0];
        cursor->p[2].rgbc.rgbc = polygons->other_colors[1];
        AddPrim(ordering_table, cursor);
        ++cursor;
    }
    return face_count ? 0 : result;
}

/* Original SCUS_942.49 0x800277CC, complete MIPS and pseudocode reviewed */
uint32 sub_800277CC(GAME_OBJECT *effect, const uint32 *parameters)
{
    FUNCTION_MARKER(0x800277CC, "SCUS_942.49");
    uint32 position_address = parameters[1];
    uint32 lifetime = parameters[6];
    uint32 kind = parameters[0];
    uint32 direction = parameters[2];
    uint32 size = parameters[3];
    uint32 material = parameters[4];
    uint32 sound_owner = parameters[5];
    const uint16 *position = (const uint16 *)psx_addr(position_address, 6);
    w_u16(effect + 8, position[0]);
    w_u16(effect + 12, position[2]);
    if (kind == 0 || kind == 2 || kind == 4)
        w_u16(effect + 10, position[1]);
    else
    {
        sint32 half_size = (sint32)(size + (size >> 31)) >> 1;
        uint32 y = position[1];
        w_u16(effect + 10, y - half_size);
    }
    sint32 x = r_s16(effect + 8);
    sint32 y = r_s16(effect + 10);
    sint32 z = r_s16(effect + 12);
    w_u16(effect - 20, x);
    w_u16(effect - 18, y);
    w_u16(effect - 16, z);
    sint32 direction_x = 0;
    sint32 direction_y = -256;
    sint32 direction_z = 0;
    if (direction)
    {
        const sint16 *axis = (const sint16 *)psx_addr(direction, 6);
        direction_x = axis[0];
        direction_y = axis[1];
        direction_z = axis[2];
    }
    w_u16(effect, (136 * direction_x + 2048) >> 12);
    w_u16(effect + 2, (136 * direction_y + 2048) >> 12);
    w_u16(effect + 14, 0);
    w_u16(effect + 4, (136 * direction_z + 2048) >> 12);
    if (sound_owner == 0xFFFFFFFE)
        w_u16(effect + 16, 0xFFFF);
    else
    {
        uint32 entry = 0x8007DFB8 + ((kind * 9 + material) << 2);
        w_u16(effect + 16, r_u16(entry));
        uint32 volume = r_u16(entry + 2);
        sint32 sound = r_s16(effect + 16);
        w_u16(effect + 18, volume);
        if (sound != -1)
        {
            uint32 point_y = (sint16)position[1];
            uint32 point_x = (sint16)position[0];
            uint32 point_z = (sint16)position[2];
            uint32 sound_volume = r_s16(effect + 18);
            if (sound_owner == 0xFFFFFFFF)
                object_create(22, &(const SOUND_SPAWN){.sample = (uint32)sound, .flags = 22, .position = {point_x, point_y, point_z}, .pitch = sound_volume});
            else
                object_create(22, &(const SOUND_SPAWN){.sample = (uint32)sound, .flags = 30, .position = {point_x, point_y, point_z}, .pitch = sound_volume, .volume = sound_owner});
        }
    }
    uint32 delta = 1 - lifetime;
    uint32 mask = (sint32)delta >> 31;
    uint32 value = 1 - (delta & mask);
    delta = value - 30;
    mask = (sint32)delta >> 31;
    lifetime = (delta & mask) + 30;
    uint32 frame_ticks = 30 / lifetime;
    w_u16(effect + 20, size);
    w_u16(effect + 22, size);
    if (kind >= 6)
        draft_unimplemented("Invalid impact animation");
    effect->animation = &terrain.effect_animations[kind];
    uint32 color = r_u32(0x8007E090 + (kind << 2));
    w_u32(effect + 24, color);
    w_u8(effect + 27, 0);
    w_u16(effect + 6, frame_ticks);
    return 1;
}
