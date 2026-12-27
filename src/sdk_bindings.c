#include <ctype.h>
#include <string.h>
#include <stdio.h>

#include "sdk_bindings.h"
#include "frame.h"
#include "serial.h"

/* Accepted original SDK boundary: open */
uint32 sdk_open_device(const char *path, uint32 mode)
{
    if (path && strcmp(path, "sio:") == 0)
    {
#if defined(_DEBUG)
        fprintf(stderr, "TM3 BIOS open: SIO device unavailable, mode=%u\n", mode);
#endif
        return 0xFFFFFFFF;
    }
    return openPSX(path, mode);
}

/* Accepted original SDK boundary: close */
uint32 sdk_close_device(uint32 descriptor)
{
    return closePSX(descriptor);
}

/* sdk boundary: ASCII toupper; extended PsyQ bytes are unsupported */
uint32 sdk_uppercase_ascii(uint32 input)
{
    uint32 character = input & 0xFF;
    if (character >= 128)
        game_fail("PsyQ toupper extended-byte mapping");
    return toupper(character);
}

// non-OT image transfers complete synchronously
void sdk_gpu_submission_complete(void)
{
    if (DrawSync(0) == 0 && frame_clock.connected)
        frame_on_draw_complete();
}

/* Accepted original SDK boundary: RotTransPers3 */
uint32 gte_project_three(const SVECTOR *vertex0, const SVECTOR *vertex1, const SVECTOR *vertex2, uint32 *xy0, uint32 *xy1, uint32 *xy2, uint32 *depth_cue, uint32 *flags)
{
    uint32 words[6];
    memcpy(words, vertex0, sizeof(SVECTOR));
    memcpy(words + 2, vertex1, sizeof(SVECTOR));
    memcpy(words + 4, vertex2, sizeof(SVECTOR));
    for (uint32 word = 0; word < 6; ++word)
    {
        xport_gte_write_data(word, words[word]);
    }
    xport_gte_execute(0x4A280030);
    *xy0 = xport_gte_read_data(12);
    *xy1 = xport_gte_read_data(13);
    *xy2 = xport_gte_read_data(14);
    *depth_cue = xport_gte_read_data(8);
    *flags = xport_gte_read_flag();
    return (sint32)xport_gte_read_data(19) >> 2;
}

/* Accepted original SDK boundary: __divdi3 */
uint64 sdk_divide_signed_words(uint32 numerator_low, uint32 numerator_high, uint32 denominator_low, uint32 denominator_high)
{
    sint64 left = (uint64)numerator_high << 32 | numerator_low;
    sint64 right = (uint64)denominator_high << 32 | denominator_low;
    if (!right)
        game_fail("__divdi3 division by zero");
    if (left == INT64_MIN && right == -1)
        return (uint64)INT64_MIN;
    return (uint64)(left / right);
}

/* Accepted original SDK boundary: AddCOMB */
void sdk_install_serial_driver(void)
{
    sint32 restore = xport_bios_enter_critical();
#if defined(_DEBUG)
    fprintf(stderr, "TM3 AddCOMB: SIO driver unavailable\n");
#endif
    if (restore == 1)
        xport_bios_exit_critical();
}

/* Accepted original SDK boundary: DelCOMB */
void sdk_remove_serial_driver(void)
{
    sint32 restore = xport_bios_enter_critical();
#if defined(_DEBUG)
    fprintf(stderr, "TM3 DelCOMB: SIO driver unavailable\n");
#endif
    FlushCache();
    if (restore == 1)
        xport_bios_exit_critical();
}

void sdk_get_display_environment(DISPENV *environment)
{
    game_fail("SDK GetDispEnv current-display adapter");
}

uint32 gte_clip_three(const SVECTOR *first, const SVECTOR *second, const SVECTOR *third, uint32 *xy_first, uint32 *xy_second, uint32 *xy_third, uint32 *p, uint32 *depth, uint32 *flags)
{
    uint32 words[6];
    memcpy(words, first, sizeof(SVECTOR));
    memcpy(words + 2, second, sizeof(SVECTOR));
    memcpy(words + 4, third, sizeof(SVECTOR));
    for (uint32 word = 0; word < 6; ++word)
    {
        xport_gte_write_data(word, words[word]);
    }
    xport_gte_execute(0x280030);
    uint32 projection_flags = xport_gte_read_flag();
    xport_gte_execute(0x1400006);
    *flags = projection_flags;
    sint32 area = xport_gte_read_data(24);
    if (area > 0)
    {
        *xy_first = xport_gte_read_data(12);
        *xy_second = xport_gte_read_data(13);
        *xy_third = xport_gte_read_data(14);
        *p = xport_gte_read_data(8);
        sint32 z = xport_gte_read_data(19);
        *depth = z >> 2;
    }
    return area;
}

uint32 gte_clip_four(const SVECTOR *first, const SVECTOR *second, const SVECTOR *third, const SVECTOR *fourth, uint32 *xy_first, uint32 *xy_second, uint32 *xy_third, uint32 *xy_fourth, uint32 *p, uint32 *depth, uint32 *flags)
{
    uint32 words[6];
    memcpy(words, first, sizeof(SVECTOR));
    memcpy(words + 2, second, sizeof(SVECTOR));
    memcpy(words + 4, third, sizeof(SVECTOR));
    for (uint32 word = 0; word < 6; ++word)
    {
        xport_gte_write_data(word, words[word]);
    }
    xport_gte_execute(0x280030);
    uint32 projection_flags = xport_gte_read_flag();
    xport_gte_execute(0x1400006);
    *flags = projection_flags;
    sint32 area = xport_gte_read_data(24);
    if (area <= 0)
        return area;
    *xy_first = xport_gte_read_data(12);
    *xy_second = xport_gte_read_data(13);
    *xy_third = xport_gte_read_data(14);
    memcpy(words, fourth, sizeof(SVECTOR));
    xport_gte_write_data(0, words[0]);
    xport_gte_write_data(1, words[1]);
    xport_gte_execute(0x180001);
    *xy_fourth = xport_gte_read_data(14);
    sint32 z = xport_gte_read_data(19);
    *p = xport_gte_read_data(8);
    uint32 final_flags = xport_gte_read_flag();
    *depth = z >> 2;
    final_flags |= projection_flags;
    *flags = final_flags;
    return final_flags;
}
