#ifndef _STDINT_H
#include <stdint.h>
#endif

#define SERIAL_BASE 0x3f8

int initserial();

int rxserial();
char readserial();

int txempty();
void writeserial(char c);

void printserial(const char *s);
