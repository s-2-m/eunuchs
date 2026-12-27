#ifndef _DEFAULT_H
#include <sys/default.h>
#endif

#define _KBD_H 1

#define KBD_BASE 0x60
#define KBD_DATA 0x60
#define KBD_STATUS 0x64

void initkbd();

uint8_t kbdpoll();
