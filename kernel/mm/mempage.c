#include <sys/mempage.h>
#include <sys/journal.h>

uint32_t *ramcount;

int initmempage(struct mempage *mpp)
{
  ramcount=(uint32_t *)RAMBANK_COUNT;
  mpp->size = (sizeof(int) * 2) + (*ramcount * sizeof(ramentry_t));
  mpp->entrycnt = *ramcount;
  mpp->base = (ramentry_t *) RAMBANK_BASE;
  return 0;
}
