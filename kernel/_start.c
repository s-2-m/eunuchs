// system setup after entering protected mode: setup idt
// drivers

#include "_kinit.h"

__attribute__((section(".text._start"), used, noreturn))
void _start()
{ 
  _kinit();
  for(;;);
}

