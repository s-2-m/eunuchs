/*
 *
 * INTERRUPTS ARE CLEARED IN BOOT.S
 * 'STI' AFTER IDT SETUP AND PIC REMAP
 *
 * */

#include "_kinit.h"

#include <hw/kbd.h>
#include <hw/pit.h>
#include <hw/rtc.h>
#include <hw/ser.h>
#include <hw/vga.h>

#ifndef _IOPORT_H
#include <hw/ioport.h>
#endif

#include <sys/journal.h>
#include <sys/mempage.h>
#include <helper.h>

struct _journal *jptr = (struct _journal *)JOURNAL_BASE;

uint32_t _systicks = 0;

extern void idtinit();
extern void picinit();
extern void _journalcreate();
extern int _kmain();

void hwinit()
{
  initTerminal();
  initserial();
  initkbd();
  pitinit();
}

void _kinit()
{
  _journalcreate();
  printserial("journal mempage created.\n\r");

  idtinit();

  picinit();

  hwinit();

  printserial("init done\n\r");
  __asm__ volatile ("sti"); // set the interrupt flag
  // inits complete. entering kernel
  _kmain();
}
