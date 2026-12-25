#include "game_draft_signatures.h"

extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

/* Vehicle collision forces and first-contact damage */
uint32 vehicles_collide(GAME_OBJECT *first_vehicle, GAME_OBJECT *second_vehicle)
{
    FUNCTION_MARKER(0x80022510, "SCUS_942.49");
    GAME_OBJECT *vehicles[2] = {first_vehicle, second_vehicle};
    uint32 bodies[2] = {first_vehicle + 68, second_vehicle + 68};
    MATRIX inverse[2] = {0};
    uint32 centers[2][3];
    uint32 separation[4];
    uint32 direction[4];

    union
    {
        VECTOR vector;
        uint32 components[4];
    } point;

    uint32 intersections[2][4];
    SVECTOR relative = {0};
    sint16 weights[4];
    uint8 faces[2];
    uint32 overlap;
    uint32 index;

    for (index = 0; index < 2; ++index)
    {
        sub_8005BD24(bodies[index] + 1468);
        sub_8005BDB4(bodies[index] + 1468);
        const sint16 *center = vehicles[index]->vehicle.center;
        SVECTOR local = {center[0], center[1], center[2]};
        VECTOR output;
        sint32 flags;
        RotTrans(&local, &output, &flags);
        centers[index][0] = xport_gte_read_data(25);
        centers[index][1] = xport_gte_read_data(26);
        centers[index][2] = xport_gte_read_data(27);
    }
    separation[0] = centers[1][0] - centers[0][0];
    separation[1] = centers[1][1] - centers[0][1];
    separation[2] = centers[1][2] - centers[0][2];
    overlap = sub_80013D64(separation);
    for (index = 0; index < 2; ++index)
    {
        uint32 body = bodies[index];
        uint32 translation_x;
        uint32 translation_y;
        uint32 translation_z;
        sint16 center_x;
        sint16 center_y;
        sint16 center_z;
        TransposeMatrix((MATRIX *)psx_addr(body + 1468, sizeof(MATRIX)), &inverse[index]);
        translation_x = r_u32(body + 1488);
        translation_y = r_u32(body + 1492);
        translation_z = r_u32(body + 1496);
        relative.vx = centers[1 - index][0] - translation_x;
        relative.vy = centers[1 - index][1] - translation_y;
        relative.vz = centers[1 - index][2] - translation_z;
        ApplyMatrix(&inverse[index], &relative, &point.vector);
        center_x = vehicles[index]->vehicle.center[0];
        center_z = vehicles[index]->vehicle.center[2];
        center_y = vehicles[index]->vehicle.center[1];
        direction[0] = point.components[0] - center_x;
        direction[2] = point.components[2] - center_z;
        direction[1] = point.components[1] - center_y;
        VectorNormal((VECTOR *)direction, (VECTOR *)direction);
        faces[index] = vehicle_intersect_box(vehicles[index]->vehicle.center, direction, vehicles[index]->vehicle.bounds.minimum, vehicles[index]->vehicle.bounds.maximum, intersections[index]);
        overlap -= sub_80013D64(intersections[index]);
    }
    if ((sint32)overlap < 0)
    {
        sint16 normal_y;
        sint16 normal_z;
        VectorNormalS((VECTOR *)separation, (SVECTOR *)psx_addr(0x8008A1C8, sizeof(SVECTOR)));
        w_u16(0x8008A1C0, -r_s16(0x8008A1C8));
        normal_y = r_s16(0x8008A1CA);
        normal_z = r_s16(0x8008A1CC);
        w_u16(0x8008A1C2, -normal_y);
        w_u16(0x8008A1C4, -normal_z);
        for (index = 0; index < 2; ++index)
        {
            uint32 corner;
            uint32 face = faces[index];
            const uint8 *face_corners = vehicle_face_corners[face];
            uint32 force_base = 0x8008A200 + index * 96;
            const sint16 *face_center = vehicles[index]->vehicle.face_center[face];
            uint32 normal = 0x8008A1C0 + index * 8;
            uint32 damping;
            uint32 impulse;
            sint16 x;
            sint16 y;
            sint16 z;
            for (corner = 0; corner < 8; ++corner)
            {
                uint32 force = force_base + corner * 12;
                w_u32(force, 0);
                w_u32(force + 4, 0);
                w_u32(force + 8, 0);
            }
            x = face_center[0];
            y = face_center[1];
            z = face_center[2];
            intersections[index][0] -= x;
            intersections[index][1] -= y;
            intersections[index][2] -= z;
            for (corner = 0; corner < 4; ++corner)
            {
                const SVECTOR *vertex = &vehicles[index]->vehicle.bounds.corners[face_corners[corner]];
                const sint16 *center = vehicles[index]->vehicle.face_center[faces[index]];
                sint16 vertex_x = vertex->vx;
                sint16 vertex_y = vertex->vy;
                sint16 center_x = center[0];
                sint16 vertex_z = vertex->vz;
                sint16 center_z = center[2];
                sint16 center_y = center[1];
                uint32 axis;
                weights[corner] = 4096;
                w_u32(0x8008A1F0, vertex_x - center_x);
                w_u32(0x8008A1F8, vertex_z - center_z);
                w_u32(0x8008A1F4, vertex_y - center_y);
                for (axis = 0; axis < 3; ++axis)
                {
                    uint32 displacement = intersections[index][axis];
                    sint32 edge = r_s32(0x8008A1F0 + axis * 4);
                    if ((sint32)(displacement ^ edge) < 0 && displacement && edge)
                    {
                        sint32 numerator = (edge + displacement) << 12;
                        sint32 fraction = numerator == (sint32)0x80000000 && edge == -1 ? numerator : numerator / edge;
                        uint32 product;
                        if (fraction < 0)
                            fraction = 0;
                        product = (uint32)weights[corner] * fraction + 2048;
                        weights[corner] = (sint32)product >> 12;
                    }
                }
            }
            w_u32(0x8008A1D0, 0);
            w_u32(0x8008A1D4, 0);
            w_u32(0x8008A1D8, 0);
            for (corner = 0; corner < 4; ++corner)
            {
                uint32 sum_x = r_u32(0x8008A1D0);
                uint32 sum_y = r_u32(0x8008A1D4);
                uint32 sum_z = r_u32(0x8008A1D8);
                uint32 particle = bodies[index] + face_corners[corner] * 112 + 1524;
                uint32 velocity_x = r_u32(particle + 32);
                uint32 velocity_y = r_u32(particle + 36);
                uint32 velocity_z = r_u32(particle + 40);
                uint32 other_corner;
                sum_x += velocity_x;
                sum_y += velocity_y;
                sum_z += velocity_z;
                w_u32(0x8008A1D0, sum_x);
                w_u32(0x8008A1D4, sum_y);
                w_u32(0x8008A1D8, sum_z);
                other_corner = vehicle_face_corners[faces[1 - index]][corner];
                particle = bodies[1 - index] + other_corner * 112 + 1524;
                velocity_x = r_u32(particle + 32);
                velocity_y = r_u32(particle + 36);
                velocity_z = r_u32(particle + 40);
                w_u32(0x8008A1D0, sum_x - velocity_x);
                w_u32(0x8008A1D4, sum_y - velocity_y);
                w_u32(0x8008A1D8, sum_z - velocity_z);
            }
            {
                sint32 sum_x = r_s32(0x8008A1D0);
                sint32 sum_y = r_s32(0x8008A1D4);
                w_u32(0x8008A1D0, sum_x / 4);
                {
                    sint32 sum_z = r_s32(0x8008A1D8);
                    w_u32(0x8008A1D4, sum_y / 4);
                    w_u32(0x8008A1D8, sum_z / 4);
                }
            }
            damping = sub_80013A90((const uint32 *)psx_addr(0x8008A1D0, 12), (const uint16 *)psx_addr(normal, 6));
            damping = sub_80015684(r_s32(0x80089CD8), damping, 12);
            impulse = 0 - (r_u32(0x80089CE4) * overlap + damping);
            sub_80014B6C((uint32 *)psx_addr(0x8008A1E0, 12), (const uint16 *)psx_addr(normal, 6), impulse, 12);
            sub_800155A4((const uint32 *)psx_addr(0x8008A1D0, 12), (const uint16 *)psx_addr(normal, 6), (uint32 *)psx_addr(0x8008A1D0, 12));
            sub_80014C04((uint32 *)psx_addr(0x8008A1D0, 12), (const uint32 *)psx_addr(0x8008A1D0, 12), 0 - r_u32(0x80089CDC), 12);
            for (corner = 0; corner < 4; ++corner)
            {
                uint32 force = force_base + face_corners[corner] * 12;
                uint32 friction_z;
                uint32 force_x;
                uint32 force_y;
                uint32 force_z;
                uint32 friction_x;
                uint32 friction_y;
                sub_8001498C((uint32 *)psx_addr(force, 12), (const uint32 *)psx_addr(0x8008A1E0, 12), weights[corner], 12);
                force = force_base + face_corners[corner] * 12;
                friction_z = r_u32(0x8008A1D8);
                force_x = r_u32(force);
                force_y = r_u32(force + 4);
                friction_x = r_u32(0x8008A1D0);
                force_z = r_u32(force + 8);
                friction_y = r_u32(0x8008A1D4);
                w_u32(force, force_x + friction_x);
                w_u32(force + 8, force_z + friction_z);
                w_u32(force + 4, force_y + friction_y);
            }
        }
    }
    else
    {
        overlap = 0;
        for (index = 0; index < 2; ++index)
        {
            uint32 other = 1 - index;
            uint32 corner;
            uint32 inverse_address = draft_local_address(&inverse[other], sizeof(inverse[other]));
            sub_8005BD24(inverse_address);
            for (corner = 0; corner < 8; ++corner)
            {
                uint32 force = 0x8008A200 + index * 96 + corner * 12;
                uint32 particle = bodies[index] + 1524 + corner * 112;
                uint32 other_body = bodies[other];
                uint32 translation_x;
                uint32 translation_y;
                uint32 translation_z;
                sint16 particle_x;
                sint16 particle_y;
                sint16 particle_z;
                sint32 extent;
                sint16 face;
                uint32 normal;
                uint32 column;
                sint16 normal_x;
                sint16 normal_y;
                sint16 normal_z;
                uint32 side;
                uint32 damping;
                uint32 impulse;
                w_u32(force, 0);
                w_u32(force + 4, 0);
                w_u32(force + 8, 0);
                translation_x = r_u32(other_body + 1488);
                particle_x = r_s16(particle + 12);
                particle_y = r_s16(particle + 14);
                particle_z = r_s16(particle + 16);
                translation_y = r_u32(other_body + 1492);
                translation_z = r_u32(other_body + 1496);
                relative.vx = particle_x - translation_x;
                relative.vy = particle_y - translation_y;
                relative.vz = particle_z - translation_z;
                sub_80013DC4(&relative, &point.vector.vx);
                extent = vehicles[other]->vehicle.bounds.extent[0];
                if ((sint32)point.components[0] <= -extent / 2 || (sint32)point.components[0] >= extent / 2)
                    continue;
                extent = vehicles[other]->vehicle.bounds.extent[2];
                if ((sint32)point.components[2] <= -extent / 2 || (sint32)point.components[2] >= extent / 2)
                    continue;
                extent = vehicles[other]->vehicle.bounds.extent[1];
                if ((sint32)point.components[1] <= -extent / 2 || (sint32)point.components[1] >= extent / 2)
                    continue;
                overlap = sub_80013D64(point.components);
                {
                    sint16 center_x = vehicles[other]->vehicle.center[0];
                    sint16 center_y = vehicles[other]->vehicle.center[1];
                    sint16 center_z = vehicles[other]->vehicle.center[2];
                    direction[0] = point.components[0] - center_x;
                    direction[1] = point.components[1] - center_y;
                    direction[2] = point.components[2] - center_z;
                }
                VectorNormal((VECTOR *)direction, (VECTOR *)direction);
                face = vehicle_intersect_box(vehicles[other]->vehicle.center, direction, vehicles[other]->vehicle.bounds.minimum, vehicles[other]->vehicle.bounds.maximum, intersections[other]);
                overlap -= sub_80013D64(intersections[other]);
                normal = 0x8008A1C0 + other * 8;
                column = other_body + (uint32)(face < 3 ? face : face - 3) * 2;
                normal_x = r_s16(column + 1468);
                normal_y = r_s16(column + 1474);
                normal_z = r_s16(column + 1480);
                w_u16(normal, face < 3 ? normal_x : -normal_x);
                w_u16(normal + 2, face < 3 ? normal_y : -normal_y);
                w_u16(normal + 4, face < 3 ? normal_z : -normal_z);
                w_u32(0x8008A1D0, 0);
                w_u32(0x8008A1D4, 0);
                w_u32(0x8008A1D8, 0);
                for (side = 0; side < 4; ++side)
                {
                    uint32 sum_x = r_u32(0x8008A1D0);
                    uint32 sum_y = r_u32(0x8008A1D4);
                    uint32 sum_z = r_u32(0x8008A1D8);
                    uint32 other_particle = other_body + vehicle_face_corners[face][side] * 112 + 1524;
                    uint32 velocity_x = r_u32(other_particle + 32);
                    uint32 velocity_y = r_u32(other_particle + 36);
                    uint32 velocity_z = r_u32(other_particle + 40);
                    w_u32(0x8008A1D0, sum_x - velocity_x);
                    w_u32(0x8008A1D4, sum_y - velocity_y);
                    w_u32(0x8008A1D8, sum_z - velocity_z);
                }
                {
                    sint32 average_x = r_s32(0x8008A1D0) / 4;
                    sint32 average_y = r_s32(0x8008A1D4) / 4;
                    sint32 average_z = r_s32(0x8008A1D8) / 4;
                    uint32 velocity_x;
                    uint32 velocity_y;
                    uint32 velocity_z;
                    w_u32(0x8008A1D0, average_x);
                    w_u32(0x8008A1D4, average_y);
                    w_u32(0x8008A1D8, average_z);
                    velocity_x = r_u32(particle + 32);
                    velocity_y = r_u32(particle + 36);
                    velocity_z = r_u32(particle + 40);
                    w_u32(0x8008A1D0, average_x + velocity_x);
                    w_u32(0x8008A1D4, average_y + velocity_y);
                    w_u32(0x8008A1D8, average_z + velocity_z);
                }
                damping = sub_80013A90((const uint32 *)psx_addr(0x8008A1D0, 12), (const uint16 *)psx_addr(normal, 6));
                damping = sub_80015684(r_s32(0x80089CD8), damping, 12);
                impulse = 0 - (r_u32(0x80089CE4) * overlap + damping);
                sub_800155A4((const uint32 *)psx_addr(0x8008A1D0, 12), (const uint16 *)psx_addr(normal, 6), (uint32 *)psx_addr(0x8008A1D0, 12));
                sub_80014B6C((uint32 *)psx_addr(0x8008A1E0, 12), (const uint16 *)psx_addr(normal, 6), impulse, 12);
                sub_80014C04((uint32 *)psx_addr(0x8008A1D0, 12), (const uint32 *)psx_addr(0x8008A1D0, 12), 0 - r_u32(0x80089CDC), 12);
                {
                    uint32 impulse_x = r_u32(0x8008A1E0);
                    uint32 impulse_z = r_u32(0x8008A1E8);
                    uint32 force_x = r_u32(force);
                    uint32 force_y = r_u32(force + 4);
                    uint32 force_z = r_u32(force + 8);
                    uint32 impulse_y = r_u32(0x8008A1E4);
                    uint32 friction_x;
                    uint32 friction_z;
                    uint32 friction_y;
                    force_x += impulse_x;
                    force_z += impulse_z;
                    w_u32(force, force_x);
                    w_u32(force + 8, force_z);
                    force_y += impulse_y;
                    w_u32(force + 4, force_y);
                    friction_x = r_u32(0x8008A1D0);
                    friction_z = r_u32(0x8008A1D8);
                    friction_y = r_u32(0x8008A1D4);
                    w_u32(force, force_x + friction_x);
                    w_u32(force + 8, force_z + friction_z);
                    w_u32(force + 4, force_y + friction_y);
                }
            }
        }
    }
    if ((sint32)overlap >= 0)
        return 0;
    {
        uint32 apply_forces[2] = {1, 1};
        uint32 new_contact = 0;
        uint32 speed;
        for (index = 0; index < 2; ++index)
        {
            uint32 kind = vehicles[index]->vehicle.type;
            uint32 response = 0;
            if (kind == 0)
                response = vehicle_try_drill_contact(vehicles[1 - index], vehicles[index]);
            else if (kind == 6)
                response = sub_800222C4(vehicles[1 - index], vehicles[index]);
            if (response & 2)
                apply_forces[index] = 0;
            if (response & 1)
                apply_forces[1 - index] = 0;
        }
        for (index = 0; index < 2; ++index)
        {
            VEHICLE_STATE *state = &vehicles[index]->vehicle;
            VEHICLE_CONTACT *node = state->contacts;
            while (node && node->other != vehicles[1 - index])
            {
                node = node->next;
            }
            if (node)
                node->iteration = match_get_iteration();
            else
            {
                node = heap_allocate(12, sizeof(*node));
                if (node)
                {
                    node->other = vehicles[1 - index];
                    node->next = state->contacts;
                    node->iteration = match_get_iteration();
                    new_contact = 1;
                    state->contacts = node;
                }
            }
            if (apply_forces[index])
            {
                uint32 corner;
                for (corner = 0; corner < 8; ++corner)
                {
                    uint32 force = 0x8008A200 + index * 96 + corner * 12;
                    uint32 x = r_u32(force);
                    uint32 y = r_u32(force + 4);
                    uint32 z = r_u32(force + 8);
                    uint32 destination = bodies[index] + 1524 + corner * 112 + 68;
                    w_u32(destination, x);
                    w_u32(destination + 4, y);
                    w_u32(destination + 8, z);
                }
            }
        }
        if (!new_contact)
            return overlap;
        for (index = 0; index < 2; ++index)
        {
            GAME_OBJECT *vehicle = vehicles[index];
            uint32 x = r_u32(vehicle + 1556);
            uint32 old_x = r_u32(vehicle + 1568);
            uint32 y = r_u32(vehicle + 1560);
            uint32 z = r_u32(vehicle + 1564);
            uint32 old_y = r_u32(vehicle + 1572);
            uint32 old_z = r_u32(vehicle + 1576);
            uint32 velocity = 0x8008A2C0 + index * 8;
            w_u16(velocity, x - old_x);
            w_u16(velocity + 2, y - old_y);
            w_u16(velocity + 4, z - old_z);
        }
        {
            sint16 velocity_x = r_s16(0x8008A2C0);
            sint16 velocity_y = r_s16(0x8008A2C2);
            sint16 other_x = r_s16(0x8008A2C8);
            sint16 velocity_z = r_s16(0x8008A2C4);
            sint16 other_y = r_s16(0x8008A2CA);
            sint16 other_z = r_s16(0x8008A2CC);
            uint32 x;
            uint32 other_position_x;
            uint32 y;
            uint32 z;
            uint32 other_position_y;
            uint32 other_position_z;
            w_u16(0x80089CC8, velocity_x - other_x);
            w_u16(0x80089CCA, velocity_y - other_y);
            w_u16(0x80089CCC, velocity_z - other_z);
            x = r_u32(first_vehicle + 1556);
            other_position_x = r_u32(second_vehicle + 1556);
            y = r_u32(first_vehicle + 1560);
            z = r_u32(first_vehicle + 1564);
            other_position_y = r_u32(second_vehicle + 1560);
            other_position_z = r_u32(second_vehicle + 1564);
            w_u16(0x80089CD0, x - other_position_x);
            w_u16(0x80089CD2, y - other_position_y);
            w_u16(0x80089CD4, z - other_position_z);
        }
        VectorNormalSS((SVECTOR *)psx_addr(0x80089CD0, sizeof(SVECTOR)), (SVECTOR *)psx_addr(0x80089CD0, sizeof(SVECTOR)));
        speed = sub_80013E5C((const SVECTOR *)psx_addr(0x80089CC8, sizeof(SVECTOR)), (const SVECTOR *)psx_addr(0x80089CD0, sizeof(SVECTOR)));
        if ((sint32)speed < 0)
            speed = 0 - speed;
        for (index = 0; index < 2; ++index)
        {
            sint16 defense = vehicles[index]->vehicle.profile->defense;
            sint16 attack = vehicles[1 - index]->vehicle.profile->attack;
            uint32 multiplier = defense * attack + 2048;
            uint32 damage;
            const char *name;
            multiplier = (sint32)multiplier >> 12;
            damage = multiplier * speed + 2048;
            damage = (sint32)damage >> 12;
            damage = (sint32)(damage << 14) >> 12;
            name = vehicle_names[vehicles[1 - index]->vehicle.type];
            vehicle_apply_damage(vehicles[index], vehicles[1 - index], damage, 0, "RAMMED TO DEATH BY %s", name);
            if (vehicles[index]->vehicle.role == 1)
            {
                uint32 feedback = (sint32)speed < 43 ? 7 : (sint32)speed < 85 ? 8 : (sint32)speed < 128 ? 9 : 10;
                pad_player_feedback(vehicles[index]->vehicle.player, feedback);
            }
        }
        match_random();
        {
            uint32 x = r_u32(first_vehicle + 1556);
            uint32 other_x = r_u32(second_vehicle + 1556);
            uint32 y = r_u32(first_vehicle + 1560);
            uint32 other_y = r_u32(second_vehicle + 1560);
            uint32 other_z = r_u32(second_vehicle + 1564);
            uint32 z = r_u32(first_vehicle + 1564);
            sint32 midpoint_x = (sint32)(x + other_x) / 2;
            sint32 midpoint_y = (sint32)(y + other_y) / 2;
            sint32 midpoint_z = (sint32)(z + other_z) / 2;
            object_create(22, &(const SOUND_SPAWN){.sample = 29, .flags = 26, .position = {(uint32)midpoint_x, (uint32)midpoint_y, (uint32)midpoint_z}, .volume = speed << 3});
        }
    }
    return overlap;
}
