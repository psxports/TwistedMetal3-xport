#include "batch.h"

/* canonical SCUS_942.49 public prefixes; reviewed shared bodies reused */

void menu_update_password(void)
{
    FUNCTION_MARKER(0x80051320, "SCUS_942.49");
    MENU_PAGE *menu = menu_state.page;
    sint32 entered = (sint32)menu_state.password_count;
    menu_enter_password(entered, menu);
}
