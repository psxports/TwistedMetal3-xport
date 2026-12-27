#include "game.h"

const BUTTON_ICON *controls_find_icon(uint32 buttons, uint32 mode);
sint32 controls_icon_character(uint16 buttons, uint32 mode);
uint32 controls_navigate_grid(uint32 controller, uint32 selection, uint32 item_count, sint32 layout);
uint32 pad_start_communication(void);
void pad_stop_communication(void);

uint32 pad_start_communication(void)
{
    FUNCTION_MARKER(0x8003E698, "SCUS_942.49");
    PadStartCom();
    return 1;
}

void pad_stop_communication(void)
{
    FUNCTION_MARKER(0x8003E6B8, "SCUS_942.49");
    PadStopCom();
}

uint32 controls_navigate_grid(uint32 controller, uint32 selection, uint32 item_count, sint32 layout)
{
    FUNCTION_MARKER(0x8004EC18, "SCUS_942.49");
    uint32 stride = layout;
    uint32 up = 0x1000, down = 0x4000, left = 0x8000, right = 0x2000;
    if (layout < 0)
    {
        up = 0x8000;
        down = 0x2000;
        left = 0x1000;
        right = 0x4000;
        stride = 0 - stride;
        stride = (uint32)((sint64)(sint32)(item_count - 1 + stride) / (sint32)stride);
    }
    PAD_INPUT *input = &pad_inputs[controller];
    if (input->pressed & left)
    {
        if ((stride ? (sint32)((sint64)(sint32)selection % (sint32)stride) : (sint32)selection))
            --selection;
        else
        {
            uint32 last = item_count - 1;
            sint32 difference = selection + stride - last;
            selection = last + (difference < 0 ? (uint32)difference : 0);
        }
        object_create(22, &(const SOUND_SPAWN){.sample = 18, .flags = 0});
    }
    if (input->pressed & right)
    {
        uint32 next = selection + 1;
        if ((stride ? (sint32)((sint64)(sint32)next % (sint32)stride) : (sint32)next) && selection != item_count - 1)
            selection = next;
        else
        {
            selection -= (uint32)(stride ? (sint32)((sint64)(sint32)selection % (sint32)stride) : (sint32)selection);
        }
        object_create(22, &(const SOUND_SPAWN){.sample = 18, .flags = 0});
    }
    if (input->pressed & up)
    {
        if (!(stride ? (sint32)((sint64)(sint32)selection / (sint32)stride) : ((sint32)selection < 0 ? 1 : -1)))
        {
            selection += stride;
            while ((sint32)(item_count - 1) >= (sint32)selection)
            {
                selection += stride;
            }
        }
        selection -= stride;
        object_create(22, &(const SOUND_SPAWN){.sample = 18, .flags = 0});
    }
    if (input->pressed & down)
    {
        selection += stride;
        if ((sint32)(item_count - 1) < (sint32)selection)
        {
            selection = (stride ? (sint32)((sint64)(sint32)selection % (sint32)stride) : (sint32)selection);
        }
        object_create(22, &(const SOUND_SPAWN){.sample = 18, .flags = 0});
    }
    return selection;
}

void controls_edit_binding(void)
{
    FUNCTION_MARKER(0x8004F4E4, "SCUS_942.49");
    if (capturing_binding)
    {
        MENU_PAGE *menu = menu_state.page;
        uint32 controller = menu_controller;
        menu->items[0].help = &menu_help[HELP_CAPTURE];
        PAD_INPUT *input = &pad_inputs[controller];
        uint32 released = input->released;
        if (released && !(released & 0x900))
        {
            uint32 preset = input->profile;
            uint32 selection = selected_binding;
            capturing_binding = 0;
            XASSERT(preset < 3 && selection < 12);
            uint16 *binding = &menu_settings.players[controller].controls.profiles[preset].buttons[selection];
            *binding |= (uint16)released;
            menu_set_back_enabled(1);
        }
        return;
    }
    uint32 controller = menu_controller;
    uint32 selection = selected_binding;
    MENU_PAGE *menu = menu_state.page;
    menu->items[0].help = &menu_help[HELP_BIND];
    selection = controls_navigate_grid(controller, selection, 12, -2);
    controller = menu_controller;
    PAD_INPUT *input = &pad_inputs[controller];
    uint32 released = input->released;
    selected_binding = selection;
    if (released & 0x800)
    {
        uint32 preset = input->profile;
        XASSERT(preset < 3 && selection < 12);
        menu_settings.players[controller].controls.profiles[preset].buttons[selection] = 0;
    }
    controller = menu_controller;
    input = &pad_inputs[controller];
    if (input->released & 0x40)
    {
        capturing_binding = 1;
        menu_set_back_enabled(0);
    }
    controller = menu_controller;
    input = &pad_inputs[controller];
    if (input->released & 8)
    {
        controls_set_defaults(&menu_settings.players[controller].controls, input->profile);
        controller = menu_controller;
    }
    input = &pad_inputs[controller];
    if ((input->buttons & 3) == 3)
        controls_set_alternate(&menu_settings.players[controller].controls, input->profile);
}

const BUTTON_ICON *controls_find_icon(uint32 mask, uint32 mode)
{
    FUNCTION_MARKER(0x8004F6E0, "SCUS_942.49");
    static const BUTTON_ICON icons[18] = {
        {0x0020, "a"},
        {0x0010, "c"},
        {0x0020, "d"},
        {0x0010, "f"},
        {0x0040, "h"},
        {0x0080, "i"},
        {0x8000, "k"},
        {0x2000, "l"},
        {0x1000, "m"},
        {0x4000, "n"},
        {0x0100, "o"},
        {0x0800, "p"},
        {0x0004, "q"},
        {0x0008, "r"},
        {0x0001, "s"},
        {0x0002, "t"},
        {0x0200, "u"},
        {0x0400, "v"},
    };
    for (uint32 index = 0; index < 18; ++index)
    {
        const BUTTON_ICON *icon = &icons[index];
        if ((icon->mask & mask) == 0)
            continue;
        char kind = icon->label[0];
        if (mode == 1 ? (kind == 'h' || kind == 'i') : (kind == 'a' || kind == 'f'))
            continue;
        return icon;
    }
    return NULL;
}

const char *controls_icon_label(uint32 mask, uint32 mode)
{
    FUNCTION_MARKER(0x8004F78C, "SCUS_942.49");
    const BUTTON_ICON *icon = controls_find_icon(mask & 0xFFFF, mode);
    return icon ? icon->label : NULL;
}

sint32 controls_icon_character(uint16 buttons, uint32 mode)
{
    FUNCTION_MARKER(0x8004F7C4, "SCUS_942.49");
    const BUTTON_ICON *icon = controls_find_icon(buttons, mode);
    return icon ? icon->label[0] : -1;
}

uint32 controls_draw_bindings(void)
{
    FUNCTION_MARKER(0x8004F7FC, "SCUS_942.49");
    uint32 controller = menu_controller;
    PAD_INPUT *input = &pad_inputs[controller];
    uint32 disabled = input->disconnected_frames;
    if (disabled)
        return disabled;
    uint32 preset = input->profile;
    XASSERT(preset < 3);
    const CONTROL_PROFILE *profile = &menu_settings.players[controller].controls.profiles[preset];
    for (uint32 item = 0; item < 12; ++item)
    {
        uint32 mask = profile->buttons[item];
        uint32 count = 0;
        for (uint32 bit = 0; bit < 16; ++bit)
        {
            count += mask >> bit & 1;
        }
        uint32 displayed_button = 0;
        if (count)
        {
            uint32 ordinal = match_get_iteration() / 10 % count + 1;
            mask = profile->buttons[item];
            uint32 found = 0;
            for (uint32 bit = 0; bit < 16; ++bit)
            {
                found += mask >> bit & 1;
                if (found == ordinal)
                {
                    displayed_button = (uint32)1 << bit;
                    break;
                }
            }
        }
        uint32 column = item / 6;
        uint32 label_x = column * 160;
        if (!column)
            label_x += 16;
        uint32 label_y = item % 6 * (((uint32)compact_font.height < (uint32)button_font.height ? (uint32)button_font.height : (uint32)compact_font.height) + 4) + 64;
        uint32 selected = selected_binding;
        menu_draw_label(menu_binding_labels[item], label_x, label_y, item, selected, (capturing_binding ? 0xFFFF : 0x840), 1, &compact_font);
        uint32 mode = pad_inputs[menu_controller].profile;
        const char *name = controls_icon_label(displayed_button, mode);
        const HUD_FONT *font = name ? &button_font : &small_font;
        uint32 name_x = label_x - (column ? 16 : 32) + 160 - (((uint32)font->width + 16) >> 1);
        uint32 name_y = label_y - (font->height - compact_font.height) / 2;
        if (name)
            hud_draw_text(name, font, name_x, name_y, &frame_render.draw->layers[1], 0);
        else
            hud_draw_text("?", font, name_x, name_y, &frame_render.draw->layers[1], 18, 128u, 128u, 0u, 1u, 1u);
    }
    return 0;
}

uint32 controls_toggle_vibration(void)
{
    FUNCTION_MARKER(0x8004FB4C, "SCUS_942.49");
    uint32 controller;
    uint32 value = menu_settings.players[menu_controller].controls.vibration;
    value = menu_adjust_value(value, 0, 1, 1);
    controller = menu_controller;
    menu_settings.players[controller].controls.vibration = value;
    return value;
}

void controls_draw_vibration(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x8004FBB4, "SCUS_942.49");
    menu_draw_option(y, &detail_controls_draw_vibration, 2, menu_switch_labels, menu_settings.players[menu_controller].controls.vibration, 3, 0);
}

uint32 controls_toggle_compact_hud(void)
{
    FUNCTION_MARKER(0x8004FC1C, "SCUS_942.49");
    uint32 controller;
    uint32 value = menu_settings.players[menu_controller].controls.compact_hud;
    value = menu_adjust_value(value, 0, 1, 1);
    controller = menu_controller;
    menu_settings.players[controller].controls.compact_hud = value;
    return value;
}

void controls_draw_compact_hud(uint32 unused, uint32 y)
{
    FUNCTION_MARKER(0x8004FC84, "SCUS_942.49");
    menu_draw_option(y, &detail_controls_draw_compact_hud, 2, menu_switch_labels, menu_settings.players[menu_controller].controls.compact_hud, 3, 0);
}
