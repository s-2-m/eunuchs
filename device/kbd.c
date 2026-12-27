#include <hw/kbd.h>

#ifndef _IOPORT_H
#include <hw/ioport.h>
#endif

#include <sys/interrupt.h>
#include <sys/input.h>

/*
 * will have to do caps, ctrl, etc later
 * 
 * 1: esc, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, -, =, backspace
 * 15: tab, q, w, e, r, t, y, u, i, o, p, [, ], enter
 * 30: a, s, d f, h, j, k, l, ;, ', `, \
 * 44: z, x, c, v, b, n, m, ,, ., /,  55
 *
 * 56: alt
 * 29: ctrl
 * 42: lshift
 * 54: rshift
 * 57: space
 * */

uint8_t keymap[256] = {
  '\0', '\0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\0',
  '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
  '\0', 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 
  '\0', '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', '\0', 
  '\0', '\0', ' '
};

void kbdint();

extern void kbd_irq_stub(void);

void initkbd()
{
  idt_set_descriptor(0x21, &kbd_irq_stub, 0x8e);
}

uint8_t kbdpoll()
{
  while((inb(KBD_STATUS) & 0x01) == 0)
  {
    //iowait();
    outb(0x80,0);
  }
  return inb(KBD_DATA);
}


void kbdint()
{
  uint8_t a=inb(KBD_DATA);
  if(a<58)
    queueevent(INPUT_KBD, keymap[a]);
}

/*
#include <hw/vga.h>
void kbdint()
{
  uint8_t a=inb(KBD_DATA);
  terminal_putentryat(a, 0x1f, 79, 0);
  if(a==42)
    terminal_writestring("Hello \n");
  if(a==54)
    terminal_writestring("H2llo \n");
  if(a==0x01)
  {
    extern void dbgint(int a);
    extern uint32_t _systicks;
    extern void printserial(const char *c);
    printserial("systicks: ");
    dbgint(_systicks);
    printserial("\n\r");
  }
  if(a<58){
    terminal_putchar(keymap[a]);
    updatecursor();
  }
}
*/
