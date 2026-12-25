#include "batch.h"

static void camera_set_direction(GAME_CAMERA *basis, const uint32 *position, VECTOR *direction)
{
    FUNCTION_MARKER(0x8003EF08, "SCUS_942.49");
    uint32 x = position[0];
    uint32 y = position[1];
    uint32 z = position[2];
    sint32 forward_z;
    sint32 forward_x;
    SVECTOR *right;
    SVECTOR *up;
    basis->position[0] = x;
    basis->position[1] = y;
    basis->position[2] = z;
    VectorNormalS(direction, &basis->forward);
    forward_z = basis->forward.vz;
    forward_x = basis->forward.vx;
    basis->right.vy = (sint16)0;
    basis->right.vx = (sint16)forward_z;
    basis->right.vz = (sint16)-forward_x;
    right = &basis->right;
    VectorNormalSS(right, right);
    sub_80013EC8(&basis->forward.vx, &basis->right.vx, &basis->up.vx);
    up = &basis->up;
    VectorNormalSS(up, up);
}

void camera_look_at(GAME_CAMERA *basis, const uint32 *position, const uint32 *target)
{
    FUNCTION_MARKER(0x8003EFA0, "SCUS_942.49");
    VECTOR direction;
    uint32 target_x = target[0];
    uint32 target_y = target[1];
    uint32 target_z = target[2];
    uint32 position_x = position[0];
    uint32 position_z = position[2];
    uint32 position_y = position[1];
    direction.vx = target_x - position_x;
    direction.vz = target_z - position_z;
    direction.vy = target_y - position_y;
    direction.pad = 0;
    camera_set_direction(basis, position, &direction);
}

static void camera_build_view(GAME_CAMERA *camera)
{
    FUNCTION_MARKER(0x8003EFF0, "SCUS_942.49");
    VECTOR negative_position;
    VECTOR translation;
    camera->view.m[0][0] = camera->right.vx;
    camera->view.m[0][2] = camera->right.vz;
    camera->view.m[0][1] = camera->right.vy;
    camera->view.m[1][0] = camera->up.vx;
    camera->view.m[1][1] = camera->up.vy;
    camera->view.m[1][2] = camera->up.vz;
    camera->view.m[2][0] = camera->forward.vx;
    camera->view.m[2][1] = camera->forward.vy;
    camera->view.m[2][2] = camera->forward.vz;
    negative_position.vx = 0 - camera->position[0];
    negative_position.vy = 0 - camera->position[1];
    negative_position.vz = 0 - camera->position[2];
    negative_position.pad = 0;
    ApplyMatrixLV(&camera->view, &negative_position, &translation);
    camera->view.t[0] = translation.vx;
    camera->view.t[1] = translation.vy;
    camera->view.t[2] = translation.vz;
}

static void camera_set_cockpit(GAME_CAMERA *camera, uint32 vehicle, uint32 reversed)
{
    FUNCTION_MARKER(0x8003F098, "SCUS_942.49");
    static const uint32 vehicle_offsets[6] = {1536, 1542, 1548, 1540, 1546, 1552};
    sint16 *axes[] = {&camera->right.vx, &camera->right.vy, &camera->right.vz,
                      &camera->forward.vx, &camera->forward.vy, &camera->forward.vz};
    uint32 i;
    uint32 x;
    uint32 y;
    uint32 z;
    sint32 near_distance;
    sint32 far_distance;
    uint32 ground;
    sint32 pitch;
    sint32 tilt;
    sint32 current_y;
    sint32 distance;
    sint32 limit;
    camera->up.vx = (sint16)(r_u16(vehicle + 1538));
    camera->up.vy = (sint16)(r_u16(vehicle + 1544));
    camera->up.vz = (sint16)(r_u16(vehicle + 1550));
    for (i = 0; i < 6; ++i)
    {
        uint32 coefficient = r_u16(vehicle + vehicle_offsets[i]);
        if (reversed)
            coefficient = 0 - coefficient;
        *axes[i] = (sint16)coefficient;
    }
    x = r_u32(vehicle + 1580);
    y = r_u32(vehicle + 1584);
    z = r_u32(vehicle + 1588);
    camera->position[0] = x;
    camera->position[1] = y;
    camera->position[2] = z;
    sub_800148DC(camera->position, (const uint16 *)&camera->forward.vx, -96, 12);
    if (match_settings.local_players == 2)
    {
        near_distance = 40;
        far_distance = 64;
    }
    else
    {
        near_distance = 64;
        far_distance = 96;
    }
    x = camera->position[0];
    y = camera->position[1];
    z = camera->position[2];
    ground = sub_80013420(x, y, z);
    pitch = r_s16(vehicle + 1544);
    tilt = (4096 - pitch) / 2;
    current_y = (sint32)camera->position[1];
    distance = near_distance + (((far_distance - near_distance) * tilt + 2048) >> 12);
    limit = ground - distance;
    if (limit < current_y)
        camera->position[1] = limit;
}

static void camera_find_nearest_marker(uint32 *output, uint32 target)
{
    FUNCTION_MARKER(0x8003FEFC, "SCUS_942.49");
    sint32 closest = 0x7FFFFFFF;
    static const sint16 default_position[3] = {0, -2000, 0};
    uint32 index;

    output[0] = default_position[0];
    output[1] = default_position[1];
    output[2] = default_position[2];
    for (index = 0; index < 128; ++index)
    {
        const WORLD_MARKER *point = &terrain.markers[index];
        if (point->kind == 1)
        {
            uint32 target_x = r_u32(target);
            uint32 target_y = r_u32(target + 4);
            sint32 point_x = point->x;
            uint32 target_z = r_u32(target + 8);
            sint32 point_y = point->y;
            sint32 point_z = point->z;
            sint32 distance = sub_80015764(target_x - point_x, target_y - point_y, target_z - point_z);
            if (distance < closest)
            {
                point_x = point->x;
                point_y = point->y;
                point_z = point->z;
                closest = distance;
                output[0] = point_x;
                output[1] = point_y;
                output[2] = point_z;
            }
        }
    }
}

void camera_update(GAME_CAMERA *camera, const PAD_INPUT *input)
{
    FUNCTION_MARKER(0x8003F24C, "SCUS_942.49");

    VECTOR delta;
    VECTOR rotated;
    VECTOR edge_left;
    VECTOR edge_right;
    VECTOR plane_normal;
    uint32 intersection[3];
    sint32 segment[6];
    SVECTOR direction = {0};
    SVECTOR normalized = {0};
    SVECTOR cross;
    SVECTOR vehicle_point;
    SVECTOR camera_point;
    MATRIX rotation = {0};
    WORLD_HIT hit;
    CollisionPolygon triangle;
    GAME_OBJECT *vehicle = camera->vehicle;
    uint32 x, y, z, other_x, other_y, other_z;
    uint32 mode;
    uint32 phase;
    const CollisionPolygon *polygon;
    uint32 ground;
    uint32 squared_length;
    uint32 distance;
    uint32 slot;
    uint32 kind;
    uint16 input_mask;
    sint32 cross_y;
    sint32 pitch;
    sint32 count;
    sint32 index;
    sint32 next_index;
    sint16 forward_x;
    sint16 forward_z;

    if (!vehicle)
        goto update_view;

    x = camera->position[0];
    y = camera->position[1];
    z = camera->position[2];
    camera->previous[0] = x;
    camera->previous[1] = y;
    camera->previous[2] = z;
    kind = input->profile;
    slot = (uint32)(input - pad_inputs);
    XASSERT(kind < 3 && slot < 8);
    input_mask = match_settings.players[slot].controls.profiles[kind].buttons[11];
    if ((input->buttons & input_mask) && !match_settings.flow.display_mode)
    {
        mode = camera->mode;
        if (mode != 5)
        {
            if (!mode)
                camera_set_cockpit(camera, vehicle, 1);
            else if (mode < 4)
            {
                forward_x = r_s16(vehicle + 1540);
                forward_z = r_s16(vehicle + 1552);
                direction.vx = forward_x;
                direction.vy = 0;
                direction.vz = forward_z;
                VectorNormalSS(&direction, &direction);
                mode = camera->mode;
                distance = r_s16(0x8007E9E0 + mode * 2);
                gte_add_scaled_vector(camera->position, distance, &direction.vx, (const uint32 *)psx_addr(vehicle + 1580, 12));
                camera->position[1] = camera->position[1] - 192;
                x = r_u32(vehicle + 1580);
                y = r_u32(vehicle + 1584);
                other_x = camera->position[0];
                z = r_u32(vehicle + 1588);
                other_z = camera->position[2];
                other_y = camera->position[1];
                delta.vx = x - other_x;
                delta.vz = z - other_z;
                delta.vy = y - other_y;
                VectorNormalS(&delta, &camera->forward);
                forward_z = camera->forward.vz;
                forward_x = camera->forward.vx;
                camera->right.vy = (sint16)0;
                camera->right.vx = (sint16)forward_z;
                camera->right.vz = (sint16)-forward_x;
                VectorNormalSS(&camera->right, &camera->right);
                sub_80013EC8(&camera->forward.vx, &camera->right.vx, &camera->up.vx);
                VectorNormalSS(&camera->up, &camera->up);
            }
            camera->orbit = 0;
            goto clear_transition;
        }
    }
    else
        mode = camera->mode;

    if (mode >= 5)
    {
        if (mode != 5)
            goto clear_transition;
        camera_find_nearest_marker(camera->position, vehicle + 1580);
        x = camera->position[0];
        y = camera->position[1];
        z = camera->position[2];
        ground = sub_80013420(x, y, z) - 68;
        if ((sint32)ground < (sint32)camera->position[1])
            camera->position[1] = ground;
        x = r_u32(vehicle + 1580);
        y = r_u32(vehicle + 1584);
        other_x = camera->position[0];
        z = r_u32(vehicle + 1588);
        other_z = camera->position[2];
        other_y = camera->position[1];
        delta.vx = x - other_x;
        delta.vz = z - other_z;
        delta.vy = y - other_y;
        VectorNormalS(&delta, &camera->forward);
        goto rebuild_basis;
    }
    if (!mode)
    {
        camera_set_cockpit(camera, vehicle, 0);
        goto clear_transition;
    }

    camera->position[1] = camera->position[1] + 4;
    pitch = r_s16(vehicle + 1546);
    if (pitch < 0)
        pitch = -pitch;
    if (pitch < 3547)
    {
        forward_x = r_s16(vehicle + 1540);
        forward_z = r_s16(vehicle + 1552);
    }
    else
    {
        forward_x = r_s16(vehicle + 1538);
        forward_z = r_s16(vehicle + 1550);
    }
    direction.vx = -forward_x;
    direction.vy = 0;
    direction.vz = -forward_z;
    VectorNormalSS(&direction, &direction);
    phase = camera->orbit;
    if (phase)
    {
        phase &= 0xFFF;
        camera->orbit = phase;
        sub_8001434C(phase, &rotation);
        ApplyMatrixSV(&rotation, &direction, &direction);
    }
    if (((input->previous & input_mask) && !match_settings.flow.display_mode) || camera->reset || camera->orbit)
    {
        mode = camera->mode;
        distance = r_s16(0x8007E9E0 + mode * 2);
        gte_add_scaled_vector(camera->position, distance, &direction.vx, (const uint32 *)psx_addr(vehicle + 1580, 12));
    }
    else
    {
        x = r_u32(vehicle + 1580);
        y = r_u32(vehicle + 1584);
        other_x = camera->position[0];
        z = r_u32(vehicle + 1588);
        other_y = camera->position[1];
        other_z = camera->position[2];
        delta.vx = x - other_x;
        delta.vy = y - other_y;
        delta.vz = z - other_z;
        mode = camera->mode;
        delta.vy = (uint32)delta.vy - r_s16(0x8007E9D4 + mode * 2);
        squared_length = VectorNormalS(&delta, &normalized);
        distance = SquareRoot0(squared_length);
        mode = camera->mode;
        distance -= r_s16(0x8007E9E0 + mode * 2);
        gte_add_scaled_vector(camera->position, distance, &normalized.vx, camera->position);
        x = camera->position[0];
        other_x = r_u32(vehicle + 1580);
        z = camera->position[2];
        other_z = r_u32(vehicle + 1588);
        delta.vx = x - other_x;
        delta.vy = 0;
        delta.vz = z - other_z;
        VectorNormalS(&delta, &normalized);
        sub_80013EC8(&normalized.vx, &direction.vx, &cross.vx);
        cross_y = cross.vy;
        if ((sint32)sub_80013E20(&normalized, &direction) < 0)
            cross_y = cross_y < 0 ? cross_y - 8192 : 8192 - cross_y;
        sub_8001434C((cross_y + 16) >> 5, &rotation);
        x = camera->position[0];
        y = camera->position[1];
        other_x = r_u32(vehicle + 1580);
        z = camera->position[2];
        other_z = r_u32(vehicle + 1588);
        other_y = r_u32(vehicle + 1584);
        delta.vx = x - other_x;
        delta.vz = z - other_z;
        delta.vy = y - other_y;
        ApplyMatrixLV(&rotation, &delta, &rotated);
        x = rotated.vx;
        y = rotated.vy;
        other_x = r_u32(vehicle + 1580);
        z = rotated.vz;
        other_z = r_u32(vehicle + 1588);
        other_y = r_u32(vehicle + 1584);
        camera->position[0] = x + other_x;
        camera->position[2] = z + other_z;
        camera->position[1] = y + other_y;
    }
    ground = r_u32(vehicle + 1584);
    y = camera->position[1];
    ground -= 68;
    if ((sint32)ground < (sint32)y)
        camera->position[1] = ground;
    x = camera->position[0];
    y = camera->position[1];
    z = camera->position[2];
    ground = sub_80013420(x, y, z);
    mode = camera->mode;
    distance = r_s16(0x8007E9D4 + mode * 2);
    y = camera->position[1];
    ground -= distance;
    if ((sint32)ground < (sint32)y)
        camera->position[1] = ground;
    x = camera->position[0];
    y = camera->position[1];
    other_x = camera->previous[0];
    z = camera->position[2];
    other_z = camera->previous[2];
    other_y = camera->previous[1];
    delta.vx = x - other_x;
    delta.vz = z - other_z;
    delta.vy = y - other_y;
    if ((sint32)sub_80013E98(&delta) < 64)
    {
        x = camera->previous[0];
        y = camera->previous[1];
        z = camera->previous[2];
        camera->position[0] = x;
        camera->position[1] = y;
        camera->position[2] = z;
    }
    x = r_u32(vehicle + 1580);
    y = r_u32(vehicle + 1584);
    z = r_u32(vehicle + 1588);
    vehicle_point.vx = x;
    vehicle_point.vy = y;
    vehicle_point.vz = z;
    x = camera->position[0];
    y = camera->position[1];
    z = camera->position[2];
    camera_point.vx = x;
    camera_point.vy = y;
    camera_point.vz = z;
    count = 0;
    while (world_trace_segment((const sint16 *)&vehicle_point.vx, (const sint16 *)&camera_point.vx, 1, &hit) == 1)
    {
        if (++count >= 4)
        {
            x = r_u32(vehicle + 1580);
            y = r_u32(vehicle + 1584);
            z = r_u32(vehicle + 1588);
            vehicle_point.vx = x;
            vehicle_point.vy = y;
            vehicle_point.vz = z;
            x = camera->position[0];
            y = camera->position[1];
            z = camera->position[2];
            camera_point.vx = x;
            camera_point.vy = y;
            camera_point.vz = z;
            world_trace_segment((const sint16 *)&vehicle_point.vx, (const sint16 *)&camera_point.vx, 0, &hit);
            count = 0;
            x = hit.position[0];
            y = hit.position[1];
            z = hit.position[2];
            camera->position[0] = (sint32)(x + 2048) >> 12;
            camera->position[1] = (sint32)(y + 2048) >> 12;
            camera->position[2] = (sint32)(z + 2048) >> 12;
            break;
        }
        camera_point.vx = (sint32)(hit.position[0] + 2048) >> 12;
        camera_point.vy = (sint32)(hit.position[1] + 2048) >> 12;
        camera_point.vz = (sint32)(hit.position[2] + 2048) >> 12;
    }
    if (count > 0)
    {
        if (count == 1)
        {
            triangle.vertices[0].pad = 3;
            triangle.vertices[2].pad = -1;
            triangle.vertices[3].pad = -1;
            triangle.vertices[1].pad = 0;
            triangle.edges[0].pad = 1;
            y = r_u32(vehicle + 1584);
            z = r_u32(vehicle + 1588);
            x = r_u32(vehicle + 1580);
            triangle.vertices[0].vx = x;
            triangle.vertices[0].vy = y;
            triangle.vertices[0].vz = z;
            x = camera->position[0];
            y = camera->position[1];
            z = camera->position[2];
            triangle.vertices[1].vx = x;
            triangle.vertices[1].vy = y;
            triangle.vertices[1].vz = z;
            triangle.vertices[2].vx = camera_point.vx;
            triangle.vertices[2].vy = camera_point.vy;
            triangle.vertices[2].vz = camera_point.vz;
            for (index = 0; index < 3; ++index)
            {
                next_index = (index + 1) % 3;
                triangle.edges[index].vx = triangle.vertices[next_index].vx - triangle.vertices[index].vx;
                triangle.edges[index].vy = triangle.vertices[next_index].vy - triangle.vertices[index].vy;
                triangle.edges[index].vz = triangle.vertices[next_index].vz - triangle.vertices[index].vz;
            }
            edge_left.vx = triangle.edges[0].vx;
            edge_left.vz = triangle.edges[0].vz;
            edge_left.vy = triangle.edges[0].vy;
            edge_right.vx = triangle.edges[1].vx;
            edge_right.vy = triangle.edges[1].vy;
            edge_right.vz = triangle.edges[1].vz;
            OuterProduct0(&edge_left, &edge_right, &plane_normal);
            triangle.normal[0] = plane_normal.vx;
            triangle.normal[1] = plane_normal.vy;
            triangle.normal[2] = plane_normal.vz;
            polygon = hit.face;
            index = 0;
            if (polygon && polygon->vertices[0].pad > 0)
            {
                do
                {
                    const SVECTOR *vertex = &polygon->vertices[index];
                    segment[0] = vertex->vx;
                    segment[1] = vertex->vy;
                    segment[2] = vertex->vz;
                    next_index = index + 1;
                    const SVECTOR *next_vertex = &polygon->vertices[next_index % polygon->vertices[0].pad];
                    x = next_vertex->vx;
                    y = next_vertex->vy;
                    z = next_vertex->vz;
                    segment[3] = x - segment[0];
                    segment[4] = y - segment[1];
                    segment[5] = z - segment[2];
                    if ((sint32)collision_intersect_segment(&triangle, (const uint32 *)segment, 0, intersection) >= 0)
                    {
                        x = intersection[0];
                        y = intersection[1];
                        z = intersection[2];
                        camera_point.vx = (sint32)(x + 2048) >> 12;
                        camera_point.vz = (sint32)(z + 2048) >> 12;
                        camera_point.vy = (sint32)(y + 2048) >> 12;
                        x = r_u32(vehicle + 1580);
                        z = r_u32(vehicle + 1588);
                        y = r_u32(vehicle + 1584);
                        camera_point.vx = (uint32)camera_point.vx - x;
                        camera_point.vz = (uint32)camera_point.vz - z;
                        camera_point.vy = (uint32)camera_point.vy - y;
                        VectorNormalSS(&camera_point, &camera_point);
                        mode = camera->mode;
                        distance = r_s16(0x8007E9E0 + mode * 2);
                        sub_80013FF0(&camera_point.vx, distance, &camera_point.vx);
                        x = r_u32(vehicle + 1580);
                        z = r_u32(vehicle + 1588);
                        y = r_u32(vehicle + 1584);
                        camera_point.vx = (uint32)camera_point.vx + x;
                        camera_point.vz = (uint32)camera_point.vz + z;
                        camera_point.vy = (uint32)camera_point.vy + y;
                        break;
                    }
                    polygon = hit.face;
                    index = next_index;
                } while (index < polygon->vertices[0].pad);
            }
        }
        camera->position[0] = camera_point.vx;
        camera->position[1] = camera_point.vy;
        camera->position[2] = camera_point.vz;
    }
    x = r_u32(vehicle + 1580);
    y = r_u32(vehicle + 1584);
    other_x = camera->position[0];
    z = r_u32(vehicle + 1588);
    other_y = camera->position[1];
    other_z = camera->position[2];
    delta.vx = x - other_x;
    delta.vy = y - other_y;
    delta.vz = z - other_z;
    VectorNormal(&delta, &delta);
    x = delta.vx;
    y = delta.vy;
    forward_x = camera->forward.vx;
    z = delta.vz;
    forward_z = camera->forward.vz;
    delta.vx = x - forward_x;
    delta.vz = z - forward_z;
    delta.vy = y - camera->forward.vy;
    if ((sint32)sub_80013E98(&delta) >= 256)
    {
        forward_x = camera->forward.vx;
        pitch = camera->forward.vy;
        x = delta.vx;
        forward_z = camera->forward.vz;
        z = delta.vz;
        y = delta.vy;
        camera->forward.vx = (sint16)(forward_x + x);
        camera->forward.vz = (sint16)(forward_z + z);
        camera->forward.vy = (sint16)(pitch + y);
    }

rebuild_basis:
    forward_x = camera->forward.vx;
    if (!forward_x)
    {
        forward_z = camera->forward.vz;
        if (!forward_z)
        {
            forward_x = r_s16(vehicle + 1540);
            forward_z = r_s16(vehicle + 1552);
            camera->up.vx = (sint16)-forward_x;
            camera->up.vy = (sint16)0;
            camera->up.vz = (sint16)-forward_z;
            VectorNormalSS(&camera->up, &camera->up);
            sub_80013EC8(&camera->up.vx, &camera->forward.vx, &camera->right.vx);
            goto clear_transition;
        }
    }
    else
        forward_z = camera->forward.vz;
    forward_x = camera->forward.vx;
    camera->right.vy = (sint16)0;
    camera->right.vx = (sint16)forward_z;
    camera->right.vz = (sint16)-forward_x;
    VectorNormalSS(&camera->right, &camera->right);
    sub_80013EC8(&camera->forward.vx, &camera->right.vx, &camera->up.vx);
    VectorNormalSS(&camera->up, &camera->up);
clear_transition:
    camera->reset = 0;
update_view:
    camera_build_view(camera);
}
