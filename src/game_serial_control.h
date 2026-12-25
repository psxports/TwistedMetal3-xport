#ifndef GAME_SERIAL_CONTROL_H
#define GAME_SERIAL_CONTROL_H
#include "psx.h"
void serial_reset_configuration(void);
void serial_reset_session(void);
uint32 serial_control(uint32 command, uint32 option, uint32 payload);
uint16 serial_register_read(uint32 offset);
void serial_register_write(uint32 offset, uint16 value);

typedef struct
{
    const uint32 *clock;
    uint32 start;
    sint32 limit;
    uint32 (*poll)(void);
    uint32 callback_token;
} SERIAL_TIMEOUT;

extern SERIAL_TIMEOUT serial_timeout;
uint32 serial_clock_now(void);
uint32 serial_timeout_pending(void);

typedef struct
{
    const uint32 *clock;
    sint32 limit;
    uint32 (*poll)(void);
    uint32 callback_token;
} SERIAL_TIMEOUT_CONFIG;

uint32 serial_set_timeout(uint32 mode, SERIAL_TIMEOUT_CONFIG config);
uint32 serial_transfer(const void *send_buffer, uint32 send_size, void *receive_buffer, uint32 receive_size);
uint32 serial_is_ready(void);
uint32 serial_get_role(void);
uint32 serial_exchange_role(uint32 value);
void serial_shutdown(void);
uint32 serial_initialize(void);
uint32 serial_handshake(uint32 token, uint32 immediate);
uint32 serial_disconnect(void);

#endif
