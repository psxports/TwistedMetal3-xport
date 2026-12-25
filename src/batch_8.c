#include "batch.h"

uint32 menu_configure_ally(void)
{
    FUNCTION_MARKER(0x80053EF4, "SCUS_942.49");
    MENU_PAGE *menu = menu_state.page;
    menu_controller = 0;
    menu_state.opponent = 0;
    for (uint32 index = 0; index < menu->count; ++index)
    {
        MENU_PAGE *child = menu_pages[PAGE_ALLY].items[index].target;
        if (child && child != &menu_pages[PAGE_START])
            child->parent = &menu_pages[PAGE_ALLY];
    }
    return 0;
}
