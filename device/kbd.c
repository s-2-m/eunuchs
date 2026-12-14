#include <hw/kbd.h>
#include <hw/ioport.h>

uint8_t kbdpoll()
{
  while((inb(KBD_STATUS) & 0x01) == 0)
  {
    //iowait();
    outb(0x80,0);
  }
  return inb(KBD_DATA);
}
