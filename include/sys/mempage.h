#ifndef _DEFAULT_H
#include <sys/default.h>
#endif

#define RAMBANK_COUNT 0x7e00
#define RAMBANK_BASE 0x7e04

typedef struct{
  uint64_t base;
  uint64_t size;
  uint32_t type;
  uint32_t rsvd;
}ramentry_t;

struct mempage{
  uint32_t size;
  uint32_t entrycnt;
  ramentry_t *base;
};

