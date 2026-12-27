#ifndef _DEFAULT_H
#include <sys/default.h>
#endif

int strcmp(const char *a, const char *b){
  int i=0;
  while(a[i]==b[i]){
    if(a[i]=='\0' && b[i]=='\0')
      return 0;
    i++;
  }
  return 1;
}

size_t strlen(const char* str){
	size_t len=0;
	while(str[len])
		len++;
	return len;
}
