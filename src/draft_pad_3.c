#include "game_draft_support.h"
#include "game_draft_signatures.h"

/* Unverified draft; TODO items require later review */
uint32 sub_800460C8(uint32 frame)
{
    FUNCTION_MARKER(0x800460C8, "SCUS_942.49");
    uint32 displayed = r_u32(0x800D2F74);
    if (!displayed)
        return displayed;

    uint32 text_storage[16];
    uint32 won_lines[4];
    uint32 lost_lines[4];
    uint32 text = DRAFT_LOCAL_ADDRESS(text_storage, sizeof(text_storage));
    uint32 won_list = DRAFT_LOCAL_ADDRESS(won_lines, sizeof(won_lines));
    uint32 lost_list = DRAFT_LOCAL_ADDRESS(lost_lines, sizeof(lost_lines));
    won_lines[0] = text;
    won_lines[1] = 0x8008833C;
    won_lines[2] = 0;
    won_lines[3] = 0;
    lost_lines[0] = text;
    lost_lines[1] = 0x8008834C;
    lost_lines[2] = 0;
    lost_lines[3] = 0;

    uint32 winner = r_u32(0x800D2F70);
    uint32 list;
    if (winner != 0xFFFFFFFF)
    {
        if (r_u32(0x800D2E90) == 1)
            text_storage[0] = r_u32(0x8008985C);
        else
            sub_800496E0(text, 0x80088360, winner + 1);
        list = won_list;
    }
    else
    {
        if (r_u32(0x800D2E90) == 1)
            text_storage[0] = r_u32(0x8008985C);
        else
        {
            uint32 first = r_u32(0x80089860);
            uint32 second = r_u32(0x80089864);
            text_storage[0] = first;
            text_storage[1] = second;
        }
        list = lost_list;
    }
    uint32 y = sub_80045A20(frame, 0x8007F11C, list, 2, 160, 24, 4);
    y += r_u8(0x8007F130) >> 1;

    uint32 matches = r_u32(0x800D2F80);
    if (matches == 1)
    {
        uint32 first = r_u32(0x8008836C);
        uint32 second = r_u32(0x80088370);
        sint16 ending = r_s16(0x80088374);
        text_storage[0] = first;
        text_storage[1] = second;
        memcpy((uint8 *)text_storage + 8, &ending, sizeof(ending));
    }
    else
        sub_800496E0(text, 0x80088378, matches);
    sub_80045A20(frame, 0x8007F11C, won_list, 1, 16, y, 0);
    text_storage[0] = r_u32(0x80089868);
    sub_80045A20(frame, 0x8007F11C, won_list, 1, 200, y, 4);
    uint32 lost_word = r_u32(0x8008986C);
    sint8 lost_end = r_s8(0x80089870);
    text_storage[0] = lost_word;
    ((uint8 *)text_storage)[4] = (uint8)lost_end;
    y = sub_80045A20(frame, 0x8007F11C, won_list, 1, 280, y, 4);

    /* original initialization repair: TM3-SCOREBOARD-HIGHLIGHT-001 */
    uint32 highlighted = 0xFFFFFFFF;
    if (r_u32(0x800D2F78) == 3)
        highlighted = 0xFFFFFFFF;
    else
    {
        uint32 count = r_u32(0x800D2E90);
        if (count == 1)
            highlighted = 0xFFFFFFFF;
        else if ((sint32)count > 0)
        {
            uint32 index = 0;
            uint32 record = 0x800D2E88;
            do
            {
                if (r_s32(record + 392) > -1)
                    highlighted = index;
                ++index;
                record += 144;
            } while ((sint32)index < (sint32)count);
        }
    }

    if (r_s32(0x800D2E90) > 0)
    {
        uint32 index = 0;
        uint32 record = 0x800D2E88;
        do
        {
            if (r_u32(0x800D2E90) == 1)
                text_storage[0] = r_u32(0x8008985C);
            else
                sub_800496E0(text, 0x80088360, index + 1);
            uint32 flags = 0;
            if (index == highlighted)
            {
                flags = 2;
                uint32 clock = sub_80039FC8();
                uint32 pulse = sub_8005AF24((clock & 0xFFF) << 8);
                pulse += pulse >> 31;
                pulse = (uint32)((sint32)pulse >> 1) + 4096;
                w_u32(0x80089E20, pulse);
            }
            sub_80045A20(frame, 0x8007F004, won_list, 1, 16, y, flags);
            uint32 wins = r_u32(record + 392);
            ++index;
            sub_800496E0(text, 0x80089874, wins);
            flags |= 4;
            sub_80045A20(frame, 0x8007F004, won_list, 1, 200, y, flags);
            uint32 losses = r_u32(record + 396);
            record += 144;
            sub_800496E0(text, 0x80089874, losses);
            y = sub_80045A20(frame, 0x8007F004, won_list, 1, 280, y, flags);
        } while ((sint32)index < r_s32(0x800D2E90));
    }

    if (r_u32(0x800D2F7C))
    {
        uint32 clock = sub_80039FC8();
        if (((clock / 15) & 1) == 0)
        {
            uint32 help = r_u32(0x800D2F78) == 3 ? 0x8008999C : 0x800899A8;
            sub_8004D344(frame, help);
        }
    }

    uint32 packet = frame + 0x20BD0;
    uint32 tag = r_u32(packet);
    uint32 head = r_u32(frame + 88);
    w_u32(packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
    head = r_u32(frame + 88);
    uint32 result = (head & 0xFF000000) | (packet & 0xFFFFFF);
    w_u32(frame + 88, result);
    for (uint32 index = 0; index < 2; ++index)
    {
        packet += 16;
        tag = r_u32(packet);
        w_u32(packet, (tag & 0xFF000000) | (result & 0xFFFFFF));
        head = r_u32(frame + 88);
        result = (head & 0xFF000000) | (packet & 0xFFFFFF);
        w_u32(frame + 88, result);
    }
    return result;
}

/* Unverified draft; TODO items require later review */
uint32 sub_80051D04(void)
{
    FUNCTION_MARKER(0x80051D04, "SCUS_942.49");
    uint16 peer_input[12];
    uint32 peer_input_address = DRAFT_LOCAL_ADDRESS(peer_input, sizeof(peer_input));
    uint32 exchange_failed = 0;
    w_u32(0x800D296C, 0);
    uint32 page = r_u32(0x800804BC);
    w_u32(page + 32, 0x80089AC0);
    w_u32(0x8008007C, 0x8007FF14);
    sub_80051C04();
    if (sub_800474AC())
    {
        uint32 outgoing = sub_800474AC() == 2 ? 4 : 0;
        uint32 incoming = sub_800474AC() != 2 ? 4 : 0;
        if (sub_80047630(0x800D295C, outgoing, 0x800D295C, incoming) != 1)
            goto exchange_error;
        if (sub_80047630(0x800D28B8, 4, 0x800D28BC, 4) != 1)
            goto exchange_error;
        outgoing = sub_800474AC() == 2 ? 4 : 0;
        incoming = sub_800474AC() != 2 ? 4 : 0;
        if (sub_80047630(0x800D2940, outgoing, 0x800D2940, incoming) != 1)
            goto exchange_error;
        outgoing = sub_800474AC() == 2 ? 24 : 0;
        incoming = sub_800474AC() != 2 ? 24 : 0;
        uint32 controller = r_u32(0x80089BEC);
        uint32 input = 0x800D1D00 + controller * 24;
        if (sub_80047630(input, outgoing, peer_input_address, incoming) != 1)
            goto exchange_error;
        sub_80051C04();
        if (sub_800474AC() == 1)
        {
            uint32 released = peer_input[5];
            w_u32(0x8008007C, 0);
            if (released & 0x40)
            {
                controller = r_u32(0x80089BEC);
                input = 0x800D1D00 + controller * 24;
                released = r_u16(input + 10);
                w_u16(input + 10, released | 0x40);
            }
            else if (peer_input[4] & 0x10)
            {
                controller = r_u32(0x80089BEC);
                input = 0x800D1D00 + controller * 24;
                uint32 held = r_u16(input);
                uint32 pressed = r_u16(input + 8);
                w_u32(input + 16, 0);
                w_u16(input, held | 0x10);
                w_u16(input + 8, pressed | 0x10);
                w_u32(0x8008007C, 0x8007FF14);
            }
        }
        goto exchange_done;
    exchange_error:
        exchange_failed = 1;
    }
exchange_done:
    if (r_u8(0x80080084))
    {
        uint32 item = 0, entry = 0x80080070;
        uint32 count;
        do
        {
            if (sub_800474AC() == 1 && !exchange_failed)
            {
                uint32 help = r_u32(entry + 32);
                if (help == 0x80089AC0)
                {
                    w_u32(entry + 32, 0x80089A98);
                    help = r_u32(entry + 32);
                }
                if (help == 0x80089A98)
                {
                    if (peer_input[5] & 0x40)
                        w_u32(entry + 28, r_u32(0x800804BC));
                    else
                        w_u32(entry + 28, 0);
                }
            }
            else
            {
                uint32 help = r_u32(entry + 32);
                if (help == 0x80089A98)
                {
                    w_u32(entry + 32, 0x80089AC0);
                    help = r_u32(entry + 32);
                }
                if (help == 0x80089AC0)
                {
                    uint32 mode = r_u32(0x800D295C);
                    uint32 target = r_u32(0x80089BB4 + mode * 4);
                    w_u32(entry + 28, target);
                }
            }
            count = r_u8(0x80080084);
            ++item;
            entry += 28;
        } while ((sint32)item < (sint32)count);
    }
    uint32 child, parent;
    if (sub_800474AC() == 1)
    {
        child = r_u32(0x800804BC);
        parent = 0x8007FF14;
    }
    else
    {
        uint32 mode = r_u32(0x800D295C);
        uint32 first = r_u32(0x800804BC);
        uint32 target = r_u32(0x80089BB4 + mode * 4);
        w_u32(first + 12, target);
        uint32 role = sub_800474AC();
        mode = r_u32(0x800D295C);
        child = r_u32(0x80089BB4 + mode * 4);
        parent = role ? 0x8007FF14 : 0x80080070;
    }
    w_u32(child + 12, parent);
    uint32 page_index = 0;
    if ((sint32)(r_u32(0x800D28B8) - 1) > 0)
    {
        uint32 slot = 0x800804BC, next_slot = 0x800804C0;
        do
        {
            page = r_u32(slot);
            if (r_u8(page + 20))
            {
                uint32 item = 0, offset = 0;
                uint32 count;
                do
                {
                    page = r_u32(slot);
                    uint32 category = sub_8004C6C0(r_u32(page + offset + 28));
                    uint32 replace = category != 0;
                    if (!replace)
                    {
                        page = r_u32(slot);
                        replace = r_u32(page + offset + 28) == 0x800D36E0;
                    }
                    if (replace)
                    {
                        page = r_u32(slot);
                        uint32 target = r_u32(next_slot);
                        w_u32(page + offset + 28, target);
                    }
                    page = r_u32(0x800804BC + page_index * 4);
                    count = r_u8(page + 20);
                    ++item;
                    offset += 28;
                } while ((sint32)item < (sint32)count);
            }
            if ((sint32)page_index > 0)
            {
                page = r_u32(slot);
                uint32 previous = r_u32(0x800804BC + (page_index - 1) * 4);
                w_u32(page + 12, previous);
            }
            slot += 4;
            uint32 local = r_u32(0x800D28B8);
            ++page_index;
            next_slot += 4;
            if ((sint32)page_index >= (sint32)(local - 1))
                break;
        } while (1);
    }
    uint32 slot = 0x800804BC + page_index * 4;
    page = r_u32(slot);
    uint32 result = r_u8(page + 20);
    if (result)
    {
        uint32 item = 0, offset = 0;
        do
        {
            page = r_u32(slot);
            uint32 category = sub_8004C6C0(r_u32(page + offset + 28));
            uint32 replace = category != 0;
            if (!replace)
            {
                page = r_u32(slot);
                replace = r_u32(page + offset + 28) == 0x800D36E0;
            }
            if (replace)
            {
                page = r_u32(slot);
                w_u32(page + offset + 28, 0x800D36E0);
            }
            page = r_u32(0x800804BC + page_index * 4);
            uint32 count = r_u8(page + 20);
            ++item;
            result = (sint32)item < (sint32)count;
            offset += 28;
        } while (result);
    }
    return result;
}

/* original SCUS_942.49 0x80012EB4, complete MIPS and pseudocode reviewed */
uint32 sub_80012EB4(uint32 resource)
{
    FUNCTION_MARKER(0x80012EB4, "SCUS_942.49");
    uint32 record_count = r_u16(resource + 10256);
    w_u32(0x80089C98, resource);
    uint32 records = resource + 10300 + 56 * record_count;
    uint32 alignment = records & 3;
    for (uint32 offset = 0; offset < 192; offset += 16)
    {
        uint32 words[4];
        for (uint32 word = 0; word < 4; ++word)
        {
            uint32 source = records + offset + word * 4;
            if (alignment)
            {
                uint32 high = r_u32((source + 3) & 0xFFFFFFFC);
                uint32 low = r_u32(source & 0xFFFFFFFC);
                words[word] = (high << ((4 - alignment) * 8)) | (low >> (alignment * 8));
            }
            else
                words[word] = r_u32(source);
        }
        for (uint32 word = 0; word < 4; ++word)
        {
            uint32 destination = 0x1F800340 + offset + word * 4;
            w_u32(destination, words[word]);
            if (alignment)
                w_u32(destination, words[word]);
        }
    }

    resource = r_u32(0x80089C98);
    uint32 cursor = records + 24 * r_u16(resource + 10268);
    uint32 count = r_u32(resource + 10272);
    w_u32(0x80089CB4, cursor);
    uint32 index = 0;
    if (count)
        do
        {
            uint32 kind = r_u8(cursor);
            if (kind == 11)
            {
                uint32 value = r_u32(cursor + 52);
                uint32 relocated = value + resource;
                if ((value & 0x1F800000) == 0x1F800000)
                {
                    uint32 relative = value + 0xE07FFCC0;
                    uint32 entry = (uint32)(((uint64)relative * 0xAAAAAAAB) >> 36);
                    relocated = records + 24 * entry;
                }
                w_u32(cursor + 52, relocated);
            }
            else if (kind == 23 && r_u8(cursor + 27))
            {
                uint32 component = 0;
                uint32 part = cursor;
                do
                {
                    uint32 value = r_u32(part + 76);
                    uint32 relocated = value + resource;
                    if ((value & 0x1F800000) == 0x1F800000)
                    {
                        uint32 relative = value + 0xE07FFCC0;
                        uint32 entry = (uint32)(((uint64)relative * 0xAAAAAAAB) >> 36);
                        relocated = records + 24 * entry;
                    }
                    w_u32(part + 76, relocated);
                    count = r_u8(cursor + 27);
                    ++component;
                    part += 52;
                    if (component >= count)
                        break;
                } while (1);
            }
            ++index;
            uint32 stride = r_u16(cursor + 10);
            count = r_u32(resource + 10272);
            cursor += stride;
        } while (index < count);

    resource = r_u32(0x80089C98);
    uint32 record_base = r_u32(0x80089CB4);
    uint32 block_offset = r_u32(resource + 10276);
    uint32 sector_count = r_u32(resource + 10284);
    uint32 block = record_base + block_offset;
    uint32 sector = block + 4 * sector_count;
    uint32 object_count = r_u32(resource + 10280);
    w_u32(0x80089C90, block);
    block = sector + 316 * object_count;
    w_u32(0x80089EE8, block);
    count = r_u16(resource + 10264);
    w_u32(0x80089EEC, count);
    block += 2 * count;
    w_u32(0x80089EE0, block);
    count = r_u16(resource + 10266);
    w_u32(0x80089CA4, sector);
    w_u32(0x80089EE4, count);
    block += 76 * count;
    uint32 byte_count = r_u16(resource + 10290);
    uint32 byte_offset = r_u32(resource + 10292);
    uint32 group_count = r_u16(resource + 10270);
    count = r_u16(resource + 10258);
    w_u32(0x80089DA4, block);
    block += byte_count;
    w_u32(0x80089DA8, block);
    block += byte_offset;
    w_u32(0x80089C94, block);
    uint32 polygons = block + 32 * group_count;
    w_u32(0x80089CC0, polygons);
    cursor = polygons + 20;
    index = 0;
    if (count)
        do
        {
            uint32 kind = r_u8(cursor - 17);
            uint32 stride = 0;
            uint32 slot = cursor;
            if (kind == 36 || kind == 44)
            {
                slot -= 8;
                stride = 16;
            }
            else if (kind == 52 || kind == 60)
                stride = 24;
            if (stride)
            {
                uint32 value = r_u32(slot);
                uint32 relocated = value + resource;
                if ((value & 0x1F800000) == 0x1F800000)
                {
                    uint32 relative = value + 0xE07FFCC0;
                    uint32 entry = (uint32)(((uint64)relative * 0xAAAAAAAB) >> 36);
                    relocated = records + 24 * entry;
                }
                w_u32(slot, relocated);
                cursor += stride;
                polygons += stride;
            }
            count = r_u16(resource + 10258);
            ++index;
        } while (index < count);

    resource = r_u32(0x80089C98);
    w_u32(0x80089CB0, polygons);
    uint32 vertex_count = r_u32(resource + 10260);
    count = r_u32(resource + 10296);
    uint32 vertices = polygons + 8 * vertex_count;
    w_u32(0x80089CA8, vertices);
    cursor = vertices + 48;
    index = 0;
    if (count)
        do
        {
            uint32 value = r_u32(cursor);
            uint32 relocated = value + resource;
            if ((value & 0x1F800000) == 0x1F800000)
            {
                uint32 relative = value + 0xE07FFCC0;
                uint32 entry = (uint32)(((uint64)relative * 0xAAAAAAAB) >> 36);
                relocated = records + 24 * entry;
            }
            w_u32(cursor, relocated);
            count = r_u32(resource + 10296);
            ++index;
            cursor += 52;
        } while (index < count);

    for (uint32 z = 0; z < 64; ++z)
        for (uint32 x = 0; x < 64; ++x)
        {
            uint32 directions[2];
            (void)r_u32(0x80089698);
            directions[0] = r_u32(0x80089698);
            (void)r_u32(0x8008969C);
            directions[1] = r_u32(0x8008969C);
            resource = r_u32(0x80089C98);
            uint32 cell = r_u16(resource + 2 * x + (z << 7));
            if (cell == 0xFFFF)
                continue;
            sector = resource + 10300 + 56 * cell;
            for (uint32 direction = 0; direction < 4; ++direction)
            {
                uint32 pair = directions[direction / 2] >> ((direction & 1) * 16);
                sint32 neighbor_z = (sint32)z + (sint8)(pair >> 8);
                uint32 neighbor_x = x + (uint32)(sint32)(sint8)pair;
                uint32 neighbor = 0;
                if (neighbor_x < 64 && neighbor_z >= 0 && neighbor_z < 64)
                {
                    uint32 neighbor_cell = r_u16(resource + 2 * neighbor_x + ((uint32)neighbor_z << 7));
                    if (neighbor_cell != 0xFFFF)
                        neighbor = resource + 10300 + 56 * neighbor_cell;
                }
                w_u32(sector + 24 + 4 * direction, neighbor);
            }
        }
    return 0;
}

/* Original SCUS_942.49 0x8001E430, complete MIPS and pseudocode reviewed */
uint32 sub_8001E430(uint32 vehicle, const sint16 *position, const sint16 *heading)
{
    FUNCTION_MARKER(0x8001E430, "SCUS_942.49");
    if (r_u32(0x800896DC))
    {
        w_u32(0x80089CE0, 1888);
        w_u32(0x80089CE4, 65536);
        w_u32(0x80089CD8, 256);
        w_u32(0x80089CDC, 1638);
        w_u32(0x8008A370, 31744);
        w_u32(0x8008A374, 31744);
        w_u32(0x8008A378, 12288);
        w_u32(0x8008A37C, 12288);
        w_u32(0x8008A380, 12288);
        w_u32(0x8008A384, 12288);
        w_u32(0x8008A388, 6144);
        w_u32(0x8008A38C, 0);
        w_u32(0x8008A390, 12288);
        w_u32(0x8008A398, 8192);
        w_u32(0x8008A39C, 8192);
        w_u32(0x8008A3A0, 6144);
        w_u32(0x8008A3A4, 6144);
        w_u32(0x8008A3A8, 6144);
        w_u32(0x8008A3AC, 6144);
        w_u32(0x8008A3B0, 2048);
        w_u32(0x8008A3B4, 0);
        w_u32(0x8008A3B8, 6144);
        w_u32(0x8008A2D0, 30720);
        w_u32(0x8008A2D4, 30720);
        w_u32(0x8008A2D8, 12288);
        w_u32(0x8008A2DC, 12288);
        w_u32(0x8008A2E0, 12288);
        w_u32(0x8008A2E4, 12288);
        w_u32(0x8008A2E8, 6144);
        w_u32(0x8008A2EC, 0);
        w_u32(0x8008A2F0, 12288);
        w_u32(0x8008A320, 8192);
        w_u32(0x800896DC, 0);
        w_u32(0x8008A324, 8192);
        w_u32(0x8008A328, 6144);
        w_u32(0x8008A32C, 6144);
        w_u32(0x8008A330, 6144);
        w_u32(0x8008A334, 6144);
        w_u32(0x8008A338, 2048);
        w_u32(0x8008A33C, 0);
        w_u32(0x8008A340, 6144);
        w_u32(0x8008A2F8, 3072);
        w_u32(0x8008A2FC, 3072);
        w_u32(0x8008A300, 3072);
        w_u32(0x8008A304, 3072);
        w_u32(0x8008A308, 3072);
        w_u32(0x8008A30C, 3072);
        w_u32(0x8008A310, 3072);
        w_u32(0x8008A314, 0);
        w_u32(0x8008A318, 3072);
        w_u32(0x8008A348, 1536);
        w_u32(0x8008A34C, 1536);
        w_u32(0x8008A350, 1536);
        w_u32(0x8008A354, 1536);
        w_u32(0x8008A358, 1536);
        w_u32(0x8008A35C, 1536);
        w_u32(0x8008A360, 1536);
        w_u32(0x8008A364, 0);
        w_u32(0x8008A368, 1536);
        w_u32(0x8008A3C0, 0);
        w_u32(0x8008A3C4, 0);
        w_u32(0x8008A3C8, 0);
        w_u32(0x8008A3CC, 48);
        w_u32(0x8008A3D0, 48);
        w_u32(0x8008A3D4, 0);
        w_u32(0x8008A3D8, 0);
        w_u32(0x8008A3DC, 0);
        w_u32(0x8008A3E0, 0);
    }
    if (sub_80048078(22))
    {
        for (uint32 index = 0; index < 9; ++index)
        {
            uint32 offset = 4 * index;
            uint32 value = r_u32(0x8008A388);
            w_u32(0x8008A370 + offset, value);
            value = r_u32(0x8008A3B0);
            w_u32(0x8008A398 + offset, value);
            value = r_u32(0x8008A2E8);
            w_u32(0x8008A2D0 + offset, value);
            value = r_u32(0x8008A338);
            w_u32(0x8008A320 + offset, value);
            value = r_u32(0x8008A310);
            w_u32(0x8008A2F8 + offset, value);
            value = r_u32(0x8008A360);
            w_u32(0x8008A348 + offset, value);
            value = r_u32(0x8008A3D8);
            w_u32(0x8008A3C0 + offset, value);
        }
    }
    uint32 first_resource = r_u32(vehicle + 4040);
    uint32 resource = r_u32(vehicle + 4040);
    w_u32(vehicle + 1592, r_u16(first_resource + 6));
    w_u32(vehicle + 1704, r_u16(resource + 6));
    w_u32(vehicle + 1816, r_u16(resource + 6));
    w_u32(vehicle + 1928, r_u16(resource + 6));
    w_u32(vehicle + 2376, r_u16(resource + 4));
    w_u32(vehicle + 2264, r_u16(resource + 4));
    w_u32(vehicle + 2152, r_u16(resource + 4));
    w_u32(vehicle + 2040, r_u16(resource + 4));
    if (position)
    {
        w_u32(vehicle + 1556, position[0]);
        w_u32(vehicle + 1560, position[1]);
        sint32 input_z = position[2];
        uint32 y = r_u32(vehicle + 1560);
        w_u32(vehicle + 1564, input_z);
        uint32 x = r_u32(vehicle + 1556);
        uint32 z = r_u32(vehicle + 1564);
        w_u32(vehicle + 1572, y);
        w_u32(vehicle + 1568, x);
        w_u32(vehicle + 1576, z);
    }
    if (heading)
    {
        uint32 axis = (uint16)heading[2];
        w_u16(vehicle + 1542, 0);
        w_u16(vehicle + 1536, axis);
        axis = (uint16)heading[0];
        w_u16(vehicle + 1538, 0);
        w_u16(vehicle + 1544, 4096);
        w_u16(vehicle + 1550, 0);
        w_u16(vehicle + 1548, 0 - axis);
        axis = (uint16)heading[0];
        w_u16(vehicle + 1546, 0);
        w_u16(vehicle + 1540, axis);
        axis = (uint16)heading[2];
        w_u16(vehicle + 1552, axis);
    }
    for (uint32 index = 0; index < 4; ++index)
    {
        uint32 component = vehicle + 80 * index;
        w_u32(component + 68, vehicle + 1592 + 112 * index);
        if (index < 2)
            w_u8(component + 144, 1);
    }
    first_resource = r_u32(vehicle + 4040);
    resource = r_u32(vehicle + 4040);
    w_u32(vehicle + 388, vehicle + 308);
    sint32 coefficient = r_s32(first_resource + 24);
    w_u32(vehicle + 3300, 4);
    w_u32(vehicle + 3284, coefficient);
    sint32 divisor = r_s32(resource + 28);
    sint32 ratio = divisor ? 0x40000000 / divisor : -1;
    w_u32(vehicle + 3296, ratio);
    divisor = sub_80015684(coefficient, ratio, 18);
    ratio = divisor ? 0x40000000 / divisor : -1;
    resource = r_u32(vehicle + 4040);
    w_u32(vehicle + 3296, ratio / 2);
    sint32 mode = r_s8(resource + 3);
    if (!mode)
    {
        sint32 count = r_s32(vehicle + 3300);
        w_u8(vehicle + 145, 1);
        w_u8(vehicle + 225, 1);
        w_u8(vehicle + 305, 1);
        w_u8(vehicle + 385, 1);
        sint32 scale = r_s32(vehicle + 3296);
        w_u32(vehicle + 3300, count / 4);
        sint32 result = scale / 4;
        w_u32(vehicle + 3296, result);
        return result;
    }
    if (mode == 1 || mode == -1)
    {
        sint32 count = r_s32(vehicle + 3300);
        w_u8(vehicle + 145, mode == 1);
        w_u8(vehicle + 225, mode == 1);
        w_u8(vehicle + 305, mode == -1);
        w_u8(vehicle + 385, mode == -1);
        sint32 scale = r_s32(vehicle + 3296);
        w_u32(vehicle + 3300, count / 2);
        sint32 result = scale / 2;
        w_u32(vehicle + 3296, result);
        return result;
    }
    return 1;
}
