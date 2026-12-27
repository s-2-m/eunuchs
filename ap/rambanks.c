#include <sys/mempage.h>
#include <sys/journal.h>
#include <hw/vga.h>
#include <helper.h>

extern struct _journal *jptr;

char buff[17];

void rambanks()
{
  terminal_writestring("entries: ");
  int2hex(jptr->memptr->entrycnt, buff);
  terminal_writestring(buff);
  terminal_writestring(" size: ");
  int2hex(jptr->memptr->size, buff);
  terminal_writestring(buff);
  terminal_writestring(" base addr: ");
  long2hex((uint32_t)jptr->memptr->base, buff);
  terminal_writestring(buff);
  terminal_writestring("\n");

  int n = jptr->memptr->entrycnt;
  ramentry_t *p = jptr->memptr->base;

  for(int i=0; i<n; i++)
  {
    terminal_writestring("entry | base: ");
    long2hex(p->base, buff);
    terminal_writestring(buff);
    terminal_writestring(" size: ");
    long2hex(p->size, buff);
    terminal_writestring(buff);
    terminal_writestring(" type: ");
    int2hex(p->type, buff);
    terminal_writestring(buff);
    terminal_writestring("\n");
    p++;
  }
}
