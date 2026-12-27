#ifndef _STDINT_H
#include <stdint.h>
#endif

extern void terminal_writestring(char *c);
extern void terminal_putchar(char c);

__attribute__((noreturn))
void exception_handler(uint8_t irq);

extern const char*byte2hex(char b, char *buf);

void exception_handler(uint8_t irq) {
  char buf[3];
  byte2hex(irq, buf);

  terminal_writestring("code 0x");
  terminal_writestring(buf);
  terminal_writestring(": UNHANDLED EXCEPTION\n");
  while(1)
  {
    __asm__ volatile ("cli; hlt"); // hang
  }
}
