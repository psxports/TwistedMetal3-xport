#ifndef GAME_HEAP_H
#define GAME_HEAP_H

#include "xport.h"

/* charge original bytes against the stage budget independently of host layout */
uint32 heap_reset(uint32 start_stage);
void *heap_allocate(uint32 game_bytes, uint32 native_bytes);
void heap_release(void *data);

#endif
