#ifndef _STDDEF_H
#include <stddef.h>
#endif

#ifndef _STDINT_H
#include <stdint.h>
#endif

size_t strlen(const char* str){
	size_t len=0;
	while(str[len])
		len++;
	return len;
}

const char *byte2hex(uint8_t b, char *buf){
	char hex[]="0123456789abcdef";
	buf[0]=hex[b>>4];
	buf[1]=hex[b&0x0f];
	buf[2]='\0';
	return buf;
}
