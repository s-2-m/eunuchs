#ifndef _IOPORT_H
#include <hw/ioport.h>
#endif

#define PIC1 0x20
#define PIC2 0xa0
#define PIC1_CMD 0x20
#define PIC2_CMD 0xa0
#define PIC1_DATA 0x21
#define PIC2_DATA 0xa1

#define PIC_EOI 0x20

#define ICW1_ICW4	0x01
#define ICW1_SINGLE	0x02
#define ICW1_INTERVAL4	0x04
#define ICW1_LEVEL	0x08
#define ICW1_INIT	0x10

#define ICW4_8086	0x01
#define ICW4_AUTO	0x02
#define ICW4_BUF_SLAVE	0x08
#define ICW4_BUF_MASTER	0x0C
#define ICW4_SFNM	0x10

#define CASCADE_IRQ 2

void _picdisable()
{
  outb(PIC1_DATA, 0xff);
  outb(PIC2_DATA, 0xff);
}

void _picremap(int offset1, int offset2)
{
  // icw1 (4 parts)
  outb(PIC1_CMD, ICW1_INIT | ICW1_ICW4);
  io_wait();
  outb(PIC2_CMD, ICW1_INIT | ICW1_ICW4);
  io_wait();
  // icw2: offset
  outb(PIC1_DATA, offset1);
  io_wait();
  outb(PIC2_DATA, offset2);
  io_wait();
  // icw3: cascade
  outb(PIC1_DATA, 1 << CASCADE_IRQ);
  io_wait();
  outb(PIC2_DATA, CASCADE_IRQ);
  io_wait();

  // icw4: mode
  outb(PIC1_DATA, ICW4_8086);
  io_wait();
  outb(PIC2_DATA, ICW4_8086);
  io_wait();

  // unmask both PICs.
  outb(PIC1_DATA, 0); //temporarily mask IRQ0 (timer)
  outb(PIC2_DATA, 0);
}

void picinit()
{
  extern void printserial(char *msg);
  printserial("disabling PIC.\n\r");
  _picdisable();
  printserial("remapping base PIC IRQ to 0x20, 0x28.\n\r");
  _picremap(0x20, 0x28);
}

