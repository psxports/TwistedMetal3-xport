#include "game.h"
#include "psx_spu.h"

uint32 matrix_from_quaternion(const uint32 *quaternion, MATRIX *matrix);
uint32 quaternion_from_axis_angle(const sint16 *axis, uint32 angle, uint32 *quaternion);
uint32 vector_length_q12(const uint32 *vector);
uint32 vector_normalize_q12(const uint32 *input, uint16 *output);
uint32 vector_project_normal(const uint32 *vector, const uint16 *normal, uint32 *output);
uint32 vector_project_normal_short(const uint16 *vector, const uint16 *normal, uint16 *output);

uint32 vector_dot_normal(const uint32 *vector, const uint16 *normal)
{
    FUNCTION_MARKER(0x80013A90, "SCUS_942.49");
    sint64 dot = (sint64)((sint32)vector[0]) * ((sint16)normal[0]) + (sint64)((sint32)vector[1]) * ((sint16)normal[1]) + (sint64)((sint32)vector[2]) * ((sint16)normal[2]);
    uint32 result = dot >> 12;
    uint32 rounding = (uint32)dot >> 11 & 1;
    if (result == 0x7FFFFFFF && rounding)
        xport_mips_overflow_exception(0x80013B14);
    return result + rounding;
}

uint32 fixed_sqrt_q12(uint32 input)
{
    FUNCTION_MARKER(0x80013BA0, "SCUS_942.49");
    xport_gte_write_data(30, input);
    uint32 leading_pairs = xport_gte_read_data(31) >> 1;
    uint32 iterations = 22 - leading_pairs;
    uint32 normalized = input << (leading_pairs * 2 & 31);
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

uint32 vector_length_q12(const uint32 *vector)
{
    FUNCTION_MARKER(0x80013C84, "SCUS_942.49");
    uint64 sum = (sint64)(sint32)vector[0] * (sint32)vector[0] + (uint64)((sint64)(sint32)vector[1] * (sint32)vector[1]) + (sint64)(sint32)vector[2] * (sint32)vector[2];
    return fixed_sqrt_q12((uint32)(sum >> 12) + ((uint32)(sum >> 11) & 1));
}

/* Original SCUS_942.49 0x80013D08 including its shared 0x80013C00 tail */
uint32 vector_length_wide(const uint32 *vector)
{
    FUNCTION_MARKER(0x80013D08, "SCUS_942.49");
    uint64 sum = 0;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        sint64 component = (sint32)vector[index * 4 / 4];
        sum += component * component;
    }
    uint32 high = sum >> 32;
    uint32 low = sum;
    xport_gte_write_data(30, high);
    uint32 leading_pairs = xport_gte_read_data(31) >> 1;
    uint32 remaining = 32 - leading_pairs;
    uint32 shift = leading_pairs * 2;
    /* Keep masked shifts, including the original shift-by-zero case */
    high = high << (shift & 31) | low >> (32 - shift & 31);
    low <<= shift & 31;
    uint32 root = 0;
    uint32 remainder = 0;
    do
    {
        remainder |= high >> 30;
        high = high << 2 | low >> 30;
        low <<= 2;
        root <<= 1;
        uint32 trial = (root << 1) + 1;
        --remaining;
        if ((sint32)remainder >= (sint32)trial)
        {
            remainder -= trial;
            ++root;
        }
        remainder <<= 2;
    } while (remaining);
    return root;
}

uint32 gte_vector_length(const uint32 *vector)
{
    FUNCTION_MARKER(0x80013D64, "SCUS_942.49");
    xport_gte_write_data(9, vector[0]);
    xport_gte_write_data(10, vector[1]);
    xport_gte_write_data(11, vector[2]);
    xport_gte_execute(0xA00428);
    uint32 x_squared = xport_gte_read_data(25);
    uint32 y_squared = xport_gte_read_data(26);
    uint32 z_squared = xport_gte_read_data(27);
    return SquareRoot0(x_squared + y_squared + z_squared);
}

sint32 *gte_rotate_vector(const SVECTOR *vector, sint32 *output)
{
    FUNCTION_MARKER(0x80013DC4, "SCUS_942.49");
    uint32 packed;
    memcpy(&packed, vector, sizeof(packed));
    xport_gte_write_data(0, packed);
    memcpy(&packed, (const uint8 *)vector + 4, sizeof(packed));
    xport_gte_write_data(1, packed);
    xport_gte_execute(0x486012);
    output[0] = xport_gte_read_data(25);
    output[1] = xport_gte_read_data(26);
    output[2] = xport_gte_read_data(27);
    return output;
}

uint32 gte_dot_raw(const SVECTOR *vector, const SVECTOR *coefficients)
{
    FUNCTION_MARKER(0x80013E20, "SCUS_942.49");
    uint32 first, second, packed;
    memcpy(&first, coefficients, sizeof(first));
    memcpy(&second, (const uint8 *)coefficients + 4, sizeof(second));
    memcpy(&packed, vector, sizeof(packed));
    xport_gte_write_data(0, packed);
    memcpy(&packed, (const uint8 *)vector + 4, sizeof(packed));
    xport_gte_write_data(1, packed);
    xport_gte_write_control(2, 0);
    xport_gte_write_control(3, 0);
    xport_gte_write_control(4, 0);
    xport_gte_write_control(0, first);
    xport_gte_write_control(1, second);
    xport_gte_execute(0x406012);
    return xport_gte_read_data(25);
}

uint32 gte_dot_q12(const SVECTOR *vector, const SVECTOR *coefficients)
{
    FUNCTION_MARKER(0x80013E5C, "SCUS_942.49");
    uint32 first, second, packed;
    memcpy(&first, coefficients, sizeof(first));
    memcpy(&second, (const uint8 *)coefficients + 4, sizeof(second));
    memcpy(&packed, vector, sizeof(packed));
    xport_gte_write_data(0, packed);
    memcpy(&packed, (const uint8 *)vector + 4, sizeof(packed));
    xport_gte_write_data(1, packed);
    xport_gte_write_control(2, 0);
    xport_gte_write_control(3, 0);
    xport_gte_write_control(4, 0);
    xport_gte_write_control(0, first);
    xport_gte_write_control(1, second);
    xport_gte_execute(0x486012);
    return xport_gte_read_data(25);
}

uint32 gte_length_squared(const VECTOR *vector)
{
    FUNCTION_MARKER(0x80013E98, "SCUS_942.49");
    xport_gte_write_data(9, vector->vx);
    xport_gte_write_data(10, vector->vy);
    xport_gte_write_data(11, vector->vz);
    xport_gte_execute(0xA00428);
    uint32 x_squared = xport_gte_read_data(25);
    uint32 y_squared = xport_gte_read_data(26);
    return x_squared + y_squared + xport_gte_read_data(27);
}

void gte_cross_q12(const sint16 *left, const sint16 *right, sint16 *output)
{
    FUNCTION_MARKER(0x80013EC8, "SCUS_942.49");
    sint32 ly = left[1];
    sint32 lz = left[2];
    sint32 rx = right[0];
    sint32 ry = right[1];
    sint32 rz = right[2];
    xport_gte_write_control(0, left[0]);
    xport_gte_write_control(2, ly);
    xport_gte_write_control(4, lz);
    xport_gte_write_data(9, rx);
    xport_gte_write_data(10, ry);
    xport_gte_write_data(11, rz);
    xport_gte_execute(0x178000C);
    uint32 x = xport_gte_read_data(25);
    uint32 y = xport_gte_read_data(26);
    uint32 z = xport_gte_read_data(27);
    output[0] = x;
    output[1] = y;
    output[2] = z;
}

uint32 *gte_scale_raw(uint32 *output, uint32 scale, const sint16 *vector)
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

uint32 *gte_scale_q12(uint32 *output, uint32 scale, const sint16 *vector)
{
    FUNCTION_MARKER(0x80013FB4, "SCUS_942.49");
    sint32 x = vector[0];
    sint32 y = vector[1];
    sint32 z = vector[2];
    xport_gte_write_data(8, scale);
    xport_gte_write_data(9, x);
    xport_gte_write_data(10, y);
    xport_gte_write_data(11, z);
    xport_gte_execute(0x198003D);
    output[0] = xport_gte_read_data(25);
    output[1] = xport_gte_read_data(26);
    output[2] = xport_gte_read_data(27);
    return output;
}

sint16 *gte_scale_short_q12(sint16 *output, uint32 scale, const sint16 *input)
{
    FUNCTION_MARKER(0x80013FF0, "SCUS_942.49");
    sint16 x = input[0], y = input[1], z = input[2];
    xport_gte_write_data(8, scale);
    xport_gte_write_data(9, x);
    xport_gte_write_data(10, y);
    xport_gte_write_data(11, z);
    xport_gte_execute(0x4B98003D);
    uint32 mx = xport_gte_read_data(25), my = xport_gte_read_data(26), mz = xport_gte_read_data(27);
    output[0] = mx;
    output[1] = my;
    output[2] = mz;
    return output;
}

void gte_add_scaled_vector(uint32 *output, uint32 scale, const sint16 *vector, const uint32 *base)
{
    FUNCTION_MARKER(0x80014080, "SCUS_942.49");
    xport_gte_write_data(8, scale);
    sint32 x = vector[0];
    sint32 y = vector[1];
    sint32 z = vector[2];
    xport_gte_write_data(25, base[0]);
    xport_gte_write_data(26, base[1]);
    xport_gte_write_data(27, base[2]);
    xport_gte_write_data(9, x);
    xport_gte_write_data(10, y);
    xport_gte_write_data(11, z);
    xport_gte_execute(0x1A8003E);
    output[0] = xport_gte_read_data(25);
    output[1] = xport_gte_read_data(26);
    output[2] = xport_gte_read_data(27);
}

sint16 *gte_add_scaled_short(sint16 *output, uint32 scale, const sint16 *vector, const sint16 *base)
{
    FUNCTION_MARKER(0x800140C8, "SCUS_942.49");
    xport_gte_write_data(8, scale);
    sint32 vy = vector[1];
    sint32 vz = vector[2];
    sint32 bx = base[0];
    sint32 by = base[1];
    sint32 bz = base[2];
    xport_gte_write_data(9, vector[0]);
    xport_gte_write_data(10, vy);
    xport_gte_write_data(11, vz);
    xport_gte_write_data(25, bx);
    xport_gte_write_data(26, by);
    xport_gte_write_data(27, bz);
    xport_gte_execute(0x1A8003E);
    uint32 x = xport_gte_read_data(25);
    uint32 y = xport_gte_read_data(26);
    uint32 z = xport_gte_read_data(27);
    output[0] = x;
    output[1] = y;
    output[2] = z;
    return output;
}

void matrix_identity_rotation(MATRIX *matrix)
{
    FUNCTION_MARKER(0x80014128, "SCUS_942.49");
    uint32 word = 4096;
    memcpy(matrix, &word, 4);
    word = 0;
    memcpy((uint8 *)matrix + 4, &word, 4);
    word = 4096;
    memcpy((uint8 *)matrix + 8, &word, 4);
    word = 0;
    memcpy((uint8 *)matrix + 12, &word, 4);
    uint16 halfword = 4096;
    memcpy((uint8 *)matrix + 16, &halfword, 2);
}

MATRIX *matrix_pitch(uint32 angle, MATRIX *matrix)
{
    FUNCTION_MARKER(0x800142E4, "SCUS_942.49");
    sint32 signed_angle = angle;
    if (signed_angle == -2147483647 - 1)
        xport_mips_overflow_exception(0x800142F0);
    sint16 c = (sint16)rcos(signed_angle);
    sint16 s = (sint16)rsin(signed_angle);
    const sint16 rotation[3][3] = {
        {4096, 0, 0 },
        {0,    c, -s},
        {0,    s, c },
    };
    memcpy(matrix->m, rotation, sizeof(rotation));
    return matrix;
}

MATRIX *matrix_yaw(uint32 angle, MATRIX *matrix)
{
    FUNCTION_MARKER(0x8001434C, "SCUS_942.49");
    sint32 signed_angle = angle;
    if (signed_angle == -2147483647 - 1)
        xport_mips_overflow_exception(0x80014358);
    sint16 c = (sint16)rcos(signed_angle);
    sint16 s = (sint16)rsin(signed_angle);
    const sint16 rotation[3][3] = {
        {c,  0,    s},
        {0,  4096, 0},
        {-s, 0,    c},
    };
    memcpy(matrix->m, rotation, sizeof(rotation));
    return matrix;
}

MATRIX *matrix_roll(uint32 angle, MATRIX *matrix)
{
    FUNCTION_MARKER(0x800143B0, "SCUS_942.49");
    sint32 signed_angle = angle;
    if (signed_angle == -2147483647 - 1)
        xport_mips_overflow_exception(0x800143BC);
    sint16 c = (sint16)rcos(signed_angle);
    sint16 s = (sint16)rsin(signed_angle);
    const sint16 rotation[3][3] = {
        {c, -s, 0   },
        {s, c,  0   },
        {0, 0,  4096},
    };
    memcpy(matrix->m, rotation, sizeof(rotation));
    return matrix;
}

MATRIX *matrix_pitch_yaw(uint32 pitch, uint32 yaw, MATRIX *matrix)
{
    FUNCTION_MARKER(0x8001441C, "SCUS_942.49");
    if (pitch == 0x80000000)
        xport_mips_overflow_exception(0x8001442C);
    if (yaw == 0x80000000)
        xport_mips_overflow_exception(0x80014448);
    sint32 pitch_cosine = rcos(pitch);
    sint32 pitch_sine = rsin(pitch);
    sint32 yaw_cosine = rcos(yaw);
    sint32 yaw_sine = rsin(yaw);
    xport_gte_write_data(8, yaw_cosine);
    xport_gte_write_data(9, pitch_sine);
    xport_gte_write_data(10, pitch_cosine);
    xport_gte_execute(0x198003D);
    uint32 first_sine = xport_gte_read_data(9);
    uint32 first_cosine = xport_gte_read_data(10);
    xport_gte_write_data(8, yaw_sine);
    xport_gte_write_data(9, pitch_sine);
    xport_gte_write_data(10, pitch_cosine);
    xport_gte_execute(0x198003D);
    matrix->m[1][1] = pitch_cosine;
    matrix->m[1][2] = -pitch_sine;
    matrix->m[2][0] = -yaw_sine;
    matrix->m[2][1] = first_sine;
    matrix->m[2][2] = first_cosine;
    matrix->m[0][0] = yaw_cosine;
    matrix->m[0][1] = xport_gte_read_data(9);
    matrix->m[0][2] = xport_gte_read_data(10);
    matrix->m[1][0] = 0;
    return matrix;
}

uint32 vector_normalize_wide(const uint32 *input, uint16 *output)
{
    FUNCTION_MARKER(0x800146A4, "SCUS_942.49");
    sint32 length = vector_length_wide(input);
    vector_scale_to_short(output, input, (length ? 0x40000000 / length : 0), 18);
    return length;
}

uint32 vector_normalize_q12(const uint32 *input, uint16 *output)
{
    FUNCTION_MARKER(0x80014710, "SCUS_942.49");
    sint32 length = vector_length_q12(input);
    vector_scale_to_short(output, input, (length ? 0x40000000 / length : 0), 18);
    return length;
}

uint32 vector_add_scaled_short(uint32 *output, const uint16 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x800148DC, "SCUS_942.49");
    sint32 components[3];
    uint32 previous[3];
    components[0] = (sint16)input[0];
    components[1] = (sint16)input[1];
    components[2] = (sint16)input[2];
    previous[0] = output[0];
    previous[1] = output[1];
    previous[2] = output[2];
    uint32 high_shift = 32 - shift;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> (shift - 1 & 31);
        uint32 rounded = (low >> 1 | (uint32)(product >> 32) << (high_shift & 31)) + (low & 1);
        output[index * 4 / 4] = previous[index] + rounded;
    }
    return high_shift;
}

uint32 vector_add_scaled_wide(uint32 *output, const uint32 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x8001498C, "SCUS_942.49");
    sint32 components[3];
    components[0] = input[0];
    components[1] = input[1];
    components[2] = input[2];
    uint32 previous[3];
    previous[0] = output[0];
    previous[1] = output[1];
    previous[2] = output[2];
    uint32 high_shift = 32 - shift;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> (shift - 1 & 31);
        uint32 rounded = (low >> 1 | (uint32)(product >> 32) << (high_shift & 31)) + (low & 1);
        output[index * 4 / 4] = previous[index] + rounded;
    }
    return high_shift;
}

uint32 vector_scale_short(uint16 *output, const uint16 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x80014A3C, "SCUS_942.49");
    sint32 components[3];
    components[0] = (sint16)input[0];
    components[1] = (sint16)input[1];
    components[2] = (sint16)input[2];
    uint32 high_shift = 32 - shift;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> (shift - 1 & 31);
        uint32 rounded = (low >> 1 | (uint32)(product >> 32) << (high_shift & 31)) + (low & 1);
        output[index * 2 / 2] = rounded;
    }
    return high_shift;
}

uint32 vector_scale_to_short(uint16 *output, const uint32 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x80014AD4, "SCUS_942.49");
    sint32 components[3];
    components[0] = input[0];
    components[1] = input[1];
    components[2] = input[2];
    uint32 high_shift = 32 - shift;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> (shift - 1 & 31);
        uint32 high = (uint32)(product >> 32) << (high_shift & 31);
        output[index * 2 / 2] = (low >> 1 | high) + (low & 1);
    }
    return high_shift;
}

uint32 vector_scale_to_wide(uint32 *output, const uint16 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x80014B6C, "SCUS_942.49");
    sint32 components[3];
    components[0] = (sint16)input[0];
    components[1] = (sint16)input[1];
    components[2] = (sint16)input[2];
    uint32 high_shift = 32 - shift;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> (shift - 1 & 31);
        uint32 high = (uint32)(product >> 32) << (high_shift & 31);
        output[index * 4 / 4] = (low >> 1 | high) + (low & 1);
    }
    return high_shift;
}

uint32 vector_scale_wide(uint32 *output, const uint32 *input, sint32 scale, uint32 shift)
{
    FUNCTION_MARKER(0x80014C04, "SCUS_942.49");
    sint32 components[3];
    components[0] = input[0];
    components[1] = input[1];
    components[2] = input[2];
    uint32 high_shift = 32 - shift;
    uint32 index;
    for (index = 0; index < 3; ++index)
    {
        uint64 product = (sint64)components[index] * scale;
        uint32 low = (uint32)product >> (shift - 1 & 31);
        uint32 rounded = (low >> 1 | (uint32)(product >> 32) << (high_shift & 31)) + (low & 1);
        output[index * 4 / 4] = rounded;
    }
    return high_shift;
}

uint32 quaternion_from_axis_angle(const sint16 *axis, uint32 angle, uint32 *quaternion)
{
    FUNCTION_MARKER(0x80014CC4, "SCUS_942.49");
    sint32 half_angle = (sint32)(angle + (angle >> 31)) >> 1;
    sint32 s = rsin(half_angle);
    uint32 product_y = (sint64)axis[1] * s;
    uint32 product_z = (sint64)axis[2] * s;
    quaternion[0] = (sint32)((uint32)((sint64)axis[0] * s) + 2048) >> 12;
    quaternion[1] = (sint32)(product_y + 2048) >> 12;
    quaternion[2] = (sint32)(product_z + 2048) >> 12;
    uint32 c = rcos(half_angle);
    quaternion[3] = c;
    return c;
}

uint32 matrix_from_quaternion(const uint32 *quaternion, MATRIX *matrix)
{
    FUNCTION_MARKER(0x80014D6C, "SCUS_942.49");
    uint32 wx = quaternion[3] * (quaternion[0] << 1);
    uint32 wy = quaternion[3] * (quaternion[1] << 1);
    uint32 wz = quaternion[3] * (quaternion[2] << 1);
    uint32 xy = quaternion[0] * (quaternion[1] << 1);
    uint32 yy = quaternion[1] * (quaternion[1] << 1);
    uint32 zz = quaternion[2] * (quaternion[2] << 1);
    uint32 xz = quaternion[0] * (quaternion[2] << 1);
    uint32 xx = quaternion[0] * (quaternion[0] << 1);
    uint32 yz = quaternion[1] * (quaternion[2] << 1);
    matrix->t[2] = 0;
    matrix->t[1] = 0;
    matrix->t[0] = 0;
    yy = (sint32)(yy + 2048) >> 12;
    zz = (sint32)(zz + 2048) >> 12;
    matrix->m[0][0] = 4096 - (yy + zz);
    wz = (sint32)(wz + 2048) >> 12;
    xy = (sint32)(xy + 2048) >> 12;
    wy = (sint32)(wy + 2048) >> 12;
    xz = (sint32)(xz + 2048) >> 12;
    matrix->m[0][1] = xy - wz;
    matrix->m[0][2] = xz + wy;
    matrix->m[1][0] = xy + wz;
    matrix->m[2][0] = xz - wy;
    xx = (sint32)(xx + 2048) >> 12;
    matrix->m[1][1] = 4096 - (xx + zz);
    wx = (sint32)(wx + 2048) >> 12;
    matrix->m[2][2] = 4096 - (xx + yy);
    yz = (sint32)(yz + 2048) >> 12;
    matrix->m[1][2] = yz - wx;
    uint32 result = yz + wx;
    matrix->m[2][1] = result;
    return result;
}

uint32 matrix_from_axis_angle(const sint16 *axis, uint32 angle, MATRIX *matrix)
{
    FUNCTION_MARKER(0x80014EA8, "SCUS_942.49");
    uint32 quaternion[4];
    quaternion_from_axis_angle(axis, angle, quaternion);
    return matrix_from_quaternion(quaternion, matrix);
}

uint32 matrix_rotate_about_point(const uint32 *origin, const sint16 *axis, uint32 angle, MATRIX *matrix)
{
    FUNCTION_MARKER(0x80014EDC, "SCUS_942.49");
    matrix_from_axis_angle(axis, angle, matrix);
    sint32 coefficient;
    uint32 projection;
    coefficient = matrix->m[1][0];
    matrix->t[0] = origin[0] - ((sint32)((uint32)((sint64)matrix->m[0][0] * (sint32)origin[0]) + (uint32)((sint64)matrix->m[0][1] * ((sint32)origin[1])) + (uint32)((sint64)matrix->m[0][2] * ((sint32)origin[2])) + 2048) >> 12);

    matrix->t[1] = origin[1] - ((sint32)((uint32)((sint64)coefficient * ((sint32)origin[0])) + (uint32)((sint64)matrix->m[1][1] * (sint32)origin[1]) + (uint32)((sint64)matrix->m[1][2] * ((sint32)origin[2])) + 2048) >> 12);

    projection = (sint32)((uint32)((sint64)matrix->m[2][0] * ((sint32)origin[0])) + (uint32)((sint64)matrix->m[2][1] * ((sint32)origin[1])) + (uint32)((sint64)matrix->m[2][2] * (sint32)origin[2]) + 2048) >> 12;
    matrix->t[2] = origin[2] - projection;
    return projection;
}

uint32 matrix_orthonormalize(MATRIX *matrix, uint32 fixed_column, uint32 other_column)
{
    FUNCTION_MARKER(0x800150FC, "SCUS_942.49");
    sint16 other[3], cross[3], fixed[3];
    uint32 remaining_column, component;

    if (fixed_column == 0)
        remaining_column = other_column == 1 ? 2 : 1;
    else if (fixed_column == 1)
        remaining_column = other_column == 0 ? 2 : 0;
    else if (fixed_column == 2)
        remaining_column = other_column == 0 ? 1 : 0;
    else
    {
        /* original callers pass fixed 1 or 2 and other 0 */
        game_fail("150FC fixed column outside original call contract");
        return 0;
    }

    for (component = 0; component < 3; ++component)
    {
        other[component] = matrix->m[component][other_column];
    }
    for (component = 0; component < 3; ++component)
    {
        fixed[component] = matrix->m[component][fixed_column];
    }
    VectorNormalSS((SVECTOR *)fixed, (SVECTOR *)fixed);
    gte_cross_q12(fixed, other, cross);
    VectorNormalSS((SVECTOR *)cross, (SVECTOR *)cross);
    gte_cross_q12(cross, fixed, other);

    for (component = 0; component < 3; ++component)
    {
        matrix->m[component][other_column] = other[component];
    }
    for (component = 0; component < 3; ++component)
    {
        matrix->m[component][remaining_column] = cross[component];
    }
    for (component = 0; component < 3; ++component)
    {
        matrix->m[component][fixed_column] = fixed[component];
    }
    return (uint16)fixed[2];
}

uint32 matrix_orthonormalize_forward(MATRIX *matrix)
{
    FUNCTION_MARKER(0x80015298, "SCUS_942.49");
    return matrix_orthonormalize(matrix, 2, 0);
}

uint32 vector_project_normal(const uint32 *vector, const uint16 *normal, uint32 *output)
{
    FUNCTION_MARKER(0x800154EC, "SCUS_942.49");
    sint32 projection = vector_dot_normal(vector, normal);
    vector_scale_to_wide(output, normal, projection, 12);
    return projection;
}

uint32 vector_project_normal_short(const uint16 *vector, const uint16 *normal, uint16 *output)
{
    FUNCTION_MARKER(0x80015538, "SCUS_942.49");
    sint32 wide[3];
    wide[0] = (sint16)vector[0];
    wide[1] = (sint16)vector[1];
    wide[2] = (sint16)vector[2];
    sint32 projection = vector_dot_normal((const uint32 *)wide, normal);
    vector_scale_short(output, normal, projection, 12);
    return projection;
}

uint32 vector_remove_normal(const uint32 *vector, const uint16 *normal, uint32 *output)
{
    FUNCTION_MARKER(0x800155A4, "SCUS_942.49");
    uint32 projected[3];
    vector_project_normal(vector, normal, projected);
    uint32 y = vector[1];
    uint32 z = vector[2];
    uint32 projected_z = projected[2];
    output[0] = vector[0] - projected[0];
    output[1] = y - projected[1];
    output[2] = z - projected_z;
    return projected_z;
}

uint32 vector_remove_normal_short(const uint16 *vector, const uint16 *normal, uint16 *output)
{
    FUNCTION_MARKER(0x8001560C, "SCUS_942.49");
    sint16 projected[3];
    vector_project_normal_short(vector, normal, (uint16 *)projected);
    sint32 y = (sint16)vector[1];
    sint32 z = (sint16)vector[2];
    sint32 projected_z = projected[2];
    output[0] = vector[0] - projected[0];
    output[1] = y - projected[1];
    output[2] = z - projected_z;
    return projected_z;
}

uint32 fixed_multiply_rounded(sint32 left, sint32 right, uint32 shift)
{
    FUNCTION_MARKER(0x80015684, "SCUS_942.49");
    uint64 product = (sint64)left * right;
    uint32 low = (uint32)product >> (shift - 1 & 31);
    return (low >> 1 | (uint32)(product >> 32) << (32 - shift & 31)) + (low & 1);
}

uint32 approximate_length_2d(uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x80015724, "SCUS_942.49");
    uint32 x_sign = (sint32)x >> 31;
    uint32 y_sign = (sint32)y >> 31;
    uint32 absolute_x = (x ^ x_sign) - x_sign;
    uint32 absolute_y = (y ^ y_sign) - y_sign;
    uint32 difference = absolute_x - absolute_y;
    return absolute_x + absolute_y - (sint32)((difference & (sint32)difference >> 31) + absolute_y) / 2;
}

uint32 approximate_length_3d(uint32 delta_x, uint32 delta_y, uint32 delta_z)
{
    FUNCTION_MARKER(0x80015764, "SCUS_942.49");
    sint32 x = ((sint32)delta_x < 0 ? 0 - delta_x : delta_x);
    sint32 y = ((sint32)delta_y < 0 ? 0 - delta_y : delta_y);
    sint32 z = ((sint32)delta_z < 0 ? 0 - delta_z : delta_z);
    if (z < x)
    {
        sint32 t = x;
        x = z;
        z = t;
    }
    if (y < x)
    {
        sint32 t = x;
        x = y;
        y = t;
    }
    if (z < y)
    {
        sint32 t = y;
        y = z;
        z = t;
    }
    /* Keep INT_MIN signed during sorting and wrap the final additions */
    return z + (uint32)(y / 2) + x / 4;
}
