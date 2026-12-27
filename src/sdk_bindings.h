#ifndef SDK_BINDINGS_H
#define SDK_BINDINGS_H

#include "support.h"

void sdk_gpu_submission_complete(void);
uint32 sdk_open_device(const char *path, uint32 mode);
uint32 sdk_close_device(uint32 descriptor);
uint32 sdk_uppercase_ascii(uint32 input);
uint32 gte_project_three(const SVECTOR *vertex0, const SVECTOR *vertex1, const SVECTOR *vertex2, uint32 *xy0, uint32 *xy1, uint32 *xy2, uint32 *depth_cue, uint32 *flags);
uint64 sdk_divide_signed_words(uint32 numerator_low, uint32 numerator_high, uint32 denominator_low, uint32 denominator_high);
void sdk_install_serial_driver(void);
void sdk_remove_serial_driver(void);

uint32 gte_clip_three(const SVECTOR *first, const SVECTOR *second, const SVECTOR *third, uint32 *xy_first, uint32 *xy_second, uint32 *xy_third, uint32 *p, uint32 *depth, uint32 *flags);
uint32 gte_clip_four(const SVECTOR *first, const SVECTOR *second, const SVECTOR *third, const SVECTOR *fourth, uint32 *xy_first, uint32 *xy_second, uint32 *xy_third, uint32 *xy_fourth, uint32 *p, uint32 *depth, uint32 *flags);
void sdk_get_display_environment(DISPENV *environment);

#endif
