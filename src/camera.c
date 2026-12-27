#include "game.h"

static void camera_set_direction(GAME_CAMERA *basis, const uint32 *position, VECTOR *direction)
{
    FUNCTION_MARKER(0x8003EF08, "SCUS_942.49");
    uint32 y = position[1];
    uint32 z = position[2];
    sint32 forward_z;
    sint32 forward_x;
    SVECTOR *right;
    SVECTOR *up;
    basis->position[0] = position[0];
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
    gte_cross_q12(&basis->forward.vx, &basis->right.vx, &basis->up.vx);
    up = &basis->up;
    VectorNormalSS(up, up);
}

void camera_look_at(GAME_CAMERA *basis, const uint32 *position, const uint32 *target)
{
    FUNCTION_MARKER(0x8003EFA0, "SCUS_942.49");
    VECTOR direction;
    direction.vx = target[0] - position[0];
    direction.vz = target[2] - position[2];
    direction.vy = target[1] - position[1];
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

static void camera_set_cockpit(GAME_CAMERA *camera, GAME_OBJECT *vehicle, uint32 reversed)
{
    FUNCTION_MARKER(0x8003F098, "SCUS_942.49");
    sint16 *axes[] = {&camera->right.vx, &camera->right.vy, &camera->right.vz, &camera->forward.vx, &camera->forward.vy, &camera->forward.vz};
    uint32 i;
    uint32 y;
    sint32 near_distance;
    sint32 far_distance;
    uint32 ground;
    sint32 limit;
    camera->up.vx = vehicle->vehicle.pose.m[0][1];
    camera->up.vy = vehicle->vehicle.pose.m[1][1];
    camera->up.vz = vehicle->vehicle.pose.m[2][1];
    for (i = 0; i < 6; ++i)
    {
        uint32 coefficient = (uint16)vehicle->vehicle.pose.m[i % 3][i < 3 ? 0 : 2];
        if (reversed)
            coefficient = 0 - coefficient;
        *axes[i] = (sint16)coefficient;
    }
    y = vehicle->vehicle.body_center[1];
    camera->position[2] = vehicle->vehicle.body_center[2];
    camera->position[0] = vehicle->vehicle.body_center[0];
    camera->position[1] = y;
    vector_add_scaled_short(camera->position, (const uint16 *)&camera->forward.vx, -96, 12);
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
    ground = world_ground_height_from(camera->position[0], camera->position[1], camera->position[2]);
    limit = ground - (near_distance + (((far_distance - near_distance) * ((4096 - vehicle->vehicle.pose.m[1][1]) / 2) + 2048) >> 12));
    if (limit < ((sint32)camera->position[1]))
        camera->position[1] = limit;
}

static void camera_find_nearest_marker(uint32 *output, const uint32 *target)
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
            sint32 point_y;
            sint32 point_z;
            sint32 distance = approximate_length_3d(target[0] - point->x, target[1] - point->y, target[2] - point->z);
            if (distance < closest)
            {
                point_y = point->y;
                point_z = point->z;
                closest = distance;
                output[0] = point->x;
                output[1] = point_y;
                output[2] = point_z;
            }
        }
    }
}

void camera_update(GAME_CAMERA *camera, const PAD_INPUT *input)
{
    FUNCTION_MARKER(0x8003F24C, "SCUS_942.49");
    static const sint16 heights[6] = {92, 160, 200, 270, 640, 0};
    static const sint16 distances[6] = {340, 520, 580, 640, 768, 0};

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
    uint32 x, y, z, other_y, other_z;
    uint32 mode;
    uint32 phase;
    const CollisionPolygon *polygon;
    uint32 ground;
    sint32 squared_length;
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

    y = camera->position[1];
    z = camera->position[2];
    camera->previous[0] = camera->position[0];
    camera->previous[1] = y;
    camera->previous[2] = z;
    kind = input->profile;
    slot = (uint32)(input - pad_inputs);
    XASSERT(kind < 3 && slot < 8);
    input_mask = match_settings.players[slot].controls.profiles[kind].buttons[11];
    if (input->buttons & input_mask && !match_settings.flow.display_mode)
    {
        mode = camera->mode;
        if (mode != 5)
        {
            if (!mode)
                camera_set_cockpit(camera, vehicle, 1);
            else if (mode < 4)
            {
                forward_z = vehicle->vehicle.pose.m[2][2];
                direction.vx = vehicle->vehicle.pose.m[0][2];
                direction.vy = 0;
                direction.vz = forward_z;
                VectorNormalSS(&direction, &direction);
                gte_add_scaled_vector(camera->position, distances[camera->mode], &direction.vx, vehicle->vehicle.body_center);
                camera->position[1] -= 192;
                y = vehicle->vehicle.body_center[1];
                z = vehicle->vehicle.body_center[2];
                delta.vx = vehicle->vehicle.body_center[0] - camera->position[0];
                delta.vz = z - camera->position[2];
                delta.vy = y - camera->position[1];
                VectorNormalS(&delta, &camera->forward);
                forward_z = camera->forward.vz;
                forward_x = camera->forward.vx;
                camera->right.vy = (sint16)0;
                camera->right.vx = forward_z;
                camera->right.vz = (sint16)-forward_x;
                VectorNormalSS(&camera->right, &camera->right);
                gte_cross_q12(&camera->forward.vx, &camera->right.vx, &camera->up.vx);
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
        camera_find_nearest_marker(camera->position, vehicle->vehicle.body_center);
        ground = world_ground_height_from(camera->position[0], camera->position[1], camera->position[2]) - 68;
        if ((sint32)ground < (sint32)camera->position[1])
            camera->position[1] = ground;
        y = vehicle->vehicle.body_center[1];
        z = vehicle->vehicle.body_center[2];
        delta.vx = vehicle->vehicle.body_center[0] - camera->position[0];
        delta.vz = z - camera->position[2];
        delta.vy = y - camera->position[1];
        VectorNormalS(&delta, &camera->forward);
        goto rebuild_basis;
    }
    if (!mode)
    {
        camera_set_cockpit(camera, vehicle, 0);
        goto clear_transition;
    }

    camera->position[1] += 4;
    pitch = vehicle->vehicle.pose.m[1][2];
    if (pitch < 0)
        pitch = -pitch;
    if (pitch < 3547)
    {
        forward_x = vehicle->vehicle.pose.m[0][2];
        forward_z = vehicle->vehicle.pose.m[2][2];
    }
    else
    {
        forward_x = vehicle->vehicle.pose.m[0][1];
        forward_z = vehicle->vehicle.pose.m[2][1];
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
        matrix_yaw(phase, &rotation);
        ApplyMatrixSV(&rotation, &direction, &direction);
    }
    if (input->previous & input_mask && !match_settings.flow.display_mode || camera->reset || camera->orbit)
    {
        gte_add_scaled_vector(camera->position, distances[camera->mode], &direction.vx, vehicle->vehicle.body_center);
    }
    else
    {
        y = vehicle->vehicle.body_center[1];
        z = vehicle->vehicle.body_center[2];
        delta.vx = vehicle->vehicle.body_center[0] - camera->position[0];
        delta.vy = y - camera->position[1];
        delta.vz = z - camera->position[2];
        delta.vy = (uint32)delta.vy - heights[camera->mode];
        squared_length = VectorNormalS(&delta, &normalized);
        distance = SquareRoot0(squared_length);
        distance -= distances[camera->mode];
        gte_add_scaled_vector(camera->position, distance, &normalized.vx, camera->position);
        other_z = vehicle->vehicle.body_center[2];
        delta.vx = camera->position[0] - vehicle->vehicle.body_center[0];
        delta.vy = 0;
        delta.vz = camera->position[2] - other_z;
        VectorNormalS(&delta, &normalized);
        gte_cross_q12(&normalized.vx, &direction.vx, &cross.vx);
        cross_y = cross.vy;
        if ((sint32)gte_dot_raw(&normalized, &direction) < 0)
            cross_y = cross_y < 0 ? cross_y - 8192 : 8192 - cross_y;
        matrix_yaw((cross_y + 16) >> 5, &rotation);
        other_z = vehicle->vehicle.body_center[2];
        other_y = vehicle->vehicle.body_center[1];
        delta.vx = camera->position[0] - vehicle->vehicle.body_center[0];
        delta.vz = camera->position[2] - other_z;
        delta.vy = camera->position[1] - other_y;
        ApplyMatrixLV(&rotation, &delta, &rotated);
        other_z = vehicle->vehicle.body_center[2];
        other_y = vehicle->vehicle.body_center[1];
        camera->position[0] = rotated.vx + vehicle->vehicle.body_center[0];
        camera->position[2] = rotated.vz + other_z;
        camera->position[1] = rotated.vy + other_y;
    }
    ground = vehicle->vehicle.body_center[1];
    ground -= 68;
    if ((sint32)ground < (sint32)camera->position[1])
        camera->position[1] = ground;
    ground = world_ground_height_from(camera->position[0], camera->position[1], camera->position[2]);
    ground -= heights[camera->mode];
    if ((sint32)ground < (sint32)camera->position[1])
        camera->position[1] = ground;
    delta.vx = camera->position[0] - camera->previous[0];
    delta.vz = camera->position[2] - camera->previous[2];
    delta.vy = camera->position[1] - camera->previous[1];
    if ((sint32)gte_length_squared(&delta) < 64)
    {
        y = camera->previous[1];
        camera->position[2] = camera->previous[2];
        camera->position[0] = camera->previous[0];
        camera->position[1] = y;
    }
    y = vehicle->vehicle.body_center[1];
    z = vehicle->vehicle.body_center[2];
    vehicle_point.vx = vehicle->vehicle.body_center[0];
    vehicle_point.vy = y;
    vehicle_point.vz = z;
    camera_point.vx = camera->position[0];
    camera_point.vy = camera->position[1];
    camera_point.vz = camera->position[2];
    count = 0;
    while (world_trace_segment(&vehicle_point.vx, &camera_point.vx, 1, &hit) == 1)
    {
        if (++count >= 4)
        {
            y = vehicle->vehicle.body_center[1];
            z = vehicle->vehicle.body_center[2];
            vehicle_point.vx = vehicle->vehicle.body_center[0];
            vehicle_point.vy = y;
            vehicle_point.vz = z;
            camera_point.vx = camera->position[0];
            camera_point.vy = camera->position[1];
            camera_point.vz = camera->position[2];
            world_trace_segment(&vehicle_point.vx, &camera_point.vx, 0, &hit);
            count = 0;
            camera->position[0] = (sint32)(hit.position[0] + 2048) >> 12;
            camera->position[1] = (sint32)(hit.position[1] + 2048) >> 12;
            camera->position[2] = (sint32)(hit.position[2] + 2048) >> 12;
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
            y = vehicle->vehicle.body_center[1];
            z = vehicle->vehicle.body_center[2];
            x = vehicle->vehicle.body_center[0];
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
                    y = next_vertex->vy;
                    segment[5] = (uint32)next_vertex->vz - segment[2];
                    segment[3] = (uint32)next_vertex->vx - segment[0];
                    segment[4] = y - segment[1];
                    if ((sint32)collision_intersect_segment(&triangle, (const uint32 *)segment, 0, intersection) >= 0)
                    {
                        y = intersection[1];
                        z = intersection[2];
                        camera_point.vx = (sint32)(intersection[0] + 2048) >> 12;
                        camera_point.vz = (sint32)(z + 2048) >> 12;
                        camera_point.vy = (sint32)(y + 2048) >> 12;
                        z = vehicle->vehicle.body_center[2];
                        y = vehicle->vehicle.body_center[1];
                        camera_point.vx -= vehicle->vehicle.body_center[0];
                        camera_point.vz -= z;
                        camera_point.vy -= y;
                        VectorNormalSS(&camera_point, &camera_point);
                        gte_scale_short_q12(&camera_point.vx, distances[camera->mode], &camera_point.vx);
                        z = vehicle->vehicle.body_center[2];
                        y = vehicle->vehicle.body_center[1];
                        camera_point.vx += vehicle->vehicle.body_center[0];
                        camera_point.vz += z;
                        camera_point.vy += y;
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
    y = vehicle->vehicle.body_center[1];
    z = vehicle->vehicle.body_center[2];
    delta.vx = vehicle->vehicle.body_center[0] - camera->position[0];
    delta.vy = y - camera->position[1];
    delta.vz = z - camera->position[2];
    VectorNormal(&delta, &delta);
    y = delta.vy;
    z = delta.vz;
    delta.vx = (uint32)delta.vx - camera->forward.vx;
    delta.vz = z - camera->forward.vz;
    delta.vy = y - camera->forward.vy;
    if ((sint32)gte_length_squared(&delta) >= 256)
    {
        pitch = camera->forward.vy;
        forward_z = camera->forward.vz;
        camera->forward.vx = (sint16)(camera->forward.vx + (uint32)delta.vx);
        camera->forward.vz = (sint16)(forward_z + (uint32)delta.vz);
        camera->forward.vy = (sint16)(pitch + (uint32)delta.vy);
    }

rebuild_basis:;
    if (!camera->forward.vx)
    {
        forward_z = camera->forward.vz;
        if (!forward_z)
        {
            forward_z = vehicle->vehicle.pose.m[2][2];
            camera->up.vx = (sint16)-vehicle->vehicle.pose.m[0][2];
            camera->up.vy = (sint16)0;
            camera->up.vz = (sint16)-forward_z;
            VectorNormalSS(&camera->up, &camera->up);
            gte_cross_q12(&camera->up.vx, &camera->forward.vx, &camera->right.vx);
            goto clear_transition;
        }
    }
    else
        forward_z = camera->forward.vz;
    forward_x = camera->forward.vx;
    camera->right.vy = (sint16)0;
    camera->right.vx = forward_z;
    camera->right.vz = (sint16)-forward_x;
    VectorNormalSS(&camera->right, &camera->right);
    gte_cross_q12(&camera->forward.vx, &camera->right.vx, &camera->up.vx);
    VectorNormalSS(&camera->up, &camera->up);
clear_transition:
    camera->reset = 0;
update_view:
    camera_build_view(camera);
}
