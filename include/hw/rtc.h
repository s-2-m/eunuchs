#ifndef _DEFAULT_H
#include <sys/default.h>
#endif

#define _RTC_H 1

#define RTC_BASE 0x70
#define RTC_ADDR 0x70
#define RTC_DATA 0x71

uint8_t rtcreadsec();
