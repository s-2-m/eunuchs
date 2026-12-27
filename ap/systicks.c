#ifndef _DEFAULT_H
#include <sys/default.h>
#endif

#include <hw/vga.h>
#include <helper.h>

extern uint32_t _systicks;

char b[12];

int systicks(){
  terminal_writestring("systicks: ");
  int2dec(_systicks, b);
  terminal_writestring(b);
  terminal_writestring("\n");
  return 0;
}
