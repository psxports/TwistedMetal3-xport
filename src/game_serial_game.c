#include "game_draft_support.h"
#include "game_draft_signatures.h"
#include "game_sdk_bindings.h"
#include "game_serial_control.h"

static uint32 serial_bios_read(uint32 fd, uint32 buffer, uint32 size)
{
    draft_unimplemented("BIOS read for COMB serial transport");
}

static uint32 serial_bios_write(uint32 fd, uint32 buffer, uint32 size)
{
    draft_unimplemented("BIOS write for COMB serial transport");
}

uint32 sub_80047630(uint32 send_buffer, uint32 send_size, uint32 receive_buffer, uint32 receive_size)
{
    FUNCTION_MARKER(0x80047630, "SCUS_942.49");
    uint32 role = r_u32(0x800D3470);
    uint32 result = 1;
    uint32 control;
    uint16 status;
    uint8 bytes[3];
    uint32 bytes_address = draft_local_address(bytes, sizeof(bytes));

    if (role == 1 || role == 2)
    {
        for (uint32 phase = 0; phase < 2; ++phase)
        {
            uint32 sending = (role == 2) == (phase == 0);
            uint32 size = sending ? send_size : receive_size;
            uint32 attempt;
            if (size == 0)
                continue;
            if (sending)
            {
                bytes[0] = 113;
                for (uint32 index = 0; index < send_size; ++index)
                    bytes[0] ^= r_u8(send_buffer + index);
            }
            for (attempt = 1; attempt <= 9; ++attempt)
            {
                uint32 clock_pointer, descriptor, clock;
                uint32 transferred, checksum_count, acknowledgement_count;
                uint32 accepted;
                clock_pointer = r_u32(0x800D3464);
                descriptor = r_u32(sending ? 0x800D345C : 0x800D3458);
                clock = r_u32(clock_pointer);
                w_u32(0x800D3468, clock);
                if (sending)
                    transferred = serial_bios_write(descriptor, send_buffer, send_size);
                else
                {
                    transferred = serial_bios_read(descriptor, receive_buffer, receive_size);
                    bytes[0] = 113;
                    for (uint32 index = 0; index < receive_size; ++index)
                        bytes[0] ^= r_u8(receive_buffer + index);
                }
                clock_pointer = r_u32(0x800D3464);
                descriptor = r_u32(sending ? 0x800D345C : 0x800D3458);
                clock = r_u32(clock_pointer);
                w_u32(0x800D3468, clock);
                if (sending)
                    checksum_count = serial_bios_write(descriptor, bytes_address, 1);
                else
                {
                    checksum_count = serial_bios_read(descriptor, bytes_address + 2, 1);
                    bytes[1] = checksum_count == 1 && bytes[2] == bytes[0];
                }
                clock_pointer = r_u32(0x800D3464);
                descriptor = r_u32(sending ? 0x800D3458 : 0x800D345C);
                clock = r_u32(clock_pointer);
                w_u32(0x800D3468, clock);
                if (sending)
                {
                    acknowledgement_count = serial_bios_read(descriptor, bytes_address + 1, 1);
                    accepted = (transferred == send_size || transferred == send_size - 1) && checksum_count < 2 && acknowledgement_count == 1 && bytes[1] != 0;
                }
                else
                {
                    acknowledgement_count = serial_bios_write(descriptor, bytes_address + 1, 1);
                    accepted = transferred == receive_size && checksum_count == 1 && acknowledgement_count < 2 && bytes[1] != 0;
                }
                if (accepted)
                    break;
            }
            if (attempt >= 9)
            {
                sub_80063304(2, 0, 0);
                result = 0;
                break;
            }
        }
    }
    control = sub_80063304(0, 1, 0);
    sub_80063304(1, 1, control & 0xFFFFFFFE);
    status = serial_register_read(4);
    serial_register_write(4, status & 0xFF7F);
    return result;
}
