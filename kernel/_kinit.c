#include <hw/kbd.h>
#include <hw/rtc.h>
#include <hw/ser.h>
#include <hw/vga.h>

#include "_kinit.h"

/*void idtinit()
{
}*/

void hwinit()
{
  initTerminal();
  initserial();
}

void _kinit()
{
  hwinit();
  _kmain();
}
