#ifndef _DEFAULT_H
#include <sys/default.h>
#endif

#include <hw/vga.h>
#include <helper.h>

extern uint32_t _systicks;

extern char b[12];

int uptime(){
  terminal_writestring("uptime (approx.) ~ ");
  uint32_t time = _systicks / 18;
  int2dec(time, b);
  terminal_writestring(b);
  terminal_writestring(" s\n");
  return 0;
}
