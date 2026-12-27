#ifndef _DEFAULT_H
#include <sys/default.h>
#endif

#define INPUT_KBD 1

typedef union{
  unsigned short raw;
  struct{
    unsigned char type;
    unsigned char data;
  };
}inputev;

void queueevent(char type, char data);
int processevent(inputev *ev);
