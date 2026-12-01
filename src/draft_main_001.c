#include "game_draft_signatures.h"
#include <string.h>

/* Unverified drafts, pending guest buffers and original ABI integration */
extern void draft_gte_write_control(uint32 index, uint32 value);
extern void draft_gte_write_data(uint32 index, uint32 value);
extern uint32 draft_gte_read_control(uint32 index);
extern uint32 draft_gte_read_data(uint32 index);
extern void draft_gte_command(uint32 instruction);

#define dword_8007EA14 DRAFT_U32(0x8007EA14u)
#define dword_8007EA10 DRAFT_U32(0x8007EA10u)
#define byte_8007F270 DRAFT_U8(0x8007F270u)
#define off_8007E894 DRAFT_U32(0x8007E894u)
#define word_80089E00 DRAFT_U16(0x80089E00u)
#define word_80089E02 DRAFT_U16(0x80089E02u)
#define dword_80089788 DRAFT_U32(0x80089788u)
#define off_8007E588 DRAFT_U32(0x8007E588u)
#define byte_8007F018 DRAFT_U8(0x8007F018u)
#define byte_8007F004 DRAFT_U8(0x8007F004u)
#define off_800897E4 DRAFT_U32(0x800897E4u)
#define off_8007E570 DRAFT_U32(0x8007E570u)
#define byte_8007F264 DRAFT_U8(0x8007F264u)
#define dword_8007E598 DRAFT_U32(0x8007E598u)
#define dword_8007E9E0 DRAFT_U32(0x8007E9E0u)
#define dword_8007E9D4 DRAFT_U32(0x8007E9D4u)

/* Unverified decompiler-derived draft */
uint32 sub_8003B2A0(uint32 output, uint32 player, uint32 remote_pause)
{
    FUNCTION_MARKER(0x8003B2A0, "SCUS_942.49");
    uint32 saved_input_packets[8][6];
    uint16 hint_buttons[16];
    char hint_text[16];
    sint8 local_choice;
    sint8 remote_choice[3];
    uint32 renderer = r_u32(output);
    uint32 phase = 0;
    uint32 selected = 0;
    uint32 submenu = 0;
    uint32 confirmation = 0;
    uint32 previous_selection = 0;
    uint32 result;
    uint32 i;

    for (i = 0; i < 8; ++i)
    {
        uint32 packet = 0x800D1D00 + 24 * i;
        uint32 first = r_u32(packet);
        uint32 second = r_u32(packet + 4);
        uint32 third = r_u32(packet + 8);
        uint32 fourth = r_u32(packet + 12);
        saved_input_packets[i][0] = first;
        saved_input_packets[i][1] = second;
        saved_input_packets[i][2] = third;
        saved_input_packets[i][3] = fourth;
        first = r_u32(packet + 16);
        second = r_u32(packet + 20);
        saved_input_packets[i][4] = first;
        saved_input_packets[i][5] = second;
    }
    sub_8003E7D4();
    sub_800407B0();
    sub_800438D4();
    result = remote_pause ? 0xFFFFFFFE : 0xFFFFFFFF;
    do
    {
        sint32 texture_height;
        sint32 width;
        sint32 menu_height;
        uint32 extra_hint = 0;
        uint32 state;
        uint32 count;
        uint32 table_slot;
        uint32 config;
        uint32 layout;
        uint32 window_x;
        uint32 window_y;
        uint32 input;
        sint32 saved_id;
        sint32 current_id;

        sub_8003DCCC();
        DrawSync(0);
        VSync(2);
        w_u32(0x8007EA14, 1);
        w_u32(0x8007EA10, 2);
        sub_8003DF8C();
        renderer = sub_8003DB80(0x8008ACC8);
        texture_height = r_s16(renderer + 133882);
        state = r_u32(0x800D2F2C);
        width = r_s16(renderer + 133880);
        if (!state)
        {
            state = r_u32(0x800D2E9C);
            if (state || r_u32(0x800D2F44))
            {
                uint32 first = r_u32(0x800D2E90);
                uint32 second = r_u32(0x800D2F38);
                if ((sint32)(first + second) < 2)
                    extra_hint = 1;
            }
        }
        menu_height = texture_height + 4 + extra_hint * (r_u8(0x8007F270) + 4);
        count = r_u32(0x800D2E88);
        config = r_u32(0x8007E894 + (count - 1) * 4);
        menu_height += r_u32(config) == 1 ? 57 : 68;
        window_x = r_u16(0x80089E00);
        count = r_u32(0x800D2E88);
        table_slot = (count - 1) * 4;
        window_x = (sint32)(window_x - width) / 2;
        layout = r_u32(0x800D2E88 + table_slot + 116);
        config = r_u32(0x8007E894 + table_slot);
        layout = config + layout * 72 + player * 16;
        window_x += r_u16(layout + 12);
        if ((sint32)window_x < 8)
            window_x = 8;
        if (312 - width < (sint32)window_x)
            window_x = 312 - width;
        window_y = (r_u16(0x80089E02) - menu_height) / 2;
        window_y += r_u16(layout + 14);
        if ((sint32)window_y < 8)
            window_y = 8;
        if (232 - menu_height < (sint32)window_y)
            window_y = 232 - menu_height;

        sub_8003EDC0(0x800D1D00, 8);
        count = r_u32(0x800D2E88);
        current_id = r_s8(0x800D1D00 + (count - 1) * 24 + 14);
        if (current_id != -1 && (sint32)count > 0)
        {
            /* The original polling loop has one count load and no further effects */
            (void)r_u32(0x800D2E88);
        }
        input = 0x800D1D00 + player * 24;
        saved_id = r_s8(0x80089788 + player);
        current_id = r_s8(input + 14);
        if (saved_id != current_id)
        {
            input = 0;
            for (i = 0; (sint32)i < (sint32)player; ++i)
            {
                uint32 packet = 0x800D1D00 + i * 24;
                if (saved_id == r_s8(packet + 14))
                    input = packet;
            }
        }
        if (result == 0xFFFFFFFE)
        {
            sub_80049284(0x800881DC, 0x8007F004, 160, 120, renderer, renderer + 88, 20, 3, 2);
            count = r_u32(0x800D2E88);
            if ((sint32)count > 0)
            {
                count = r_u32(0x800D2E88);
                i = 0;
                do
                {
                    uint32 packet = 0x800D1D00 + i * 24;
                    uint32 interrupted = r_u16(packet + 8) & 0x800;
                    if (!interrupted)
                    {
                        saved_id = r_s8(0x80089788 + i);
                        current_id = r_s8(packet + 14);
                        interrupted = saved_id != current_id;
                        if (!interrupted)
                            interrupted = r_u32(packet + 20) >= 10;
                    }
                    if (interrupted)
                    {
                        player = i;
                        result = 0xFFFFFFFF;
                        break;
                    }
                    ++i;
                } while ((sint32)i < (sint32)count);
            }
        }
        else
        {
            uint32 text_x;
            uint32 text_y;
            sint32 sine;
            uint32 pulse;
            uint32 tag;
            uint32 head;
            uint32 hint;
            uint32 right;
            uint32 left;
            uint32 bottom;

            phase += r_u32(0x800D2F20) == 2 ? 409 : 273;
            sine = rsin(phase);
            text_y = window_y + r_s16(renderer + 133882) + 4;
            pulse = sine / 2 + 4096;
            text_x = window_x + 20;
            if (submenu == 0)
            {
                if (input)
                {
                    uint32 pressed = r_u16(input + 8);
                    if (pressed & 0x40)
                    {
                        if (selected - 3 >= 2)
                            sub_80040508(17, 0, 0x3FFF, 0x3FFF);
                        if (selected == 1)
                            submenu = 1;
                        else if (selected == 5)
                        {
                            submenu = 2;
                            confirmation = 1;
                        }
                        else if (selected == 0)
                            result = 0;
                    }
                    else
                    {
                        uint32 step = pressed & 0x4000 ? 1 : pressed & 0x1000 ? 0xFFFFFFFF : 0;
                        count = r_u32(0x800D2E88);
                        table_slot = 0x8007E894 + (count - 1) * 4;
                        do
                        {
                            selected += step;
                            if ((sint32)selected < 0)
                                selected = 5;
                            else if (selected >= 6)
                                selected = 0;
                            if (selected != 2)
                                break;
                            config = r_u32(table_slot);
                        } while (r_u32(config) == 1);
                    }
                    if (selected == 2)
                    {
                        uint32 pressed = r_u16(input + 8);
                        uint32 step = pressed & 0x8000 ? 0xFFFFFFFF : pressed & 0x2000 ? 1 : 0;
                        if (step)
                        {
                            uint32 slot;
                            uint32 setting;
                            sint32 maximum;
                            sint32 current;
                            count = r_u32(0x800D2E88);
                            slot = 0x800D2E88 + (count - 1) * 4 + 116;
                            setting = r_u32(slot);
                            w_u32(slot, setting + step);
                            count = r_u32(0x800D2E88);
                            table_slot = (count - 1) * 4;
                            config = r_u32(0x8007E894 + table_slot);
                            uint32 layout_count = r_u32(config);
                            slot = 0x800D2E88 + table_slot + 116;
                            current = r_s32(slot);
                            maximum = (sint32)(layout_count - 1);
                            if (maximum < current)
                                w_u32(slot, 0);
                            else if (current < 0)
                                w_u32(slot, maximum);
                            count = r_u32(0x800D2E88);
                            table_slot = (count - 1) * 4;
                            setting = r_u32(0x800D2E88 + table_slot + 116);
                            w_u32(0x800D28B8 + table_slot + 116, setting);
                            DrawSync(0);
                            sub_8003CD8C(0x8008ACC8);
                            sub_8003D0A8(0x8008ACC8);
                            sub_8003D0A8(0x800AE450);
                        }
                    }
                    if (selected == 3)
                    {
                        if (r_u16(input) & 0x2000)
                        {
                            sint32 volume = r_s32(0x800D2EE8);
                            if (volume < 16)
                                w_u32(0x800D2EE8, (uint32)volume + 1);
                        }
                        if (r_u16(input) & 0x8000)
                        {
                            sint32 volume = r_s32(0x800D2EE8);
                            if (volume > 0)
                                w_u32(0x800D2EE8, volume - 1);
                        }
                    }
                    if (selected == 4)
                    {
                        if (r_u16(input) & 0x2000)
                        {
                            sint32 volume = r_s32(0x800D2EEC);
                            if (volume < 16)
                                w_u32(0x800D2EEC, (uint32)volume + 1);
                        }
                        if (r_u16(input) & 0x8000)
                        {
                            sint32 volume = r_s32(0x800D2EEC);
                            if (volume > 0)
                                w_u32(0x800D2EEC, volume - 1);
                        }
                        if (previous_selection != 4)
                            sub_800438B4();
                        sub_800408A4(r_u32(0x800D2EEC));
                    }
                    else
                        sub_800438D4();
                    sub_80040898(r_u32(0x800D2EE8));
                    if (selected == 3)
                    {
                        if (previous_selection == 3)
                            sub_80040710(0, 5119, 5119);
                        else
                            sub_80040508(2, 0, 5119, 5119);
                    }
                    else if (previous_selection != selected)
                        sub_80040508(18, 0, 0x3FFF, 0x3FFF);
                    if (previous_selection == 3 && selected != 3)
                        sub_80040804(0);
                }
                w_u16(renderer + 133962, window_y + menu_height);
                w_u16(renderer + 133954, window_y + menu_height);
                previous_selection = selected;
                if (!r_u32(0x800D2F2C))
                {
                    uint32 hint_level = r_u32(0x800D2E9C);
                    if (hint_level || r_u32(0x800D2F44))
                    {
                        uint32 first_mode = r_u32(0x800D2E90);
                        uint32 second_mode = r_u32(0x800D2F38);
                        if ((sint32)(first_mode + second_mode) < 2 && input)
                        {
                            uint32 hint_seed;
                            uint32 hint_vehicle;
                            uint32 buttons_address;
                            uint32 text_address;
                            if (r_u32(0x800D2F44))
                                ++hint_level;
                            hint_seed = r_u32(0x800D2F10);
                            hint_vehicle = r_u32(0x800D2EA0);
                            buttons_address = draft_local_address(hint_buttons, sizeof(hint_buttons));
                            text_address = draft_local_address(hint_text, sizeof(hint_text));
                            sub_800512BC(hint_seed, hint_level, hint_vehicle, hint_buttons);
                            uint32 button = hint_buttons[0];
                            hint_text[0] = 0;
                            for (i = 0; button; button = hint_buttons[++i])
                            {
                                uint32 button_type = r_u8(input + 13);
                                uint32 label = sub_8004F78C(button, button_type);
                                if (label)
                                    strcat(hint_text, (const char *)psx_addr(label, 2));
                            }
                            sub_80049284(text_address, 0x8007F264, window_x + width / 2 + 1, text_y, renderer, renderer + 88, 4);
                            text_y += 4 + r_u8(0x8007F270);
                        }
                    }
                }
                for (i = 0; i < 6; ++i)
                {
                    uint32 label_slot = 0x8007E570 + i * 4;
                    uint32 bar = renderer + (i == 3 ? 134012 : 134048);
                    uint32 has_bar = i == 3 || i == 4;
                    if (i == 2)
                    {
                        count = r_u32(0x800D2E88);
                        config = r_u32(0x8007E894 + (count - 1) * 4);
                        if (r_u32(config) == 1)
                            continue;
                    }
                    if (i == selected)
                    {
                        if (has_bar)
                        {
                            tag = r_u32(bar);
                            head = r_u32(renderer + 88);
                            w_u32(bar, (tag & 0xFF000000) | (head & 0xFFFFFF));
                            head = r_u32(renderer + 88);
                            w_u32(renderer + 88, (head & 0xFF000000) | (bar & 0xFFFFFF));
                        }
                        uint32 highlight_y = (r_u8(0x8007F018) >> 1) + text_y;
                        uint32 brightness;
                        w_u16(renderer + 133946, highlight_y);
                        w_u16(renderer + 133938, highlight_y);
                        w_u16(renderer + 133926, highlight_y);
                        w_u16(renderer + 133918, highlight_y);
                        brightness = (sint32)(170 * pulse) >> 12;
                        sub_80049284(r_u32(label_slot), 0x8007F004, text_x, text_y, renderer, renderer + 88, 18, brightness, brightness, brightness, 1, 1);
                        sub_80049284(r_u32(label_slot), 0x8007F004, text_x - 1, text_y - 1, renderer, renderer + 88, 2, 0, 0, 0);
                    }
                    else
                    {
                        sub_80049284(r_u32(label_slot), 0x8007F004, text_x, text_y, renderer, renderer + 88, 0);
                        if (has_bar)
                        {
                            tag = r_u32(bar);
                            head = r_u32(renderer + 88);
                            w_u32(bar, (tag & 0xFF000000) | (head & 0xFFFFFF));
                            head = r_u32(renderer + 88);
                            w_u32(renderer + 88, (head & 0xFF000000) | (bar & 0xFFFFFF));
                        }
                    }
                    if (i == 3)
                        w_u16(renderer + 134022, text_y + 2);
                    if (i == 4)
                        w_u16(renderer + 134058, text_y + 2);
                    text_y += 11;
                }
                for (i = 0; i < 2; ++i)
                {
                    uint32 bar = renderer + 134012 + i * 36;
                    uint32 volume;
                    uint32 product;
                    sint32 fill;
                    uint32 bar_y;
                    uint32 bar_right;
                    w_u16(bar + 24, text_x);
                    w_u16(bar + 8, text_x);
                    w_u16(bar + 16, text_x);
                    volume = r_u32(i == 0 ? 0x800D2EE8 : 0x800D2EEC);
                    sint32 bar_left = r_s16(bar + 8);
                    product = (width - (bar_left - window_x + 8)) * volume;
                    fill = (sint32)product / 16;
                    bar_y = r_u16(bar + 10);
                    bar_right = r_u16(bar + 16) + fill;
                    w_u16(bar + 16, bar_right);
                    w_u16(bar + 32, bar_right);
                    w_u16(bar + 18, bar_y);
                    w_u16(bar + 34, bar_y + 4);
                    w_u16(bar + 26, bar_y + 4);
                }
            }
            else if (submenu == 1)
            {
                uint32 camera = 0x800D1DC0 + player * 108;
                if (input)
                {
                    if (r_u16(input + 8) & 0x40)
                    {
                        sub_80040508(17, 0, 0x3FFF, 0x3FFF);
                        submenu = 0;
                    }
                    if (r_u16(input + 8) & 0x4000)
                    {
                        sub_80040508(18, 0, 0x3FFF, 0x3FFF);
                        uint32 next_camera = r_u32(camera + 100) + 1;
                        w_u32(camera + 100, next_camera);
                        if (next_camera >= 4)
                            w_u32(camera + 100, 0);
                    }
                    if (r_u16(input + 8) & 0x1000)
                    {
                        sub_80040508(18, 0, 0x3FFF, 0x3FFF);
                        uint32 next_camera = r_u32(camera + 100) - 1;
                        w_u32(camera + 100, next_camera);
                        if (next_camera >= 4)
                            w_u32(camera + 100, 3);
                    }
                    uint32 current_camera = r_u32(camera + 100);
                    w_u32(0x800D2E88 + player * 144 + 384, current_camera);
                }
                w_u32(camera + 96, 1);
                sub_8003F24C(camera, 0x800D1D00 + player * 24);
                uint32 camera_bottom = r_u16(renderer + 133882) + window_y + 50;
                w_u16(renderer + 133962, camera_bottom);
                w_u16(renderer + 133954, camera_bottom);
                for (i = 0; i < 4; ++i)
                {
                    uint32 label_slot = 0x8007E588 + i * 4;
                    if (i == r_u32(camera + 100))
                    {
                        uint32 highlight_y = (r_u8(0x8007F018) >> 1) + text_y;
                        uint32 brightness;
                        w_u16(renderer + 133946, highlight_y);
                        w_u16(renderer + 133938, highlight_y);
                        w_u16(renderer + 133926, highlight_y);
                        w_u16(renderer + 133918, highlight_y);
                        brightness = (sint32)(170 * pulse) >> 12;
                        sub_80049284(r_u32(label_slot), 0x8007F004, text_x, text_y, renderer, renderer + 88, 18, brightness, brightness, brightness, 1, 1);
                        sub_80049284(r_u32(label_slot), 0x8007F004, text_x - 1, text_y - 1, renderer, renderer + 88, 2, 0, 0, 0);
                    }
                    else
                        sub_80049284(r_u32(label_slot), 0x8007F004, text_x, text_y, renderer, renderer + 88, 0);
                    text_y += 11;
                }
            }
            else if (submenu == 2)
            {
                if (input)
                {
                    uint32 pressed = r_u16(input + 8);
                    if (pressed & 0x40)
                    {
                        sub_80040508(17, 0, 0x3FFF, 0x3FFF);
                        if (confirmation)
                            submenu = 0;
                        else
                            result = selected;
                    }
                    else if (pressed & 0x5000)
                    {
                        sub_80040508(18, 0, 0x3FFF, 0x3FFF);
                        confirmation ^= 1;
                    }
                }
                sint32 title_width = r_s16(renderer + 133880);
                uint32 confirmation_bottom = r_u16(renderer + 133882) + window_y + 61;
                w_u16(renderer + 133962, confirmation_bottom);
                w_u16(renderer + 133954, confirmation_bottom);
                sub_80049284(0x800897F4, 0x8007F004, window_x + title_width / 2, text_y, renderer, renderer + 88, 22, 96, 96, 128, 1, 1);
                text_y += 11;
                sint32 prompt_width = r_s16(renderer + 133880);
                sub_80049284(r_u32(0x8007E570 + selected * 4), 0x8007F004, window_x + prompt_width / 2, text_y, renderer, renderer + 88, 22, 96, 96, 128, 1, 1);
                text_y += 22;
                for (i = 0; i < 2; ++i)
                {
                    uint32 label_slot = 0x800897E4 + i * 4;
                    if (i == confirmation)
                    {
                        uint32 highlight_y = (r_u8(0x8007F018) >> 1) + text_y;
                        uint32 brightness;
                        w_u16(renderer + 133946, highlight_y);
                        w_u16(renderer + 133938, highlight_y);
                        w_u16(renderer + 133926, highlight_y);
                        w_u16(renderer + 133918, highlight_y);
                        brightness = (sint32)(170 * pulse) >> 12;
                        sub_80049284(r_u32(label_slot), 0x8007F004, text_x, text_y, renderer, renderer + 88, 18, brightness, brightness, brightness, 1, 1);
                        sub_80049284(r_u32(label_slot), 0x8007F004, text_x - 1, text_y - 1, renderer, renderer + 88, 2, 0, 0, 0);
                    }
                    else
                        sub_80049284(r_u32(label_slot), 0x8007F004, text_x, text_y, renderer, renderer + 88, 0);
                    text_y += 11;
                }
            }

            tag = r_u32(renderer + 133864);
            w_u16(renderer + 133872, window_x);
            w_u16(renderer + 133874, window_y);
            head = r_u32(renderer + 88);
            w_u32(renderer + 133864, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(renderer + 88);
            head = (head & 0xFF000000) | ((renderer + 133864) & 0xFFFFFF);
            w_u32(renderer + 88, head);
            tag = r_u32(renderer + 133884);
            w_u32(renderer + 133884, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(renderer + 88);
            w_u32(renderer + 88, (head & 0xFF000000) | ((renderer + 133884) & 0xFFFFFF));
            if (!input)
            {
                sint32 highlight_y = r_s16(renderer + 133918);
                uint32 glyph_height = r_u8(0x8007F018);
                sub_80049284(0x800897FC, 0x8007F004, window_x + 5, highlight_y - (glyph_height >> 1), renderer, renderer + 88, 18, 255, 255, 0, 1, 1);
            }
            else
            {
                if (!submenu && selected - 2 < 3)
                    hint = 0x80089800;
                else
                    hint = r_u8(input + 13) == 1 ? 0x80089804 : 0x80089808;
                sint32 highlight_y = r_s16(renderer + 133918);
                uint32 glyph_height = r_u8(0x8007F270);
                sub_80049284(hint, 0x8007F264, window_x + 2, highlight_y - (glyph_height >> 1), renderer, renderer + 88, 0);
            }
            uint32 sprite_width = r_u16(renderer + 133880);
            uint32 sprite_y = r_u16(renderer + 133874);
            bottom = sprite_y + r_u16(renderer + 133882);
            left = window_x + 1;
            right = sprite_width + window_x - 1;
            w_u16(renderer + 133910, bottom);
            w_u16(renderer + 133902, bottom);
            tag = r_u32(renderer + 133892);
            w_u16(renderer + 133952, left);
            w_u16(renderer + 133936, left);
            w_u16(renderer + 133916, left);
            w_u16(renderer + 133900, left);
            w_u16(renderer + 133960, right);
            w_u16(renderer + 133944, right);
            w_u16(renderer + 133924, right);
            w_u16(renderer + 133908, right);
            head = r_u32(renderer + 88);
            w_u32(renderer + 133892, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(renderer + 88);
            head = (head & 0xFF000000) | ((renderer + 133892) & 0xFFFFFF);
            w_u32(renderer + 88, head);
            tag = r_u32(renderer + 133928);
            w_u32(renderer + 133928, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(renderer + 88);
            w_u32(renderer + 88, (head & 0xFF000000) | ((renderer + 133928) & 0xFFFFFF));
            sprite_y = r_u16(renderer + 133874);
            uint32 sprite_height = r_u16(renderer + 133882);
            right = r_u16(renderer + 133880);
            w_u16(renderer + 133972, window_x);
            w_u16(renderer + 133974, sprite_y + sprite_height);
            right += window_x - 1;
            uint32 frame_bottom = r_u16(renderer + 133954);
            uint32 frame_top = r_u16(renderer + 133902);
            w_u16(renderer + 133988, right);
            bottom = r_u16(renderer + 133974);
            uint32 frame_height = frame_bottom - frame_top + 1;
            w_u16(renderer + 133978, frame_height);
            w_u16(renderer + 133990, bottom);
            w_u16(renderer + 133994, frame_height);
            bottom = r_u16(renderer + 133954);
            w_u16(renderer + 134004, left);
            w_u16(renderer + 134006, bottom);
            for (i = 0; i < 3; ++i)
            {
                uint32 packet = renderer + 133964 + i * 16;
                tag = r_u32(packet);
                head = r_u32(renderer + 88);
                w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
                head = r_u32(renderer + 88);
                w_u32(renderer + 88, (head & 0xFF000000) | (packet & 0xFFFFFF));
            }
        }
        {
            uint32 other = sub_8003DC9C();
            uint32 tag = r_u32(other + 133800);
            uint32 head = r_u32(renderer + 88);
            w_u32(other + 133800, (tag & 0xFF000000) | (head & 0xFFFFFF));
            other = sub_8003DC9C();
            head = r_u32(renderer + 88);
            w_u32(renderer + 88, (head & 0xFF000000) | ((other + 133800) & 0xFFFFFF));
        }
        if (r_u32(0x800D2E8C) && r_u32(0x800D2F18) == 3)
        {
            uint32 local_address = draft_local_address(&local_choice, sizeof(local_choice));
            uint32 remote_address = draft_local_address(remote_choice, sizeof(remote_choice));
            local_choice = result;
            /* original receive-ownership repair: TM3-PAUSE-SERIAL-001 */
            uint32 serial_role = r_u32(0x800D3470);
            uint32 exchanged = sub_80047630(local_address, 1, remote_address, 1);
            if (exchanged && (serial_role == 1 || serial_role == 2))
            {
                if (local_choice == -1)
                    local_choice = 1;
                else if (local_choice == -2)
                    local_choice = 0;
                else if (local_choice == 0)
                    local_choice = 2;
                else if (local_choice == 5)
                    local_choice = 3;
                if (remote_choice[0] == -1)
                    remote_choice[0] = 1;
                else if (remote_choice[0] == -2)
                    remote_choice[0] = 0;
                else if (remote_choice[0] == 0)
                    remote_choice[0] = 2;
                else if (remote_choice[0] == 5)
                    remote_choice[0] = 3;
                result = r_s8(0x8007E598 + 5 * local_choice + remote_choice[0]);
            }
            else if (result != 5)
                result = 0xFFFFFFFF;
        }
    } while (result + 2 < 2);
    w_u32(output, renderer);
    sub_800407B0();
    sub_800438B4();
    sub_8003EDC0(0x800D1D00, 8);
    {
        uint32 count = r_u32(0x800D2E88);
        sint32 last_id = r_s8(0x800D1D00 + (count - 1) * 24 + 14);
        if (last_id != -1)
        {
            for (i = 0; (sint32)i < (sint32)count;)
            {
                uint32 id = r_u8(0x800D1D00 + i * 24 + 14);
                w_u8(0x80089788 + i, id);
                count = r_u32(0x800D2E88);
                ++i;
            }
        }
        for (i = 0; i < 8; ++i)
        {
            uint32 packet = 0x800D1D00 + i * 24;
            uint32 first = saved_input_packets[i][0];
            uint32 second = saved_input_packets[i][1];
            uint32 third = saved_input_packets[i][2];
            uint32 fourth = saved_input_packets[i][3];
            w_u32(packet, first);
            w_u32(packet + 4, second);
            w_u32(packet + 8, third);
            w_u32(packet + 12, fourth);
            first = saved_input_packets[i][4];
            second = saved_input_packets[i][5];
            w_u32(packet + 16, first);
            w_u32(packet + 20, second);
        }
        if (last_id != -1)
        {
            count = r_u32(0x800D2E88);
            for (i = 0; (sint32)i < (sint32)count;)
            {
                uint32 id = r_u8(0x80089788 + i);
                ++i;
                w_u8(0x800D1D00 + (i - 1) * 24 + 14, id);
                count = r_u32(0x800D2E88);
            }
        }
    }
    {
        uint32 count = r_u32(0x800D2E88);
        for (i = 0; (sint32)i < (sint32)count;)
        {
            uint32 remote = 0;
            if (r_u32(0x800D2F18) == 3)
                remote = r_u32(0x800D2E88 + i * 144 + 376) != 0;
            sub_8003E728(i, remote);
            count = r_u32(0x800D2E88);
            ++i;
        }
    }
    return result;
}

/* Unverified decompiler-derived draft */
uint32 sub_8003F24C(uint32 camera, uint32 input)
{
    FUNCTION_MARKER(0x8003F24C, "SCUS_942.49");

    typedef struct
    {
        uint32 position[3];
        uint32 normal[2];
        uint32 surface;
        uint32 flags;
        uint32 face;
    } CAMERA_HIT;

    VECTOR delta;
    VECTOR rotated;
    VECTOR edge_left;
    VECTOR edge_right;
    VECTOR plane_normal;
    uint32 intersection[3];
    sint32 segment[6];
    SVECTOR direction = {0};
    SVECTOR normalized = {0};
    SVECTOR cross;
    SVECTOR vehicle_point;
    SVECTOR camera_point;
    MATRIX rotation = {0};
    CAMERA_HIT hit;
    CollisionPolygon triangle;
    uint32 vehicle = r_u32(camera + 104);
    uint32 x, y, z, other_x, other_y, other_z;
    uint32 mode;
    uint32 phase;
    uint32 polygon;
    uint32 vertex;
    uint32 next_vertex;
    uint32 ground;
    uint32 squared_length;
    uint32 distance;
    uint32 slot;
    uint32 kind;
    uint16 input_mask;
    sint32 cross_y;
    sint32 pitch;
    sint32 count;
    sint32 index;
    sint32 next_index;
    sint16 forward_x;
    sint16 forward_z;

    if (!vehicle)
        goto update_view;

    x = r_u32(camera + 48);
    y = r_u32(camera + 52);
    z = r_u32(camera + 56);
    w_u32(camera + 36, x);
    w_u32(camera + 40, y);
    w_u32(camera + 44, z);
    kind = r_u8(input + 13);
    slot = (sint32)((input - 0x800D1D00) * 0xAAAAAAAB) >> 3;
    input_mask = r_u16(0x800D2FA4 + kind * 38 + slot * 144);
    if ((r_u16(input) & input_mask) && !r_u32(0x800D2F20))
    {
        mode = r_u32(camera + 100);
        if (mode != 5)
        {
            if (!mode)
                sub_8003F098(camera, vehicle, 1);
            else if (mode < 4)
            {
                forward_x = r_s16(vehicle + 1540);
                forward_z = r_s16(vehicle + 1552);
                direction.vx = forward_x;
                direction.vy = 0;
                direction.vz = forward_z;
                VectorNormalSS(&direction, &direction);
                mode = r_u32(camera + 100);
                distance = r_s16(0x8007E9E0 + mode * 2);
                sub_80014080(camera + 48, distance, &direction.vx, (const uint32 *)psx_addr(vehicle + 1580, 12));
                w_u32(camera + 52, r_u32(camera + 52) - 192);
                x = r_u32(vehicle + 1580);
                y = r_u32(vehicle + 1584);
                other_x = r_u32(camera + 48);
                z = r_u32(vehicle + 1588);
                other_z = r_u32(camera + 56);
                other_y = r_u32(camera + 52);
                delta.vx = x - other_x;
                delta.vz = z - other_z;
                delta.vy = y - other_y;
                VectorNormalS(&delta, (SVECTOR *)psx_addr(camera + 16, sizeof(SVECTOR)));
                forward_z = r_s16(camera + 20);
                forward_x = r_s16(camera + 16);
                w_u16(camera + 2, 0);
                w_u16(camera, forward_z);
                w_u16(camera + 4, -forward_x);
                VectorNormalSS((SVECTOR *)psx_addr(camera, sizeof(SVECTOR)), (SVECTOR *)psx_addr(camera, sizeof(SVECTOR)));
                sub_80013EC8((const sint16 *)psx_addr(camera + 16, 6), (const sint16 *)psx_addr(camera, 6), (sint16 *)psx_addr(camera + 8, 6));
                VectorNormalSS((SVECTOR *)psx_addr(camera + 8, sizeof(SVECTOR)), (SVECTOR *)psx_addr(camera + 8, sizeof(SVECTOR)));
            }
            w_u32(camera + 92, 0);
            goto clear_transition;
        }
    }
    else
        mode = r_u32(camera + 100);

    if (mode >= 5)
    {
        if (mode != 5)
            goto clear_transition;
        sub_8003FEFC(camera + 48, vehicle + 1580);
        x = r_u32(camera + 48);
        y = r_u32(camera + 52);
        z = r_u32(camera + 56);
        ground = sub_80013420(x, y, z) - 68;
        if ((sint32)ground < r_s32(camera + 52))
            w_u32(camera + 52, ground);
        x = r_u32(vehicle + 1580);
        y = r_u32(vehicle + 1584);
        other_x = r_u32(camera + 48);
        z = r_u32(vehicle + 1588);
        other_z = r_u32(camera + 56);
        other_y = r_u32(camera + 52);
        delta.vx = x - other_x;
        delta.vz = z - other_z;
        delta.vy = y - other_y;
        VectorNormalS(&delta, (SVECTOR *)psx_addr(camera + 16, sizeof(SVECTOR)));
        goto rebuild_basis;
    }
    if (!mode)
    {
        sub_8003F098(camera, vehicle, 0);
        goto clear_transition;
    }

    w_u32(camera + 52, r_u32(camera + 52) + 4);
    pitch = r_s16(vehicle + 1546);
    if (pitch < 0)
        pitch = -pitch;
    if (pitch < 3547)
    {
        forward_x = r_s16(vehicle + 1540);
        forward_z = r_s16(vehicle + 1552);
    }
    else
    {
        forward_x = r_s16(vehicle + 1538);
        forward_z = r_s16(vehicle + 1550);
    }
    direction.vx = -forward_x;
    direction.vy = 0;
    direction.vz = -forward_z;
    VectorNormalSS(&direction, &direction);
    phase = r_u32(camera + 92);
    if (phase)
    {
        phase &= 0xFFF;
        w_u32(camera + 92, phase);
        sub_8001434C(phase, &rotation);
        ApplyMatrixSV(&rotation, &direction, &direction);
    }
    if (((r_u16(input + 6) & input_mask) && !r_u32(0x800D2F20)) || r_u32(camera + 96) || r_u32(camera + 92))
    {
        mode = r_u32(camera + 100);
        distance = r_s16(0x8007E9E0 + mode * 2);
        sub_80014080(camera + 48, distance, &direction.vx, (const uint32 *)psx_addr(vehicle + 1580, 12));
    }
    else
    {
        x = r_u32(vehicle + 1580);
        y = r_u32(vehicle + 1584);
        other_x = r_u32(camera + 48);
        z = r_u32(vehicle + 1588);
        other_y = r_u32(camera + 52);
        other_z = r_u32(camera + 56);
        delta.vx = x - other_x;
        delta.vy = y - other_y;
        delta.vz = z - other_z;
        mode = r_u32(camera + 100);
        delta.vy = (uint32)delta.vy - r_s16(0x8007E9D4 + mode * 2);
        squared_length = VectorNormalS(&delta, &normalized);
        distance = SquareRoot0(squared_length);
        mode = r_u32(camera + 100);
        distance -= r_s16(0x8007E9E0 + mode * 2);
        sub_80014080(camera + 48, distance, &normalized.vx, (const uint32 *)psx_addr(camera + 48, 12));
        x = r_u32(camera + 48);
        other_x = r_u32(vehicle + 1580);
        z = r_u32(camera + 56);
        other_z = r_u32(vehicle + 1588);
        delta.vx = x - other_x;
        delta.vy = 0;
        delta.vz = z - other_z;
        VectorNormalS(&delta, &normalized);
        sub_80013EC8(&normalized.vx, &direction.vx, &cross.vx);
        cross_y = cross.vy;
        if ((sint32)sub_80013E20(&normalized, &direction) < 0)
            cross_y = cross_y < 0 ? cross_y - 8192 : 8192 - cross_y;
        sub_8001434C((cross_y + 16) >> 5, &rotation);
        x = r_u32(camera + 48);
        y = r_u32(camera + 52);
        other_x = r_u32(vehicle + 1580);
        z = r_u32(camera + 56);
        other_z = r_u32(vehicle + 1588);
        other_y = r_u32(vehicle + 1584);
        delta.vx = x - other_x;
        delta.vz = z - other_z;
        delta.vy = y - other_y;
        ApplyMatrixLV(&rotation, &delta, &rotated);
        x = rotated.vx;
        y = rotated.vy;
        other_x = r_u32(vehicle + 1580);
        z = rotated.vz;
        other_z = r_u32(vehicle + 1588);
        other_y = r_u32(vehicle + 1584);
        w_u32(camera + 48, x + other_x);
        w_u32(camera + 56, z + other_z);
        w_u32(camera + 52, y + other_y);
    }
    ground = r_u32(vehicle + 1584);
    y = r_u32(camera + 52);
    ground -= 68;
    if ((sint32)ground < (sint32)y)
        w_u32(camera + 52, ground);
    x = r_u32(camera + 48);
    y = r_u32(camera + 52);
    z = r_u32(camera + 56);
    ground = sub_80013420(x, y, z);
    mode = r_u32(camera + 100);
    distance = r_s16(0x8007E9D4 + mode * 2);
    y = r_u32(camera + 52);
    ground -= distance;
    if ((sint32)ground < (sint32)y)
        w_u32(camera + 52, ground);
    x = r_u32(camera + 48);
    y = r_u32(camera + 52);
    other_x = r_u32(camera + 36);
    z = r_u32(camera + 56);
    other_z = r_u32(camera + 44);
    other_y = r_u32(camera + 40);
    delta.vx = x - other_x;
    delta.vz = z - other_z;
    delta.vy = y - other_y;
    if ((sint32)sub_80013E98(&delta) < 64)
    {
        x = r_u32(camera + 36);
        y = r_u32(camera + 40);
        z = r_u32(camera + 44);
        w_u32(camera + 48, x);
        w_u32(camera + 52, y);
        w_u32(camera + 56, z);
    }
    x = r_u32(vehicle + 1580);
    y = r_u32(vehicle + 1584);
    z = r_u32(vehicle + 1588);
    vehicle_point.vx = x;
    vehicle_point.vy = y;
    vehicle_point.vz = z;
    x = r_u32(camera + 48);
    y = r_u32(camera + 52);
    z = r_u32(camera + 56);
    camera_point.vx = x;
    camera_point.vy = y;
    camera_point.vz = z;
    count = 0;
    while (sub_80013484((const sint16 *)&vehicle_point.vx, (const sint16 *)&camera_point.vx, 1, (uint32 *)&hit) == 1)
    {
        if (++count >= 4)
        {
            x = r_u32(vehicle + 1580);
            y = r_u32(vehicle + 1584);
            z = r_u32(vehicle + 1588);
            vehicle_point.vx = x;
            vehicle_point.vy = y;
            vehicle_point.vz = z;
            x = r_u32(camera + 48);
            y = r_u32(camera + 52);
            z = r_u32(camera + 56);
            camera_point.vx = x;
            camera_point.vy = y;
            camera_point.vz = z;
            sub_80013484((const sint16 *)&vehicle_point.vx, (const sint16 *)&camera_point.vx, 0, (uint32 *)&hit);
            count = 0;
            x = hit.position[0];
            y = hit.position[1];
            z = hit.position[2];
            w_u32(camera + 48, (sint32)(x + 2048) >> 12);
            w_u32(camera + 52, (sint32)(y + 2048) >> 12);
            w_u32(camera + 56, (sint32)(z + 2048) >> 12);
            break;
        }
        camera_point.vx = (sint32)(hit.position[0] + 2048) >> 12;
        camera_point.vy = (sint32)(hit.position[1] + 2048) >> 12;
        camera_point.vz = (sint32)(hit.position[2] + 2048) >> 12;
    }
    if (count > 0)
    {
        if (count == 1)
        {
            triangle.vertices[0].pad = 3;
            triangle.vertices[2].pad = -1;
            triangle.vertices[3].pad = -1;
            triangle.vertices[1].pad = 0;
            triangle.edges[0].pad = 1;
            y = r_u32(vehicle + 1584);
            z = r_u32(vehicle + 1588);
            x = r_u32(vehicle + 1580);
            triangle.vertices[0].vx = x;
            triangle.vertices[0].vy = y;
            triangle.vertices[0].vz = z;
            x = r_u32(camera + 48);
            y = r_u32(camera + 52);
            z = r_u32(camera + 56);
            triangle.vertices[1].vx = x;
            triangle.vertices[1].vy = y;
            triangle.vertices[1].vz = z;
            triangle.vertices[2].vx = camera_point.vx;
            triangle.vertices[2].vy = camera_point.vy;
            triangle.vertices[2].vz = camera_point.vz;
            for (index = 0; index < 3; ++index)
            {
                next_index = (index + 1) % 3;
                triangle.edges[index].vx = triangle.vertices[next_index].vx - triangle.vertices[index].vx;
                triangle.edges[index].vy = triangle.vertices[next_index].vy - triangle.vertices[index].vy;
                triangle.edges[index].vz = triangle.vertices[next_index].vz - triangle.vertices[index].vz;
            }
            edge_left.vx = triangle.edges[0].vx;
            edge_left.vz = triangle.edges[0].vz;
            edge_left.vy = triangle.edges[0].vy;
            edge_right.vx = triangle.edges[1].vx;
            edge_right.vy = triangle.edges[1].vy;
            edge_right.vz = triangle.edges[1].vz;
            OuterProduct0(&edge_left, &edge_right, &plane_normal);
            triangle.normal[0] = plane_normal.vx;
            triangle.normal[1] = plane_normal.vy;
            triangle.normal[2] = plane_normal.vz;
            polygon = hit.face;
            index = 0;
            if (polygon && r_s16(polygon + 18) > 0)
            {
                do
                {
                    vertex = polygon + index * 8 + 12;
                    segment[0] = r_s16(vertex);
                    segment[1] = r_s16(vertex + 2);
                    segment[2] = r_s16(vertex + 4);
                    next_index = index + 1;
                    next_vertex = polygon + 8 * (next_index % r_s16(polygon + 18)) + 12;
                    x = r_s16(next_vertex);
                    y = r_s16(next_vertex + 2);
                    z = r_s16(next_vertex + 4);
                    segment[3] = x - segment[0];
                    segment[4] = y - segment[1];
                    segment[5] = z - segment[2];
                    if ((sint32)sub_80014510(&triangle, (const uint32 *)segment, 0, intersection) >= 0)
                    {
                        x = intersection[0];
                        y = intersection[1];
                        z = intersection[2];
                        camera_point.vx = (sint32)(x + 2048) >> 12;
                        camera_point.vz = (sint32)(z + 2048) >> 12;
                        camera_point.vy = (sint32)(y + 2048) >> 12;
                        x = r_u32(vehicle + 1580);
                        z = r_u32(vehicle + 1588);
                        y = r_u32(vehicle + 1584);
                        camera_point.vx = (uint32)camera_point.vx - x;
                        camera_point.vz = (uint32)camera_point.vz - z;
                        camera_point.vy = (uint32)camera_point.vy - y;
                        VectorNormalSS(&camera_point, &camera_point);
                        mode = r_u32(camera + 100);
                        distance = r_s16(0x8007E9E0 + mode * 2);
                        sub_80013FF0(&camera_point.vx, distance, &camera_point.vx);
                        x = r_u32(vehicle + 1580);
                        z = r_u32(vehicle + 1588);
                        y = r_u32(vehicle + 1584);
                        camera_point.vx = (uint32)camera_point.vx + x;
                        camera_point.vz = (uint32)camera_point.vz + z;
                        camera_point.vy = (uint32)camera_point.vy + y;
                        break;
                    }
                    polygon = hit.face;
                    index = next_index;
                } while (index < r_s16(polygon + 18));
            }
        }
        w_u32(camera + 48, camera_point.vx);
        w_u32(camera + 52, camera_point.vy);
        w_u32(camera + 56, camera_point.vz);
    }
    x = r_u32(vehicle + 1580);
    y = r_u32(vehicle + 1584);
    other_x = r_u32(camera + 48);
    z = r_u32(vehicle + 1588);
    other_y = r_u32(camera + 52);
    other_z = r_u32(camera + 56);
    delta.vx = x - other_x;
    delta.vy = y - other_y;
    delta.vz = z - other_z;
    VectorNormal(&delta, &delta);
    x = delta.vx;
    y = delta.vy;
    forward_x = r_s16(camera + 16);
    z = delta.vz;
    forward_z = r_s16(camera + 20);
    delta.vx = x - forward_x;
    delta.vz = z - forward_z;
    delta.vy = y - r_s16(camera + 18);
    if ((sint32)sub_80013E98(&delta) >= 256)
    {
        forward_x = r_s16(camera + 16);
        pitch = r_s16(camera + 18);
        x = delta.vx;
        forward_z = r_s16(camera + 20);
        z = delta.vz;
        y = delta.vy;
        w_u16(camera + 16, forward_x + x);
        w_u16(camera + 20, forward_z + z);
        w_u16(camera + 18, pitch + y);
    }

rebuild_basis:
    forward_x = r_s16(camera + 16);
    if (!forward_x)
    {
        forward_z = r_s16(camera + 20);
        if (!forward_z)
        {
            forward_x = r_s16(vehicle + 1540);
            forward_z = r_s16(vehicle + 1552);
            w_u16(camera + 8, -forward_x);
            w_u16(camera + 10, 0);
            w_u16(camera + 12, -forward_z);
            VectorNormalSS((SVECTOR *)psx_addr(camera + 8, sizeof(SVECTOR)), (SVECTOR *)psx_addr(camera + 8, sizeof(SVECTOR)));
            sub_80013EC8((const sint16 *)psx_addr(camera + 8, 6), (const sint16 *)psx_addr(camera + 16, 6), (sint16 *)psx_addr(camera, 6));
            goto clear_transition;
        }
    }
    else
        forward_z = r_s16(camera + 20);
    forward_x = r_s16(camera + 16);
    w_u16(camera + 2, 0);
    w_u16(camera, forward_z);
    w_u16(camera + 4, -forward_x);
    VectorNormalSS((SVECTOR *)psx_addr(camera, sizeof(SVECTOR)), (SVECTOR *)psx_addr(camera, sizeof(SVECTOR)));
    sub_80013EC8((const sint16 *)psx_addr(camera + 16, 6), (const sint16 *)psx_addr(camera, 6), (sint16 *)psx_addr(camera + 8, 6));
    VectorNormalSS((SVECTOR *)psx_addr(camera + 8, sizeof(SVECTOR)), (SVECTOR *)psx_addr(camera + 8, sizeof(SVECTOR)));
clear_transition:
    w_u32(camera + 96, 0);
update_view:
    return sub_8003EFF0(camera);
}
