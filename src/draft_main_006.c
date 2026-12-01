#include "game_draft_signatures.h"

/* Unverified drafts, pending guest buffers and original ABI integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_80089CBC DRAFT_U32(0x80089CBCu)
#define off_80089BE4 DRAFT_U32(0x80089BE4u)
#define dword_80089BE8 DRAFT_U32(0x80089BE8u)
#define dword_8007FF28 DRAFT_U32(0x8007FF28u)
#define off_800804BC DRAFT_U32(0x800804BCu)
#define off_800806B0 DRAFT_U32(0x800806B0u)
#define dword_80089E38 DRAFT_U32(0x80089E38u)
#define dword_800806CC DRAFT_U32(0x800806CCu)
#define dword_800806BC DRAFT_U32(0x800806BCu)
#define dword_80089D14 DRAFT_U32(0x80089D14u)
#define off_800898A0 DRAFT_U32(0x800898A0u)

/* Unverified decompiler-derived draft */
uint32 sub_800451B0(void)
{
    FUNCTION_MARKER(0x800451B0, "SCUS_942.49");
    uint32 world = r_u32(0x80089CBC);
    uint32 players = r_u32(0x800D2E90);
    uint32 capacity = r_u8(world + 298);
    uint32 others = r_u32(0x800D2F38);
    uint32 total = r_u32(0x800D2E98);
    uint32 difference = capacity + players + others - total;
    uint32 result = difference & ((sint32)difference >> 31);
    uint32 count = result + total;
    if ((sint32)count > 0)
    {
        uint32 index = 0;
        do
        {
            sub_800443DC(index, 0, 0, 0, 0, 0, 0, 0);
            ++index;
        } while ((sint32)index < (sint32)count);
        return 0;
    }
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_80054284(uint32 player)
{
    FUNCTION_MARKER(0x80054284, "SCUS_942.49");
    uint32 menu = r_u32(0x80089BE4);
    uint32 parent_slot = 0x800804BC + 4 * player;
    uint32 offset = 0;
    sint32 index = 0;
    uint32 count;
    uint32 back;

    w_u32(0x80089BEC, player);
    count = r_u8(menu + 20);
    if (count)
    {
        do
        {
            uint32 child = r_u32(menu + offset + 28);
            if (child && child != 0x800D36E0)
                w_u32(child + 12, r_u32(parent_slot));
            menu = r_u32(0x80089BE4);
            count = r_u8(menu + 20);
            ++index;
            offset += 28;
        } while (index < count);
    }
    back = r_u32(0x800806BC);
    w_u32(0x80089E48, 0);
    w_u32(0x800806CC, back);
    return 0x800806B0;
}

/* Original SCUS_942.49 0x80014C04, complete MIPS and pseudocode reviewed */
uint32 sub_80014C04(uint32 *output, const uint32 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x80014C04, "SCUS_942.49");
    sint32 components[3];
    components[0] = (sint32)input[0];
    components[1] = (sint32)input[1];
    components[2] = (sint32)input[2];
    uint32 high_shift = 32 - shift;
    uint32 low_shift = (shift - 1) & 31;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> low_shift;
        uint32 high = (uint32)(product >> 32) << (high_shift & 31);
        uint32 rounded = ((low >> 1) | high) + (low & 1);
        output[(index * 4) / 4] = rounded;
    }
    return high_shift;
}

/* Original SCUS_942.49 0x80030A74, complete MIPS and IDA pseudocode reviewed */
uint32 sub_80030A74(uint32 object)
{
    FUNCTION_MARKER(0x80030A74, "SCUS_942.49");
    sub_8002EE68(object);
    uint32 geometry = r_u32(0x80089D14);
    sint32 radius = r_s16(geometry + 74);
    sub_80028B60(object + 8, radius);
    if (r_u8(object + 328) >= 2)
    {
        uint32 frame = r_u8(object + 329);
        uint32 animation = r_u32(object + 340);
        uint8 next_frame = frame + 1;
        w_u8(object + 329, next_frame);
        sint32 frame_count = r_s16(animation);
        if (next_frame >= frame_count)
            w_u8(object + 329, 0);
        w_u8(object + 328, 0);
    }
    uint32 age = r_u8(object + 328) + 1;
    w_u8(object + 328, age);
    return age;
}

/* Original SCUS_942.49 0x8001560C, complete MIPS and pseudocode reviewed */
uint32 sub_8001560C(const uint16 *vector, const uint16 *normal, uint16 *output)
{
    FUNCTION_MARKER(0x8001560C, "SCUS_942.49");
    sint16 projected[3];
    sub_80015538(vector, normal, (uint16 *)projected);
    sint32 x = (sint16)vector[0];
    sint32 y = (sint16)vector[1];
    sint32 z = (sint16)vector[2];
    sint32 projected_x = projected[0];
    sint32 projected_y = projected[1];
    sint32 projected_z = projected[2];
    output[0] = x - projected_x;
    output[1] = y - projected_y;
    output[2] = z - projected_z;
    return projected_z;
}

/* Original SCUS_942.49 0x800302CC, complete MIPS and pseudocode reviewed */
uint32 sub_800302CC(uint32 object, const uint32 *parameters)
{
    FUNCTION_MARKER(0x800302CC, "SCUS_942.49");
    w_u32(object + 56, parameters[0]);
    w_u32(object + 60, parameters[1]);
    uint32 count = parameters[2];
    uint32 geometry = r_u32(0x80089D14);
    w_u32(object + 68, 0);
    w_u32(object + 72, 0);
    w_u32(object + 76, geometry + 280);
    uint32 delta = 1 - count;
    uint32 mask = (sint32)delta >> 31;
    count = 1 - (delta & mask);
    delta = 30 - count;
    mask = (sint32)delta >> 31;
    w_u32(object + 64, count + (delta & mask));
    return sub_80030410(object);
}

/* Unverified decompiler-derived draft */
uint32 sub_800529DC(uint32 frame, uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x800529DC, "SCUS_942.49");
    uint32 enabled = sub_80052978();
    uint32 selected = r_u32(0x800D2964);
    return sub_8004E9B8(frame, y, 0x800529DC, 2, 0x800898A0, selected, 3, enabled == 0);
}

/* Original SCUS_942.49 0x80015538, complete MIPS and pseudocode reviewed */
uint32 sub_80015538(const uint16 *vector, const uint16 *normal, uint16 *output)
{
    FUNCTION_MARKER(0x80015538, "SCUS_942.49");
    sint32 wide[3];
    wide[0] = (sint16)vector[0];
    wide[1] = (sint16)vector[1];
    wide[2] = (sint16)vector[2];
    sint32 projection = sub_80013A90((const uint32 *)wide, normal);
    sub_80014A3C(output, normal, projection, 12);
    return projection;
}

/* Original SCUS_942.49 0x800155A4, complete MIPS and pseudocode reviewed */
uint32 sub_800155A4(const uint32 *vector, const uint16 *normal, uint32 *output)
{
    FUNCTION_MARKER(0x800155A4, "SCUS_942.49");
    uint32 projected[3];
    sub_800154EC(vector, normal, projected);
    uint32 x = vector[0];
    uint32 y = vector[1];
    uint32 projected_x = projected[0];
    uint32 z = vector[2];
    uint32 projected_y = projected[1];
    uint32 projected_z = projected[2];
    output[0] = x - projected_x;
    output[1] = y - projected_y;
    output[2] = z - projected_z;
    return projected_z;
}

/* Original SCUS_942.49 0x80025F98, complete MIPS and pseudocode reviewed */
uint32 sub_80025F98(uint32 object, uint32 model_index, uint32 kind)
{
    FUNCTION_MARKER(0x80025F98, "SCUS_942.49");
    uint32 slot = object + (model_index << 2);
    uint32 model = r_u32(slot);
    if (r_s32(model) <= 0)
        return 0;
    uint32 index = 0;
    uint32 record_offset = 36;
    uint32 stride_offset = 0;
    for (;;)
    {
        model = r_u32(slot);
        sint32 record_kind = r_s8(model + stride_offset + 59);
        index += 1;
        if ((uint32)record_kind == kind)
            return model + record_offset;
        record_offset += 24;
        sint32 count = r_s32(model);
        if ((sint32)index >= count)
            return 0;
        stride_offset += 24;
    }
}

/* Unverified decompiler-derived draft */
uint32 sub_80026B24(uint32 kind, uint32 index)
{
    FUNCTION_MARKER(0x80026B24, "SCUS_942.49");
    uint32 row = 0x8008A3E8;
    uint32 count;
    for (count = 0; count < 16; ++count, row += 8)
    {
        if (r_u32(row) == kind)
            break;
    }
    /* initialized stage loading publishes every constructor kind */
    XASSERT(count < 16);
    uint32 resource = r_u32(row + 4);
    uint32 entry = resource + (index << 2);
    uint32 start = r_u32(entry);
    uint32 end = r_u32(entry + 4);
    return start == end ? 0 : resource + start;
}

/* Original SCUS_942.49 0x80013BA0, complete MIPS and pseudocode reviewed */
uint32 sub_80013BA0(uint32 input)
{
    FUNCTION_MARKER(0x80013BA0, "SCUS_942.49");
    xport_gte_write_data(30, input);
    uint32 leading_pairs = xport_gte_read_data(31) >> 1;
    uint32 iterations = 22 - leading_pairs;
    uint32 normalized = input << ((leading_pairs * 2) & 31);
    uint32 root = 0;
    uint32 remainder = 0;
    do
    {
        remainder |= normalized >> 30;
        normalized <<= 2;
        root <<= 1;
        uint32 trial = (root << 1) + 1;
        --iterations;
        if ((sint32)remainder >= (sint32)trial)
        {
            remainder -= trial;
            ++root;
        }
        remainder <<= 2;
    } while (iterations);
    return root;
}

/* Original SCUS_942.49 0x80032E4C, complete MIPS and pseudocode reviewed */
uint32 sub_80032E4C(uint32 vehicle)
{
    FUNCTION_MARKER(0x80032E4C, "SCUS_942.49");
    sub_8004A294(19, vehicle, 30, 15);
    uint32 resource = r_u32(vehicle + 4040);
    uint32 sound = r_u8(resource + 55);
    return sub_8004A294(22, sound, 5, vehicle, 1300);
}

/* Unverified decompiler-derived draft */
uint32 sub_8003EFA0(uint32 basis, const uint32 *position, const uint32 *target)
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
    return sub_8003EF08(basis, position, &direction);
}

/* Original SCUS_942.49 0x80015724, complete MIPS and pseudocode reviewed */
uint32 sub_80015724(uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x80015724, "SCUS_942.49");
    uint32 x_sign = (sint32)x >> 31;
    uint32 y_sign = (sint32)y >> 31;
    uint32 absolute_x = (x ^ x_sign) - x_sign;
    uint32 absolute_y = (y ^ y_sign) - y_sign;
    uint32 difference = absolute_x - absolute_y;
    uint32 difference_sign = (sint32)difference >> 31;
    sint32 selected = (difference & difference_sign) + absolute_y;
    return absolute_x + absolute_y - selected / 2;
}

/* Original SCUS_942.49 0x80013F78, complete MIPS and pseudocode reviewed */
uint32 *sub_80013F78(uint32 *output, uint32 scale, const sint16 *vector)
{
    FUNCTION_MARKER(0x80013F78, "SCUS_942.49");
    sint32 x = vector[0];
    sint32 y = vector[1];
    sint32 z = vector[2];
    xport_gte_write_data(8, scale);
    xport_gte_write_data(9, x);
    xport_gte_write_data(10, y);
    xport_gte_write_data(11, z);
    xport_gte_execute(0x190003D);
    output[0] = xport_gte_read_data(25);
    output[1] = xport_gte_read_data(26);
    output[2] = xport_gte_read_data(27);
    return output;
}

/* Original SCUS_942.49 0x80014EA8, complete MIPS and pseudocode reviewed */
uint32 sub_80014EA8(const sint16 *axis, uint32 angle, MATRIX *matrix)
{
    FUNCTION_MARKER(0x80014EA8, "SCUS_942.49");
    uint32 quaternion[4];
    sub_80014CC4(axis, angle, quaternion);
    return sub_80014D6C(quaternion, matrix);
}

/* Adapt fixed projectile arguments to the constructor payload */
uint32 sub_80026F64(uint32 object, uint32 owner, uint32 position, uint32 axis, uint32 length)
{
    FUNCTION_MARKER(0x80026F64, "SCUS_942.49");
    uint32 payload[4] = {owner, position, axis, length};
    return sub_80026E28(object, payload);
}

/* Unverified decompiler-derived draft */
uint32 sub_800496E0(uint32 output, uint32 format, uint32 first, ...)
{
    FUNCTION_MARKER(0x800496E0, "SCUS_942.49");
    va_list arguments;
    uint32 result;
    va_start(arguments, first);
    result = format_native(output, format, &arguments, first, 1);
    va_end(arguments);
    return result;
}
