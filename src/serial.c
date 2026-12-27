#include "game.h"

/* Disconnected native UART retains configuration without a peer */
static uint16 serial_status = 0x0005;
static uint16 serial_control_register;
static uint16 serial_mode;
static uint16 serial_baud;
static uint16 configured_control;

/* signed mode bits from SCUS_942.49 at 0x80087d38 */
static const sint16 mode_bits[] = {-1, 0, 0x100, -1, 0x200, -1, -1, -1, 0x300};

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
    game_fail("Serial register read offset");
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
    game_fail("Serial register write offset");
}

/* serial register configuration */
uint32 serial_control(uint32 command, uint32 option, uint32 payload)
{
    uint16 control;
    if (command == 0 && option == 0)
        return serial_register_read(4);
    if (command == 0 && option == 1)
    {
        control = serial_register_read(10);
        return control >> 1 & 1 | ((control & 0x20) ? 2 : 0);
    }
    if (command == 3 && option == 1)
        return (serial_register_read(4) & 0x100u) != 0;
    if (command == 3 && option == 0)
    {
        control = serial_register_read(10);
        if (payload)
            control = (uint16)(control | 0x20);
        else
            control = (uint16)(control & 0xFFDF);
        serial_register_write(10, control);
        return 0;
    }
    if (command == 1 && option == 1)
    {
        control = (uint16)(serial_register_read(10) & 0xFFDD);
        control = (uint16)(control | (payload & 1) << 1);
        if (payload & 2)
            control = (uint16)(control | 0x20);
        configured_control = control;
        serial_register_write(10, control);
        return 0;
    }
    if (command == 1 && option == 3)
    {
        if (!payload)
            game_fail("_comb_control baud division by zero");
        if (2073600 % payload)
            return 0xFFFFFFFF;
        serial_register_write(14, ((uint16)(2073600 / payload)));
        serial_register_write(10, (uint16)(serial_register_read(10) | 0x10));
        return 0;
    }
    if (command == 1 && option == 4)
    {
        sint16 mode;
        if (payload - 1 >= 8)
            return 0;
        mode = mode_bits[payload];
        if (mode < 0)
            return mode;
        control = (uint16)(configured_control & 0xFCFF);
        control = (uint16)(control | mode);
        configured_control = control;
        serial_register_write(10, control);
        return mode;
    }
#if defined(_DEBUG)
    fprintf(stderr, "TM3 unsupported serial control: command=%u option=%u payload=0x%08x\n", command, option, payload);
#endif
    game_fail("_comb_control command");
}

_Static_assert(sizeof(TOURNAMENT_SETTINGS) == 44, "Link tournament settings");
_Static_assert(sizeof(BATTLE_SETTINGS) == 44, "Link battle settings");

SERIAL_TIMEOUT serial_timeout;

typedef struct
{
    uint32 initialized;
    uint32 read_descriptor;
    uint32 write_descriptor;
    uint32 role;
    uint32 negotiated_role[3][3][3];
} SERIAL_SESSION;

static SERIAL_SESSION session;

uint32 serial_clock_now(void)
{
    /* the default clock belongs to the SDK VBlank service */
    return serial_timeout.clock ? *serial_timeout.clock : display_vblanks;
}

uint32 serial_timeout_pending(void)
{
    FUNCTION_MARKER(0x80047394, "SCUS_942.49");
    uint32 start = serial_timeout.start;
    uint32 now = serial_clock_now();
    return serial_timeout.limit >= (sint32)(now - start);
}

void serial_set_timeout(uint32 mode, SERIAL_TIMEOUT_CONFIG config)
{
    FUNCTION_MARKER(0x800473BC, "SCUS_942.49");
    if (mode == 0 || mode == 1)
    {
        serial_timeout.poll = serial_timeout_pending;
        serial_timeout.clock = mode == 1 ? config.clock : NULL;
        serial_timeout.limit = config.limit;
    }
    else if (mode == 2)
    {
        serial_timeout.poll = config.poll;
    }
}

static uint32 serial_bios_read(uint32 fd, void *buffer, uint32 size)
{
    game_fail("BIOS read for COMB serial transport");
}

static uint32 serial_bios_write(uint32 fd, const void *buffer, uint32 size)
{
    game_fail("BIOS write for COMB serial transport");
}

uint32 serial_transfer(const void *send_buffer, uint32 send_size, void *receive_buffer, uint32 receive_size)
{
    FUNCTION_MARKER(0x80047630, "SCUS_942.49");
    uint32 role = session.role;
    uint32 result = 1;
    uint8 bytes[3];

    if (role == 1 || role == 2)
    {
        for (uint32 phase = 0; phase < 2; ++phase)
        {
            uint32 sending = role == 2 == (phase == 0);
            uint32 attempt;
            if ((sending ? send_size : receive_size) == 0)
                continue;
            if (sending)
            {
                bytes[0] = 113;
                for (uint32 index = 0; index < send_size; ++index)
                {
                    bytes[0] ^= ((const uint8 *)send_buffer)[index];
                }
            }
            for (attempt = 1; attempt <= 9; ++attempt)
            {
                uint32 descriptor;
                uint32 transferred, checksum_count, acknowledgement_count;
                uint32 accepted;
                descriptor = sending ? session.write_descriptor : session.read_descriptor;
                serial_timeout.start = serial_clock_now();
                if (sending)
                    transferred = serial_bios_write(descriptor, send_buffer, send_size);
                else
                {
                    transferred = serial_bios_read(descriptor, receive_buffer, receive_size);
                    bytes[0] = 113;
                    for (uint32 index = 0; index < receive_size; ++index)
                    {
                        bytes[0] ^= ((const uint8 *)receive_buffer)[index];
                    }
                }
                descriptor = sending ? session.write_descriptor : session.read_descriptor;
                serial_timeout.start = serial_clock_now();
                if (sending)
                    checksum_count = serial_bios_write(descriptor, bytes, 1);
                else
                {
                    checksum_count = serial_bios_read(descriptor, bytes + 2, 1);
                    bytes[1] = checksum_count == 1 && bytes[2] == bytes[0];
                }
                descriptor = sending ? session.read_descriptor : session.write_descriptor;
                serial_timeout.start = serial_clock_now();
                if (sending)
                {
                    acknowledgement_count = serial_bios_read(descriptor, bytes + 1, 1);
                    accepted = (transferred == send_size || transferred == send_size - 1) && checksum_count < 2 && acknowledgement_count == 1 && bytes[1] != 0;
                }
                else
                {
                    acknowledgement_count = serial_bios_write(descriptor, bytes + 1, 1);
                    accepted = transferred == receive_size && checksum_count == 1 && acknowledgement_count < 2 && bytes[1] != 0;
                }
                if (accepted)
                    break;
            }
            if (attempt >= 9)
            {
                serial_control(2, 0, 0);
                result = 0;
                break;
            }
        }
    }
    serial_control(1, 1, serial_control(0, 1, 0) & 0xFFFFFFFE);
    serial_register_write(4, serial_register_read(4) & 0xFF7F);
    return result;
}

uint32 serial_is_ready(void)
{
    FUNCTION_MARKER(0x80047480, "SCUS_942.49");
    return (serial_control(0, 0, 0) & 0x80) == 0;
}

uint32 serial_get_role(void)
{
    FUNCTION_MARKER(0x800474AC, "SCUS_942.49");
    return session.role;
}

uint32 serial_exchange_role(uint32 value)
{
    FUNCTION_MARKER(0x800474BC, "SCUS_942.49");
    uint32 previous = session.role;
    session.role = value;
    return previous;
}

void serial_shutdown(void)
{
    FUNCTION_MARKER(0x800474D0, "SCUS_942.49");
    uint32 active = session.initialized;
    session.role = 0;
    if (active)
    {
        uint32 handle = session.write_descriptor;
        session.initialized = 0;
        sdk_close_device(handle);
        sdk_close_device(session.read_descriptor);
        xport_bios_enter_critical();
        sdk_remove_serial_driver();
        xport_bios_exit_critical();
    }
}

uint32 serial_initialize(void)
{
    FUNCTION_MARKER(0x80047534, "SCUS_942.49");
    uint32 initialized, descriptor;
    session.role = 0;
    serial_set_timeout(0, (SERIAL_TIMEOUT_CONFIG){NULL, 8, NULL});
    initialized = session.initialized;
    if (initialized != 0)
        return initialized;
    session.initialized = 1;
    sdk_install_serial_driver();
    serial_control(1, 3, 2073600);
    serial_control(1, 4, 4);
    descriptor = sdk_open_device("sio:", 2);
    session.write_descriptor = descriptor;
    descriptor = sdk_open_device("sio:", 1);
    session.read_descriptor = descriptor;
    session.negotiated_role[0][0][2] = 2;
    session.negotiated_role[0][0][1] = 1;
    session.negotiated_role[0][2][2] = 1;
    session.negotiated_role[0][2][1] = 1;
    session.negotiated_role[0][1][2] = 2;
    session.negotiated_role[0][1][1] = 2;
    session.negotiated_role[2][0][2] = 2;
    session.negotiated_role[2][0][1] = 2;
    session.negotiated_role[2][2][2] = 2;
    session.negotiated_role[2][2][1] = 1;
    session.negotiated_role[2][1][2] = 2;
    session.negotiated_role[2][1][1] = 2;
    session.negotiated_role[1][0][2] = 1;
    session.negotiated_role[1][0][1] = 1;
    session.negotiated_role[1][2][2] = 1;
    session.negotiated_role[1][2][1] = 1;
    session.negotiated_role[1][1][2] = 2;
    session.negotiated_role[1][1][1] = 1;
    return 2;
}

uint32 serial_handshake(uint32 token, uint32 immediate)
{
    FUNCTION_MARKER(0x80047C44, "SCUS_942.49");
    /* unavailable serial devices cannot enter the peer handshake */
    if ((sint32)session.read_descriptor < 0 || (sint32)session.write_descriptor < 0)
        return 0;
    if (!serial_timeout.poll)
        game_fail("Missing serial timeout callback");
    uint32 origin = serial_clock_now();
    uint32 previous_role, peer_role, peer_token;
    DISPENV display_environment;
    for (;;)
    {
        uint32 waited = 0;
        serial_timeout.start = origin;
        for (;;)
        {
            if (!serial_timeout.poll())
                return 0;
            if (serial_is_ready())
                break;
            waited = 1;
        }
        if (waited)
        {
            do
            {
                VSync(0);
            } while (serial_clock_now() & 7);
        }
        uint32 role;
        if (serial_control(3, 1, 0))
        {
            serial_control(3, 0, 0);
            role = 1;
        }
        else
        {
            serial_control(3, 0, 0);
            serial_timeout.start = origin;
            if (!waited)
                serial_timeout.start = origin + 8;
            for (;;)
            {
                if (!serial_timeout.poll())
                {
                    serial_control(3, 0, 0);
                    return 0;
                }
                if (serial_control(3, 1, 0))
                    break;
            }
            role = 2;
        }
        VSync(0);
        serial_control(3, 0, 0);
        previous_role = session.role;
        session.role = role;
        if (!serial_transfer(&previous_role, 4, &peer_role, 4) || !serial_transfer(&token, 4, &peer_token, 4))
        {
            session.role = previous_role;
            continue;
        }
        if (token && token != peer_token)
            continue;
        if (previous_role > 2 || peer_role > 2)
            game_fail("Invalid Link role");
        session.role = session.negotiated_role[previous_role][peer_role][role];
        if (immediate)
            return 1;
        DrawSync(0);
        SetDispMask(0);
        sdk_get_display_environment(&display_environment);
        serial_timeout.start = origin + 1;
        if (!waited)
            serial_timeout.start = origin + 9;
        serial_control(3, 0, 0);
        for (;;)
        {
            if (!serial_timeout.poll())
            {
                serial_control(3, 0, 0);
                VSync(0);
                VSync(0);
                SetDispMask(1);
                VSync(0);
                VSync(0);
                return 0;
            }
            if (serial_control(3, 1, 0))
                break;
        }
        serial_control(5, 0, 0);
        VSync(0);
        VSync(0);
        PutDispEnv(&display_environment);
        VSync(0);
        VSync(0);
        SetDispMask(1);
        VSync(0);
        VSync(0);
        serial_control(3, 0, 0);
        VSync(0);
        VSync(0);
        return 1;
    }
}

uint32 serial_disconnect(void)
{
    FUNCTION_MARKER(0x800517D0, "SCUS_942.49");
    menu_settings.remote_players = 0;
    return serial_exchange_role(0);
}
