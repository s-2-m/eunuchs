#include <sys/input.h>

#define INPUTQ_SIZE 256

volatile inputev _inputq[INPUTQ_SIZE];

volatile short head, tail = 0;

void queueevent(char type, char data)
{
  short next = (head + 1) % INPUTQ_SIZE;
  if(next == tail)
    return;
  _inputq[head].type=type;
  _inputq[head].data=data;
  head=next;
}

int processevent(inputev *ev)
{
  //__asm__ volatile("cli");
  if(head == tail)
    return 1;
  *ev = _inputq[tail];
  tail = (tail + 1) % INPUTQ_SIZE;
  //__asm__ volatile("sti");
  return 0;
}
