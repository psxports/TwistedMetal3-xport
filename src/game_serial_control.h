#ifndef GAME_SERIAL_CONTROL_H
#define GAME_SERIAL_CONTROL_H
#include "psx.h"
uint32 serial_control(uint32 command, uint32 option, uint32 payload);
uint16 serial_register_read(uint32 offset);
void serial_register_write(uint32 offset, uint16 value);
#endif
