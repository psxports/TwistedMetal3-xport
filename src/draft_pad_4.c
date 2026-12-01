#include "game_draft_support.h"
#include "game_draft_signatures.h"

/* Original SCUS_942.49 0x8001DDD8, complete MIPS and pseudocode reviewed */
uint32 sub_8001DDD8(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001DDD8, "SCUS_942.49");
    uint32 transition = sub_8001AE7C(vehicle);
    if (transition)
        return transition;
    transition = sub_8001AE3C(vehicle);
    if (transition)
        return transition;
    transition = sub_8001AF24(vehicle);
    if (transition)
        return transition;
    transition = sub_8001B010(vehicle);
    if (transition)
        return transition;
    uint32 target = r_u32(vehicle + 3684);
    if (!target)
        return sub_8001C23C(vehicle) ? 0x8001CA04 : 0;
    uint32 record = r_u32(vehicle + 3688);
    if (!record)
    {
        sint32 target_node = r_s16(target + 3386);
        if (sub_8001BD70(vehicle, target_node) || sub_8001C23C(vehicle))
            return 0x8001CA04;
        return 0;
    }
    uint32 resource = r_u32(vehicle + 4040);
    sint32 distance = r_s16(record + 4);
    sint32 threshold = r_s16(resource + 106);
    if (threshold < distance)
        return 0x8001D888;
    if (r_u32(vehicle + 3948))
    {
        sint32 speed = r_s16(vehicle + 3392);
        sint32 axis_x = r_s16(vehicle + 1540);
        sint32 velocity_x = speed * axis_x / 4096;
        sint32 axis_z = r_s16(vehicle + 1552);
        sint32 velocity_z = speed * axis_z / 4096;
        w_u16(vehicle + 3356, velocity_x);
        uint32 resource = r_u32(vehicle + 4040);
        w_u16(vehicle + 3358, velocity_z);
        axis_x = r_s16(vehicle + 1540);
        axis_z = r_s16(vehicle + 1552);
        sint32 radius = r_s16(resource + 90);
        uint32 probe = (uint32)radius * (axis_x - axis_z);
        resource = r_u32(vehicle + 4040);
        w_u16(vehicle + 3360, (sint32)probe / 4096);
        axis_z = r_s16(vehicle + 1552);
        axis_x = r_s16(vehicle + 1540);
        radius = r_s16(resource + 90);
        probe = (uint32)radius * (axis_z + axis_x);
        resource = r_u32(vehicle + 4040);
        w_u16(vehicle + 3362, (sint32)probe / 4096);
        axis_x = r_s16(vehicle + 1540);
        axis_z = r_s16(vehicle + 1552);
        radius = r_s16(resource + 90);
        probe = (uint32)radius * (axis_x + axis_z);
        resource = r_u32(vehicle + 4040);
        w_u16(vehicle + 3364, (sint32)probe / 4096);
        axis_z = r_s16(vehicle + 1552);
        axis_x = r_s16(vehicle + 1540);
        radius = r_s16(resource + 90);
        probe = (uint32)radius * (axis_z - axis_x);
        w_u16(vehicle + 3366, (sint32)probe / 4096);
        uint32 model = r_u32(vehicle + 3396);
        uint32 node = r_u32(vehicle + 3400);
        uint32 main_blocked = sub_800163A0(model, node, vehicle + 3348, (const sint16 *)psx_addr(vehicle + 3356, 4), vehicle + 3372);
        model = r_u32(vehicle + 3396);
        node = r_u32(vehicle + 3400);
        uint32 left_blocked = sub_800163A0(model, node, vehicle + 3348, (const sint16 *)psx_addr(vehicle + 3360, 4), 0);
        model = r_u32(vehicle + 3396);
        node = r_u32(vehicle + 3400);
        uint32 right_blocked = sub_800163A0(model, node, vehicle + 3348, (const sint16 *)psx_addr(vehicle + 3364, 4), 0);
        uint32 obstructed = left_blocked && right_blocked;
        if (!obstructed && main_blocked)
        {
            resource = r_u32(vehicle + 4040);
            speed = r_s16(vehicle + 3392);
            radius = r_s16(resource + 90);
            obstructed = speed < radius;
        }
        if (obstructed)
        {
            if (r_s16(vehicle + 3392) >= 201)
            {
                w_u8(vehicle + 3331, 0);
                w_u8(vehicle + 3332, 15);
                w_u8(vehicle + 3330, 0);
                return 0;
            }
            resource = r_u32(vehicle + 4040);
            record = r_u32(vehicle + 3688);
            uint32 acceleration = r_u8(resource + 85);
            w_u8(vehicle + 3332, 0);
            w_u8(vehicle + 3331, acceleration);
            sint32 angle = r_s16(record + 6);
            w_u8(vehicle + 3330, angle < 0 ? -16 : 16);
            sub_8001C9EC(vehicle);
            return 0;
        }
        record = r_u32(vehicle + 3688);
        uint32 angle_bits = r_u16(record + 6);
        sint32 angle = (sint16)angle_bits;
        sint32 turn = 0;
        if ((uint16)(angle_bits + 2048) < 4097)
        {
            if (angle < 0)
            {
                if (!right_blocked)
                    turn = 16;
            }
            else if (!left_blocked)
                turn = -16;
        }
        else if (angle < 0)
        {
            if (!right_blocked)
                turn = (angle + 4096) / 128;
        }
        else if (!left_blocked)
            turn = (angle - 4096) / 128;
        w_u8(vehicle + 3330, turn);
        if (main_blocked)
        {
            record = r_u32(vehicle + 3688);
            resource = r_u32(vehicle + 4040);
            distance = r_s16(record + 4);
            threshold = r_s16(resource + 104);
            if (threshold < distance)
                return 0x8001D888;
            sub_8001C91C(vehicle);
            return 0;
        }
        resource = r_u32(vehicle + 4040);
        uint32 acceleration = r_u8(resource + 84);
        w_u8(vehicle + 3332, 0);
        w_u8(vehicle + 3331, acceleration);
        return 0;
    }
    sint32 speed = r_s16(vehicle + 3392);
    sint32 axis_x = r_s16(vehicle + 1540);
    sint32 velocity_x = speed * axis_x;
    uint32 timer = r_u16(vehicle + 3338) + 1;
    w_u16(vehicle + 3338, timer);
    sint32 reverse_x = (velocity_x / 4096) * -2048 / 4096;
    speed = r_s16(vehicle + 3392);
    sint32 axis_z = r_s16(vehicle + 1552);
    sint32 velocity_z = speed * axis_z;
    w_u16(vehicle + 3356, reverse_x);
    sint32 reverse_z = (velocity_z / 4096) * -2048 / 4096;
    w_u16(vehicle + 3358, reverse_z);
    w_u16(vehicle + 3360, 0);
    w_u16(vehicle + 3362, 0);
    w_u16(vehicle + 3364, 0);
    w_u16(vehicle + 3366, 0);
    uint32 model = r_u32(vehicle + 3396);
    uint32 node = r_u32(vehicle + 3400);
    uint32 blocked = sub_800163A0(model, node, vehicle + 3348, (const sint16 *)psx_addr(vehicle + 3356, 4), vehicle + 3372);
    uint32 recover = r_s16(vehicle + 3338) >= 41 || blocked;
    if (!recover)
    {
        record = r_u32(vehicle + 3688);
        uint32 angle = r_u16(record + 6);
        recover = (uint16)(angle + 682) < 1365;
    }
    if (recover)
    {
        sub_8001C9F8(vehicle);
        return 0x8001D888;
    }
    return 0;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80025AC0(uint32 object, uint32 ordering, uint32 *cursor, uint32 end, uint32 view)
{
    SVECTOR vertices[4] = {0};
    uint32 matrix_words[8];
    sint32 projection, flags;
    uint32 primary = 0, secondary = 0;
    sint32 largest = 0, second_largest = 0;
    uint32 packet, selector;
    const uint32 *matrix;
    FUNCTION_MARKER(0x80025AC0, "SCUS_942.49");
    packet = *cursor;
    if (packet + 32 >= end)
        return 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint32 component = r_s16(object + 1542 + 2 * axis);
        sint32 magnitude = component < 0 ? -component : component;
        if (magnitude > largest)
        {
            second_largest = largest;
            largest = magnitude;
            secondary = primary;
            primary = axis;
            if (component < 0)
                primary += 3;
        }
        else if (magnitude > second_largest)
        {
            second_largest = magnitude;
            secondary = axis;
            if (component < 0)
                secondary += 3;
        }
    }
    /* a zero row leaves the original secondary selector undefined */
    if (largest == 0)
        return 0;
    if (primary >= 3)
    {
        primary -= 3;
        secondary = secondary < 3 ? secondary + 3 : secondary - 3;
    }
    if (primary < secondary)
    {
        if (secondary >= 3 && primary < secondary - 3)
            --secondary;
        --secondary;
    }
    selector = 0x8007DF88 + (primary << 4) + (secondary << 2);
    matrix = (const uint32 *)psx_addr(object + 1536, 32);
    if (r_u32(object + 4072))
    {
        for (uint32 index = 0; index < 8; ++index)
            matrix_words[index] = r_u32(object + 1536 + index * 4);
        uint32 phase = r_u32(object + 4072) - 6;
        uint32 magnitude = (sint32)phase < 0 ? 0 - phase : phase;
        sint32 shifted = magnitude << 12;
        sint64 product = (sint64)shifted * 0x2AAAAAAB;
        sint32 scale = (product >> 32) - (shifted >> 31);
        VECTOR scale_vector = {scale, scale, scale, 0};
        ScaleMatrixL((MATRIX *)matrix_words, &scale_vector);
        matrix = matrix_words;
    }
    for (uint32 block = 0; block < 2; ++block)
    {
        uint32 words[4];
        for (uint32 index = 0; index < 4; ++index)
            words[index] = matrix[block * 4 + index];
        for (uint32 index = 0; index < 4; ++index)
            xport_gte_write_control(block * 4 + index, words[index]);
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 corner = r_u8(selector + index);
        uint32 position = object + 952 + 8 * corner;
        xport_gte_write_data(0, r_u32(position));
        xport_gte_write_data(1, r_u32(position + 4));
        xport_gte_execute(0x480012);
        uint32 x = xport_gte_read_data(25);
        uint32 z = xport_gte_read_data(27);
        vertices[index].vx = x;
        vertices[index].vz = z;
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 corner = r_u8(selector + index);
        uint32 particle = object + 112 * corner;
        sint32 x = r_s16(particle + 1604);
        sint32 y = r_s16(particle + 1606);
        sint32 z = r_s16(particle + 1608);
        vertices[index].vy = sub_80013420(x, y, z);
    }
    uint32 shade = r_u32(object + 56) >> 3;
    uint32 color = shade | (shade << 8) | (shade << 16) | 0x2A000000;
    for (uint32 block = 0; block < 2; ++block)
    {
        uint32 words[4];
        for (uint32 index = 0; index < 4; ++index)
            words[index] = r_u32(view + block * 16 + index * 4);
        for (uint32 index = 0; index < 4; ++index)
            xport_gte_write_control(block * 4 + index, words[index]);
    }
    RotTransPers4(&vertices[0], &vertices[1], &vertices[2], &vertices[3], (sint32 *)psx_addr(packet + 8, 4), (sint32 *)psx_addr(packet + 12, 4), (sint32 *)psx_addr(packet + 16, 4), (sint32 *)psx_addr(packet + 20, 4), &projection, &flags);
    w_u32(packet + 4, color);
    uint32 old_link = r_u32(ordering);
    w_u32(packet, (old_link & 0xFFFFFF) | 0x05000000);
    uint32 draw_mode = packet + 24;
    w_u32(ordering, packet & 0xFFFFFF);
    w_u8(draw_mode + 3, 1);
    uint32 dither = r_u32(0x800D2EF0);
    w_u32(draw_mode + 4, dither ? 0xE1000200 : 0xE1000000);
    uint32 tag = r_u32(draw_mode);
    old_link = r_u32(ordering);
    w_u32(draw_mode, (tag & 0xFF000000) | (old_link & 0xFFFFFF));
    old_link = r_u32(ordering);
    uint32 result = (old_link & 0xFF000000) | (draw_mode & 0xFFFFFF);
    w_u32(ordering, result);
    *cursor = draw_mode + 8;
    return result;
}

/* Original SCUS_942.49 0x8001C354, complete MIPS and pseudocode reviewed */
uint32 sub_8001C354(uint32 vehicle)
{
    FUNCTION_MARKER(0x8001C354, "SCUS_942.49");
    uint32 selected = r_u8(vehicle + 3395);
    uint32 count = r_u8(vehicle + 3394);
    w_u8(vehicle + 3714, 0);
    if (selected + 1 >= count)
    {
        selected = r_u8(vehicle + 3395);
        w_u16(vehicle + 3704, 4096);
        uint32 node_id = r_u16(vehicle + 3716 + 2 * selected);
        uint32 nodes = r_u32(0x80089F00);
        uint32 kind = r_u8(nodes + 28 * node_id + 9);
        uint32 speed = 1000;
        if (kind)
        {
            uint32 resource = r_u32(vehicle + 4040);
            speed = r_u16(resource + 86);
        }
        w_u16(vehicle + 3706, speed);
        return speed;
    }
    uint32 resource = r_u32(vehicle + 4040);
    uint32 speed = r_u16(resource + 86);
    selected = r_u8(vehicle + 3395);
    w_u16(vehicle + 3704, 4096);
    w_u16(vehicle + 3706, speed);
    uint32 node_id = r_u16(vehicle + 3716 + 2 * selected);
    uint32 nodes = r_u32(0x80089F00);
    uint32 node_x = r_u16(nodes + 28 * node_id);
    uint32 own_x = r_u16(vehicle + 3348);
    sint32 dx = (sint16)(node_x - own_x);
    uint32 squared_x = dx * dx;
    selected = r_u8(vehicle + 3395);
    node_id = r_u16(vehicle + 3716 + 2 * selected);
    uint32 node_z = r_u16(nodes + 28 * node_id + 2);
    uint32 own_z = r_u16(vehicle + 3350);
    sint32 dz = (sint16)(node_z - own_z);
    uint32 squared_z = dz * dz;
    sint32 length = sub_8005B124(squared_x + squared_z);
    sint16 previous_x;
    sint16 previous_z;
    if (length)
    {
        sint32 normalized_x = dx * 4096 / length;
        sint32 normalized_z = dz * 4096 / length;
        previous_x = normalized_x;
        previous_z = normalized_z;
    }
    else
    {
        previous_x = 0;
        previous_z = 0;
    }
    selected = r_u8(vehicle + 3395);
    count = r_u8(vehicle + 3394);
    uint32 index = selected + 1;
    if (index >= count)
        return 0;
    uint32 total_distance = 0;
    for (;;)
    {
        uint32 previous_path = vehicle + 2 * (index - 1);
        uint32 current_path = vehicle + 2 * index;
        uint32 previous_id = r_u16(previous_path + 3716);
        nodes = r_u32(0x80089F00);
        uint32 previous_node = nodes + 28 * previous_id;
        uint32 previous_kind = r_u8(previous_node + 9);
        if (previous_kind == 1)
        {
            uint32 current_id = r_u16(current_path + 3716);
            if (r_u8(nodes + 28 * current_id + 9) == 1)
                return 1;
        }
        sint32 distance_limit = r_s16(vehicle + 3710);
        if (distance_limit < (sint32)total_distance)
            return 1;
        uint32 current_id = r_u16(current_path + 3716);
        uint32 current_x = r_u16(nodes + 28 * current_id);
        uint32 previous_node_x = r_u16(previous_node);
        dx = (sint16)(current_x - previous_node_x);
        squared_x = dx * dx;
        current_id = r_u16(current_path + 3716);
        previous_id = r_u16(previous_path + 3716);
        uint32 current_z = r_u16(nodes + 28 * current_id + 2);
        uint32 previous_node_z = r_u16(nodes + 28 * previous_id + 2);
        dz = (sint16)(current_z - previous_node_z);
        squared_z = dz * dz;
        length = sub_8005B124(squared_x + squared_z);
        sint16 direction_x;
        sint16 direction_z;
        if (length)
        {
            sint32 normalized_x = dx * 4096 / length;
            sint32 normalized_z = dz * 4096 / length;
            direction_x = normalized_x;
            direction_z = normalized_z;
        }
        else
        {
            direction_x = 0;
            direction_z = 0;
        }
        uint32 dot_x = previous_x * direction_x;
        uint32 dot_z = previous_z * direction_z;
        total_distance += length;
        sint32 dot = (sint32)(dot_x + dot_z) / 4096;
        if (dot < -4096)
            dot = -4096;
        else if (dot > 4096)
            dot = 4096;
        sint32 angle;
        if (dot < 0)
            angle = -r_s16(0x8007BCF4 - 2 * dot);
        else
            angle = r_s16(0x8007BCF4 + 2 * dot);
        angle += 2048;
        sint32 score = angle * angle / 4096;
        sint32 minimum_score = r_s16(vehicle + 3704);
        if (score < minimum_score)
        {
            resource = r_u32(vehicle + 4040);
            w_u16(vehicle + 3704, score);
            sint32 resource_speed = r_s16(resource + 86);
            sint32 scaled_speed = resource_speed * score / 4096;
            w_u16(vehicle + 3706, scaled_speed);
            if ((sint16)scaled_speed < 1000)
                w_u16(vehicle + 3706, 1000);
        }
        previous_x = direction_x;
        previous_z = direction_z;
        count = r_u8(vehicle + 3394);
        ++index;
        if (index >= count)
            return 0;
    }
}

/* Original SCUS_942.49 0x80017C30, complete MIPS and pseudocode reviewed */
uint32 sub_80017C30(uint32 object, const uint32 *payload, const sint16 *position, const sint16 *heading)
{
    FUNCTION_MARKER(0x80017C30, "SCUS_942.49");
    if (r_u32(0x800896CC))
    {
        w_u32(0x8008A1B0, 4096);
        w_u32(0x8008A1B4, 4096);
        w_u32(0x8008A1B8, 4096);
        w_u32(0x8008A1A0, 4096);
        w_u32(0x800896CC, 0);
        w_u32(0x8008A1A4, 4096);
        w_u32(0x8008A1A8, 4096);
    }
    uint32 resource_id = payload[0];
    uint32 parameter_1 = payload[1];
    uint32 variant = payload[2];
    uint32 mode = payload[3];
    sub_800566A4(object, 0, 4404);
    w_u32(object + 3920, parameter_1);
    w_u32(object + 3924, variant);
    w_u32(object + 3928, resource_id);
    uint32 resource = sub_80026B24(resource_id, 0);
    w_u32(object + 4040, resource);
    if (!resource)
        w_u32(object + 4040, 0x8007DCF8);
    w_u32(object + 3948, 2);
    w_u32(object + 3996, 0xFFFFFFFF);
    w_u8(object + 3976, 65);
    w_u32(object + 3940, 15);
    w_u32(object + 3968, 15);
    w_u8(object + 3977, 192);
    w_u32(object + 3932, 0);
    w_u32(object + 3936, 0);
    w_u32(object + 3956, 0);
    w_u32(object + 3952, 0);
    w_u32(object + 3960, 0);
    w_u32(object + 3964, 0);
    w_u16(object + 4108, 0);
    w_u16(object + 4110, 0);
    uint32 difficulty = r_u32(0x800D2F10);
    uint32 value = r_u32(0x8008A1B0 + difficulty * 4);
    w_u32(object + 4080, value);
    w_u32(object + 4076, value);
    difficulty = r_u32(0x800D2F10);
    value = r_u32(0x8008A1A0 + difficulty * 4);
    w_u32(object + 4088, value);
    w_u32(object + 4084, value);
    difficulty = r_u32(0x800D2F10);
    resource = r_u32(object + 4040);
    sint32 initial_value = r_s16(resource + (mode * 3 + difficulty) * 2 + 66);
    w_u32(object + 4096, initial_value);
    w_u32(object + 4092, initial_value);
    if (mode == 1)
    {
        variant = r_u32(object + 3924);
        uint32 settings = 0x800D2E88 + variant * 144;
        sint32 high = r_u8(settings + 326);
        sint32 low = r_u8(settings + 325);
        sint32 denominator = high - low;
        w_u16(object + 3978, denominator ? 65536 / denominator : -1);
        high = r_u8(settings + 370);
        low = r_u8(settings + 369);
        denominator = high - low;
        w_u16(object + 3980, denominator ? 65536 / denominator : -1);
        uint32 high_offset = r_s16(settings + 298) == 1 ? 6 : 3;
        sint32 selection = r_s16(settings + 298);
        high = r_u8(settings + high_offset + 326);
        uint32 low_offset = selection == 1 ? 6 : 3;
        low = r_u8(settings + low_offset + 325);
        denominator = high - low;
        w_u16(object + 3982, denominator ? 61440 / denominator : -1);
        high = r_u8(settings + 364);
        low = r_u8(settings + 363);
        denominator = high - low;
        w_u16(object + 3984, denominator ? 61440 / denominator : -1);
        high = r_u8(settings + 367);
        low = r_u8(settings + 366);
        denominator = high - low;
        w_u16(object + 3986, denominator ? 61440 / denominator : -1);
        high_offset = r_s16(settings + 298) == 1 ? 3 : 6;
        selection = r_s16(settings + 298);
        high = r_u8(settings + high_offset + 326);
        low_offset = selection == 1 ? 3 : 6;
        low = r_u8(settings + low_offset + 325);
        denominator = high - low;
        w_u16(object + 3988, denominator ? 61440 / denominator : -1);
        high = r_u8(settings + 364);
        low = r_u8(settings + 363);
        denominator = high - low;
        w_u16(object + 3990, denominator ? 61440 / denominator : -1);
        high = r_u8(settings + 367);
        low = r_u8(settings + 366);
        denominator = high - low;
        w_u16(object + 3992, denominator ? 61440 / denominator : -1);
    }
    sub_8001E430(object, position, heading);
    sub_8001978C(object, mode);
    sub_800267F0(object);
    sub_8001EC44(object, 0);
    sub_800337F4(object);
    uint32 x = r_u32(object + 1580);
    uint32 y = r_u32(object + 1584);
    uint32 z = r_u32(object + 1588);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    resource = r_u32(object + 4040);
    uint32 sound_id = r_u8(resource + 54);
    uint32 sound_mode = 1;
    uint32 sound = sub_8004A294(22, sound_id, sound_mode, object);
    w_u32(object + 4376, sound);
    sub_80046944(object);
    return 1;
}

/* Original SCUS_942.49 0x80029AB0, complete MIPS and pseudocode reviewed */
uint32 sub_80029AB0(uint32 geometry, uint32 primitives, uint32 vertices, uint32 texture_index, uint32 color, uint32 ordering_table, uint32 *packet_pointer, uint32 packet_end)
{
    FUNCTION_MARKER(0x80029AB0, "SCUS_942.49");
    uint32 face_count = r_u8(geometry + 1);
    uint32 packet = *packet_pointer;
    if (packet + face_count * 52 >= packet_end)
        return 0;
    uint32 vertex = vertices + (r_u16(geometry + 2) << 3);
    uint32 primitive_offset = r_u32(geometry + 4);
    sint32 remaining = r_u8(geometry);
    uint32 primitive = primitives + primitive_offset;
    uint32 projected = 0x1F800000;
    uint32 depths = 0x1F800200;
    while (remaining > 0)
    {
        for (uint32 word = 0; word < 6; ++word)
            xport_gte_write_data(word, r_u32(vertex + (word << 2)));
        xport_gte_execute(0x4A280030);
        for (uint32 index = 0; index < 3; ++index)
            w_u32(projected + (index << 2), xport_gte_read_data(12 + index));
        for (uint32 index = 0; index < 3; ++index)
            w_u32(depths + (index << 2), xport_gte_read_data(17 + index));
        remaining -= 3;
        vertex += 24;
        projected += 12;
        depths += 12;
    }
    if (!r_u8(geometry + 1))
        return 1;
    uint32 texture_offset = texture_index * 12;
    uint32 face = 0;
    do
    {
        uint32 opcode = r_u8(primitive + 3);
        uint32 quad = opcode == 0x2C || opcode == 0x2E;
        if (!quad && opcode != 0x24 && opcode != 0x26)
            return 0;
        uint32 double_sided = r_u8(primitive + 1);
        uint32 index0 = r_u8(primitive + 4);
        uint32 index1 = r_u8(primitive + 5);
        uint32 texture = r_u32(primitive + 8) + texture_offset;
        uint32 index2 = r_u8(primitive + 6);
        uint32 screen0 = 0x1F800000 + (index0 << 2);
        uint32 screen1 = 0x1F800000 + (index1 << 2);
        uint32 screen2 = 0x1F800000 + (index2 << 2);
        xport_gte_write_data(12, r_u32(screen0));
        xport_gte_write_data(13, r_u32(screen1));
        xport_gte_write_data(14, r_u32(screen2));
        w_u32(packet + 12, r_u32(texture));
        w_u32(packet + 20, r_u32(texture + 4));
        xport_gte_execute(0x4B400006);
        sint32 depth;
        uint32 size;
        if (quad)
        {
            w_u32(packet + 8, r_u32(screen0));
            w_u32(packet + 16, r_u32(screen1));
            w_u32(packet + 24, r_u32(screen2));
            sint32 first_area = xport_gte_read_data(24);
            uint32 index3 = r_u8(primitive + 7);
            uint32 screen3 = 0x1F800000 + (index3 << 2);
            xport_gte_write_data(12, r_u32(screen3));
            w_u16(packet + 28, r_u16(texture + 8));
            w_u16(packet + 36, r_u16(texture + 10));
            xport_gte_execute(0x4B400006);
            uint32 depth0 = r_u32(0x1F800200 + (index0 << 2));
            uint32 depth1 = r_u32(0x1F800200 + (index1 << 2));
            uint32 sum = depth0 + depth1;
            uint32 depth2 = r_u32(0x1F800200 + (index2 << 2));
            uint32 depth3 = r_u32(0x1F800200 + (index3 << 2));
            sum += depth2;
            sum += depth3;
            depth = (sint32)sum >> 4;
            sint32 second_area = xport_gte_read_data(24);
            if ((!double_sided && second_area > 0 && first_area <= 0) || depth < 41)
            {
                primitive += 12;
                ++face;
                continue;
            }
            w_u32(packet + 4, color);
            uint32 last_screen = r_u32(screen3);
            w_u8(packet + 7, opcode);
            w_u32(packet + 32, last_screen);
            size = 40;
        }
        else
        {
            uint32 depth0 = r_u32(0x1F800200 + (index0 << 2));
            uint32 depth1 = r_u32(0x1F800200 + (index1 << 2));
            uint32 depth2 = r_u32(0x1F800200 + (index2 << 2));
            uint32 sum = depth0 + depth1 + depth2 + depth0;
            depth = (sint32)sum >> 4;
            sint32 area = xport_gte_read_data(24);
            w_u16(packet + 28, r_u16(texture + 8));
            if ((!double_sided && area <= 0) || depth < 41)
            {
                primitive += 12;
                ++face;
                continue;
            }
            w_u32(packet + 8, r_u32(screen0));
            w_u32(packet + 16, r_u32(screen1));
            uint32 last_screen = r_u32(screen2);
            w_u32(packet + 4, color);
            w_u8(packet + 7, opcode);
            w_u32(packet + 24, last_screen);
            size = 32;
        }
        uint32 limit = r_u32(0x80089DD0);
        if (depth >= (sint32)limit)
            depth = limit - 1;
        primitive += 12;
        uint32 bucket = ordering_table + ((uint32)depth << 2);
        uint32 old_link = r_u32(bucket);
        uint32 tag = (old_link & 0xFFFFFF) | ((size == 40 ? 9 : 7) << 24);
        uint32 link = packet & 0xFFFFFF;
        w_u32(packet, tag);
        packet += size;
        w_u32(bucket, link);
        *packet_pointer = packet;
        ++face;
    } while (face < r_u8(geometry + 1));
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 sub_800417CC(sint32 player, uint32 frame, uint32 head)
{
    FUNCTION_MARKER(0x800417CC, "SCUS_942.49");
    uint32 record;
    uint32 index;
    uint32 visible = 0;
    sint32 maximum_width = 0;
    sint32 count;
    uint32 base;
    uint32 width;
    uint32 height;
    uint32 height_again;
    uint32 font_height;
    uint32 text_y;
    uint32 head_word;
    uint32 result;
    if (player >= 4)
        return 0;
    record = 0x800D23E8 + (uint32)player * 200;
    count = r_s32(record);
    if (count <= 0)
        return count;
    index = 0;
    do
    {
        sint32 text_width = sub_80049130(0x8007F24C, record + 8 + (index << 6));
        sint32 screen_limit = r_u16(0x80089E00) - 16;
        if ((sint32)((uint32)text_width + 108) < screen_limit)
        {
            ++visible;
            if (maximum_width < text_width)
                maximum_width = text_width;
        }
        ++index;
    } while ((sint32)index < r_s32(record));
    if (!visible)
        return 0;
    base = frame + (uint32)player * 1728;
    w_u16(base + 0x22344, (uint32)maximum_width + 4);
    font_height = r_u8(0x8007F260);
    width = r_u16(base + 0x22344);
    w_u16(base + 0x22304, width + 2);
    w_u16(base + 0x22310, width + 102);
    w_u16(base + 0x22346, visible * (font_height + 2) + 2);
    width = r_u16(base + 0x22344);
    height = r_u16(base + 0x22346);
    w_u16(base + 0x22324, width + 2);
    height_again = r_u16(base + 0x22346);
    w_u16(base + 0x22316, height + 2);
    w_u16(base + 0x22322, height_again + 14);
    w_u16(base + 0x22336, height_again + 2);
    text_y = 16;
    if (r_s32(record) > 0)
    {
        index = 0;
        do
        {
            uint32 text = record + 8 + (index << 6);
            uint32 text_width = sub_80049130(0x8007F24C, text);
            sint32 screen_limit = r_u16(0x80089E00) - 16;
            if ((sint32)(text_width + 108) < screen_limit)
            {
                sub_80049284(text, 0x8007F24C, 104, text_y, frame, head, 18, 128, 128, 128, 1, 1);
                text_y += 2 + r_u8(0x8007F260);
            }
            ++index;
        } while ((sint32)index < r_s32(record));
    }
    for (index = 0; index < 4; ++index)
    {
        uint32 packet = base + 0x222F8 + index * 16;
        uint32 tag = r_u32(packet);
        uint32 previous = r_u32(head);
        w_u32(packet, (tag & 0xFF000000) | (previous & 0xFFFFFF));
        previous = r_u32(head);
        head_word = (previous & 0xFF000000) | (packet & 0xFFFFFF);
        w_u32(head, head_word);
    }
    result = base + 0x22338;
    width = r_u32(result);
    w_u32(result, (width & 0xFF000000) | (head_word & 0xFFFFFF));
    head_word = r_u32(head);
    result &= 0xFFFFFF;
    w_u32(head, (head_word & 0xFF000000) | result);
    return result;
}

/* Original SCUS_942.49 0x8002B914, complete MIPS and pseudocode reviewed */
uint32 sub_8002B914(uint32 object, const uint32 *payload)
{
    FUNCTION_MARKER(0x8002B914, "SCUS_942.49");
    uint32 descriptor = payload[0];
    w_u32(object + 48, descriptor);
    uint32 type = r_u8(descriptor + 12);
    uint32 initial_descriptor = r_u32(object + 48);
    w_u8(object, type);
    w_u16(object + 8, r_u8(initial_descriptor + 13));
    if (sub_80048078(28))
        return 0;
    if (r_u16(object + 8) != 255)
    {
        type = r_u8(object);
        if (type == 0 || type == 15)
            w_u16(object + 8, 0);
        else
        {
            sint32 scale = r_s16(r_u32(0x80089CBC) + 270);
            sint32 lifetime = r_u16(object + 8);
            sint32 rounded = (scale * lifetime + 2048) >> 12;
            uint32 scaled = (uint16)rounded;
            w_u16(object + 8, scaled * 30);
        }
    }
    type = r_u8(object);
    if (type == 0 || type == 15)
    {
        if (sub_80048078(26))
            return 0;
        if (sub_80048078(25) && r_u32(0x800D295C) == 1)
            w_u16(object + 8, 255);
    }
    else
    {
        sint32 choices = 0;
        if (sub_80048078(17))
        {
            w_u16(0x8008A468, 6);
            choices = 1;
        }
        if (sub_80048078(18))
        {
            w_u16(0x8008A468 + choices * 2, 2);
            ++choices;
        }
        if (sub_80048078(19))
        {
            w_u16(0x8008A468 + choices * 2, 3);
            ++choices;
        }
        if (sub_80048078(20))
        {
            w_u16(0x8008A468 + choices * 2, 7);
            ++choices;
        }
        if (choices)
        {
            sint32 random = sub_80039FD4();
            sint32 selected = random % choices;
            w_u8(object, r_u8(0x8008A468 + selected * 2));
        }
    }
    sint32 owner = r_s32(r_u32(object + 48) + 16);
    if (owner < 0)
        w_u8(object + 1, 2);
    else
    {
        uint32 owner_entry = r_u32(0x80089CA4) + (uint32)owner * 316;
        uint32 old_list = r_u32(owner_entry + 296);
        uint32 count = 0;
        if (old_list)
        {
            uint32 scan = old_list;
            while (r_u32(scan))
            {
                scan += 4;
                ++count;
            }
        }
        uint32 new_list = sub_8004A000((count + 2) * 4);
        if (new_list)
        {
            uint32 destination = new_list;
            if (old_list)
            {
                uint32 scan = old_list;
                uint32 entry;
                while ((entry = r_u32(scan)) != 0)
                {
                    w_u32(destination, entry);
                    destination += 4;
                    scan += 4;
                }
            }
            w_u32(destination, object);
            w_u32(destination + 4, 0);
            if (old_list)
                sub_8004A0F8(old_list);
            uint32 current_owner = r_u32(r_u32(object + 48) + 16);
            owner_entry = r_u32(0x80089CA4) + current_owner * 316;
            w_u32(owner_entry + 296, new_list);
            w_u8(object + 1, 0);
        }
    }
    descriptor = r_u32(object + 48);
    w_u16(object + 4, 0);
    uint32 units = r_u8(descriptor + 14);
    if (units < 1)
        units = 1;
    w_u16(object + 2, units);
    w_u32(object + 16, 0);
    w_u32(object + 24, 0);
    w_u32(object + 12, 4096);
    w_u32(object + 20, 4096);
    w_u16(object + 28, 4096);
    sint32 random = sub_80039FD4();
    descriptor = r_u32(object + 48);
    w_u16(object + 6, random % 1024);
    sint32 x = r_s16(descriptor + 4);
    sint32 y = r_s16(descriptor + 6);
    sint32 z = r_s16(descriptor + 8);
    w_u16(object - 20, x);
    w_u16(object - 18, y);
    w_u16(object - 16, z);
    uint32 x_descriptor = r_u32(object + 48);
    uint32 yz_descriptor = r_u32(object + 48);
    uint32 action_type = r_u8(object);
    w_u32(object + 32, r_s16(x_descriptor + 4));
    w_u32(object + 36, r_s16(yz_descriptor + 6));
    z = r_s16(yz_descriptor + 8);
    uint32 current_type = r_u8(object);
    w_u32(object - 24, 40);
    uint32 resources = r_u32(0x80089CF8);
    w_u32(object + 44, resources + current_type * 8);
    w_u32(object + 40, z);
    if (action_type == 0 || action_type == 15)
    {
        if (!sub_80048078(27))
            sub_80017A48(object);
    }
    return 1;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8003EA38(uint32 port, uint32 raw_packet, uint32 output_index, uint32 capacity)
{
    FUNCTION_MARKER(0x8003EA38, "SCUS_942.49");
    uint32 state;
    uint32 record;
    uint32 output;
    uint32 raw_type;
    uint32 previous_buttons;
    uint32 button_high;
    uint32 button_low;
    uint32 buttons;
    uint32 packet_type;
    sint32 physical_port;
    uint32 slot;
    if (r_u8(raw_packet + 1) == 128)
    {
        uint32 child;
        for (child = 0; child < 4; ++child)
        {
            if ((sint32)output_index >= (sint32)capacity)
                break;
            output_index = sub_8003EA38(port + child, raw_packet + 2 + child * 8, output_index, capacity);
        }
        return output_index;
    }
    state = PadGetState(port);
    physical_port = (sint32)port >> 4;
    slot = physical_port * 4 + (port & 15);
    record = 0x800D1C20 + slot * 28;
    switch (state)
    {
        case 0:
            w_u8(record + 3, 1);
            return output_index;
        case 1:
            w_u8(record + 3, 1);
            return output_index + 1;
        case 6:
            if (PadInfoMode(port, 2, 0))
            {
                if (r_u8(record + 3))
                {
                    PadSetActAlign(port, (uint8 *)psx_addr(0x80089814, 6));
                    PadSetAct(port, (uint8 *)psx_addr(record, 2), 2);
                    w_u8(record + 3, 0);
                }
                if (r_u8(record + 2))
                {
                    uint32 now = sub_80039FC8();
                    uint32 deadline = r_u32(record + 4);
                    if (now >= deadline)
                    {
                        w_u8(record, 0);
                        w_u32(record + 4, 0xFFFFFFFF);
                    }
                    now = sub_80039FC8();
                    deadline = r_u32(record + 8);
                    if (now >= deadline)
                    {
                        now = sub_80039FC8();
                        deadline = r_u32(record + 16);
                        if (now >= deadline)
                        {
                            w_u32(record + 8, 0xFFFFFFFF);
                            w_u8(record + 1, 0);
                            w_u16(record + 26, 255);
                        }
                        else
                        {
                            uint32 start;
                            uint32 rate;
                            uint32 base;
                            uint32 product;
                            now = sub_80039FC8();
                            start = r_u32(record + 12);
                            rate = r_u32(record + 20);
                            product = rate * (now - start);
                            base = r_u8(record + 24);
                            w_u8(record + 1, base + (product >> 12));
                            now = sub_80039FC8();
                            w_u32(record + 8, now + 1);
                        }
                    }
                }
            }
            break;
        default:
            break;
    }
    output = 0x800D1D00 + output_index * 24;
    w_u32(output + 20, 0);
    w_u8(output + 13, 0);
    raw_type = r_u8(raw_packet + 1);
    previous_buttons = r_u16(output);
    w_u8(output + 14, port);
    w_u8(output + 12, raw_type);
    w_u16(output + 6, previous_buttons);
    button_high = r_u8(raw_packet + 2);
    button_low = r_u8(raw_packet + 3);
    buttons = ~(button_low | (button_high << 8));
    packet_type = r_u8(output + 12);
    if (packet_type == 0x41)
    {
        w_u16(output + 2, 0);
        w_u16(output + 4, 0);
    }
    else if (packet_type == 0x23)
    {
        uint32 axes = r_u16(raw_packet + 4);
        uint32 steering;
        w_u16(output + 2, axes);
        axes = r_u16(raw_packet + 6);
        w_u16(output + 4, axes);
        steering = r_u8(output + 5);
        if (steering >= 97)
            buttons |= 4;
        if (buttons & 0x20)
            buttons = (buttons | 0x40) & 0xFFDE;
        w_u8(output + 13, 1);
    }
    else if (packet_type == 0x73)
    {
        uint32 axes = r_u16(raw_packet + 4);
        w_u16(output + 2, axes);
        axes = r_u16(raw_packet + 6);
        w_u16(output + 4, axes);
        w_u8(output + 13, 2);
    }
    w_u16(output, buttons);
    return output_index + 1;
}

/* Original SCUS_942.49 0x80027FE0, complete MIPS and pseudocode reviewed */
uint32 sub_80027FE0(uint32 effect, const uint32 *parameters)
{
    FUNCTION_MARKER(0x80027FE0, "SCUS_942.49");
    const sint16 *position = (const sint16 *)psx_addr(parameters[0], 6);
    const uint32 *color_source = (const uint32 *)psx_addr(parameters[1], 4);
    sint32 count = (sint16)parameters[2];
    if (count < 8)
        count = 8;
    w_u16(effect + 140, count);
    sint32 delay = (sint16)parameters[3];
    if (delay < 0)
        delay = 0;
    w_u16(effect + 142, delay);
    sint32 segments = (sint16)parameters[4];
    if (segments < 32)
        segments = 32;
    w_u16(effect + 144, segments);
    uint32 divisor = parameters[5];
    uint32 delta = 1 - divisor;
    uint32 mask = (sint32)delta >> 31;
    divisor = 1 - (delta & mask);
    w_u32(effect + 136, divisor);
    w_u32(effect + 224, parameters[6]);
    uint32 axis = parameters[7];
    if (axis)
    {
        const sint16 *direction = (const sint16 *)psx_addr(axis, 6);
        uint32 packed;
        memcpy(&packed, direction, sizeof(packed));
        sint32 z = direction[2];
        /* Preserve both aligned SWL/SWR writes */
        w_u32(effect + 252, packed);
        w_u32(effect + 252, packed);
        w_u16(effect + 256, z);
        w_u16(effect + 258, 1);
    }
    else
    {
        w_u16(effect + 256, 0);
        w_u16(effect + 254, 0);
        w_u16(effect + 252, 0);
        w_u16(effect + 258, 0);
    }
    uint32 source_matrix = parameters[8];
    w_u32(effect + 272, parameters[9]);
    w_u32(effect + 248, parameters[10]);
    w_u32(effect + 148, parameters[11]);
    uint32 finish = parameters[12];
    uint32 start = r_u32(effect + 148);
    w_u32(effect + 152, finish);
    uint32 parameter = (uint16)parameters[13];
    uint32 sum = start + finish;
    w_u16(effect + 264, parameter);
    w_u32(effect + 156, (sint32)sum / 4);
    if (source_matrix)
    {
        for (uint32 group = 0; group < 2; ++group)
        {
            const uint32 *source = (const uint32 *)psx_addr(source_matrix + group * 16, 16);
            uint32 a = source[0];
            uint32 b = source[1];
            uint32 c = source[2];
            uint32 d = source[3];
            uint32 destination = effect + 276 + group * 16;
            w_u32(destination, a);
            w_u32(destination + 4, b);
            w_u32(destination + 8, c);
            w_u32(destination + 12, d);
        }
    }
    else
    {
        w_u32(effect + 280, 0);
        w_u32(effect + 288, 0);
        w_u32(effect + 276, 4096);
        w_u32(effect + 284, 4096);
        w_u16(effect + 292, 4096);
    }
    w_u32(effect + 296, position[0]);
    w_u32(effect + 300, position[1]);
    w_u32(effect + 304, position[2]);
    sint32 x = position[0];
    sint32 y = position[1];
    sint32 z = position[2];
    w_u16(effect - 20, x);
    w_u16(effect - 18, y);
    w_u16(effect - 16, z);
    sint32 segment_count = r_s16(effect + 144);
    w_u32(effect - 24, 1);
    w_u16(effect + 128, 0);
    w_u16(effect + 130, 0);
    sint32 spacing = segment_count / 4;
    if (spacing < 16)
        spacing = 16;
    w_u16(effect + 146, spacing);
    uint32 color = *color_source;
    sint32 color_divisor = r_s32(effect + 136);
    sint32 green_channel = (color >> 8) & 255;
    sint32 green = green_channel / color_divisor;
    sint32 blue_channel = (color >> 16) & 255;
    sint32 blue = blue_channel / color_divisor;
    sint32 red_channel = color & 255;
    sint32 red = red_channel / color_divisor;
    uint32 green_byte = green & 255;
    uint32 blue_byte = blue & 255;
    uint32 red_byte = red & 255;
    w_u32(effect + 132, (blue_byte << 16) | (green_byte << 8) | red_byte);
    uint32 positive_table = 0x80081E38;
    for (uint32 index = 0; index < 32; ++index)
    {
        sint32 cosine = r_s16(0x80081E3A + (index << 9));
        w_u16(effect + (index << 2), cosine);
        sint32 sine = -r_s16(positive_table);
        w_u16(effect + (index << 2) + 2, sine);
        positive_table += 512;
    }
    for (uint32 index = 0; index < 16; ++index)
        w_u32(effect + 220 - (index << 2), 0);
    w_u16(effect + 260, 26);
    w_u16(effect + 262, 1200);
    uint32 point_y = position[1];
    uint32 sound = r_s16(effect + 260);
    uint32 point_x = position[0];
    uint32 point_z = position[2];
    uint32 volume = r_s16(effect + 262);
    sub_8004A294(22, sound, 22, point_x, point_y, point_z, volume);
    w_u32(effect + 268, *color_source);
    return sub_800288AC(effect + 228, position, effect);
}
