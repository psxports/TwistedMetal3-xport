#include "game_draft_signatures.h"

/* Unverified drafts, pending guest buffers and original ABI integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_8007BCF4 DRAFT_U32(0x8007BCF4u)
#define dword_80089C98 DRAFT_U32(0x80089C98u)
#define dword_80089EE8 DRAFT_U32(0x80089EE8u)
#define dword_80089EE0 DRAFT_U32(0x80089EE0u)
#define off_8007E894 DRAFT_U32(0x8007E894u)
#define dword_80089DD8 DRAFT_U32(0x80089DD8u)
#define dword_80089DE0 DRAFT_U32(0x80089DE0u)
#define dword_80089DE4 DRAFT_U32(0x80089DE4u)
#define dword_80089DE8 DRAFT_U32(0x80089DE8u)
#define dword_8007DF60 DRAFT_U32(0x8007DF60u)
#define dword_80089CFC DRAFT_U32(0x80089CFCu)
#define dword_80089838 DRAFT_U32(0x80089838u)
#define dword_80087DB8 DRAFT_U32(0x80087DB8u)
#define dword_80087DF8 DRAFT_U32(0x80087DF8u)
#define dword_80087DEC DRAFT_U32(0x80087DECu)
#define dword_80087E24 DRAFT_U32(0x80087E24u)
#define dword_80087E28 DRAFT_U32(0x80087E28u)
#define dword_80087DAC DRAFT_U32(0x80087DACu)
#define dword_80087DB4 DRAFT_U32(0x80087DB4u)
#define dword_80087E04 DRAFT_U32(0x80087E04u)
#define dword_80087DE0 DRAFT_U32(0x80087DE0u)
#define dword_80087DCC DRAFT_U32(0x80087DCCu)
#define dword_80087DD0 DRAFT_U32(0x80087DD0u)
#define dword_8007EA0C DRAFT_U32(0x8007EA0Cu)
#define byte_8007F004 DRAFT_U8(0x8007F004u)
#define word_80089E02 DRAFT_U16(0x80089E02u)
#define byte_80089D20 DRAFT_U8(0x80089D20u)
#define byte_80089D21 DRAFT_U8(0x80089D21u)
#define byte_80089D22 DRAFT_U8(0x80089D22u)

/* Original SCUS_942.49 0x8001A954, complete MIPS and pseudocode reviewed */
uint32 sub_8001A954(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001A954, "SCUS_942.49");
    sint32 forward_x = (sint16)r_u16(vehicle + 1540);
    w_u32(vehicle + 3692, 0);
    w_u32(vehicle + 3688, 0);
    uint32 result = r_u32(0x800D340C);
    sint32 forward_z = (sint16)r_u16(vehicle + 1552);
    for (uint32 index = result - 1; (sint32)index >= 0; --index)
    {
        uint32 registry_entry = 0x800D3418 + (index << 2);
        uint32 other = r_u32(registry_entry);
        result = other;
        if (other == vehicle)
            continue;
        uint32 model = r_u32(vehicle + 3396);
        uint32 other_model = r_u32(other + 3396);
        result = 2;
        if (model != other_model)
            continue;
        sint32 mode = r_s8(vehicle + 3328);
        if (mode == 2)
        {
            sint32 other_mode = r_s8(other + 3328);
            if (other_mode == mode)
            {
                result = r_s16(other + 3344) < 1229;
                if (result)
                    continue;
            }
        }
        result = r_u32(other + 64);
        if (result)
            continue;
        mode = r_s8(vehicle + 3328);
        if (mode == 0)
        {
            result = r_u8(other + 3328) < 2;
            if (result)
                continue;
        }
        sint32 other_x = r_s16(other + 3348);
        sint32 own_x = r_s16(vehicle + 3348);
        sint32 dx = other_x - own_x;
        sint32 other_z = r_s16(other + 3350);
        sint32 own_z = r_s16(vehicle + 3350);
        sint32 dz = other_z - own_z;
        sint32 metric = sub_80015724(dx, dz);
        uint32 resource = r_u32(vehicle + 4040);
        sint32 range = r_s16(resource + 92);
        result = metric < range;
        if (!result)
            continue;
        sint16 direction[2];
        direction[0] = dx;
        direction[1] = dz;
        model = r_u32(vehicle + 3396);
        uint32 node = r_u32(vehicle + 3400);
        result = sub_800163A0(model, node, vehicle + 3348, direction, 0);
        if (result)
            continue;
        uint32 square_x = direction[0] * direction[0];
        uint32 square_z = direction[1] * direction[1];
        sint32 distance = sub_8005B124(square_x + square_z);
        if (distance)
        {
            sint32 normalized_x = direction[0] * 4096 / distance;
            sint32 normalized_z = direction[1] * 4096 / distance;
            direction[0] = normalized_x;
            direction[1] = normalized_z;
        }
        else
        {
            direction[0] = 0;
            direction[1] = 0;
        }
        uint32 dot_word = forward_x * direction[0];
        dot_word += forward_z * direction[1];
        sint32 dot = (sint32)dot_word / 4096;
        dot = dot < -4096 ? -4096 : dot > 4096 ? 4096 : dot;
        uint32 cross_word = forward_x * direction[1];
        cross_word -= forward_z * direction[0];
        if ((sint32)cross_word < 0)
            cross_word += 4095;
        sint32 magnitude = dot < 0 ? -dot : dot;
        sint32 table_angle = r_s16(0x8007BCF4 + magnitude * 2);
        sint32 angle;
        if ((sint32)cross_word < 0)
            angle = dot < 0 ? table_angle + 2048 : 2048 - table_angle;
        else
            angle = dot < 0 ? -table_angle - 2048 : table_angle - 2048;
        uint32 current_target = r_u32(vehicle + 3684);
        uint32 current_other = r_u32(registry_entry);
        sint32 target_angle = 0;
        if (current_target == current_other)
        {
            uint32 records = r_u32(vehicle + 3696);
            w_u32(vehicle + 3688, records + (index << 4));
            sint32 target_x = (sint16)(0 - r_u16(other + 1540));
            sint32 target_z = (sint16)(0 - r_u16(other + 1552));
            dot_word = direction[0] * target_x;
            dot_word += direction[1] * target_z;
            dot = (sint32)dot_word / 4096;
            dot = dot < -4096 ? -4096 : dot > 4096 ? 4096 : dot;
            cross_word = direction[0] * target_z;
            cross_word -= direction[1] * target_x;
            if ((sint32)cross_word < 0)
                cross_word += 4095;
            magnitude = dot < 0 ? -dot : dot;
            table_angle = r_s16(0x8007BCF4 + magnitude * 2);
            if ((sint32)cross_word < 0)
                target_angle = dot < 0 ? table_angle + 2048 : 2048 - table_angle;
            else
                target_angle = dot < 0 ? -table_angle - 2048 : table_angle - 2048;
        }
        uint32 records = r_u32(vehicle + 3696);
        current_other = r_u32(registry_entry);
        w_u32(records + (index << 4), current_other);
        records = r_u32(vehicle + 3696);
        w_u16(records + (index << 4) + 4, distance);
        records = r_u32(vehicle + 3696);
        w_u16(records + (index << 4) + 6, angle);
        records = r_u32(vehicle + 3696);
        w_u16(records + (index << 4) + 8, target_angle);
        uint32 next = r_u32(vehicle + 3692);
        uint32 previous = 0;
        if (next)
        {
            records = r_u32(vehicle + 3696);
            sint32 new_distance = r_s16(records + (index << 4) + 4);
            do
            {
                sint32 old_distance = r_s16(next + 4);
                if (old_distance >= new_distance)
                    break;
                previous = next;
                next = r_u32(next + 12);
            } while (next);
        }
        records = r_u32(vehicle + 3696);
        if (previous)
            w_u32(previous + 12, records + (index << 4));
        else
            w_u32(vehicle + 3692, records + (index << 4));
        records = r_u32(vehicle + 3696);
        result = records + (index << 4);
        w_u32(result + 12, next);
    }
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_80013484(const sint16 *start, const sint16 *end, uint32 mode, uint32 *output)
{
    FUNCTION_MARKER(0x80013484, "SCUS_942.49");
    uint32 segment[6];
    uint32 candidate[3];
    uint32 point[3];
    uint16 normal[3];
    uint32 material;
    uint32 sector;
    uint32 polygon = 0;
    uint32 found = 0;
    uint32 nearest = 0xFFFFFFFF;
    sint32 x = (sint16)start[0];
    sint32 y = (sint16)start[1];
    sint32 z = (sint16)start[2];
    segment[0] = (uint32)x;
    segment[1] = (uint32)y;
    segment[2] = (uint32)z;
    sint32 end_x = (sint16)end[0];
    sint32 end_y = (sint16)end[1];
    x = (sint16)start[0];
    sint32 end_z = (sint16)end[2];
    z = (sint16)start[2];
    y = (sint16)start[1];
    segment[3] = (uint32)(end_x - x);
    segment[4] = (uint32)(end_y - y);
    segment[5] = (uint32)(end_z - z);
    sint32 end_cell_x = ((sint16)(uint16)end[0] >> 10) + 32;
    sint32 end_cell_z = ((sint16)(uint16)end[2] >> 10) + 32;
    sint32 start_cell_x = ((sint16)(uint16)start[0] >> 10) + 32;
    sint32 start_cell_z = ((sint16)(uint16)start[2] >> 10) + 32;
    sint32 step_x = end_cell_x < start_cell_x ? -1 : 1;
    sint32 step_z = end_cell_z < start_cell_z ? -1 : 1;
    sint32 stop_x = end_cell_x + step_x;
    sint32 stop_z = end_cell_z + step_z;
    sint32 cell_x = start_cell_x;
    if (cell_x != stop_x)
    {
        do
        {
            sint32 cell_z = start_cell_z;
            if (cell_z != stop_z)
            {
                do
                {
                    if ((uint32)cell_x < 64 && cell_z >= 0 && cell_z < 64)
                    {
                        uint32 world = r_u32(0x80089C98);
                        uint32 cell_index = r_u16(world + 2 * (uint32)cell_x + ((uint32)cell_z << 7));
                        if (cell_index == 0xFFFF)
                            goto empty_cell;
                        uint32 cell = world + 56 * cell_index + 10300;
                        uint32 first = r_u16(cell + 10);
                        uint32 links = r_u32(0x80089EE8);
                        uint32 count = r_u8(cell + 9);
                        uint32 cursor = links + first * 2;
                        if (count)
                        {
                            uint32 index = 0;
                            do
                            {
                                sint32 face_index = r_s16(cursor);
                                uint32 faces = r_u32(0x80089EE0);
                                uint32 face = faces + 76 * (uint32)face_index;
                                if (r_s16(face + 50))
                                {
                                    uint32 fraction = sub_80014510((const CollisionPolygon *)psx_addr(face, 76), segment, mode, candidate);
                                    if ((sint32)fraction >= 0 && fraction < nearest)
                                    {
                                        nearest = fraction;
                                        point[0] = candidate[0];
                                        point[1] = candidate[1];
                                        point[2] = candidate[2];
                                        polygon = face;
                                        sub_800146A4((const uint32 *)psx_addr(face, 12), normal);
                                        material = (uint32)r_s16(face + 26);
                                        sector = (uint32)r_s16(face + 34);
                                        found = 1;
                                    }
                                }
                                ++index;
                                count = r_u8(cell + 9);
                                cursor += 2;
                            } while (index < count);
                        }
                        goto advance_cell;
                    }
                empty_cell:
                    if (cell_x == stop_x - step_x && cell_z == stop_z - step_z && !found)
                        goto fallback;
                advance_cell:
                    cell_z += step_z;
                } while (cell_z != stop_z);
            }
            cell_x += step_x;
        } while (cell_x != stop_x);
    }
    if (!found)
    {
        if (segment[1] + segment[4] + 0x4000 > 0x8000)
            goto fallback;
        return 0;
    }
    goto publish;
fallback:
    point[0] = segment[0] << 12;
    point[2] = segment[2] << 12;
    point[1] = segment[1] << 12;
    {
        uint32 world = r_u32(0x80089C98);
        normal[0] = 0;
        normal[1] = 0;
        normal[2] = 0;
        material = r_u16(world + 10270) - 1;
        sector = 0xFFFFFFFF;
    }
    /* no polygon exists for a synthetic boundary hit */
publish:
{
    uint32 normal_xy = normal[0] | ((uint32)normal[1] << 16);
    uint32 normal_z = normal[2];
    output[0] = point[0];
    output[1] = point[1];
    output[2] = point[2];
    output[3] = normal_xy;
    output[4] = normal_z;
    output[5] = material;
    output[6] = sector;
    output[7] = polygon;
    return 1;
}
}

#undef v52
#undef v53

/* Unverified decompiler-derived draft */
void sub_80044D64(void)
{
    FUNCTION_MARKER(0x80044D64, "SCUS_942.49");
    uint32 mode = r_u32(0x800D2F1C);
    uint32 previous = r_u32(0x800D2F18);
    uint32 display = 0;
    if (mode == 4)
        display = 2;
    else if (mode == 1 && (!previous || previous == 3 || previous == mode))
        display = r_u32(0x800D2EF4) != 0;
    w_u32(0x800D2F20, display);
    if (!r_u32(0x800D2E8C))
    {
        uint32 first = sub_8005FA24(0xFFFFFFFF);
        uint32 second = sub_8005FA24(0xFFFFFFFF);
        uint32 third = sub_8005FA24(0xFFFFFFFF);
        uint32 fourth = sub_8005FA24(0xFFFFFFFF);
        uint32 fifth = sub_8005FA24(0xFFFFFFFF);
        uint32 seed = first * second * third * fourth * fifth;
        w_u32(0x800D2F0C, seed);
        sub_80039FFC(seed);
    }
    if (mode == 1)
    {
        w_u32(0x800D2E88, 1);
        w_u32(0x800D2E8C, 0);
        sint32 random = sub_80039FD4();
        uint32 index = (r_u32(0x800D2E88) - 1) * 4;
        uint32 layouts = r_u32(0x8007E894 + index);
        sint32 divisor = r_s32(layouts);
        uint32 layout = divisor ? (sint64)random % divisor : random;
        w_u32(0x800D2EFC + index, layout);
        w_u32(0x800D2F2C, 1);
        w_u32(0x800D2F60, 0);
        w_u32(0x800D2F64, 0);
        w_u32(0x800D2F68, 0);
        w_u32(0x800D2F84, 1);
        if (previous < 2)
        {
            w_u32(0x800D2F6C, 0);
            random = sub_80039FD4();
            w_u32(0x800D2E9C, random % 8);
            random = sub_80039FD4();
            divisor = 8 - r_u32(0x800D2E88);
            uint32 opponents = divisor ? (sint64)random % divisor : random;
            w_u32(0x800D2E94, opponents + 1);
            w_u32(0x800D2EA0, sub_80044AE0());
        }
        else
        {
            uint32 total = r_u32(0x800D2E98);
            uint32 players = r_u32(0x800D2E88);
            w_u32(0x800D2F6C, 2);
            w_u32(0x800D2E94, total - players);
        }
    }
    else if (mode == 4)
    {
        mode = 1;
        w_u32(0x800D2F10, 0);
        w_u32(0x800D2E88, 1);
        w_u32(0x800D2F6C, 2);
        w_u32(0x800D2E8C, 0);
        w_u32(0x800D2F2C, 1);
        w_u32(0x800D2F60, 0);
        w_u32(0x800D2F64, 0);
        w_u32(0x800D2F68, 0);
        w_u32(0x800D2F84, 1);
        w_u32(0x800D2E94, 15);
        for (uint32 index = 0; index < 16; ++index)
        {
            if (index - 14 < 2)
                w_u32(0x800D2E94, r_u32(0x800D2E94) - 1);
            else
                w_u32(0x800D2EA0 + index * 4, index);
        }
    }
    else if (previous != 3 || mode != 3)
    {
        uint32 destination = 0x800D2E88;
        for (uint32 source = 0x800D28B8; source != 0x800D2E88; source += 16)
        {
            uint32 first = r_u32(source);
            uint32 second = r_u32(source + 4);
            uint32 third = r_u32(source + 8);
            uint32 fourth = r_u32(source + 12);
            w_u32(destination, first);
            w_u32(destination + 4, second);
            w_u32(destination + 8, third);
            w_u32(destination + 12, fourth);
            destination += 16;
        }
        if (r_u32(0x800D2E8C))
            sub_80039FFC(r_u32(0x800D2F0C));
    }
    uint32 players = r_u32(0x800D2E88);
    uint32 others = r_u32(0x800D2E8C);
    uint32 selection = r_u32(0x800D2F2C);
    uint32 opponents = r_u32(0x800D2E94);
    w_u32(0x800D2F28, 0);
    w_u32(0x800D2E90, players + others);
    w_u32(0x800D2E98, players + others + opponents);
    if (!selection)
        sub_800447D4();
    else if (selection == 1)
        sub_80044B5C();
    uint32 reset = 0;
    if (!previous || r_u32(0x800D2F20) == 2)
        reset = 1;
    else if (mode == 3 && (previous - 1 < 2 || sub_800447A0()))
        reset = 1;
    else if (mode == 1 && previous == 1)
        reset = 1;
    w_u32(0x800D2F24, reset);
    display = r_u32(0x800D2F20);
    w_u32(0x800D2F18, mode);
    w_u32(0x800D2F1C, 0);
    w_u32(0x800D2F30, 1);
    w_u32(0x800D340C, 0);
    w_u32(0x800D3410, 0);
    w_u32(0x800D3414, 0);
    if (display)
    {
        sub_80047534();
        sub_800473BC(0, 5);
    }
    else if (!r_u32(0x800D2E8C))
        sub_800474D0();
}

/* Unverified decompiler-derived draft */
/* Project the stored quads and link visible packets into the ordering table */

uint32 sub_8003E21C(uint32 ordering_table, uint32 camera_matrix, uint32 variant)
{
    FUNCTION_MARKER(0x8003E21C, "SCUS_942.49");
    MATRIX translation;
    uint32 group;
    static const uint32 count_offsets[3] = {2, 0, 1};
    static const uint32 source_globals[3] = {0x80089DD8, 0x80089DE4, 0x80089DE8};
    static const uint32 source_strides[3] = {196, 176, 128};
    static const uint32 packet_strides[3] = {40, 36, 24};
    PushMatrix();
    translation.t[0] = 0;
    translation.t[1] = 0;
    translation.t[2] = 0;
    SetTransMatrix(&translation);
    variant &= 255;
    for (group = 0; group < 3; ++group)
    {
        uint32 header;
        uint32 count;
        uint32 source;
        uint32 index = 0;
        if (group == 1 && r_s16(camera_matrix + 14) < -3199)
            continue;
        header = r_u32(0x80089DE0);
        count = r_u8(header + count_offsets[group]);
        source = r_u32(source_globals[group]);
        if (!count)
            continue;
        do
        {
            SVECTOR vertices[3];
            sint32 screen[3];
            sint32 depths[3];
            sint32 depth;
            sint32 first_area;
            sint32 second_area;
            uint32 vertex;
            uint32 packet = source + 32 + variant * packet_strides[group];
            uint32 packed_xy;
            uint32 packed_z;
            for (vertex = 0; vertex < 3; ++vertex)
            {
                packed_xy = r_u32(source + vertex * 8);
                packed_z = r_u32(source + vertex * 8 + 4);
                vertices[vertex].vx = packed_xy;
                vertices[vertex].vy = packed_xy >> 16;
                vertices[vertex].vz = packed_z;
                vertices[vertex].pad = 0;
            }
            gte_project3_full_depth(vertices, screen, depths, 0);
            w_u32(packet + 8, screen[0]);
            w_u32(packet + (group == 2 ? 12 : 16), screen[1]);
            w_u32(packet + (group == 2 ? 16 : 24), screen[2]);
            AverageZ3(depths[0], depths[1], depths[2]);
            depth = depths[2] >> 2;
            first_area = NormalClip(screen[0], screen[1], screen[2]);
            packed_xy = r_u32(source + 24);
            packed_z = r_u32(source + 28);
            vertices[0].vx = packed_xy;
            vertices[0].vy = packed_xy >> 16;
            vertices[0].vz = packed_z;
            /* The second RTPT retains V1 and V2 from the first projection */
            gte_project3_full_depth(vertices, screen, depths, 0);
            second_area = NormalClip(screen[0], screen[1], screen[2]);
            if ((second_area <= 0 || first_area > 0) && depth > 0)
            {
                uint32 tag;
                uint32 head;
                w_u32(packet + (group == 2 ? 20 : 32), screen[0]);
                tag = r_u32(packet);
                head = r_u32(ordering_table);
                w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
                head = r_u32(ordering_table);
                w_u32(ordering_table, (head & 0xFF000000) | (packet & 0xFFFFFF));
            }
            header = r_u32(0x80089DE0);
            ++index;
            count = r_u8(header + count_offsets[group]);
            source += source_strides[group];
        } while (index < count);
    }
    PopMatrix();
    return 0;
}

/* Unverified decompiler-derived draft */
uint32 sub_80042250(uint32 player, uint32 target, uint32 packets, uint32 ordering_table)
{
    FUNCTION_MARKER(0x80042250, "SCUS_942.49");
    SVECTOR forward;
    SVECTOR side;
    SVECTOR origin;
    sint16 forward_x = r_s16(player + 1540);
    sint16 forward_z = r_s16(player + 1552);
    uint32 descriptor;
    sint32 count;
    uint32 team;
    uint32 index;
    /* producer bounds keep the horizontal squared norm below signed overflow */
    forward.vx = forward_x;
    forward.vy = 0;
    forward.vz = forward_z;
    forward.pad = 0;
    VectorNormalSS(&forward, &forward);
    side.vx = forward.vz;
    side.vy = 0;
    side.vz = -forward.vx;
    origin.vx = r_s16(player - 20);
    origin.vy = r_s16(player - 18);
    origin.vz = r_s16(player - 16);
    descriptor = r_u32(player + 3396);
    count = r_s32(0x800D340C);
    team = r_u16(descriptor + 20);
    if (count <= 0)
        return team;
    index = 0;
    do
    {
        uint32 object = r_u32(0x800D3418 + index * 4);
        uint32 packet;
        uint32 palette;
        uint32 forward_sum;
        uint32 side_sum;
        uint32 tag;
        uint32 head;
        sint32 dx, dy, dz;
        sint32 facing;
        sint32 x, y;
        sint32 squared;
        sint32 radius;
        uint8 flags;
        uint8 blue;
        if (object == player)
            goto next_object;
        descriptor = r_u32(object + 3396);
        if (r_u16(descriptor + 20) != team)
        {
            uint32 clock = sub_80039FC8();
            sint32 current_count = r_s32(0x800D340C);
            uint32 step;
            if (current_count)
                step = 8 / current_count;
            else
                step = 0xFFFFFFFF;
            if (((clock + index * step) >> 3) & 1)
                goto next_object;
        }
        dx = r_s16(object - 20);
        dy = r_s16(object - 18);
        dz = r_s16(object - 16);
        dx -= origin.vx;
        dy -= origin.vy;
        dz -= origin.vz;
        forward_sum = (uint32)forward.vx * dx;
        forward_sum += (uint32)forward.vy * dy;
        forward_sum += (uint32)forward.vz * dz;
        side_sum = (uint32)side.vx * dx;
        side_sum += (uint32)side.vy * dy;
        side_sum += (uint32)side.vz * dz;
        facing = -((sint32)(forward_sum + 2048) >> 12);
        x = sub_80015684((sint32)(side_sum + 2048) >> 12, 8, 12);
        y = sub_80015684(facing, 8, 12);
        squared = x * x + y * y;
        if (squared >= 485)
        {
            radius = SquareRoot0(squared);
            x = 22 * x / radius;
            y = 22 * y / radius;
        }
        packet = packets + index * 16 + 1468;
        flags = r_u8(packet + 7);
        if (object == target)
            flags &= 0xFD;
        else
            flags |= 2;
        w_u8(packet + 7, flags);
        palette = r_u32(object + 4040);
        w_u8(packet + 4, r_u8(palette));
        palette = r_u32(object + 4040);
        w_u8(packet + 5, r_u8(palette + 1));
        palette = r_u32(object + 4040);
        blue = r_u8(palette + 2);
        w_u16(packet + 8, x + 33);
        w_u16(packet + 10, y + 48);
        w_u8(packet + 6, blue);
        tag = r_u32(packet);
        head = r_u32(ordering_table);
        w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering_table);
        w_u32(ordering_table, (head & 0xFF000000) | (packet & 0xFFFFFF));
    next_object:
        count = r_s32(0x800D340C);
        ++index;
    } while ((sint32)index < count);
    return 0;
}

/* Unverified decompiler-derived draft */
/* Rounded low-word product used by the original ring vertices */
static sint16 ring_coordinate(sint32 value, sint32 scale)
{
    uint32 product = (uint32)value * (uint32)scale;
    return (sint32)(product + 2048) >> 12;
}

uint32 sub_800284D0(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view_matrix)
{
    SVECTOR vertices[4] = {0};
    uint32 colors[4], matrix[8];
    uint32 vertices_address = DRAFT_LOCAL_ADDRESS(vertices, sizeof(vertices));
    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(matrix, sizeof(matrix));
    sint32 outer, inner;
    uint32 index, result = 0;
    FUNCTION_MARKER(0x800284D0, "SCUS_942.49");
    r_s16(object - 20);
    r_s16(object - 18);
    r_s16(object - 16);
    outer = r_s16(object + 130);
    inner = (sint32)((uint32)r_s16(object + 142) * (uint32)outer + 2048) >> 12;
    for (index = 0; index < 4; ++index)
        colors[index] = r_u32(object + 0x10c);
    sub_8005B8D4();
    sub_8005B614(view_matrix, object + 0x114, matrix_address);
    sub_8005BD24(matrix_address);
    sub_8005BDB4(matrix_address);
    vertices[0].vx = ring_coordinate(r_s16(object), outer);
    vertices[0].vy = 0;
    vertices[0].vz = ring_coordinate(r_s16(object + 2), outer);
    vertices[2].vx = ring_coordinate(r_s16(object), inner);
    vertices[2].vy = -r_u16(object + 0x8c);
    vertices[2].vz = ring_coordinate(r_s16(object + 2), inner);
    for (index = 1; index <= 32; ++index)
    {
        uint32 point = object + (index & 31) * 4;
        uint32 texture;
        vertices[1].vx = ring_coordinate(r_s16(point), outer);
        vertices[1].vy = 0;
        vertices[1].vz = ring_coordinate(r_s16(point + 2), outer);
        vertices[3].vx = ring_coordinate(r_s16(point), inner);
        vertices[3].vy = -r_u16(object + 0x8c);
        vertices[3].vz = ring_coordinate(r_s16(point + 2), inner);
        texture = r_u32(object + 0x110);
        if (texture != 0)
        {
            texture = r_u32(object + 0x110);
            result = sub_8002A72C(vertices, colors[0], texture, ordering_table, cursor, 1, end, 200);
        }
        else
            result = sub_8002A940(vertices_address, colors, ordering_table, cursor, 1, end, 200);
        vertices[0].vx = vertices[1].vx;
        vertices[0].vy = vertices[1].vy;
        vertices[0].vz = vertices[1].vz;
        vertices[2].vx = vertices[3].vx;
        vertices[2].vy = vertices[3].vy;
        vertices[2].vz = vertices[3].vz;
    }
    sub_8005B978();
    return result;
}

/* Original SCUS_942.49 0x8001E8FC, complete MIPS and pseudocode reviewed */
uint32 sub_8001E8FC(uint32 box)
{
    FUNCTION_MARKER(0x8001E8FC, "SCUS_942.49");
    sint32 x = r_s16(box);
    sint32 y = r_s16(box + 10);
    sint32 z = r_s16(box + 12);
    w_u16(box + 16, x);
    w_u16(box + 18, y);
    w_u16(box + 20, z);
    x = r_s16(box + 8);
    y = r_s16(box + 10);
    z = r_s16(box + 12);
    w_u16(box + 24, x);
    w_u16(box + 26, y);
    w_u16(box + 28, z);
    x = r_s16(box + 8);
    z = r_s16(box + 4);
    w_u16(box + 32, x);
    y = r_s16(box + 10);
    w_u16(box + 36, z);
    w_u16(box + 34, y);
    x = r_s16(box);
    y = r_s16(box + 10);
    z = r_s16(box + 4);
    w_u16(box + 40, x);
    w_u16(box + 42, y);
    w_u16(box + 44, z);
    x = r_s16(box);
    y = r_s16(box + 2);
    z = r_s16(box + 12);
    w_u16(box + 72, x);
    w_u16(box + 74, y);
    w_u16(box + 76, z);
    x = r_s16(box + 8);
    y = r_s16(box + 2);
    z = r_s16(box + 12);
    w_u16(box + 64, x);
    w_u16(box + 66, y);
    w_u16(box + 68, z);
    x = r_s16(box + 8);
    y = r_s16(box + 2);
    z = r_s16(box + 4);
    w_u16(box + 56, x);
    w_u16(box + 58, y);
    w_u16(box + 60, z);
    x = r_s16(box);
    y = r_s16(box + 2);
    z = r_s16(box + 4);
    w_u16(box + 48, x);
    w_u16(box + 50, y);
    w_u16(box + 52, z);
    sint32 maximum_x = r_s16(box + 8);
    sint32 maximum_y = r_s16(box + 10);
    sint32 minimum_x = r_s16(box);
    sint32 maximum_z = r_s16(box + 12);
    sint32 minimum_y = r_s16(box + 2);
    sint32 minimum_z = r_s16(box + 4);
    w_u16(box + 80, maximum_x - minimum_x);
    w_u16(box + 82, maximum_y - minimum_y);
    w_u16(box + 84, maximum_z - minimum_z);
    uint32 face_offset = 88;
    uint32 record_offset = 0;
    uint32 table_offset = 0;
    uint32 cursor = box;
    uint32 end = box + 456;
    VECTOR left = {0};
    VECTOR right = {0};
    VECTOR normal = {0};
    uint32 more;
    do
    {
        uint32 face = box + face_offset;
        w_u16(cursor + 106, 4);
        w_u16(cursor + 122, -1);
        w_u16(cursor + 130, -1);
        w_u16(cursor + 114, 0);
        w_u16(cursor + 138, 1);
        for (uint32 vertex = 0; vertex < 4; ++vertex)
        {
            uint32 destination = face + 12 + 8 * vertex;
            uint32 index = r_u8(0x8007DF60 + table_offset + vertex);
            uint32 source = box + 16 + 8 * index;
            x = r_s16(source);
            y = r_s16(source + 2);
            z = r_s16(source + 4);
            w_u16(destination + 4, z);
            w_u16(destination, x);
            w_u16(destination + 2, y);
        }
        for (sint32 edge = 0; edge < 4; ++edge)
        {
            sint32 count = r_s16(box + record_offset + 106);
            sint32 next_index = count ? (edge + 1) % count : edge + 1;
            uint32 current = face + 12 + 8 * edge;
            uint32 next = face + 12 + 8 * next_index;
            sint32 current_x = r_s16(current);
            sint32 next_x = r_s16(next);
            sint32 next_y = r_s16(next + 2);
            sint32 next_z = r_s16(next + 4);
            sint32 current_y = r_s16(current + 2);
            sint32 current_z = r_s16(current + 4);
            uint32 direction = face + 44 + 8 * edge;
            w_u16(direction, next_x - current_x);
            w_u16(direction + 2, next_y - current_y);
            w_u16(direction + 4, next_z - current_z);
            uint32 sign_source = box + record_offset + 132 + 8 * edge;
            sint32 dx = r_s16(sign_source);
            sint32 dy = r_s16(sign_source + 2);
            sint32 dz = r_s16(sign_source + 4);
            w_u16(direction, (dx > 0) - (dx < 0));
            w_u16(direction + 2, (dy > 0) - (dy < 0));
            w_u16(direction + 4, (dz > 0) - (dz < 0));
        }
        left.vx = r_s16(face + 44);
        left.vy = r_s16(face + 46);
        left.vz = r_s16(face + 48);
        right.vx = r_s16(face + 52);
        right.vy = r_s16(face + 54);
        right.vz = r_s16(face + 56);
        OuterProduct0(&left, &right, &normal);
        sint32 normal_x = normal.vx;
        sint32 normal_y = normal.vy;
        sint32 normal_z = normal.vz;
        cursor += 76;
        w_u32(face, normal_x);
        more = (sint32)cursor < (sint32)end;
        w_u32(face + 4, normal_y);
        w_u32(face + 8, normal_z);
        face_offset += 76;
        record_offset += 76;
        table_offset += 4;
    } while (more);
    return more;
}

#undef v52
#undef v53

/* Original SCUS_942.49 0x8002EE68, complete MIPS and pseudocode reviewed */
uint32 sub_8002EE68(uint32 object)
{
    FUNCTION_MARKER(0x8002EE68, "SCUS_942.49");
    if (r_u16(object + 110))
    {
        if (r_u8(object + 321) == 1)
            sub_8002DF70(object);
        uint32 age = r_u32(object + 148) + 1;
        uint16 countdown = r_u16(object + 110) - 1;
        w_u16(object + 110, countdown);
        w_u32(object + 148, age);
        return countdown ? age : sub_8004A570(object);
    }
    uint32 radius = r_u16(object + 104);
    uint32 moving = sub_80026F98(object, object, radius, radius);
    sint32 x = r_s16(object + 8);
    sint32 y = r_s16(object + 10);
    sint32 z = r_s16(object + 12);
    w_u32(object + 136, x);
    w_u32(object + 140, y);
    w_u32(object + 144, z);
    if (!moving)
        return sub_8002DEA4(object);
    SVECTOR direction = {0};
    direction.vx = r_s16(object + 120);
    direction.vy = r_s16(object + 126);
    direction.vz = r_s16(object + 132);

    uint32 velocity[3];

    uint32 speed = r_u16(object + 112);
    sub_80013FB4(velocity, speed, &direction.vx);
    w_u16(object + 16, velocity[0]);
    w_u16(object + 18, velocity[1]);
    w_u16(object + 20, velocity[2]);
    uint32 target = r_u32(object + 164);
    if (target && !sub_800470DC(target))
        target = 0;
    SVECTOR correction = {0};
    if (target)
    {
        sint32 target_x = r_s16(target - 20);
        sint32 target_y = r_s16(target - 18);
        sint32 target_z = r_s16(target - 16);
        uint32 delta[3];
        delta[0] = target_x - r_u32(object + 136);
        delta[1] = target_y - r_u32(object + 140);
        delta[2] = target_z - r_u32(object + 144);
        /* Retain the original reads of the unused matrix column */
        r_s16(object + 118);
        r_s16(object + 124);
        r_s16(object + 130);
        sint32 basis_x = r_s16(object + 116);
        sint32 basis_y = r_s16(object + 122);
        sint32 basis_z = r_s16(object + 128);
        (void)basis_y;
        sint32 limit = r_u16(object + 108);
        uint32 product_x = delta[0] * basis_x;
        uint32 product_z = delta[2] * basis_z;
        sint32 dot = (sint32)(product_x + product_z) >> 12;
        SVECTOR steering = {0};
        if (dot < 0)
        {
            sint32 magnitude = -dot;
            if (magnitude > limit)
                magnitude = limit;
            steering.vx = -magnitude;
        }
        else
            steering.vx = dot > limit ? limit : dot;
        uint32 steering_address = draft_local_address(&steering, sizeof(steering));
        uint32 correction_address = draft_local_address(&correction, sizeof(correction));
        sub_8005BB84(object + 116, steering_address, correction_address);
        correction.vy += r_u16(0x80089D08);
    }
    else
        correction.vy = r_u16(0x80089D08);
    velocity[0] = direction.vx + correction.vx;
    velocity[1] = direction.vy + correction.vy;
    velocity[2] = direction.vz + correction.vz;
    uint32 normalized[3];
    VectorNormal((VECTOR *)velocity, (VECTOR *)normalized);
    w_u16(object + 120, normalized[0]);
    w_u16(object + 126, normalized[1]);
    w_u16(object + 132, normalized[2]);
    if (normalized[0] && normalized[2])
    {
        w_u16(object + 122, 0);
        w_u16(object + 116, normalized[2]);
        w_u16(object + 128, 0 - normalized[0]);
    }
    sub_800150FC((MATRIX *)psx_addr(object + 116, 18), 2, 0);
    if (r_u8(object + 321))
        sub_8002DF70(object);
    uint32 age = r_u32(object + 148) + 1;
    uint32 lifetime = r_u32(object + 152);
    w_u32(object + 148, age);
    if (lifetime < age)
    {
        w_u32(object + 68, 0);
        return sub_8002DEA4(object);
    }
    return age;
}

/* Unverified decompiler-derived draft */
uint32 sub_80034890(uint32 object)
{
    FUNCTION_MARKER(0x80034890, "SCUS_942.49");
    uint32 owner = r_u32(object);
    if (owner)
    {
        sint16 x = r_s16(owner - 20);
        sint16 y = r_s16(owner - 18);
        sint16 z = r_s16(owner - 16);
        w_u16(object - 20, x);
        w_u16(object - 18, y);
        w_u16(object - 16, z);
        if (!sub_800470DC(r_u32(object)))
            return sub_8004A570(object);
    }
    else
        w_u32(0x80089838, (sub_80039FD4() & 3) == 3);
    sint16 origin_x = r_s16(object - 20);
    sint16 origin_y = r_s16(object - 18);
    sint16 origin_z = r_s16(object - 16);
    sint32 count = r_s32(0x800D340C);
    for (uint32 index = 0; (sint32)index < count; ++index)
    {
        uint32 vehicle = r_u32(0x800D3418 + (index << 2));
        owner = r_u32(object);
        if (vehicle != owner)
        {
            sint16 x = r_s16(vehicle - 20);
            sint16 y = r_s16(vehicle - 18);
            sint16 z = r_s16(vehicle - 16);
            sint32 distance = sub_80015764(x - origin_x, y - origin_y, z - origin_z);
            uint32 slot_index;
            uint32 index_address = draft_local_address(&slot_index, sizeof(slot_index));
            uint32 beam = sub_80034844(object, vehicle, index_address);
            sint32 radius = r_s32(object + 112);
            if (distance >= radius)
            {
                if (beam)
                {
                    if (r_u16(object + 156) < 2)
                    {
                        uint32 child = r_u32(object + 40 + (slot_index << 2));
                        w_u32(child + 68, 0);
                    }
                    else
                    {
                        sub_8004A570(beam);
                        w_u32(object + 40 + (slot_index << 2), 0);
                        uint32 remaining = r_u16(object + 156) - 1;
                        w_u16(object + 156, remaining);
                    }
                }
            }
            else if (!beam)
            {
                owner = r_u32(object);
                if (owner || origin_y < y)
                {
                    uint32 available = sub_800347F8(object);
                    if (available == 0xFFFFFFFF)
                        return sub_8004A570(object);
                    uint32 slot = object + 40 + (available << 2);
                    uint32 child = r_u32(slot);
                    if (child)
                        w_u32(child + 68, vehicle);
                    else
                    {
                        uint32 mode = r_u32(object + 120);
                        child = sub_8004A294(24, object, vehicle, mode);
                        w_u32(slot, child);
                        uint32 attached = r_u16(object + 156) + 1;
                        w_u16(object + 156, attached);
                    }
                    uint32 force_y = r_u32(object + 116);
                    uint32 force[3];
                    force[0] = 0;
                    force[2] = 0;
                    force[1] = force_y;

                    sub_80033D4C(vehicle, force);
                }
            }
        }
        count = r_s32(0x800D340C);
    }
    uint16 animation_tick = r_u16(object + 162) + 1;
    w_u16(object + 162, animation_tick);
    if (animation_tick >= 3)
    {
        uint32 frame = r_u16(object + 160);
        uint32 animation = r_u32(object + 164);
        uint16 next_frame = frame + 1;
        w_u16(object + 160, next_frame);
        sint32 frame_count = r_s16(animation);
        if (next_frame >= frame_count)
            w_u16(object + 160, 0);
        w_u16(object + 162, 0);
    }
    uint32 phase = r_u16(object + 158);
    uint16 next_phase = phase + 256;
    w_u16(object + 158, next_phase);
    if (next_phase >= 4097)
        w_u16(object + 158, phase - 3840);
    uint32 age = r_u32(object + 108);
    sint32 lifetime = r_s32(object + 104);
    ++age;
    w_u32(object + 108, age);
    if (lifetime < (sint32)age)
        return sub_8004A570(object);
    return age;
}

/* Unverified decompiler-derived draft */
uint32 sub_800267F0(uint32 object)
{
    FUNCTION_MARKER(0x800267F0, "SCUS_942.49");
    uint32 kind = r_u32(object + 3928);
    uint32 row = 0x8008A3E8;
    uint32 resource;
    uint32 count;
    for (count = 0; count < 16; ++count, row += 8)
    {
        if (r_u32(row) == kind)
            break;
    }
    /* initialized stage loading publishes every constructor kind */
    XASSERT(count < 16);
    resource = r_u32(row + 4);
    uint32 transform;
    switch (r_u32(object + 3928))
    {
        case 0:
            transform = 0x8002647C;
            break;
        case 1:
            transform = 0x800264E8;
            break;
        case 3:
            transform = 0x80026554;
            break;
        case 5:
            transform = 0x800265C0;
            break;
        case 7:
            transform = 0x8002662C;
            break;
        case 8:
            transform = 0x800266B4;
            break;
        case 11:
            transform = 0x800266D8;
            break;
        case 14:
            transform = 0x80026760;
            break;
        default:
            transform = 0;
            break;
    }
    w_u32(object + 48, transform);
    w_u32(object + 60, 3072);
    w_u32(object + 52, 0);
    for (uint32 level = 0; level < 3; ++level)
    {
        uint32 slot = object + level * 4;
        uint32 offset = r_u32(resource + level * 4 + 4);
        uint32 next_offset = r_u32(resource + level * 4 + 8);
        uint32 selected_level = level;
        if (offset == next_offset)
        {
            uint32 entry = resource + level * 4;
            do
            {
                entry -= 4;
                offset = r_u32(entry + 4);
                next_offset = r_u32(entry + 8);
                --selected_level;
            } while (offset == next_offset);
        }
        offset = r_u32(resource + (selected_level << 2) + 4);
        uint32 chunk = resource + offset;
        uint32 model_offset = r_u32(chunk);
        uint32 model = chunk + model_offset;
        w_u32(slot, model);
        uint32 group_count = r_u32(model);
        uint32 faces = model + group_count * 24 + 36;
        w_u32(slot + 12, faces);
        uint32 face_count = r_u32(model + 4);
        w_u32(slot + 24, faces + face_count * 20);
        uint32 texture_offset = r_u32(chunk + 4);
        model = r_u32(slot);
        w_u32(slot + 36, chunk + texture_offset);
        if (r_s32(model) > 0)
        {
            sint32 group_index = 0;
            uint32 group_offset = 36;
            do
            {
                model = r_u32(slot);
                uint32 group = model + group_offset;
                if (!r_u8(group + 22))
                {
                    sint32 sum_x = 0;
                    sint32 sum_y = 0;
                    sint32 sum_z = 0;
                    sint32 first_vertex = r_s16(group + 4);
                    uint32 vertices = r_u32(slot + 24);
                    sint32 vertex_count = r_s16(group + 6);
                    uint32 vertex = vertices + ((uint32)first_vertex << 3);
                    if (vertex_count > 0)
                    {
                        sint32 vertex_index = 0;
                        do
                        {
                            sint32 x = r_s16(vertex);
                            sint32 y = r_s16(vertex + 2);
                            sint32 z = r_s16(vertex + 4);
                            /* at most 32767 signed halfwords contribute to each sum */
                            sum_x += x;
                            sum_y += y;
                            sum_z += z;
                            vertex_count = r_s16(group + 6);
                            ++vertex_index;
                            vertex += 8;
                            if (vertex_index >= vertex_count)
                                break;
                        } while (1);
                    }
                    sint32 divisor = r_s16(group + 6);
                    sint32 center_x = divisor ? sum_x / divisor : (sum_x < 0 ? 1 : -1);
                    divisor = r_s16(group + 6);
                    sint32 center_y = divisor ? sum_y / divisor : (sum_y < 0 ? 1 : -1);
                    divisor = r_s16(group + 6);
                    sint32 center_z = divisor ? sum_z / divisor : (sum_z < 0 ? 1 : -1);
                    w_u16(group + 16, center_x);
                    w_u16(group + 18, center_y);
                    w_u16(group + 20, center_z);
                }
                model = r_u32(object + level * 4);
                sint32 current_group_count = r_s32(model);
                ++group_index;
                group_offset += 24;
                if (group_index >= current_group_count)
                    break;
            } while (1);
        }
    }
    return 0;
}

/* Unverified decompiler-derived draft */
uint32 sub_80041C94(uint32 frame)
{
    FUNCTION_MARKER(0x80041C94, "SCUS_942.49");
    uint32 player;
    uint32 selection;
    uint32 table;
    uint32 count;
    uint32 index;
    uint32 packet;
    uint32 tag;
    uint32 head;
    uint32 head_word;
    uint32 result;
    uint8 color;
    if (r_u32(0x800D2F20))
        sub_8004D838(frame);
    sub_80046694(frame);
    if ((r_u32(0x8007EA0C) >> 6) & 1)
    {
        if (r_u32(0x800D2F18) == 2)
        {
            uint32 text_y = r_u16(0x80089E02) - 30;
            sub_80049284(0x8008983C, 0x8007F004, 160, text_y, frame, frame + 88, 22, 128, 128, 128, 3, 2);
        }
        if (r_u32(0x800D2F18) == 1 && !r_u32(0x800D2F20))
            sub_80049284(0x80088230, 0x8007F004, 160, 108, frame, frame + 88, 22, 128, 128, 128, 3, 2);
    }
    player = r_u32(0x800D2E88) - 1;
    selection = r_u32(0x800D2EFC + player * 4);
    table = r_u32(0x8007E894 + player * 4);
    count = r_u8(table + selection * 72 + 6);
    index = 0;
    if (count)
    {
        do
        {
            packet = frame + 0x20A40 + index * 16;
            tag = r_u32(packet);
            head = r_u32(frame + 88);
            w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(frame + 88);
            w_u32(frame + 88, (head & 0xFF000000) | (packet & 0xFFFFFF));
            player = r_u32(0x800D2E88) - 1;
            selection = r_u32(0x800D2EFC + player * 4);
            table = r_u32(0x8007E894 + player * 4);
            count = r_u8(table + selection * 72 + 6);
            ++index;
        } while (index < count);
    }
    result = r_u32(0x80089838);
    if (!result)
        return result;
    packet = frame + 0x20A80 + (result << 4);
    color = r_u8(0x80089D20);
    w_u8(packet + 4, color);
    index = r_u32(0x80089838);
    color = r_u8(0x80089D21);
    packet = frame + 0x20A80 + (index << 4);
    w_u8(packet + 5, color);
    index = r_u32(0x80089838);
    color = r_u8(0x80089D22);
    packet = frame + 0x20A80 + (index << 4);
    w_u8(packet + 6, color);
    index = r_u32(0x80089838);
    head = r_u32(frame + 88);
    packet = frame + 0x20A80 + (index << 4);
    tag = r_u32(packet);
    w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(frame + 88);
    head_word = (head & 0xFF000000) | (packet & 0xFFFFFF);
    w_u32(frame + 88, head_word);
    packet = frame + 0x20AA0;
    tag = r_u32(packet);
    w_u32(packet, (tag & 0xFF000000) | (head_word & 0xFFFFFF));
    head = r_u32(frame + 88);
    result = (head & 0xFF000000) | (packet & 0xFFFFFF);
    w_u32(frame + 88, result);
    return result;
}
