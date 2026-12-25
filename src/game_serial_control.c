#include "game_draft_support.h"
#include "game_serial_control.h"

/* Disconnected native UART retains configuration without a peer */
static uint16 serial_status = 0x0005u;
static uint16 serial_control_register;
static uint16 serial_mode;
static uint16 serial_baud;
static uint16 configured_control;
static uint32 callback_token;

/* signed mode bits from SCUS_942.49 at 0x80087d38 */
static const sint16 mode_bits[] = {-1, 0, 0x100, -1, 0x200, -1, -1, -1, 0x300};

void serial_reset_configuration(void)
{
    configured_control = 0;
    callback_token = 0;
}

uint16 serial_register_read(uint32 offset)
{
    switch (offset)
    {
        case 4u:
            return serial_status;
        case 8u:
            return serial_mode;
        case 10u:
            return serial_control_register;
        case 14u:
            return serial_baud;
    }
    draft_unimplemented("Serial register read offset");
}

void serial_register_write(uint32 offset, uint16 value)
{
    switch (offset)
    {
        case 4u:
            serial_status = (uint16)(value & serial_status);
            return;
        case 8u:
            serial_mode = value;
            return;
        case 10u:
            serial_control_register = value;
            return;
        case 14u:
            serial_baud = value;
            return;
    }
    draft_unimplemented("Serial register write offset");
}

/* Original _comb_control configuration and callback operations */
uint32 serial_control(uint32 command, uint32 option, uint32 payload)
{
    uint16 control;
    if (command == 4u && option == 0u)
    {
        uint32 previous = callback_token;
        callback_token = payload;
        return previous;
    }
    if (command == 0u && option == 0u)
        return serial_register_read(4u);
    if (command == 0u && option == 1u)
    {
        control = serial_register_read(10u);
        return ((control >> 1u) & 1u) | ((control & 0x20u) ? 2u : 0u);
    }
    if (command == 3u && option == 1u)
        return (serial_register_read(4u) & 0x100u) != 0;
    if (command == 3u && option == 0u)
    {
        control = serial_register_read(10u);
        if (payload)
            control = (uint16)(control | 0x20u);
        else
            control = (uint16)(control & 0xFFDFu);
        serial_register_write(10u, control);
        return 0u;
    }
    if (command == 1u && option == 1u)
    {
        control = (uint16)(serial_register_read(10u) & 0xFFDDu);
        control = (uint16)(control | ((payload & 1u) << 1u));
        if (payload & 2u)
            control = (uint16)(control | 0x20u);
        configured_control = control;
        serial_register_write(10u, control);
        return 0u;
    }
    if (command == 1u && option == 3u)
    {
        uint16 divisor;
        if (!payload)
            draft_unimplemented("_comb_control baud division by zero");
        if (2073600u % payload)
            return 0xFFFFFFFFu;
        divisor = (uint16)(2073600u / payload);
        serial_register_write(14u, divisor);
        control = serial_register_read(10u);
        serial_register_write(10u, (uint16)(control | 0x10u));
        return 0u;
    }
    if (command == 1u && option == 4u)
    {
        sint16 mode;
        if (payload - 1u >= 8u)
            return 0u;
        mode = mode_bits[payload];
        if (mode < 0)
            return (uint32)(sint32)mode;
        control = (uint16)(configured_control & 0xFCFFu);
        control = (uint16)(control | (uint16)mode);
        configured_control = control;
        serial_register_write(10u, control);
        return (uint32)(sint32)mode;
    }
#if defined(_DEBUG)
    fprintf(stderr, "TM3 unsupported serial control: command=%u option=%u payload=0x%08x\n", command, option, payload);
#endif
    draft_unimplemented("_comb_control command");
}
