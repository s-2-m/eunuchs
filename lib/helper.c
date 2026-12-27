#ifndef _DEFAULT_H
#include <sys/default.h>
#endif

char hex[]="0123456789abcdef";

extern void printserial(const char *c);

const char *byte2hex(uint8_t b, char *buf){
  int i=0;
  for(int s=8-4;s>=0;s-=4)
  {
    buf[i++]=hex[b>>s & 0x0f];
  }
	buf[i]='\0';
	return buf;
}

const char *short2hex(uint16_t sh, char *buf){
  int i=0;
  for(int s=16-4;s>=0;s-=4)
  {
    buf[i++]=hex[sh>>s & 0x0f];
  }
	buf[i]='\0';
	return buf;
}

const char *int2hex(uint32_t in, char *buf){
  int i=0;
  for(int s=32-4;s>=0;s-=4)
  {
    buf[i++]=hex[in>>s & 0x0f];
  }
	buf[i]='\0';
	return buf;
}

const char *long2hex(uint64_t l, char *buf){
  int i=0;
  for(int s=64-4;s>=0;s-=4)
  {
    buf[i++]=hex[l>>s & 0x0f];
  }
	buf[i]='\0';
	return buf;
}

void dbglong(long long a)
{
  char buf[17];
  long2hex(a, buf);
  printserial("0x");
  printserial(buf);
}

void dbgint(int a)
{
  char buf[9];
  int2hex(a, buf);
  printserial("0x");
  printserial(buf);
}

void dbgshort(short a)
{
  char buf[5];
  short2hex(a, buf);
  printserial("0x");
  printserial(buf);
}

void dbgbyte(char a)
{
  char buf[3];
  byte2hex(a, buf);
  printserial("0x");
  printserial(buf);
}

const char *int2dec(int in, char *buf){
  char temp[12];
  int i=0, j;
  if (in < 0) {
    buf[i++] = '-';
    in=-in;
  }

  do {
    temp[i++] = '0' + (in % 10);
    in /= 10;
  } while (in > 0);

  for (j=0; j < i; j++)
    buf[j] = temp[i-j-1];

	buf[i]='\0';
	return buf;
}
