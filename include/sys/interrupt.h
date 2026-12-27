#ifndef _DEFAULT_H
#include <sys/default.h>
#endif

void intregister();

void idt_set_descriptor(uint8_t vector, void *isr, uint8_t flags);


