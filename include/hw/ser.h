#ifndef _DEFAULT_H
#include <sys/default.h>
#endif

#define _SER_H 1

#define SERIAL_BASE 0x3f8

int initserial();

int rxserial();
char readserial();

int txempty();
void writeserial(char c);

void printserial(const char *s);
