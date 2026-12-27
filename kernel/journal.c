#ifndef _DEFAULT_H
#include <sys/default.h>
#endif
#include <sys/journal.h>
#include <helper.h>

#include "externs.h"

void _journalcreate()
{
  volatile int done;
  jptr->status |= JOURNAL_CREATED;
  jptr->status |= JOURNAL_ACTIVE;

  if(initmempage(jptr->memptr)==0)
  {
    done = 1;
  }
}

int journalwrite(void *src, int size, int section)
{
  void *dst;
  int written;
  switch(section){
    case SECTION_MEMPAGE:
    dst=jptr->memptr;
  }
  written = mcp(src, dst, size);
  return written;
}
