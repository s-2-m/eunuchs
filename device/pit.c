#include <hw/pit.h>

#ifndef _IOPORT_H
#include <hw/ioport.h>
#endif

#include <sys/interrupt.h>

extern void pit_irq_stub(void);

extern uint32_t _systicks;

void pit_handler(void){
  _systicks++;
}

void pitinit(){
  idt_set_descriptor(0x20, &pit_irq_stub, 0x8e);
}
