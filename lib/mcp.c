#ifndef _DEFAULT_H
#include <sys/default.h>
#endif

uint32_t mcp(const void *src, void *dst, uint32_t size){
  uint32_t byteswritten=0;
  char *d = (char *)dst;
  const char *s = (const char *)src;
  for(int i=0; i<size; i++)
  {
    d[i]=s[i];
    byteswritten++;
  }
  return byteswritten;
}
