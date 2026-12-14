
/* _start and kernel are loaded at address 0x10000
 *
 * TODO (in order): 
 *  KINIT (IDT)
 *  MEMORY MGMT: ALLOC + SEGS
 *
 * */

#include "_kinit.h"

#include <hw/kbd.h>
#include <hw/vga.h>

int _kmain()
{
  while(1)
  {
    char a=kbdpoll();
    terminal_putentryat(a, 0x1f, 79, 0);
    if(a==0x01)
      terminal_writestring("Hello \n");
    if(a==0x02)
      terminal_writestring("H2llo \n");
  }
  return 0;
}
