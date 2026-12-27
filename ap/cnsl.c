#ifndef _DEFAULT_H
#include <sys/default.h>
#endif

#include <sys/input.h>
#include <sys/journal.h>

#include <hw/ioport.h>
#include <hw/vga.h>

extern uint32_t _systicks;
extern int strcmp(const char *a, const char *b);

char buf[256];
int pos=0;

void processline(){
  if(strcmp(buf, "hello")==0){
    terminal_writestring("hello\n");
  }
  if(strcmp(buf, "systicks")==0){
    extern void systicks();
    systicks();
  }
  if(strcmp(buf, "rambanks")==0){
    extern void rambanks();
    rambanks();
  }
  if(strcmp(buf, "uptime")==0){
    extern void uptime();
    uptime();
  }
  updatecursor();
  pos = 0;
  terminal_writestring("> ");
}

int cnslmain()
{
  inputev ev;
  unsigned char b[2];
  b[1]='\0';
  terminal_writestring("> ");
  while(1){
    if(processevent(&ev)==0 && ev.type==INPUT_KBD)
    {
      b[0] = ev.data;
      terminal_writestring(b);
      if(b[0] == '\n'){
        buf[pos]='\0';
        processline();
      }else{
        buf[pos++] = b[0];
      }
    }
    io_wait();
  }
}
