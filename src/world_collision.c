#include "game.h"
#include "psx_spu.h"

uint32 collision_intersection_fraction(const CollisionPolygon *polygon, const uint32 *segment);

uint32 world_ground_height(uint32 x, uint32 z)
{
    FUNCTION_MARKER(0x800133FC, "SCUS_942.49");
    return world_ground_height_from(x, 0xFFFFC000, z);
}

uint32 world_ground_height_from(uint32 x, uint32 y, uint32 z)
{
    FUNCTION_MARKER(0x80013420, "SCUS_942.49");
    uint16 start[4] = {(uint16)x, (uint16)y, (uint16)z, 0};
    uint16 end[4] = {(uint16)x, 0x4000, (uint16)z, 0};
    WORLD_HIT collision;
    if (world_trace_segment((const sint16 *)start, (const sint16 *)end, 0, &collision))
        return (sint32)collision.position[1] >> 12;
    return 0x4000;
}

uint32 world_trace_segment(const sint16 *start, const sint16 *end, uint32 mode, WORLD_HIT *output)
{
    FUNCTION_MARKER(0x80013484, "SCUS_942.49");
    uint32 segment[6];
    uint32 candidate[3];
    uint32 point[3];
    uint16 normal[3];
    uint32 material;
    uint32 sector;
    const CollisionPolygon *polygon = NULL;
    uint32 found = 0;
    uint32 nearest = 0xFFFFFFFF;
    segment[0] = start[0];
    segment[1] = start[1];
    segment[2] = start[2];
    segment[3] = end[0] - start[0];
    segment[4] = end[1] - start[1];
    segment[5] = end[2] - start[2];
    sint32 end_cell_x = (end[0] >> 10) + 32;
    sint32 end_cell_z = (end[2] >> 10) + 32;
    sint32 start_cell_x = (start[0] >> 10) + 32;
    sint32 start_cell_z = (start[2] >> 10) + 32;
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
                        const WORLD_CELL *cell = terrain.grid[cell_z][cell_x];
                        if (!cell)
                            goto empty_cell;
                        for (uint32 index = 0; index < cell->collision_count; ++index)
                        {
                            const CollisionPolygon *face = cell->collisions[index];
                            if (!face->edges[0].pad)
                                continue;
                            uint32 fraction = collision_intersect_segment(face, segment, mode, candidate);
                            if ((sint32)fraction >= 0 && fraction < nearest)
                            {
                                nearest = fraction;
                                point[0] = candidate[0];
                                point[1] = candidate[1];
                                point[2] = candidate[2];
                                polygon = face;
                                vector_normalize_wide((const uint32 *)face->normal, normal);
                                material = face->vertices[1].pad;
                                sector = face->vertices[2].pad;
                                found = 1;
                            }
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
        normal[0] = 0;
        normal[1] = 0;
        normal[2] = 0;
        material = terrain.material_count - 1;
        sector = 0xFFFFFFFF;
    }
    /* no polygon exists for a synthetic boundary hit */
publish:
    memcpy(output->position, point, sizeof(point));
    memcpy(output->normal, normal, sizeof(normal));
    output->material = material;
    output->sector = sector;
    output->face = polygon;
    return 1;
}

uint32 collision_intersection_fraction(const CollisionPolygon *polygon, const uint32 *segment)
{
    FUNCTION_MARKER(0x800138A0, "SCUS_942.49");
    uint32 edge_index = 0;
    sint32 dx = segment[3];
    sint32 dy = segment[4];
    sint32 dz = segment[5];
    sint32 nx = polygon->normal[0];
    sint32 ny = polygon->normal[1];
    sint32 nz = polygon->normal[2];
    uint64 denominator = (sint64)dx * nx;
    denominator += (sint64)dy * ny;
    denominator += (sint64)dz * nz;
    sint32 plane_x = polygon->vertices[edge_index].vx;
    if ((sint64)denominator >= 0)
        return 0xFFFFFFFF;
    sint32 plane_y = polygon->vertices[edge_index].vy;
    sint32 plane_z = polygon->vertices[edge_index].vz;
    sint32 origin_x = segment[0];
    sint32 origin_y = segment[1];
    sint32 origin_z = segment[2];
    sint64 wide = (sint64)plane_x - origin_x;
    if (wide < -2147483647 - 1 || wide > 2147483647)
        xport_mips_overflow_exception(0x80013920);
    sint32 distance_x = wide;
    wide = (sint64)plane_y - origin_y;
    if (wide < -2147483647 - 1 || wide > 2147483647)
        xport_mips_overflow_exception(0x80013924);
    sint32 distance_y = wide;
    wide = (sint64)plane_z - origin_z;
    if (wide < -2147483647 - 1 || wide > 2147483647)
        xport_mips_overflow_exception(0x80013928);
    uint64 numerator = (sint64)distance_x * nx;
    numerator += (sint64)distance_y * ny;
    numerator += (sint64)(sint32)wide * nz;
    if ((sint64)numerator > 0)
        return 0xFFFFFFFF;
    /* This ADD executes in the rejection branch delay slot */
    wide = (sint64)origin_x + dx;
    if (wide < -2147483647 - 1 || wide > 2147483647)
        xport_mips_overflow_exception(0x80013994);
    sint32 end_x = wide;
    if ((sint64)numerator < (sint64)denominator)
        return 0xFFFFFFFF;
    wide = (sint64)origin_y + dy;
    if (wide < -2147483647 - 1 || wide > 2147483647)
        xport_mips_overflow_exception(0x800139A8);
    sint32 end_y = wide;
    wide = (sint64)origin_z + dz;
    if (wide < -2147483647 - 1 || wide > 2147483647)
        xport_mips_overflow_exception(0x800139AC);
    sint32 end_z = wide;
    sint32 edges = polygon->vertices[0].pad;
    for (;;)
    {
        sint32 vertex_x = polygon->vertices[edge_index].vx;
        sint32 vertex_y = polygon->vertices[edge_index].vy;
        sint32 vertex_z = polygon->vertices[edge_index].vz;
        wide = (sint64)end_x - vertex_x;
        if (wide < -2147483647 - 1 || wide > 2147483647)
            xport_mips_overflow_exception(0x800139C0);
        sint32 projected_x = wide;
        wide = (sint64)end_y - vertex_y;
        if (wide < -2147483647 - 1 || wide > 2147483647)
            xport_mips_overflow_exception(0x800139C4);
        xport_gte_write_control(0, projected_x);
        xport_gte_write_control(2, (sint32)wide);
        wide = (sint64)end_z - vertex_z;
        if (wide < -2147483647 - 1 || wide > 2147483647)
            xport_mips_overflow_exception(0x800139D0);
        xport_gte_write_control(4, (sint32)wide);
        wide = (sint64)origin_x - vertex_x;
        if (wide < -2147483647 - 1 || wide > 2147483647)
            xport_mips_overflow_exception(0x800139D8);
        sint32 relative_x = wide;
        wide = (sint64)origin_y - vertex_y;
        if (wide < -2147483647 - 1 || wide > 2147483647)
            xport_mips_overflow_exception(0x800139DC);
        sint32 relative_y = wide;
        wide = (sint64)origin_z - vertex_z;
        if (wide < -2147483647 - 1 || wide > 2147483647)
            xport_mips_overflow_exception(0x800139E0);
        xport_gte_write_data(9, relative_x);
        xport_gte_write_data(10, relative_y);
        xport_gte_write_data(11, (sint32)wide);
        xport_gte_execute(0x170000C);
        sint32 edge_nx = polygon->edges[edge_index].vx;
        sint32 edge_ny = polygon->edges[edge_index].vy;
        sint32 edge_nz = polygon->edges[edge_index].vz;
        sint32 mac_x = xport_gte_read_data(25);
        sint32 mac_y = xport_gte_read_data(26);
        sint64 edge_dot = (sint64)mac_x * edge_nx + (sint64)mac_y * edge_ny;
        sint32 mac_z = xport_gte_read_data(27);
        edge_dot += (sint64)mac_z * edge_nz;
        --edges;
        if (edge_dot < 0)
            return 0xFFFFFFFF;
        ++edge_index;
        if (edges <= 0)
        {
            uint64 scaled = numerator << 12;
            return sdk_divide_signed_words((uint32)scaled, (uint32)(scaled >> 32), (uint32)denominator, (uint32)(denominator >> 32));
        }
    }
}

uint32 collision_intersect_segment(const CollisionPolygon *polygon, const uint32 *segment, uint32 mode, uint32 *output)
{
    FUNCTION_MARKER(0x80014510, "SCUS_942.49");
    uint32 fraction = collision_intersection_fraction(polygon, segment);
    if ((sint32)fraction < 0)
        return 0xFFFFFFFF;

    uint32 dx = segment[3];
    uint32 dz = segment[5];
    uint32 z = segment[2];
    uint32 x = segment[0];
    output[1] = (segment[1] << 12) + segment[4] * fraction;
    output[0] = (x << 12) + dx * fraction;
    output[2] = (z << 12) + dz * fraction;
    if (mode != 0 && mode < 3)
    {
        uint32 endpoint[3];
        uint32 difference[3];
        uint16 normal[3];
        endpoint[0] = (segment[0] + segment[3]) << 12;
        endpoint[2] = (segment[2] + segment[5]) << 12;
        endpoint[1] = (segment[1] + segment[4]) << 12;
        difference[0] = output[0] - endpoint[0];
        difference[1] = output[1] - endpoint[1];
        difference[2] = output[2] - endpoint[2];
        vector_normalize_wide((const uint32 *)polygon->normal, normal);
        uint32 correction = vector_dot_normal(difference, normal);
        if (mode == 2)
            correction <<= 1;
        vector_add_scaled_short(endpoint, normal, correction + 6144, 12);
        output[0] = endpoint[0];
        output[1] = endpoint[1];
        output[2] = endpoint[2];
    }
    return fraction;
}
