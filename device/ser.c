#include <hw/ser.h>

#ifndef _IOPORT_H
#include <hw/ioport.h>
#endif

int rxserial(){
	return inb(SERIAL_BASE+5)&1;
}

char readserial(){
	while(rxserial()==0);
	return inb(SERIAL_BASE);
}

int txempty(){
	return inb(SERIAL_BASE+5)&0x20;
}

void writeserial(char c){
	while(txempty()==0);
	outb(SERIAL_BASE,c);
}

void printserial(const char *s){ // insecure
	while(*s != '\0'){
		writeserial(*s);
    ++s;
	}
}

int initserial(){ // voodoo magic
	outb(SERIAL_BASE+1, 0x00);
	outb(SERIAL_BASE+3, 0x80);
	outb(SERIAL_BASE+0, 0x03);
	outb(SERIAL_BASE+1, 0x00);
	outb(SERIAL_BASE+3, 0x03);
	outb(SERIAL_BASE+2, 0xc7);
	outb(SERIAL_BASE+4, 0x0b);
	outb(SERIAL_BASE+4, 0x1e);
	outb(SERIAL_BASE+0, 0xae);
	
	if(inb(SERIAL_BASE+0)!=0xae){return -1;}
	outb(SERIAL_BASE+4, 0x0f);
	return 0;
}
