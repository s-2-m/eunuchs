#ifndef _STDINT_H
#include <stdint.h>
#endif

#define KBD_BASE 0x60
#define KBD_DATA 0x60
#define KBD_STATUS 0x64

uint8_t kbdpoll();

