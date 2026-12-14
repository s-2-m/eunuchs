#include <hw/rtc.h>
#include <hw/ioport.h>

uint8_t rtcreadsec(){
	outb(RTC_ADDR,0x00);
	uint8_t ret=inb(RTC_DATA);
	return ret;
}
