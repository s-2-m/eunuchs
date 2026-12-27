#include <hw/rtc.h>

#ifndef _IOPORT_H
#include <hw/ioport.h>
#endif

uint8_t rtcreadsec()
{
	outb(RTC_ADDR, 0x00);
	uint8_t ret = inb(RTC_DATA);
	return ret;
}
