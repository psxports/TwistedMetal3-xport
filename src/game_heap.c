#include "batch.h"
#include <stdlib.h>

typedef struct HEAP_BLOCK
{
    uint32 start;
    uint32 units;
    void *data;
    struct HEAP_BLOCK *next;
} HEAP_BLOCK;

static HEAP_BLOCK *available;
static HEAP_BLOCK *allocated;

static uint32 heap_initialize(uint32 address, uint32 size)
{
    FUNCTION_MARKER(0x80049F80, "SCUS_942.49");
    uint32 units = size >> 3;
    if (!address)
        return units;
    if (!units)
        return address & 7;
    available = malloc(sizeof(*available));
    if (!available)
        draft_unimplemented("Cannot initialize the stage heap");
    *available = (HEAP_BLOCK){(address + 7) & ~7u, units, NULL, NULL};
    return units;
}

uint32 heap_reset(uint32 start_stage)
{
    FUNCTION_MARKER(0x80049FC4, "SCUS_942.49");
    while (allocated)
    {
        HEAP_BLOCK *block = allocated;
        allocated = block->next;
        free(block->data);
        free(block);
    }
    while (available)
    {
        HEAP_BLOCK *block = available;
        available = block->next;
        free(block);
    }
    if (!start_stage)
        return 0;
    assets_align_cursor(&assets.heap_start);
    uint32 cursor = assets.heap_start;
    return heap_initialize(cursor, 0x801FF800 - cursor);
}

void *heap_allocate(uint32 game_bytes, uint32 native_bytes)
{
    FUNCTION_MARKER(0x8004A000, "SCUS_942.49");
    if (!game_bytes)
        return NULL;
    uint32 required = (game_bytes + 15) >> 3;
    if (!required || !native_bytes)
        draft_unimplemented("Invalid stage allocation size");

    HEAP_BLOCK **link = &available;
    while (*link && (sint32)(*link)->units < (sint32)required)
    {
        link = &(*link)->next;
    }
    HEAP_BLOCK *block = *link;
    if (!block)
        return NULL;

    void *data = malloc(native_bytes);
    if (!data)
        return NULL;
    if (block->units == required)
        *link = block->next;
    else
    {
        HEAP_BLOCK *tail = malloc(sizeof(*tail));
        if (!tail)
        {
            free(data);
            return NULL;
        }
        *tail = (HEAP_BLOCK){block->start + (required << 3), block->units - required, NULL, block->next};
        *link = tail;
        block->units = required;
    }
    block->data = data;
    block->next = allocated;
    allocated = block;
    return data;
}

static void heap_merge(HEAP_BLOCK *block, HEAP_BLOCK *next)
{
    FUNCTION_MARKER(0x8004A0BC, "SCUS_942.49");
    if (block->start + (block->units << 3) == next->start)
    {
        block->units += next->units;
        block->next = next->next;
        free(next);
    }
    else
        block->next = next;
}

void heap_release(void *data)
{
    FUNCTION_MARKER(0x8004A0F8, "SCUS_942.49");
    HEAP_BLOCK **link = &allocated;
    while (*link && (*link)->data != data)
    {
        link = &(*link)->next;
    }
    HEAP_BLOCK *block = *link;
    if (!block)
        draft_unimplemented("Unknown stage allocation");
    *link = block->next;
    free(block->data);
    block->data = NULL;
    block->next = NULL;

    HEAP_BLOCK *previous = NULL;
    HEAP_BLOCK *next = available;
    while (next && next->start < block->start)
    {
        previous = next;
        next = next->next;
    }
    if (next)
        heap_merge(block, next);
    if (previous)
        heap_merge(previous, block);
    else
        available = block;
}
