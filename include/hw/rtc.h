#ifndef _STDINT_H
#include <stdint.h>
#endif

#define RTC_BASE 0x70
#define RTC_ADDR 0x70
#define RTC_DATA 0x71

uint8_t rtcreadsec();
