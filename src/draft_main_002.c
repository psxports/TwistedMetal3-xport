#include "game_draft_signatures.h"

/* Unverified drafts, pending guest buffers and original ABI integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_800676CC DRAFT_U32(0x800676CCu)
#define dword_800678D0 DRAFT_U32(0x800678D0u)
#define dword_80089C98 DRAFT_U32(0x80089C98u)
#define dword_80089CB0 DRAFT_U32(0x80089CB0u)
#define word_80089E00 DRAFT_U16(0x80089E00u)
#define dword_80089CC0 DRAFT_U32(0x80089CC0u)
#define dword_8007BC04 DRAFT_U32(0x8007BC04u)
#define dword_8007BC44 DRAFT_U32(0x8007BC44u)
#define dword_80089828 DRAFT_U32(0x80089828u)
#define dword_80089DD0 DRAFT_U32(0x80089DD0u)
#define dword_80089D14 DRAFT_U32(0x80089D14u)
#define dword_80089EF0 DRAFT_U32(0x80089EF0u)
#define dword_80089EF4 DRAFT_U32(0x80089EF4u)
#define dword_80089EF8 DRAFT_U32(0x80089EF8u)
#define dword_80089EFC DRAFT_U32(0x80089EFCu)
#define dword_80089F00 DRAFT_U32(0x80089F00u)
#define dword_80089F04 DRAFT_U32(0x80089F04u)
#define dword_80089F08 DRAFT_U32(0x80089F08u)
#define dword_800896A0 DRAFT_U32(0x800896A0u)
#define dword_80089898 DRAFT_U32(0x80089898u)
#define dword_80089C00 DRAFT_U32(0x80089C00u)

/* Unverified decompiler-derived draft */
uint32 sub_80010B1C(uint32 ordering_table, uint32 packet_begin, uint32 ordering_count, uint32 packet_end, sint32 face_budget, uint32 view)
{
    FUNCTION_MARKER(0x80010B1Cu, "SCUS_942.49");

    uint32 projected_address, vertex_cursor;
    sint32 second_winding, first_winding;
    sint16 direction_x;
    sint16 direction_z;
    uint32 ordering_base;
    uint32 packet;
    sint32 last_bucket;
    sint32 heading_z;
    sint32 heading_angle;
    uint32 view_lists;
    sint32 second_list_count;
    sint16 third_list_count;
    sint16 fourth_list_count;
    sint32 origin_cell_x;
    sint32 origin_cell_z;
    uint32 list_index;
    uint32 list_entry;
    sint32 entries_left;
    sint32 packed_cell_x;
    uint32 uv_variant_offset;
    sint32 cell_x;
    sint32 cell_z;
    sint32 cell_row_limit;
    sint32 cell_column_offset;
    uint32 cell_row_offset;
    sint32 cell_index;
    uint32 cell_record;
    uint32 node;
    uint32 mesh;
    uint8 mesh_face_count;
    sint32 allowed_faces;
    sint32 faces_left;
    uint32 vertices;
    uint32 projected_output;
    uint32 depth_output;
    uint32 flags_output;
    sint32 vertices_left;
    uint32 projection_limit;
    sint32 second_outside;
    sint32 third_outside;
    sint32 last_second_outside;
    sint32 last_third_outside;
    uint32 projected_base;
    uint32 depth_base;
    uint32 flags_base;
    uint32 face;
    sint32 primitive_code;
    sint32 face_stride;
    sint32 gouraud_quad_index0;
    sint32 gouraud_quad_index1;
    sint32 gouraud_quad_index2;
    sint32 gouraud_quad_index3;
    sint32 gouraud_quad_offset0;
    sint32 gouraud_quad_offset1;
    sint32 gouraud_quad_offset2;
    sint32 gouraud_quad_offset3;
    uint32 gouraud_quad_uv;
    uint32 gouraud_quad_uv_word1;
    sint32 gouraud_quad_depth;
    sint32 gouraud_quad_bucket_delta;
    sint32 bucket_index;
    uint32 gouraud_quad_color1;
    uint32 gouraud_quad_color2;
    uint32 gouraud_quad_color3;
    uint32 packet_bytes;
    uint32 ordering_slot;
    sint32 has_next_list;
    sint32 flat_quad_index0;
    sint32 flat_quad_index1;
    sint32 flat_quad_index2;
    sint32 flat_quad_index3;
    sint32 flat_quad_offset0;
    sint32 flat_quad_offset1;
    sint32 flat_quad_offset2;
    sint32 flat_quad_offset3;
    uint32 flat_quad_uv;
    uint32 flat_quad_uv_word1;
    sint32 flat_quad_depth;
    sint32 flat_quad_bucket_delta;
    sint32 gouraud_triangle_index0;
    sint32 gouraud_triangle_index1;
    sint32 gouraud_triangle_index2;
    sint32 gouraud_triangle_offset0;
    sint32 gouraud_triangle_offset1;
    sint32 gouraud_triangle_offset2;
    uint32 gouraud_triangle_uv;
    uint32 gouraud_triangle_uv_word1;
    sint32 gouraud_triangle_depth;
    sint32 gouraud_triangle_bucket_delta;
    uint32 gouraud_triangle_color1;
    uint32 gouraud_triangle_color2;
    sint32 flat_triangle_index0;
    sint32 flat_triangle_index1;
    sint32 flat_triangle_index2;
    sint32 flat_triangle_offset0;
    sint32 flat_triangle_offset1;
    sint32 flat_triangle_offset2;
    uint32 flat_triangle_uv;
    uint32 flat_triangle_uv_word1;
    sint32 flat_triangle_depth;
    sint32 flat_triangle_bucket_delta;
    uint32 list_addresses[4];
    sint16 list_counts[4];
    uint32 callback_packet;
    sint16 first_list_count;

    last_bucket = (sint32)ordering_count - 1;
    direction_x = r_s16(view + 72);
    direction_z = r_s16(view + 76);
    w_u16(0x1f800002u, 0);
    w_u16(0x1f800000u, -direction_x);
    w_u16(0x1f800004u, direction_z);
    VectorNormalSS((SVECTOR *)psx_addr(528482304, sizeof(SVECTOR)), (SVECTOR *)psx_addr(528482304, sizeof(SVECTOR)));
    ordering_base = ordering_table;
    packet = packet_begin;
    heading_z = (r_s16(0x1f800004u) + 8) >> 4;
    if (heading_z - 256 <= 0)
    {
        if (heading_z + 256 < 0)
            heading_z = -256;
    }
    else
    {
        heading_z = 256;
    }
    heading_angle = r_s8(0x800677CCu + heading_z);
    if (r_s16(0x1f800000u) < 0)
        heading_angle = 256 - heading_angle;
    view_lists = 0x800678D0u + 1288u * (((uint32)(heading_angle + 2) >> 2) & 0x3Fu);
    first_list_count = r_s16(view_lists + 0x500);
    second_list_count = r_s16(view_lists + 0x502);
    third_list_count = r_s16(view_lists + 0x502);
    fourth_list_count = r_s16(view_lists + 0x504);

    origin_cell_x = (r_s32(view + 48) >> 10) + 32;
    origin_cell_z = (r_s32(view + 56) >> 10) + 32;
    list_addresses[0] = view_lists;
    list_addresses[1] = view_lists + 2u * (uint32)(sint32)first_list_count;
    list_addresses[2] = list_addresses[1];
    list_addresses[3] = list_addresses[1] + 2u * (uint32)second_list_count;
    list_counts[0] = first_list_count;
    list_counts[1] = second_list_count;
    list_counts[2] = third_list_count;
    list_counts[3] = fourth_list_count;
    list_index = 0;
LABEL_8:
    list_entry = list_addresses[list_index];
    entries_left = list_counts[list_index];
    while (1)
    {
        packed_cell_x = r_s8(list_entry);
        uv_variant_offset = 12 * (packed_cell_x & 1);
        cell_x = (packed_cell_x >> 1) + origin_cell_x;
        cell_z = r_s8(list_entry + 1u) + origin_cell_z;
        uint32 cell_table = r_u32(0x80089C98);
        if (cell_x >= 0)
        {
            cell_row_limit = cell_z - 64;
            if (cell_x - 64 < 0)
            {
                cell_column_offset = 2 * cell_x;
                if (cell_z >= 0)
                {
                    cell_row_offset = (uint32)cell_z << 7;
                    if (cell_row_limit < 0)
                    {
                        cell_index = r_u16(cell_table + cell_column_offset + cell_row_offset);
                        if (cell_index != 0xFFFF)
                        {
                            cell_record = cell_table + 56 * cell_index + 10300;
                            node = r_u32(cell_record + 12);
                            if (list_index != 2)
                            {
                                callback_packet = packet;
                                if (node)
                                {
                                    do
                                    {
                                        uint32 render_callback = r_u32(node + 44u);
                                        draft_indirect(render_callback, 5u, node + 48u, ordering_base, &callback_packet, packet_end, view + 0x3Cu);
                                        node = r_u32(node + 12);
                                    } while (node);
                                    packet = callback_packet;
                                }
                            }
                            mesh = cell_record + 8 * (list_index >> 1);
                            mesh_face_count = r_u8(mesh + 41);
                            if (mesh_face_count)
                                break;
                        }
                    }
                }
            }
        }
    LABEL_42:
        --entries_left;
        list_entry += 2u;
        if (entries_left <= 0)
        {
            has_next_list = list_index < 3u;
            ++list_index;
            if (!has_next_list)
                return (uint32)face_budget;
            goto LABEL_8;
        }
    }
    allowed_faces = face_budget < mesh_face_count ? face_budget : mesh_face_count;
    faces_left = (sint32)(packet_end - packet) >> 6;
    if (faces_left > allowed_faces)
        faces_left = allowed_faces;
    if (faces_left)
    {
        uint32 first_vertex = r_u16(mesh + 42);
        uint32 vertex_base = r_u32(0x80089CB0);
        vertices = vertex_base + 8u * first_vertex;
        uint8 vertex_count = r_u8(mesh + 40);
        vertex_cursor = vertices;
        projected_output = 528482304;
        depth_output = 528482608;
        flags_output = 528482912;
        draft_gte_write_data(0u, r_u32(vertex_cursor + 0u));
        draft_gte_write_data(1u, r_u32(vertex_cursor + 4u));
        draft_gte_write_data(2u, r_u32(vertex_cursor + 8u));
        draft_gte_write_data(3u, r_u32(vertex_cursor + 12u));
        draft_gte_write_data(4u, r_u32(vertex_cursor + 16u));
        draft_gte_write_data(5u, r_u32(vertex_cursor + 20u));
        vertices_left = vertex_count - 3;
        vertex_cursor = vertices + 24;
        draft_gte_command(0x280030u);
        projection_limit = r_u16(0x80089E00);
        if (vertices_left <= 0)
            goto LABEL_24;
        w_u32(projected_output + 0u, draft_gte_read_data(12u));
        w_u32(projected_output + 4u, draft_gte_read_data(13u));
        w_u32(projected_output + 8u, draft_gte_read_data(14u));
        w_u32(depth_output + 0u, draft_gte_read_data(17u));
        w_u32(depth_output + 4u, draft_gte_read_data(18u));
        w_u32(depth_output + 8u, draft_gte_read_data(19u));
        do
        {
            draft_gte_write_data(0u, r_u32(vertex_cursor + 0u));
            draft_gte_write_data(1u, r_u32(vertex_cursor + 4u));
            draft_gte_write_data(2u, r_u32(vertex_cursor + 8u));
            draft_gte_write_data(3u, r_u32(vertex_cursor + 12u));
            draft_gte_write_data(4u, r_u32(vertex_cursor + 16u));
            draft_gte_write_data(5u, r_u32(vertex_cursor + 20u));
            vertices_left -= 3;
            vertex_cursor += 24;
            draft_gte_command(0x280030u);
            uint16 first_x = r_u16(projected_output);
            uint16 second_x = r_u16(projected_output + 4);
            uint16 third_x = r_u16(projected_output + 8);
            second_outside = projection_limit < second_x;
            third_outside = projection_limit < third_x;
            w_u8(flags_output, projection_limit < first_x);
            w_u8(flags_output + 1, second_outside);
            w_u8(flags_output + 2, third_outside);
            flags_output += 3;
            projected_output += 12;
            depth_output += 12;
        LABEL_24:
            w_u32(projected_output + 0u, draft_gte_read_data(12u));
            w_u32(projected_output + 4u, draft_gte_read_data(13u));
            w_u32(projected_output + 8u, draft_gte_read_data(14u));
            w_u32(depth_output + 0u, draft_gte_read_data(17u));
            w_u32(depth_output + 4u, draft_gte_read_data(18u));
            w_u32(depth_output + 8u, draft_gte_read_data(19u));
        } while (vertices_left > 0);
        uint16 first_x = r_u16(projected_output);
        uint16 second_x = r_u16(projected_output + 4);
        uint16 third_x = r_u16(projected_output + 8);
        last_second_outside = projection_limit < second_x;
        last_third_outside = projection_limit < third_x;
        w_u8(flags_output, projection_limit < first_x);
        w_u8(flags_output + 1, last_second_outside);
        w_u8(flags_output + 2, last_third_outside);
        projected_base = 528482304;
        depth_base = 528482608;
        flags_base = 528482912;
        uint32 face_offset = r_u32(mesh + 44);
        uint32 face_base = r_u32(0x80089CC0);
        face = face_base + face_offset;
        while (1)
        {
            primitive_code = r_u8(face + 3);
            face_stride = 24;
            if (primitive_code != 60)
                break;
            gouraud_quad_index0 = r_s8(face + 4);
            gouraud_quad_index1 = r_s8(face + 5);
            gouraud_quad_index2 = r_s8(face + 6);
            gouraud_quad_index3 = r_s8(face + 7);
            {
                sint8 first = r_s8(flags_base + gouraud_quad_index0);
                sint8 second = r_s8(flags_base + gouraud_quad_index1);
                if (first)
                {
                    sint8 third = r_s8(flags_base + gouraud_quad_index2);
                    if (second)
                    {
                        sint8 fourth = r_s8(flags_base + gouraud_quad_index3);
                        if (third && fourth)
                            goto LABEL_41;
                    }
                }
            }
            gouraud_quad_offset0 = 4 * gouraud_quad_index0;
            gouraud_quad_offset1 = 4 * gouraud_quad_index1;
            gouraud_quad_offset2 = 4 * gouraud_quad_index2;
            gouraud_quad_offset3 = 4 * gouraud_quad_index3;
            projected_address = projected_base + gouraud_quad_offset0;
            draft_gte_write_data(12u, r_u32(projected_address + 0u));
            projected_address = projected_base + gouraud_quad_offset1;
            draft_gte_write_data(13u, r_u32(projected_address + 0u));
            projected_address = projected_base + gouraud_quad_offset2;
            draft_gte_write_data(14u, r_u32(projected_address + 0u));
            sint8 enabled = r_s8(face + 19);
            gouraud_quad_uv = r_u32(face + 20) + uv_variant_offset;
            draft_gte_command(0x1400006u);
            if (!enabled)
                goto LABEL_41;
            uint32 first_uv = r_u32(gouraud_quad_uv);
            gouraud_quad_uv_word1 = r_u32(gouraud_quad_uv + 4);
            w_u32(packet + 12, first_uv);
            w_u32(packet + 24, gouraud_quad_uv_word1);
            w_u32(packet + 8u, draft_gte_read_data(12u));
            w_u32(packet + 20u, draft_gte_read_data(13u));
            w_u32(packet + 32u, draft_gte_read_data(14u));
            first_winding = (sint32)draft_gte_read_data(24u);
            projected_address = projected_base + gouraud_quad_offset3;
            draft_gte_write_data(12u, r_u32(projected_address + 0u));
            sint16 third_uv = r_s16(gouraud_quad_uv + 8);
            sint16 fourth_uv = r_s16(gouraud_quad_uv + 10);
            w_u16(packet + 36, third_uv);
            w_u16(packet + 48, fourth_uv);
            draft_gte_command(0x1400006u);
            sint32 first_depth = r_s32(depth_base + gouraud_quad_offset0);
            sint32 second_depth = r_s32(depth_base + gouraud_quad_offset1);
            sint32 third_depth = r_s32(depth_base + gouraud_quad_offset2);
            sint32 fourth_depth = r_s32(depth_base + gouraud_quad_offset3);
            gouraud_quad_depth = (first_depth + second_depth + third_depth + fourth_depth) >> 4;
            second_winding = (sint32)draft_gte_read_data(24u);
            sint8 two_sided = r_s8(face + 15);
            if (gouraud_quad_depth <= 0 || second_winding > 0 && first_winding <= 0 && !two_sided)
                goto LABEL_41;
            gouraud_quad_bucket_delta = gouraud_quad_depth + r_u8(face + 11) - last_bucket;
            bucket_index = (gouraud_quad_bucket_delta & (gouraud_quad_bucket_delta >> 31)) + last_bucket;
            if (gouraud_quad_depth >= 320 || (sint32)(packet + 368u) >= (sint32)packet_end)
            {
                w_u32(packet + 44u, draft_gte_read_data(12u));
                uint32 first_color = r_u32(face);
                gouraud_quad_color1 = r_u32(face + 8);
                gouraud_quad_color2 = r_u32(face + 12);
                gouraud_quad_color3 = r_u32(face + 16);
                w_u32(packet + 4, first_color);
                w_u32(packet + 16, gouraud_quad_color1);
                w_u32(packet + 28, gouraud_quad_color2);
                w_u32(packet + 40, gouraud_quad_color3);
                packet_bytes = 52;
            LABEL_40:
                ordering_slot = 4 * bucket_index + ordering_base;
                --face_budget;
                w_u32(packet, ((packet_bytes - 4u) << 22) | (r_u32(ordering_slot) & 0xFFFFFFu));
                w_u32(ordering_slot, packet & 0xFFFFFF);
                packet += packet_bytes;
                goto LABEL_41;
            }
            packet = sub_800115C4(face, vertices, packet, 4 * bucket_index + ordering_base);
            face_stride = 24;
            sint32 packet_capacity = (sint32)(packet_end - packet) >> 6;
            if (faces_left > packet_capacity)
                faces_left = packet_capacity;
            --face_budget;
        LABEL_41:
            --faces_left;
            face += face_stride;
            if (faces_left <= 0)
                goto LABEL_42;
        }
        face_stride = 16;
        if (primitive_code == 44)
        {
            flat_quad_index0 = r_s8(face + 4);
            flat_quad_index1 = r_s8(face + 5);
            flat_quad_index2 = r_s8(face + 6);
            flat_quad_index3 = r_s8(face + 7);
            {
                sint8 first = r_s8(flags_base + flat_quad_index0);
                sint8 second = r_s8(flags_base + flat_quad_index1);
                if (first)
                {
                    sint8 third = r_s8(flags_base + flat_quad_index2);
                    if (second)
                    {
                        sint8 fourth = r_s8(flags_base + flat_quad_index3);
                        if (third && fourth)
                            goto LABEL_41;
                    }
                }
            }
            flat_quad_offset0 = 4 * flat_quad_index0;
            flat_quad_offset1 = 4 * flat_quad_index1;
            flat_quad_offset2 = 4 * flat_quad_index2;
            flat_quad_offset3 = 4 * flat_quad_index3;
            projected_address = projected_base + flat_quad_offset0;
            draft_gte_write_data(12u, r_u32(projected_address + 0u));
            projected_address = projected_base + flat_quad_offset1;
            draft_gte_write_data(13u, r_u32(projected_address + 0u));
            projected_address = projected_base + flat_quad_offset2;
            draft_gte_write_data(14u, r_u32(projected_address + 0u));
            sint8 enabled = r_s8(face + 10);
            flat_quad_uv = r_u32(face + 12) + uv_variant_offset;
            draft_gte_command(0x1400006u);
            if (!enabled)
                goto LABEL_41;
            uint32 first_uv = r_u32(flat_quad_uv);
            flat_quad_uv_word1 = r_u32(flat_quad_uv + 4);
            w_u32(packet + 12, first_uv);
            w_u32(packet + 20, flat_quad_uv_word1);
            w_u32(packet + 8u, draft_gte_read_data(12u));
            w_u32(packet + 16u, draft_gte_read_data(13u));
            w_u32(packet + 24u, draft_gte_read_data(14u));
            first_winding = (sint32)draft_gte_read_data(24u);
            projected_address = projected_base + flat_quad_offset3;
            draft_gte_write_data(12u, r_u32(projected_address + 0u));
            sint16 third_uv = r_s16(flat_quad_uv + 8);
            sint16 fourth_uv = r_s16(flat_quad_uv + 10);
            w_u16(packet + 28, third_uv);
            w_u16(packet + 36, fourth_uv);
            draft_gte_command(0x1400006u);
            sint32 first_depth = r_s32(depth_base + flat_quad_offset0);
            sint32 second_depth = r_s32(depth_base + flat_quad_offset1);
            sint32 third_depth = r_s32(depth_base + flat_quad_offset2);
            sint32 fourth_depth = r_s32(depth_base + flat_quad_offset3);
            flat_quad_depth = (first_depth + second_depth + third_depth + fourth_depth) >> 4;
            second_winding = (sint32)draft_gte_read_data(24u);
            sint8 two_sided = r_s8(face + 9);
            if (flat_quad_depth <= 0 || second_winding > 0 && first_winding <= 0 && !two_sided)
                goto LABEL_41;
            flat_quad_bucket_delta = flat_quad_depth + r_u8(face + 8) - last_bucket;
            bucket_index = (flat_quad_bucket_delta & (flat_quad_bucket_delta >> 31)) + last_bucket;
            if (flat_quad_depth < 320 && (sint32)(packet + 288u) < (sint32)packet_end)
            {
                packet = sub_80011D5C(face, vertices, packet, 4 * bucket_index + ordering_base);
                face_stride = 16;
                sint32 packet_capacity = (sint32)(packet_end - packet) >> 6;
                if (faces_left > packet_capacity)
                    faces_left = packet_capacity;
                --face_budget;
                goto LABEL_41;
            }
            w_u32(packet + 32u, draft_gte_read_data(12u));
            w_u32(packet + 4, r_u32(face));
            packet_bytes = 40;
        }
        else
        {
            face_stride = 24;
            if (primitive_code == 52)
            {
                gouraud_triangle_index0 = r_s8(face + 4);
                gouraud_triangle_index1 = r_s8(face + 5);
                gouraud_triangle_index2 = r_s8(face + 6);
                {
                    sint8 first = r_s8(flags_base + gouraud_triangle_index0);
                    sint8 second = r_s8(flags_base + gouraud_triangle_index1);
                    if (first)
                    {
                        sint8 third = r_s8(flags_base + gouraud_triangle_index2);
                        if (second && third)
                            goto LABEL_41;
                    }
                }
                gouraud_triangle_offset0 = 4 * gouraud_triangle_index0;
                gouraud_triangle_offset1 = 4 * gouraud_triangle_index1;
                gouraud_triangle_offset2 = 4 * gouraud_triangle_index2;
                projected_address = projected_base + gouraud_triangle_offset0;
                draft_gte_write_data(12u, r_u32(projected_address + 0u));
                projected_address = projected_base + gouraud_triangle_offset1;
                draft_gte_write_data(13u, r_u32(projected_address + 0u));
                projected_address = projected_base + gouraud_triangle_offset2;
                draft_gte_write_data(14u, r_u32(projected_address + 0u));
                sint8 enabled = r_s8(face + 19);
                gouraud_triangle_uv = r_u32(face + 20) + uv_variant_offset;
                draft_gte_command(0x1400006u);
                if (!enabled)
                    goto LABEL_41;
                uint32 first_uv = r_u32(gouraud_triangle_uv);
                gouraud_triangle_uv_word1 = r_u32(gouraud_triangle_uv + 4);
                w_u32(packet + 12, first_uv);
                w_u32(packet + 24, gouraud_triangle_uv_word1);
                w_u32(packet + 8u, draft_gte_read_data(12u));
                w_u32(packet + 20u, draft_gte_read_data(13u));
                w_u32(packet + 32u, draft_gte_read_data(14u));
                first_winding = (sint32)draft_gte_read_data(24u);
                w_u16(packet + 36, r_s16(gouraud_triangle_uv + 8));
                sint32 first_depth = r_s32(depth_base + gouraud_triangle_offset0);
                sint32 second_depth = r_s32(depth_base + gouraud_triangle_offset1);
                sint32 third_depth = r_s32(depth_base + gouraud_triangle_offset2);
                gouraud_triangle_depth = (2 * first_depth + second_depth + third_depth) >> 4;
                sint8 two_sided = r_s8(face + 15);
                if (gouraud_triangle_depth <= 0 || first_winding <= 0 && !two_sided)
                    goto LABEL_41;
                gouraud_triangle_bucket_delta = gouraud_triangle_depth + r_u8(face + 11) - last_bucket;
                bucket_index = (gouraud_triangle_bucket_delta & (gouraud_triangle_bucket_delta >> 31)) + last_bucket;
                uint32 first_color = r_u32(face);
                gouraud_triangle_color1 = r_u32(face + 8);
                gouraud_triangle_color2 = r_u32(face + 12);
                w_u32(packet + 4, first_color);
                w_u32(packet + 16, gouraud_triangle_color1);
                w_u32(packet + 28, gouraud_triangle_color2);
                packet_bytes = 40;
            }
            else
            {
                face_stride = 16;
                flat_triangle_index0 = r_s8(face + 4);
                flat_triangle_index1 = r_s8(face + 5);
                flat_triangle_index2 = r_s8(face + 6);
                {
                    sint8 first = r_s8(flags_base + flat_triangle_index0);
                    sint8 second = r_s8(flags_base + flat_triangle_index1);
                    if (first)
                    {
                        sint8 third = r_s8(flags_base + flat_triangle_index2);
                        if (second && third)
                            goto LABEL_41;
                    }
                }
                flat_triangle_offset0 = 4 * flat_triangle_index0;
                flat_triangle_offset1 = 4 * flat_triangle_index1;
                flat_triangle_offset2 = 4 * flat_triangle_index2;
                projected_address = projected_base + flat_triangle_offset0;
                draft_gte_write_data(12u, r_u32(projected_address + 0u));
                projected_address = projected_base + flat_triangle_offset1;
                draft_gte_write_data(13u, r_u32(projected_address + 0u));
                projected_address = projected_base + flat_triangle_offset2;
                draft_gte_write_data(14u, r_u32(projected_address + 0u));
                sint8 enabled = r_s8(face + 10);
                flat_triangle_uv = r_u32(face + 12) + uv_variant_offset;
                draft_gte_command(0x1400006u);
                if (!enabled)
                    goto LABEL_41;
                uint32 first_uv = r_u32(flat_triangle_uv);
                flat_triangle_uv_word1 = r_u32(flat_triangle_uv + 4);
                w_u32(packet + 12, first_uv);
                w_u32(packet + 20, flat_triangle_uv_word1);
                w_u32(packet + 8u, draft_gte_read_data(12u));
                w_u32(packet + 16u, draft_gte_read_data(13u));
                w_u32(packet + 24u, draft_gte_read_data(14u));
                first_winding = (sint32)draft_gte_read_data(24u);
                w_u16(packet + 28, r_s16(flat_triangle_uv + 8));
                sint32 first_depth = r_s32(depth_base + flat_triangle_offset0);
                sint32 second_depth = r_s32(depth_base + flat_triangle_offset1);
                sint32 third_depth = r_s32(depth_base + flat_triangle_offset2);
                flat_triangle_depth = (2 * first_depth + second_depth + third_depth) >> 4;
                sint8 two_sided = r_s8(face + 9);
                if (flat_triangle_depth <= 0 || first_winding <= 0 && !two_sided)
                    goto LABEL_41;
                flat_triangle_bucket_delta = flat_triangle_depth + r_u8(face + 8) - last_bucket;
                bucket_index = (flat_triangle_bucket_delta & (flat_triangle_bucket_delta >> 31)) + last_bucket;
                w_u32(packet + 4, r_u32(face));
                packet_bytes = 32;
            }
        }
        goto LABEL_40;
    }
    return (uint32)face_budget;
}

/* Unverified decompiler-derived draft */
uint32 sub_800115C4(uint32 face, uint32 vertices, uint32 packet, uint32 ordering_slot)
{
    FUNCTION_MARKER(0x800115C4, "SCUS_942.49");
    uint32 indices[4];
    for (uint32 index = 0; index < 4; ++index)
        indices[index] = r_u8(face + 4 + index);
    uint32 first = vertices + 8 * indices[0];
    uint32 second = vertices + 8 * indices[1];
    uint32 third = vertices + 8 * indices[2];
    uint32 fourth = vertices + 8 * indices[3];
    sint32 first_x = r_s16(first);
    sint32 second_x = r_s16(second);
    sint32 first_y = r_s16(first + 2);
    sint32 first_z = r_s16(first + 4);
    sint32 second_z = r_s16(second + 4);
    sint32 ab_x = (first_x + second_x) / 2;
    sint32 second_y = r_s16(second + 2);
    w_u16(0x1F8002AC, ab_x);
    sint32 ab_y = (first_y + second_y) / 2;
    sint32 ab_z = (first_z + second_z) / 2;
    w_u16(0x1F8002AE, ab_y);
    w_u16(0x1F8002B0, ab_z);
    sint32 third_x = r_s16(third);
    sint32 fourth_x = r_s16(fourth);
    sint32 fourth_y = r_s16(fourth + 2);
    sint32 third_z = r_s16(third + 4);
    sint32 fourth_z = r_s16(fourth + 4);
    sint32 third_y = r_s16(third + 2);
    w_u16(0x1F8002B4, (third_x + fourth_x) / 2);
    w_u16(0x1F8002B6, (third_y + fourth_y) / 2);
    w_u16(0x1F8002B8, (third_z + fourth_z) / 2);
    sint32 opposite_x = r_s16(0x1F8002B4);
    w_u16(0x1F8002BC, (ab_x + opposite_x) / 2);
    sint32 opposite_y = r_s16(0x1F8002B6);
    w_u16(0x1F8002BE, (ab_y + opposite_y) / 2);
    sint32 opposite_z = r_s16(0x1F8002B8);
    w_u16(0x1F8002C0, (ab_z + opposite_z) / 2);
    for (uint32 index = 0; index < 6; ++index)
        draft_gte_write_data(index, r_u32(0x1F8002AC + 4 * index));
    draft_gte_command(0x280030);
    first_x = r_s16(first);
    third_x = r_s16(third);
    third_y = r_s16(third + 2);
    first_z = r_s16(first + 4);
    third_z = r_s16(third + 4);
    first_y = r_s16(first + 2);
    w_u16(0x1F8002C4, (first_x + third_x) / 2);
    w_u16(0x1F8002C6, (first_y + third_y) / 2);
    w_u16(0x1F8002C8, (first_z + third_z) / 2);
    second_x = r_s16(second);
    fourth_x = r_s16(fourth);
    fourth_y = r_s16(fourth + 2);
    second_z = r_s16(second + 4);
    fourth_z = r_s16(fourth + 4);
    second_y = r_s16(second + 2);
    w_u16(0x1F8002CC, (second_x + fourth_x) / 2);
    w_u16(0x1F8002CE, (second_y + fourth_y) / 2);
    w_u16(0x1F8002D0, (second_z + fourth_z) / 2);
    w_u32(0x1F800304, draft_gte_read_data(12));
    w_u32(0x1F800310, draft_gte_read_data(13));
    w_u32(0x1F80031C, draft_gte_read_data(14));
    /* Retain the center vector in GTE inputs 4 and 5 for the second RTPT */
    for (uint32 index = 0; index < 4; ++index)
        draft_gte_write_data(index, r_u32(0x1F8002C4 + 4 * index));
    draft_gte_command(0x280030);
    uint32 first_screen = r_u32(0x1F800000 + 4 * indices[0]);
    uint32 uv = r_u32(face + 20);
    w_u32(0x1F8002D4, first_screen);
    for (uint32 index = 1; index < 4; ++index)
        w_u32(0x1F8002D4 + 12 * index, r_u32(0x1F800000 + 4 * indices[index]));
    w_u32(0x1F800328, draft_gte_read_data(12));
    w_u32(0x1F800334, draft_gte_read_data(13));
    w_u16(0x1F8002D8, r_u16(uv));
    w_u16(0x1F8002E4, r_u16(uv + 4));
    uint32 u0 = r_u8(0x1F8002D8);
    uint32 u1 = r_u8(0x1F8002E4);
    uint32 third_uv = r_u16(uv + 8);
    w_u16(0x1F8002F0, third_uv);
    uint32 fourth_uv = r_u16(uv + 10);
    uint32 v0 = r_u8(0x1F8002D9);
    uint32 v1 = r_u8(0x1F8002E5);
    w_u8(0x1F800308, (u0 + u1) >> 1);
    uint32 u2 = r_u8(0x1F8002F0);
    u0 = r_u8(0x1F8002D8);
    w_u8(0x1F800309, (v0 + v1) >> 1);
    uint32 v2 = r_u8(0x1F8002F1);
    w_u16(0x1F8002FC, fourth_uv);
    v0 = r_u8(0x1F8002D9);
    w_u8(0x1F80032C, (u0 + u2) >> 1);
    uint32 u3 = r_u8(0x1F8002FC);
    u2 = r_u8(0x1F8002F0);
    w_u8(0x1F80032D, (v0 + v2) >> 1);
    v2 = r_u8(0x1F8002F1);
    uint32 v3 = r_u8(0x1F8002FD);
    w_u8(0x1F800314, (u2 + u3) >> 1);
    uint32 ab_u = r_u8(0x1F800308);
    uint32 cd_v = (v2 + v3) >> 1;
    uint32 cd_u = r_u8(0x1F800314);
    w_u8(0x1F800315, cd_v);
    uint32 ab_v = r_u8(0x1F800309);
    w_u8(0x1F800320, (ab_u + cd_u) >> 1);
    u3 = r_u8(0x1F8002FC);
    u1 = r_u8(0x1F8002E4);
    w_u8(0x1F800321, (ab_v + cd_v) >> 1);
    w_u8(0x1F800338, (u1 + u3) >> 1);
    v1 = r_u8(0x1F8002E5);
    v3 = r_u8(0x1F8002FD);
    w_u8(0x1F800339, (v1 + v3) >> 1);
    w_u32(0x1F8002DC, r_u32(face));
    uint32 second_color = r_u32(face + 8);
    uint32 red0 = r_u8(0x1F8002DC);
    w_u32(0x1F8002E8, second_color);
    uint32 red1 = r_u8(0x1F8002E8);
    uint32 third_color = r_u32(face + 12);
    w_u32(0x1F8002F4, third_color);
    uint32 fourth_color = r_u32(face + 16);
    uint32 green0 = r_u8(0x1F8002DD);
    uint32 green1 = r_u8(0x1F8002E9);
    w_u8(0x1F80030C, (red0 + red1) >> 1);
    uint32 blue0 = r_u8(0x1F8002DE);
    uint32 blue1 = r_u8(0x1F8002EA);
    w_u8(0x1F80030D, (green0 + green1) >> 1);
    uint32 red2 = r_u8(0x1F8002F4);
    w_u32(0x1F800300, fourth_color);
    uint32 red3 = r_u8(0x1F800300);
    w_u8(0x1F80030E, (blue0 + blue1) >> 1);
    uint32 green2 = r_u8(0x1F8002F5);
    uint32 green3 = r_u8(0x1F800301);
    w_u8(0x1F800318, (red2 + red3) >> 1);
    uint32 blue2 = r_u8(0x1F8002F6);
    uint32 blue3 = r_u8(0x1F800302);
    w_u8(0x1F800319, (green2 + green3) >> 1);
    uint32 ab_red = r_u8(0x1F80030C);
    uint32 cd_red = r_u8(0x1F800318);
    w_u8(0x1F80031A, (blue2 + blue3) >> 1);
    uint32 ab_green = r_u8(0x1F80030D);
    uint32 cd_green = r_u8(0x1F800319);
    w_u8(0x1F800324, (ab_red + cd_red) >> 1);
    w_u8(0x1F800325, (ab_green + cd_green) >> 1);
    uint32 ab_blue = r_u8(0x1F80030E);
    uint32 cd_blue = r_u8(0x1F80031A);
    red2 = r_u8(0x1F8002F4);
    red0 = r_u8(0x1F8002DC);
    w_u8(0x1F800326, (ab_blue + cd_blue) >> 1);
    green0 = r_u8(0x1F8002DD);
    green2 = r_u8(0x1F8002F5);
    w_u8(0x1F800330, (red0 + red2) >> 1);
    blue0 = r_u8(0x1F8002DE);
    blue2 = r_u8(0x1F8002F6);
    w_u8(0x1F800331, (green0 + green2) >> 1);
    red1 = r_u8(0x1F8002E8);
    red3 = r_u8(0x1F800300);
    w_u8(0x1F800332, (blue0 + blue2) >> 1);
    green1 = r_u8(0x1F8002E9);
    green3 = r_u8(0x1F800301);
    w_u8(0x1F80033C, (red1 + red3) >> 1);
    blue1 = r_u8(0x1F8002EA);
    blue3 = r_u8(0x1F800302);
    w_u8(0x1F80033D, (green1 + green3) >> 1);
    w_u8(0x1F80033E, (blue1 + blue3) >> 1);
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 table = 0x8007BC04 + 16 * index;
        uint32 indices0 = r_u32(table);
        uint32 indices2 = r_u32(table + 8);
        uint32 indices3 = r_u32(table + 12);
        uint32 indices1 = r_u32(table + 4);
        uint32 records[4] = {0x1F8002D4 + 12 * indices0, 0x1F8002D4 + 12 * indices1, 0x1F8002D4 + 12 * indices2, 0x1F8002D4 + 12 * indices3};
        for (uint32 vertex = 0; vertex < 4; ++vertex)
            w_u16(packet + 12 + 12 * vertex, r_u16(records[vertex] + 4));
        for (uint32 vertex = 0; vertex < 4; ++vertex)
            w_u32(packet + 8 + 12 * vertex, r_u32(records[vertex]));
        for (uint32 vertex = 0; vertex < 3; ++vertex)
            w_u32(packet + 4 + 12 * vertex, r_u32(records[vertex] + 8));
        uint32 last_color = r_u32(records[3] + 8);
        w_u8(packet + 7, 0x3C);
        w_u32(packet + 40, last_color);
        w_u16(packet + 26, r_u16(uv + 6));
        w_u16(packet + 14, r_u16(uv + 2));
        uint32 previous = r_u32(ordering_slot);
        w_u32(packet, (previous & 0xFFFFFF) | 0x0C000000);
        w_u32(ordering_slot, packet & 0xFFFFFF);
        packet += 52;
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 table = 0x8007BC44 + 12 * index;
        uint32 indices0 = r_u32(table);
        uint32 indices2 = r_u32(table + 8);
        uint32 indices1 = r_u32(table + 4);
        uint32 records[3] = {0x1F8002D4 + 12 * indices0, 0x1F8002D4 + 12 * indices1, 0x1F8002D4 + 12 * indices2};
        for (uint32 vertex = 0; vertex < 3; ++vertex)
            w_u16(packet + 12 + 12 * vertex, r_u16(records[vertex] + 4));
        for (uint32 vertex = 0; vertex < 3; ++vertex)
            w_u32(packet + 8 + 12 * vertex, r_u32(records[vertex]));
        for (uint32 vertex = 0; vertex < 2; ++vertex)
            w_u32(packet + 4 + 12 * vertex, r_u32(records[vertex] + 8));
        uint32 last_color = r_u32(records[2] + 8);
        w_u8(packet + 7, 0x34);
        w_u32(packet + 28, last_color);
        w_u16(packet + 26, r_u16(uv + 6));
        w_u16(packet + 14, r_u16(uv + 2));
        uint32 previous = r_u32(ordering_slot);
        w_u32(packet, (previous & 0xFFFFFF) | 0x09000000);
        w_u32(ordering_slot, packet & 0xFFFFFF);
        packet += 40;
    }
    return packet;
}

/* Unverified decompiler-derived draft */
void sub_800254A0(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 end, uint32 view)
{
    FUNCTION_MARKER(0x800254A0, "SCUS_942.49");
    uint32 viewer = r_u32(0x80089828);
    uint32 camera = 0x800D1DC0 + 108 * viewer;
    if (r_u32(camera + 100) == 0 && r_u32(camera + 104) == object)
        return;
    if (r_u32(object + 64) != 0 && r_u32(object + 4100) == 0 && r_u32(camera + 104) != object)
        return;
    uint32 x = r_u32(object + 1556);
    uint32 y = r_u32(object + 1560);
    uint32 z = r_u32(object + 1564);
    w_u16(0x1F800000, x);
    w_u16(0x1F800002, y);
    w_u16(0x1F800004, z);
    xport_gte_write_data(0, r_u32(0x1F800000));
    xport_gte_write_data(1, r_u32(0x1F800004));
    xport_gte_execute(0x480012);
    sint32 camera_depth = (sint32)xport_gte_read_data(27);
    if (camera_depth <= 0)
        return;
    uint32 bucket_word = 4 * (camera_depth >> 4) - 96;
    if ((sint32)bucket_word < 0)
        bucket_word = 0;
    else
    {
        sint32 limit = r_s32(0x80089DD0);
        if ((sint32)bucket_word >= limit)
            bucket_word = (uint32)limit - 1;
    }
    if (r_s16(object + 4118) != 0)
    {
        xport_gte_write_data(0, r_u32(object + 4112));
        xport_gte_write_data(1, r_u32(object + 4116));
        xport_gte_execute(0x480012);
        sint32 first_depth = (sint32)xport_gte_read_data(27);
        sint32 offset_x = r_s16(object + 1540);
        sint32 point_x = r_s16(object + 4112);
        sint32 offset_y = r_s16(object + 1546);
        sint32 point_y = r_s16(object + 4114);
        sint32 offset_z = r_s16(object + 1552);
        sint32 point_z = r_s16(object + 4116);
        w_u16(0x1F800002, point_y + offset_y / 64);
        w_u16(0x1F800004, point_z + offset_z / 64);
        w_u16(0x1F800000, point_x + offset_x / 64);
        xport_gte_write_data(0, r_u32(0x1F800000));
        xport_gte_write_data(1, r_u32(0x1F800004));
        xport_gte_execute(0x480012);
        sint32 second_depth = (sint32)xport_gte_read_data(27);
        uint32 sprite_bucket = bucket_word;
        if (first_depth < second_depth)
        {
            sprite_bucket = bucket_word + 1;
            sint32 limit = r_s32(0x80089DD0);
            if ((sint32)sprite_bucket >= limit)
                sprite_bucket = (uint32)limit - 1;
        }
        uint32 resources = r_u32(0x80089D14);
        sint32 width = r_s16(resources + 698) / 4;
        sint32 height = r_s16(resources + 700) / 4;
        uint32 texture = r_u32(resources + 704);
        sub_8002A47C(object + 4112, width, height, 0x404040, texture, ordering_table + (sprite_bucket << 2), cursor, 1, end);
    }
    uint32 ordering_entry = ordering_table + (bucket_word << 2);
    x = r_u32(object + 1556);
    viewer = r_u32(0x80089828);
    y = r_u32(object + 1560);
    uint32 camera_position = 0x800D1DF0 + 108 * viewer;
    uint32 camera_x = r_u32(camera_position);
    z = r_u32(object + 1564);
    uint32 camera_y = r_u32(camera_position + 4);
    uint32 camera_z = r_u32(camera_position + 8);
    uint32 dx = x - camera_x;
    uint32 dy = y - camera_y;
    uint32 dz = z - camera_z;
    w_u32(0x1F800000, dx);
    w_u32(0x1F800004, dy);
    w_u32(0x1F800008, dz);
    sint32 distance = (sint32)sub_80015764(dx, dy, dz);
    uint32 lod = distance < 2048 ? 0 : distance < 8192 ? 1 : 2;
    sub_8005B8D4();
    uint32 phase = r_u32(object + 4072);
    uint32 model_matrix = object + 1536;
    if (phase != 0)
    {
        uint32 first = r_u32(object + 1536);
        uint32 second = r_u32(object + 1540);
        uint32 third = r_u32(object + 1544);
        w_u32(0x1F800080, first);
        w_u32(0x1F800084, second);
        w_u32(0x1F800088, third);
        first = r_u32(object + 1548);
        second = r_u32(object + 1552);
        third = r_u32(object + 1556);
        w_u32(0x1F80008C, first);
        w_u32(0x1F800090, second);
        w_u32(0x1F800094, third);
        first = r_u32(object + 1560);
        second = r_u32(object + 1564);
        w_u32(0x1F800098, first);
        w_u32(0x1F80009C, second);
        phase = r_u32(object + 4072) - 6;
        uint32 magnitude = (sint32)phase < 0 ? 0 - phase : phase;
        sint32 scaled_phase = (sint32)(magnitude << 12);
        sint64 product = (sint64)scaled_phase * 0x2AAAAAAB;
        sint32 scale = (product >> 32) - (scaled_phase >> 31);
        VECTOR scale_vector = {scale, scale, scale, 0};
        ScaleMatrixL((MATRIX *)psx_addr(0x1F800080, sizeof(MATRIX)), &scale_vector);
        model_matrix = 0x1F800080;
    }
    sub_8005B614(view, model_matrix, 0x1F800080);
    uint32 sample_sum = 0;
    uint32 point = object + 336;
    for (uint32 index = 0; index < 4; ++index)
    {
        sint32 sample_x = r_s16(point + 1604);
        sint32 sample_z = r_s16(point + 1608);
        point -= 112;
        sample_sum += sub_80012388(sample_x, sample_z);
    }
    uint32 scaled_sum = sample_sum * 255;
    uint32 light_adjustment = r_u32(object + 60);
    uint32 average = ((uint64)scaled_sum * 0x88888889) >> 37;
    uint32 base_light = ((average << 11) + 2048) >> 12;
    uint32 brightness = base_light + ((light_adjustment * base_light + 2048) >> 12);
    if (brightness < 32)
        brightness = 32;
    else if (brightness > 140)
        brightness = 140;
    uint32 state_1004 = r_u32(object + 4100);
    w_u32(object + 56, brightness);
    uint32 renderer = 0x80023F94;
    if (state_1004 != 0)
    {
        renderer = 0x80024648;
        if (r_u32(object + 64) != 0)
        {
            viewer = r_u32(0x80089828);
            camera = 0x800D1DC0 + 108 * viewer;
            if (r_u32(camera + 104) != object)
                renderer = 0x80024DF0;
        }
    }
    if (lod == 2)
    {
        uint32 groups = r_u32(object + 44);
        draft_indirect(renderer, 6, groups, ordering_entry, cursor, end, object, lod);
    }
    else
    {
        VectorNormalS((VECTOR *)psx_addr(0x1F800000, 12), (SVECTOR *)psx_addr(0x1F800000, sizeof(SVECTOR)));
        sub_8005C5B4(object + 1536, 0x1F800008);
        uint32 rotation[5];
        for (uint32 index = 0; index < 5; ++index)
            rotation[index] = r_u32(0x1F800008 + 4 * index);
        for (uint32 index = 0; index < 5; ++index)
            xport_gte_write_control(index, rotation[index]);
        xport_gte_write_data(0, r_u32(0x1F800000));
        xport_gte_write_data(1, r_u32(0x1F800004));
        xport_gte_execute(0x486012);
        sint32 direction_x = (sint32)xport_gte_read_data(25);
        sint32 direction_y = (sint32)xport_gte_read_data(26);
        sint32 direction_z = (sint32)xport_gte_read_data(27);
        uint32 orientation = direction_y >= 0 ? 8 : 0;
        if (direction_z > 2048)
            orientation |= 2;
        else if (direction_z < -2047)
            orientation |= 6;
        else if (direction_z < 0)
            orientation |= 4;
        if (direction_x < 0)
            orientation |= 1;
        uint32 geometry = r_u32(object + 4 * lod);
        uint32 group_size = r_u32(geometry) + 1;
        uint32 groups = r_u32(object + 4 * lod + 36);
        groups += orientation * group_size;
        draft_indirect(renderer, 6, groups, ordering_entry, cursor, end, object, lod);
        if (lod == 0)
            sub_80025AC0(object, ordering_entry, cursor, end, view);
    }
    sub_8005B978();
}

/* Original SCUS_942.49 0x8001590C, complete MIPS and pseudocode reviewed */
uint32 sub_8001590C(uint32 data)
{
    FUNCTION_MARKER(0x8001590C, "SCUS_942.49");
    uint32 cursor = data + 28;
    uint32 group;
    uint32 words[4];
    uint32 word;

    /* Capture the original three-word header groups before their stores */
    for (group = 0; group < 28; group += 12)
    {
        uint32 word_count = group < 24 ? 3 : 1;
        for (word = 0; word < word_count; ++word)
        {
            uint32 source = data + group + word * 4;
            uint32 upper = r_u32((source + 3) & ~3);
            uint32 lower = r_u32(source & ~3);
            uint32 shift = (source & 3) * 8;
            words[word] = shift ? (upper << (32 - shift)) | (lower >> shift) : lower;
        }
        for (word = 0; word < word_count; ++word)
        {
            uint32 destination = 0x80089EF0 + group + word * 4;
            w_u32(destination, words[word]);
            w_u32(destination, words[word]);
        }
    }
    if (sub_80056784(0x80089EF0, 0x800896AC))
    {
        w_u32(0x800896A0, 0);
        return 0;
    }

    uint32 count = r_u16(0x80089EF8);
    uint32 index = 0;
    uint32 offset = 0;
    if (count)
    {
        do
        {
            uint32 destination = 0x8008A010 + offset;
            uint32 unaligned = (cursor | destination) & 3;
            /* The final two words always use the paired transfer path */
            for (group = 0; group < 40; group += 16)
            {
                uint32 word_count = group < 32 ? 4 : 2;
                uint32 paired = unaligned || group == 32;
                for (word = 0; word < word_count; ++word)
                {
                    uint32 source = cursor + group + word * 4;
                    if (paired)
                    {
                        uint32 upper = r_u32((source + 3) & ~3);
                        uint32 lower = r_u32(source & ~3);
                        uint32 shift = (source & 3) * 8;
                        words[word] = shift ? (upper << (32 - shift)) | (lower >> shift) : lower;
                    }
                    else
                        words[word] = r_u32(source);
                }
                for (word = 0; word < word_count; ++word)
                {
                    uint32 target = destination + group + word * 4;
                    w_u32(target, words[word]);
                    if (paired)
                        w_u32(target, words[word]);
                }
            }
            cursor += 40;
            count = r_u16(0x80089EF8);
            ++index;
            offset += 40;
        } while (index < count);
    }

    count = r_u16(0x80089EF8);
    index = 0;
    uint32 model = 0x8008A010;
    if (count)
    {
        do
        {
            uint32 first_count = r_u16(model + 22);
            uint32 second_count = r_u16(model + 24);
            w_u32(model + 28, cursor);
            cursor += first_count * 4;
            w_u32(model + 32, cursor);
            cursor += second_count * 8;
            count = r_u16(0x80089EF8);
            ++index;
            model += 40;
        } while (index < count);
    }

    count = r_u16(0x80089EFA);
    w_u32(0x80089F00, cursor);
    cursor += count * 28;
    w_u32(0x80089F04, cursor);
    index = 0;
    offset = 0;
    if (count)
    {
        do
        {
            uint32 point = r_u32(0x80089F00) + offset;
            w_u32(point + 4, cursor);
            point = r_u32(0x80089F00) + offset;
            uint32 elements = r_u8(point + 8);
            count = r_u16(0x80089EFA);
            cursor += elements * 4;
            ++index;
            offset += 28;
        } while (index < count);
    }

    count = r_u16(0x80089EFE);
    w_u32(0x80089F08, cursor);
    cursor += count * 36;
    index = 0;
    offset = 0;
    if (count)
    {
        do
        {
            uint32 resource = r_u32(0x80089F08) + offset;
            w_u32(resource + 32, cursor);
            resource = r_u32(0x80089F08) + offset;
            sint32 frames = r_s16(resource + 18);
            count = r_u16(0x80089EFE);
            cursor += (uint32)frames << 3;
            ++index;
            offset += 36;
        } while (index < count);
    }

    count = r_u16(0x80089EFE);
    index = 0;
    offset = 0;
    if (count)
    {
        do
        {
            uint32 resource = r_u32(0x80089F08) + offset;
            w_u32(resource + 24, cursor);
            resource = r_u32(0x80089F08) + offset;
            sint32 width = r_s16(resource + 20);
            cursor += (uint32)width << 2;
            w_u32(resource + 28, cursor);
            resource = r_u32(0x80089F08) + offset;
            sint32 height = (sint16)r_u16(resource + 22);
            sint32 frames = r_s16(resource + 18);
            cursor += (height + height % 2) * 2;
            sint32 frame = 0;
            uint32 frame_offset = 0;
            if (frames > 0)
            {
                do
                {
                    resource = r_u32(0x80089F08) + offset;
                    uint32 frame_table = r_u32(resource + 32);
                    w_u32(frame_table + frame_offset, cursor);
                    uint32 resource_base = r_u32(0x80089F08);
                    resource = resource_base + offset;
                    width = r_s16(resource + 20);
                    uint32 width_bits = r_u16(resource + 20);
                    cursor += width;
                    if (width_bits & 3)
                    {
                        width = r_s16(resource_base + offset + 20);
                        cursor += 4 - width % 4;
                    }
                    resource = r_u32(0x80089F08) + offset;
                    frame_table = r_u32(resource + 32);
                    w_u32(frame_table + frame_offset + 4, cursor);
                    resource = r_u32(0x80089F08) + offset;
                    height = r_s16(resource + 22);
                    uint32 height_bits = r_u16(resource + 22);
                    cursor += height;
                    if (height_bits & 3)
                        cursor += 4 - height % 4;
                    resource = r_u32(0x80089F08) + offset;
                    frames = r_s16(resource + 18);
                    ++frame;
                    frame_offset += 8;
                } while (frame < frames);
            }
            count = r_u16(0x80089EFE);
            ++index;
            offset += 36;
        } while (index < count);
    }

    count = r_u16(0x80089EF8);
    index = 0;
    model = 0x8008A010;
    if (count)
    {
        do
        {
            uint32 channel_count = r_u16(model + 26);
            w_u32(model + 36, cursor);
            cursor += channel_count * 28;
            uint32 channel = 0;
            uint32 channel_offset = 0;
            if (channel_count)
            {
                do
                {
                    uint32 entry = r_u32(model + 36) + channel_offset;
                    uint32 elements = r_u8(entry);
                    if (elements)
                    {
                        w_u32(entry + 20, cursor);
                        entry = r_u32(model + 36) + channel_offset;
                        elements = r_u8(entry);
                        cursor += (elements + (elements & 1)) * 2;
                    }
                    else
                        w_u32(entry + 20, 0);
                    channel_count = r_u16(model + 26);
                    ++channel;
                    channel_offset += 28;
                } while (channel < channel_count);
            }
            channel_count = r_u16(model + 26);
            channel = 0;
            channel_offset = 0;
            if (channel_count)
            {
                do
                {
                    uint32 entry = r_u32(model + 36) + channel_offset;
                    uint32 elements = r_u8(entry + 1);
                    if (elements)
                    {
                        w_u32(entry + 24, cursor);
                        entry = r_u32(model + 36) + channel_offset;
                        elements = r_u8(entry + 1);
                        cursor += (elements + (elements & 1)) * 2;
                    }
                    else
                        w_u32(entry + 24, 0);
                    channel_count = r_u16(model + 26);
                    ++channel;
                    channel_offset += 28;
                } while (channel < channel_count);
            }
            count = r_u16(0x80089EF8);
            ++index;
            model += 40;
        } while (index < count);
    }
    w_u32(0x800896A0, 1);
    return 1;
}

/* Unverified decompiler-derived draft */
uint32 sub_80040F1C(void)
{
    FUNCTION_MARKER(0x80040F1C, "SCUS_942.49");

    typedef struct
    {
        uint32 sound;
        sint32 distance;
        VECTOR relative;
        uint32 listener;
    } SOUND_CANDIDATE;

    SOUND_CANDIDATE selected[24];
    uint32 previous_owners[24] = {0};
    uint8 key_status[24];
    VECTOR nearest_relative;
    VECTOR transformed;
    sint16 volumes[2];
    uint32 node = r_u32(0x80089898);
    uint32 count = 0;
    uint32 used = 0;
    uint32 index;

    /* todo: reconcile shared ApplyMatrixLV state at final integration */
    while (node)
    {
        uint32 sound = node + 48;
        sint32 voice = r_s32(sound + 8);
        sint32 nearest_distance;
        uint32 nearest_listener = 0;
        uint32 slot;
        /* omit invalid voices instead of indexing outside the 24 voice arrays */
        if (voice >= 24)
        {
            node = r_u32(sound - 40);
            continue;
        }
        if (voice >= 0)
            previous_owners[voice] = sound;
        if (r_u32(sound + 12) & 3)
        {
            sint32 player = 0;
            nearest_distance = 0x7FFFFFFF;
            if (r_s32(0x800D2E88) > 0)
            {
                uint32 listener = 0x800D1DC0;
                do
                {
                    uint32 x = r_s16(sound + 24);
                    uint32 y = r_s16(sound + 26);
                    uint32 listener_x = r_u32(listener + 48);
                    uint32 z = r_s16(sound + 28);
                    uint32 listener_z = r_u32(listener + 56);
                    uint32 listener_y = r_u32(listener + 52);
                    uint32 dx = x - listener_x;
                    uint32 dz = z - listener_z;
                    uint32 dy = y - listener_y;
                    sint32 distance = sub_80015764(dx, dy, dz);
                    if (distance < nearest_distance)
                    {
                        nearest_distance = distance;
                        nearest_listener = listener;
                        nearest_relative.vx = dx;
                        nearest_relative.vy = dy;
                        nearest_relative.vz = dz;
                        nearest_relative.pad = 0;
                    }
                    listener += 108;
                    ++player;
                } while (player < r_s32(0x800D2E88));
            }
            /* a positional candidate needs its own listener and relative position */
            if (!nearest_listener)
            {
                node = r_u32(sound - 40);
                continue;
            }
        }
        else
        {
            nearest_distance = 0;
            nearest_listener = 0;
        }
        if (count < 24)
            slot = count++;
        else
        {
            sint32 farthest_distance = -1;
            uint32 farthest = 24;
            for (index = 0; index < count; ++index)
            {
                if (farthest_distance < selected[index].distance)
                {
                    farthest_distance = selected[index].distance;
                    farthest = index;
                }
            }
            if (nearest_distance >= farthest_distance || farthest == 24)
            {
                node = r_u32(sound - 40);
                continue;
            }
            slot = farthest;
        }
        selected[slot].sound = sound;
        selected[slot].distance = nearest_distance;
        selected[slot].listener = nearest_listener;
        /* nonspatial relative coordinates are never consumed */
        if (nearest_listener)
            selected[slot].relative = nearest_relative;
        node = r_u32(sound - 40);
    }
    /* include pending starts before the native mixer raises their envelope */
    spu_bind_key_status_guest(0, 0);
    SpuGetAllKeysStatus(key_status);
    for (index = 0; index < count; ++index)
    {
        SOUND_CANDIDATE *candidate = &selected[index];
        uint32 sound = candidate->sound;
        sint32 voice = r_s32(sound + 8);
        if (voice < 0 || voice >= 24)
            continue;
        if (key_status[voice] == 3 || !key_status[voice])
        {
            sub_80061574(0, 1 << voice);
            if (!sub_800403A4(r_u32(sound)))
                sub_8004A570(sound);
            else
                w_u32(sound + 8, 0xFFFFFFFF);
            continue;
        }
        if (candidate->listener)
        {
            uint32 pitch;
            uint16 scale;
            ApplyMatrixLV((MATRIX *)psx_addr(candidate->listener + 60, sizeof(MATRIX)), &candidate->relative, &transformed);
            scale = r_u16(sound + 42);
            sub_80040C04(candidate->distance, scale, transformed.vx, transformed.vz, &volumes[0], &volumes[1]);
            sub_80040710(r_u32(sound + 8), volumes[0], volumes[1]);
            if (r_u32(sound + 12) & 3)
                pitch = sub_80040DC8(candidate->listener, sound);
            else
                pitch = r_s16(sound + 40);
            sub_800406F0(r_u32(sound + 8), pitch);
        }
        else
            sub_80040710(voice, 0x3FFF, 0x3FFF);
        used |= 1u << (r_u32(sound + 8) & 31);
    }
    for (index = 0; index < count; ++index)
    {
        SOUND_CANDIDATE *candidate = &selected[index];
        uint32 sound = candidate->sound;
        if (r_s32(sound + 8) < 0)
        {
            uint32 voice = 0;
            uint32 displaced;
            uint32 pitch;
            uint32 position;
            sint32 length;
            uint32 sample;
            while (voice < 24 && (used & (1 << voice)))
                ++voice;
            if (voice == 24)
                continue;
            w_u32(sound + 8, voice);
            displaced = previous_owners[voice];
            if (displaced)
                w_u32(displaced + 8, 0xFFFFFFFF);
            if (candidate->listener)
            {
                uint16 scale;
                ApplyMatrixLV((MATRIX *)psx_addr(candidate->listener + 60, sizeof(MATRIX)), &candidate->relative, &transformed);
                scale = r_u16(sound + 42);
                sub_80040C04(candidate->distance, scale, transformed.vx, transformed.vz, &volumes[0], &volumes[1]);
            }
            else
            {
                volumes[1] = 0x3FFF;
                volumes[0] = 0x3FFF;
            }
            if (r_u32(sound + 12) & 3)
                pitch = sub_80040DC8(candidate->listener, sound);
            else
                pitch = r_s16(sound + 40);
            length = r_s32(sound + 36);
            if (length > 0)
                position = (sint32)(r_u32(sound + 32) << 12) / length;
            else
                position = 0;
            sample = r_u32(sound);
            voice = r_u32(sound + 8);
            sub_800403DC(sample, position, voice, pitch, volumes[0], volumes[1]);
            used |= 1u << (r_u32(sound + 8) & 31);
        }
    }
    return sub_80061574(0, ~used);
}

/* Unverified decompiler-derived draft */
uint32 sub_8004E4B8(uint32 frame, uint32 ordering, uint32 font, uint32 y, uint32 count, uint32 strings, uint32 selected, uint32 flags)
{
    FUNCTION_MARKER(0x8004E4B8, "SCUS_942.49");
    uint32 packets = frame + 0x20000;
    uint32 width = 0;
    uint32 head_link;

    for (uint32 index = 0; (sint32)index < (sint32)count; ++index)
    {
        uint32 measured = sub_80049130(font, r_u32(strings + 4 * index));
        if (flags & 1)
            width += measured;
        else if ((sint32)width < (sint32)measured)
            width = measured;
    }
    w_u16(packets + 0xD30, 8);
    w_u16(packets + 0xD32, 4);
    if (flags & 1)
    {
        uint32 previous_width = r_u16(packets + 0xD30);
        w_u16(packets + 0xD30, previous_width - 7 + width + 7 * count);
        uint32 font_height = r_u8(font + 20);
        uint32 previous_height = r_u16(packets + 0xD32);
        w_u16(packets + 0xD32, previous_height + font_height);
    }
    else
    {
        w_u16(packets + 0xD30, r_u16(packets + 0xD30) + width);
        uint32 font_height = r_u8(font + 20);
        uint32 previous_height = r_u16(packets + 0xD32);
        w_u16(packets + 0xD32, previous_height - 5 + count * (font_height + 5));
    }
    {
        uint32 box_width = r_u16(packets + 0xD30);
        uint32 box_height = r_u16(packets + 0xD32) + 4;
        w_u16(packets + 0xD30, box_width + 8);
        w_u16(packets + 0xD32, box_height);
        if (flags & 2)
        {
            sint32 centered_height = (sint16)box_height;
            y -= (centered_height + 2) / 2;
        }
    }
    {
        sint32 signed_width = r_s16(packets + 0xD30);
        uint32 box_width = r_u16(packets + 0xD30);
        uint32 left = -20 - box_width;
        if (-20 - signed_width < 0)
            left = r_u16(0x80089E00) - 20 - box_width;
        w_u16(packets + 0xD2C, left);
        sint32 signed_height = r_s16(packets + 0xD32);
        uint32 box_height = r_u16(packets + 0xD32);
        uint32 bottom = y + signed_height + 1;
        uint32 top = y + 1;
        if ((sint32)bottom >= 202)
            top = 200 - box_height;
        w_u16(packets + 0xD2E, top);
    }
    {
        uint32 left = r_u16(packets + 0xD2C);
        uint32 top = r_u16(packets + 0xD2E);
        w_u16(packets + 0xCF2, 1);
        w_u16(packets + 0xD00, 1);
        w_u16(packets + 0xD12, 1);
        w_u16(packets + 0xD3C, left + 5);
        uint32 box_width = r_u16(packets + 0xD30);
        w_u16(packets + 0xD3E, top + 5);
        uint32 box_height = r_u16(packets + 0xD32);
        w_u16(packets + 0xD40, box_width + 2);
        left = r_u16(packets + 0xD2C);
        w_u16(packets + 0xD42, box_height + 2);
        top = r_u16(packets + 0xD2E);
        w_u16(packets + 0xCEC, left - 1);
        box_width = r_u16(packets + 0xD30);
        w_u16(packets + 0xCEE, top - 1);
        left = r_u16(packets + 0xD2C);
        w_u16(packets + 0xCF0, box_width + 2);
        top = r_u16(packets + 0xD2E);
        w_u16(packets + 0xCFC, left + box_width);
        box_height = r_u16(packets + 0xD32);
        uint32 lower_height = r_u16(packets + 0xD32);
        w_u16(packets + 0xCFE, top - 1);
        left = r_u16(packets + 0xD2C);
        w_u16(packets + 0xD02, box_height + 2);
        top = r_u16(packets + 0xD2E);
        w_u16(packets + 0xD0C, left - 1);
        box_width = r_u16(packets + 0xD30);
        w_u16(packets + 0xD0E, top + lower_height);
        left = r_u16(packets + 0xD2C);
        w_u16(packets + 0xD10, box_width + 2);
        w_u16(packets + 0xD1C, left - 1);
        w_u16(packets + 0xD20, 1);
        top = r_u16(packets + 0xD2E);
        w_u16(packets + 0xD22, lower_height + 2);
        w_u16(packets + 0xD1E, top - 1);
    }
    {
        uint32 mode = r_u32(0x800D2F20);
        uint32 phase = r_u32(0x80089C14);
        phase += mode == 2 ? 409 : 273;
        w_u32(0x80089C14, phase);
        uint32 sine = sub_8005AF24(phase);
        uint32 factor = (sint32)sine / 2 + 4096;
        uint32 pulse = 127 * factor;
        uint32 offset_x = 0;
        uint32 offset_y = 0;
        for (uint32 index = 0; (sint32)index < (sint32)count; ++index)
        {
            uint32 green = 40;
            uint32 red = 35;
            uint32 blue = 45;
            if (index == selected)
            {
                green = (sint32)pulse >> 12;
                red = green;
                blue = green;
            }
            sint32 left = r_s16(packets + 0xD2C);
            sint32 top = r_s16(packets + 0xD2E);
            uint32 text = r_u32(strings + 4 * index);
            sub_80049284(text, font, left + offset_x + 8, top + offset_y + 4, frame, ordering, 2, red, green, blue, 0, 0);
            if (flags & 1)
            {
                uint32 measured = sub_80049130(font, r_u32(strings + 4 * index));
                offset_x += 7 + measured;
            }
            else
                offset_y += 5 + r_u8(font + 20);
        }
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 tile = packets + 0xCE4 + 16 * index;
        uint32 tag = r_u32(tile);
        uint32 head = r_u32(ordering);
        w_u32(tile, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(ordering);
        head_link = (head & 0xFF000000) | (tile & 0xFFFFFF);
        w_u32(ordering, head_link);
    }
    {
        uint32 tag = r_u32(packets + 0xD24);
        w_u32(packets + 0xD24, (tag & 0xFF000000) | (head_link & 0xFFFFFF));
        uint32 head = r_u32(ordering);
        head_link = (head & 0xFF000000) | ((packets + 0xD24) & 0xFFFFFF);
        w_u32(ordering, head_link);
        tag = r_u32(packets + 0xD34);
        w_u32(packets + 0xD34, (tag & 0xFF000000) | (head_link & 0xFFFFFF));
        head = r_u32(ordering);
        head_link = (head & 0xFF000000) | ((packets + 0xD34) & 0xFFFFFF);
        w_u32(ordering, head_link);
    }
    return head_link;
}
