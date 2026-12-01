#include "game_draft_support.h"
#include "game_draft_signatures.h"

/* Original SCUS_942.49 0x80019E68, complete MIPS and pseudocode reviewed */
uint32 sub_80019E68(uint32 vehicle, uint32 fallback)
{
    FUNCTION_MARKER(0x80019E68, "SCUS_942.49");
    uint32 node = r_u32(vehicle + 3400);
    sint32 parent = r_s16(node + 8);
    if (parent >= 0)
    {
        uint32 model = r_u32(vehicle + 3396);
        uint32 tree = r_u32(model + 36);
        node = tree + parent * 28;
    }
    sint32 minimum = 9999999;
    uint32 selected = 0xFFFFFFFF;
    if (r_u8(node + 1) < 2)
    {
        uint32 list = r_u32(node + 24);
        if (list)
            selected = r_u16(list);
    }
    else if (r_u8(node + 1))
    {
        uint32 index = 0;
        do
        {
            uint32 list = r_u32(node + 24);
            sint32 vehicle_x = r_s16(vehicle + 3348);
            uint32 point_id = r_u16(list + (index << 1));
            sint32 vehicle_y = r_s16(vehicle + 3350);
            uint32 points = r_u32(0x80089F00);
            uint32 point = points + point_id * 28;
            sint32 point_x = r_s16(point);
            sint32 point_y = r_s16(point + 2);
            sint32 distance = sub_80015724(point_x - vehicle_x, point_y - vehicle_y);
            if (distance < minimum)
            {
                list = r_u32(node + 24);
                minimum = distance;
                selected = r_u16(list + (index << 1));
            }
            uint32 count = r_u8(node + 1);
            ++index;
            if (index >= count)
                break;
        } while (1);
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
        uint32 points = r_u32(0x80089F00);
        uint32 point = points + (sint16)selected * 28;
        uint32 point_x = r_u16(point);
        uint32 vehicle_x = r_u16(vehicle + 3348);
        sint16 dx = point_x - vehicle_x;
        uint32 point_y = r_u16(point + 2);
        uint32 vehicle_y = r_u16(vehicle + 3350);
        sint16 dy = point_y - vehicle_y;
        sint16 delta[2];
        delta[0] = dx;
        delta[1] = dy;
        uint32 square_x = dx * dx;
        uint32 square_y = dy * dy;
        sint32 distance = sub_8005B124(square_x + square_y);
        if (distance)
        {
            w_u16(vehicle + 3380, dx * 4096 / distance);
            w_u16(vehicle + 3382, dy * 4096 / distance);
        }
        else
        {
            w_u16(vehicle + 3380, 0);
            w_u16(vehicle + 3382, 0);
        }
        w_u16(vehicle + 3384, distance);
        if ((sint16)distance < 8193)
        {
            uint32 model = r_u32(vehicle + 3396);
            uint32 current_node = r_u32(vehicle + 3400);
            uint32 blocked = sub_800163A0(model, current_node, vehicle + 3348, delta, 0);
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
uint32 sub_80026F98(uint32 projectile, uint32 shape, uint32 ticks, uint32 damage)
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
        uint32 surface_x = r_u32(projectile + 48) - r_s16(projectile);
        previous_y = r_s16(projectile + 2);
        previous_z = r_s16(projectile + 4);
        uint32 surface_y = r_u32(projectile + 52) - previous_y;
        uint32 surface_z = r_u32(projectile + 56) - previous_z;
        uint32 surface_distance = surface_x * surface_x + surface_y * surface_y + surface_z * surface_z;
        if ((sint32)target_distance < (sint32)surface_distance)
            w_u32(projectile + 80, 0);
        else
            w_u32(projectile + 88, 0);
    }
    if (r_u32(projectile + 80))
    {
        uint32 group = r_u32(projectile + 72);
        if (group != 0xFFFFFFFF)
            sub_80012C20(ticks, group, projectile + 8);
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
        w_u32(projectile + 68, 0);
        if (!r_u32(target - 48))
        {
            uint32 weapon_name = r_u32(projectile + 44);
            target = r_u32(projectile + 88);
            uint32 attacker = r_u32(projectile + 24);
            sub_800239C0(target, attacker, damage, projectile + 92, 0x800880CC, projectile + 28, weapon_name);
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
    uint32 collision = sub_80013484((const sint16 *)psx_addr(projectile, 6), (const sint16 *)psx_addr(projectile + 8, 6), 0, (uint32 *)psx_addr(projectile + 48, 32));
    if (collision == 1 && r_u32(projectile + 84))
    {
        uint32 x = r_u32(projectile + 48);
        w_u32(projectile + 80, 1);
        uint32 y = r_u32(projectile + 52);
        sint32 rounded_x = (sint32)(x + 2048) >> 12;
        sint32 rounded_y = (sint32)(y + 2048) >> 12;
        w_u16(projectile + 8, rounded_x);
        uint32 z = r_u32(projectile + 56);
        w_u16(projectile + 10, rounded_y);
        sint32 clipped_y = r_s16(projectile + 10);
        sint32 rounded_z = (sint32)(z + 2048) >> 12;
        w_u16(projectile + 12, rounded_z);
        sint32 clipped_x = r_s16(projectile + 8);
        sint16 clipped_z = rounded_z;
        w_u32(projectile + 48, clipped_x);
        w_u32(projectile + 52, clipped_y);
        w_u32(projectile + 56, clipped_z);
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
    w_u32(shape - 24, (sint32)length / 2);
    previous_x = r_s16(projectile);
    current_x = r_s16(projectile + 8);
    current_y = r_s16(projectile + 10);
    previous_z = r_s16(projectile + 4);
    current_z = r_s16(projectile + 12);
    previous_y = r_s16(projectile + 2);
    w_u16(shape - 20, (previous_x + current_x) / 2);
    w_u16(shape - 18, (previous_y + current_y) / 2);
    w_u16(shape - 16, (previous_z + current_z) / 2);
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800447D4(void)
{
    FUNCTION_MARKER(0x800447D4, "SCUS_942.49");
    uint32 index;
    uint32 cursor;
    uint32 sum;
    uint32 players;
    uint32 extra;
    if (r_u32(0x800D2F4C))
    {
        index = 0;
        cursor = 0x800D2E88;
        sint32 count = r_s32(0x800D2E90);
        if (count > 0)
        {
            do
            {
                w_u32(cursor + 388, 2);
                w_u32(cursor + 400, 0);
                count = r_s32(0x800D2E90);
                ++index;
                cursor += 144;
            } while ((sint32)index < count);
        }
        index = r_u32(0x800D2E90);
        sum = index + r_u32(0x800D2F38);
        cursor = 0x800D2E88 + index * 144;
        while ((sint32)index < (sint32)sum)
        {
            w_u32(cursor + 388, 2);
            w_u32(cursor + 400, 1);
            players = r_u32(0x800D2E90);
            extra = r_u32(0x800D2F38);
            ++index;
            sum = players + extra;
            cursor += 144;
        }
        if (r_u32(0x800D2F3C))
        {
            w_u32(0x800D2F3C, 0);
            w_u32(0x800D296C, 0);
        }
        else
            w_u32(0x800D2E9C, 0);
        w_u32(0x800D2F5C, 0xFFFFFFFF);
    }
    else
    {
        uint32 stage = r_u32(0x800D2E9C);
        w_u32(0x800D2E9C, stage + 1);
    }
    uint32 stage = r_u32(0x800D2E9C);
    uint32 difficulty = r_u32(0x800D2F10);
    players = r_u32(0x800D2E90);
    extra = r_u32(0x800D2F38);
    uint32 row = 0x8007EA18 + stage * 8;
    sint32 special = r_s8(row + 3);
    uint32 requested = r_u8(row + difficulty);
    uint32 limit = (special == -1 ? 8 : 7) - (players + extra);
    uint32 difference = requested - limit;
    uint32 opponents = limit + (difference & ((sint32)difference >> 31));
    w_u32(0x800D2E94, opponents);
    players = r_u32(0x800D2E90);
    extra = r_u32(0x800D2F38);
    opponents = r_u32(0x800D2E94);
    w_u32(0x800D2E98, players + extra + opponents);
    uint32 selected = 0;
    if ((sint32)opponents > 0)
    {
        for (;;)
        {
            sint32 random = sub_80039FD4();
            uint32 candidate = random % 16;
            uint32 scan = 0;
            for (; scan < 8; ++scan)
                if (candidate == r_s8(0x8007EA1B + scan * 8))
                    break;
            if (scan < 8)
                continue;
            players = r_u32(0x800D2E90);
            extra = r_u32(0x800D2F38);
            sum = players + extra + selected;
            uint32 duplicate = 0;
            for (scan = 0; (sint32)scan < (sint32)sum; ++scan)
                if (candidate == r_u32(0x800D2EA0 + scan * 4))
                    duplicate = 1;
            if (duplicate)
                continue;
            players = r_u32(0x800D2E90);
            extra = r_u32(0x800D2F38);
            sum = players + extra + selected;
            w_u32(0x800D2EA0 + sum * 4, candidate);
            opponents = r_u32(0x800D2E94);
            ++selected;
            if ((sint32)selected >= (sint32)opponents)
                break;
        }
    }
    sum = r_u32(0x800D2E98);
    if ((sint32)sum < 16)
    {
        stage = r_u32(0x800D2E9C);
        special = r_s8(0x8007EA1B + stage * 8);
        w_u32(0x800D2EA0 + sum * 4, special == -1 ? 16 : special);
    }
    w_u32(0x800D2F50, 0);
    w_u32(0x800D2F4C, 0);
    w_u32(0x800D2F54, 0);
    w_u32(0x800D2F58, 0);
    w_u32(0x800D2F40, 0);
    w_u32(0x800D2F44, 0);
    w_u32(0x800D2F48, 0);
    return 0x800D2E88;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8003CD8C(uint32 buffers)
{
    FUNCTION_MARKER(0x8003CD8C, "SCUS_942.49");
    DRAWENV environment;
    uint32 count = r_u32(0x800D2E88);
    uint32 index = (count - 1) * 4;
    uint32 selected_layout = r_u32(0x800D2E88 + index + 116);
    uint32 table = r_u32(0x8007E894 + index);
    uint32 layout = table + 72 * selected_layout + 4;
    uint32 projection = r_u16(layout);
    uint32 height;
    uint32 width;
    uint32 video_mode;
    uint32 frame;

    SetGeomScreen(projection);
    height = r_u16(layout + 6);
    width = r_u16(layout + 4);
    w_u16(0x80089E02, height);
    video_mode = r_u32(0x800D2F20);
    w_u16(0x80089E00, width);
    if (video_mode == 2)
    {
        width = r_u16(0x80089E00);
        height = r_u16(0x80089E02);
        width >>= 1;
        height >>= 1;
    }
    else
    {
        height = r_u16(0x80089E02) * 4;
        width = r_u16(0x80089E00) >> 1;
        height /= 5;
    }
    SetGeomOffset(width, height);
    for (frame = 0; frame < 2; ++frame)
    {
        uint32 buffer = buffers + 145288 * frame;
        sint32 surface_x = frame ? 320 : 0;
        uint32 color;
        uint32 player;
        w_u32(buffer, frame);
        SetDefDrawEnv(&environment, surface_x, 0, 320, 240);
        SetDefDispEnv((DISPENV *)psx_addr(buffer + 4, sizeof(DISPENV)), 320 - surface_x, 0, 320, 240);
        w_u16(buffer + 12, r_u16(0x800D2EE0));
        height = r_u16(0x800D2EE4);
        w_u16(buffer + 16, 256);
        w_u16(buffer + 18, 256);
        w_u16(buffer + 14, height);
        color = r_u8(0x800D2EF0);
        environment.isbg = 0;
        environment.dfe = 0;
        environment.tw.x = 0;
        environment.tw.y = 0;
        environment.tw.w = 0;
        environment.tw.h = 0;
        environment.dtd = color;
        SetDrawEnv((DR_ENV *)psx_addr(buffer + 24, sizeof(DR_ENV)), &environment);
        count = r_u32(0x800D2E88);
        for (player = 0; (sint32)player < (sint32)count;)
        {
            uint32 viewport = layout + 16 * player;
            uint32 packet = buffer + 138376 + 1728 * player;
            uint32 x = r_u16(viewport + 8);
            uint32 y = r_u16(viewport + 10);
            width = r_u16(0x80089E00);
            height = r_u16(0x80089E02);
            SetDefDrawEnv(&environment, x + surface_x, y, width, height);
            color = r_u8(0x800D2EF0);
            environment.isbg = 1;
            environment.dfe = 0;
            environment.tw.x = 0;
            environment.tw.y = 0;
            environment.tw.w = 0;
            environment.tw.h = 0;
            environment.dtd = color;
            sub_8003E190(draft_local_address(&environment.r0, sizeof(environment.r0)), draft_local_address(&environment.g0, sizeof(environment.g0)), draft_local_address(&environment.b0, sizeof(environment.b0)));
            SetDrawEnv((DR_ENV *)psx_addr(packet, sizeof(DR_ENV)), &environment);
            if (!r_u8(layout + 3))
                environment.isbg = 0;
            else
            {
                sint32 border_x = r_s16(viewport + 20);
                sint32 border_y = r_s16(viewport + 22);
                width = r_u16(0x80089E00);
                height = r_u16(0x80089E02);
                SetDefDrawEnv(&environment, border_x + surface_x, border_y, width, height);
                environment.isbg = 1;
                environment.r0 = 0;
                environment.g0 = 0;
                environment.b0 = 0;
            }
            SetDrawEnv((DR_ENV *)psx_addr(packet + 64, sizeof(DR_ENV)), &environment);
            count = r_u32(0x800D2E88);
            ++player;
        }
    }
    return 0;
}

/* Original SCUS_942.49 0x80018054, complete MIPS and pseudocode reviewed */
uint32 sub_80018054(uint32 vehicle)
{
    FUNCTION_MARKER(0x80018054, "SCUS_942.49");
    uint32 target;
    uint32 amplitude;
    if (r_s32(vehicle + 4392) > 0)
    {
        w_u32(vehicle + 4388, 682);
        uint32 remaining = r_u32(vehicle + 4392);
        target = r_u32(vehicle + 4396);
        w_u32(vehicle + 3952, 0);
        w_u32(vehicle + 4392, remaining - 1);
        if (target && sub_800470DC(target))
        {
            target = r_u32(vehicle + 4396);
            uint32 vehicle_x = r_u32(vehicle + 1556);
            uint32 vehicle_y = r_u32(vehicle + 1560);
            uint32 target_x = r_u32(target + 1556);
            uint32 vehicle_z = r_u32(vehicle + 1564);
            uint32 target_y = r_u32(target + 1560);
            uint32 target_z = r_u32(target + 1564);
            sint32 distance = sub_80015764(target_x - vehicle_x, target_y - vehicle_y, target_z - vehicle_z);
            if (distance >= 1025)
                w_u32(vehicle + 4396, 0);
            else
            {
                uint32 resource_id = r_u32(vehicle + 3928);
                uint32 damage_argument = r_u32(0x8007FE8C + (resource_id << 2));
                target = r_u32(vehicle + 4396);
                if (!sub_800239C0(target, vehicle, 15, 0, 0x80087E70, damage_argument))
                    w_u32(vehicle + 4396, 0);
                else
                {
                    uint32 position[4] = {0};
                    MATRIX matrix = {0};
                    sint16 axis[4] = {0};
                    sint16 target_axis[4] = {0};
                    uint32 flags;
                    uint32 position_address = DRAFT_LOCAL_ADDRESS(position, sizeof(position));
                    uint32 matrix_address = DRAFT_LOCAL_ADDRESS(&matrix, sizeof(matrix));
                    uint32 flags_address = DRAFT_LOCAL_ADDRESS(&flags, sizeof(flags));
                    uint32 phase = r_u32(vehicle + 4384);
                    sint32 angle = (sint32)(((phase * 3) << 11) + 2048) >> 12;
                    uint32 sine = sub_8005AF24(angle);
                    sint32 modulation = (sint32)((sine * 51 << 2) + 2048) >> 12;
                    amplitude = r_u32(vehicle + 4388) - 204 + modulation;
                    w_u32(vehicle + 4388, amplitude);
                    /* The callee overwrites a3 before reading it */
                    uint32 node = sub_80025F98(vehicle, 0, 4);
                    sub_8005BD24(vehicle + 1536);
                    sub_8005BDB4(vehicle + 1536);
                    sub_8005C3C4(node + 16, position_address, flags_address);
                    sint16 axis_x = r_s16(vehicle + 1540);
                    sint16 axis_y = r_s16(vehicle + 1546);
                    sint16 axis_z = r_s16(vehicle + 1552);
                    axis[0] = axis_x;
                    axis[1] = axis_y;
                    axis[2] = axis_z;
                    sub_80014EDC(position, axis, r_u32(vehicle + 4388), &matrix);
                    target = r_u32(vehicle + 4396);
                    sub_8005B504(matrix_address, target + 1536, target + 1536);
                    sub_80015298((MATRIX *)psx_addr(r_u32(vehicle + 4396) + 1536, 18));
                    target = r_u32(vehicle + 4396);
                    sint16 target_x_axis = r_s16(target + 1538);
                    sint16 target_y_axis = r_s16(target + 1544);
                    sint16 target_z_axis = r_s16(target + 1550);
                    target_axis[0] = target_x_axis;
                    target_axis[1] = target_y_axis;
                    target_axis[2] = target_z_axis;
                    target = r_u32(vehicle + 4396);
                    sint32 extent = r_s16(target + 1018);
                    sub_80014080(target + 1556, extent / 2, target_axis, position);
                    sub_80023B38(r_u32(vehicle + 4396));
                    sub_80023BFC(r_u32(vehicle + 4396));
                }
            }
        }
        amplitude = r_u32(vehicle + 4388);
        uint32 sound = r_u32(vehicle + 4400);
        sint32 pitch = (sint32)(((amplitude * 3) << 10) + 2048) >> 12;
        sub_80038AFC(sound, pitch + 1536);
    }
    else
    {
        if (r_u32(vehicle + 4396))
            w_u32(vehicle + 4396, 0);
        amplitude = r_u32(vehicle + 4388);
        if ((sint32)amplitude > 0)
        {
            sint32 pitch = (sint32)(((amplitude * 3) << 10) + 2048) >> 12;
            sub_80038AFC(r_u32(vehicle + 4400), pitch + 1536);
            uint32 difference = 8 - r_u32(vehicle + 4388);
            uint32 negative_mask = (sint32)difference >> 31;
            w_u32(vehicle + 4388, 0 - (difference & negative_mask));
        }
        else
        {
            uint32 sound = r_u32(vehicle + 4400);
            if (sound)
            {
                sub_8004A570(sound);
                w_u32(vehicle + 4400, 0);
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
uint32 sub_80021E44(const sint16 *origin, const uint32 *vector, const sint16 *minimum, const sint16 *maximum, uint32 *output)
{
    FUNCTION_MARKER(0x80021E44, "SCUS_942.49");
    uint32 point[3];
    point[0] = vector[0];
    point[1] = vector[1];
    point[2] = vector[2];
    sint16 plane[3] = {0};
    sint32 fraction[3];
    fraction[0] = r_s32(0x80088020);
    fraction[1] = r_s32(0x80088024);
    fraction[2] = r_s32(0x80088028);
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
uint32 sub_8002E2D4(uint32 object, uint32 ordering_table, uint32 *cursor, uint32 packet_end)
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
    uint32 first_quad_address = draft_local_address(first_quad, sizeof(first_quad));
    uint32 second_quad_address = draft_local_address(second_quad, sizeof(second_quad));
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
        sub_8002A940(second_quad_address, colors, ordering_table, cursor, 1, packet_end, 64);
        sub_8002A940(first_quad_address, colors, ordering_table, cursor, 1, packet_end, 64);
        colors[0] += increment;
        colors[2] = colors[0];
        count = r_u8(object + 316);
        ++drawn;
        limit = count - 1;
    } while (drawn < limit);
    return 0;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80041FA4(uint32 descriptor, uint32 polygons, uint32 vertices, uint32 ordering_table, uint32 *cursor_address, uint32 end)
{
    FUNCTION_MARKER(0x80041FA4, "SCUS_942.49");
    uint32 cursor = *cursor_address;
    uint32 available = (end - cursor) / 36;
    sint32 remaining = r_u8(descriptor);
    uint32 face_count;
    uint32 difference;
    uint32 result;
    uint32 scratch = 0x1F7FFFF4;
    uint32 index;
    uint32 packet_words;
    uint32 packet_bytes;
    polygons += r_u32(descriptor + 4);
    vertices += r_u16(descriptor + 2) * 8;
    face_count = r_u8(descriptor + 1);
    difference = face_count - available;
    result = (sint32)difference < 0 ? difference : 0;
    face_count = available + result;
    while (remaining > 0)
    {
        uint32 words[6];
        SVECTOR input[3];
        sint32 screen[3];
        sint32 depth[3];
        for (index = 0; index < 6; ++index)
            words[index] = r_u32(vertices + index * 4);
        for (index = 0; index < 3; ++index)
        {
            input[index].vx = words[index * 2];
            input[index].vy = words[index * 2] >> 16;
            input[index].vz = words[index * 2 + 1];
            input[index].pad = 0;
        }
        scratch += 12;
        gte_project3_full_depth(input, screen, depth, NULL);
        remaining -= 3;
        vertices += 24;
        w_u32(scratch, screen[0]);
        w_u32(scratch + 4, screen[1]);
        w_u32(scratch + 8, screen[2]);
    }
    for (index = 0; index < face_count; ++index, polygons += 20)
    {
        uint32 first_index = r_u8(polygons + 4);
        uint32 second_index = r_u8(polygons + 5);
        uint32 third_index = r_u8(polygons + 6);
        uint32 double_sided = r_u8(polygons + 15);
        uint32 type = r_u8(polygons + 3);
        uint32 first = r_u32(0x1F800000 + first_index * 4);
        uint32 second = r_u32(0x1F800000 + second_index * 4);
        uint32 third = r_u32(0x1F800000 + third_index * 4);
        uint32 head;
        sint32 first_clip;
        sint32 second_clip;
        /* canonical icon resources contain only triangles and quads */
        XASSERT(type == 0x30 || type == 0x38);
        if (type == 0x38)
        {
            uint32 fourth_index;
            uint32 fourth;
            w_u32(cursor + 8, r_u32(0x1F800000 + first_index * 4));
            first_clip = NormalClip(first, second, third);
            w_u32(cursor + 16, r_u32(0x1F800000 + second_index * 4));
            w_u32(cursor + 24, r_u32(0x1F800000 + third_index * 4));
            fourth_index = r_u8(polygons + 7);
            fourth = r_u32(0x1F800000 + fourth_index * 4);
            second_clip = NormalClip(fourth, second, third);
            if (!double_sided && second_clip > 0 && first_clip <= 0)
                continue;
            w_u32(cursor + 32, r_u32(0x1F800000 + fourth_index * 4));
            w_u32(cursor + 4, r_u32(polygons));
            w_u32(cursor + 12, r_u32(polygons + 8));
            w_u32(cursor + 20, r_u32(polygons + 12));
            w_u32(cursor + 28, r_u32(polygons + 16));
            packet_words = 8;
            packet_bytes = 36;
        }
        else
        {
            first_clip = NormalClip(first, second, third);
            if (!double_sided && first_clip <= 0)
                continue;
            w_u32(cursor + 8, r_u32(0x1F800000 + first_index * 4));
            w_u32(cursor + 16, r_u32(0x1F800000 + second_index * 4));
            w_u32(cursor + 24, r_u32(0x1F800000 + third_index * 4));
            w_u32(cursor + 4, r_u32(polygons));
            w_u32(cursor + 12, r_u32(polygons + 8));
            w_u32(cursor + 20, r_u32(polygons + 12));
            packet_words = 6;
            packet_bytes = 28;
        }
        head = r_u32(ordering_table);
        w_u32(cursor, (head & 0xFFFFFF) | (packet_words << 24));
        w_u32(ordering_table, cursor & 0xFFFFFF);
        cursor += packet_bytes;
    }
    *cursor_address = cursor;
    return face_count ? 0 : result;
}

/* Original SCUS_942.49 0x800277CC, complete MIPS and pseudocode reviewed */
uint32 sub_800277CC(uint32 effect, const uint32 *parameters)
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
                sub_8004A294(22, (uint32)sound, 22, point_x, point_y, point_z, sound_volume);
            else
                sub_8004A294(22, (uint32)sound, 30, point_x, point_y, point_z, sound_volume, sound_owner);
        }
    }
    uint32 delta = 1 - lifetime;
    uint32 mask = (sint32)delta >> 31;
    uint32 value = 1 - (delta & mask);
    delta = value - 30;
    mask = (sint32)delta >> 31;
    lifetime = (delta & mask) + 30;
    uint32 frame_ticks = 30 / lifetime;
    uint32 animations = r_u32(0x80089CE8);
    w_u16(effect + 20, size);
    w_u16(effect + 22, size);
    w_u32(effect + 28, animations + kind * 104);
    uint32 color = r_u32(0x8007E090 + (kind << 2));
    w_u32(effect + 24, color);
    w_u8(effect + 27, 0);
    w_u16(effect + 6, frame_ticks);
    return 1;
}
