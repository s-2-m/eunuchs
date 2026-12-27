/*
 * _start and kernel are loaded at address 0x10000
 *
 * */

#include "_kinit.h"

extern int cnslmain();

int _kmain()
{
  cnslmain();
  for(;;);
  return 0;
}
