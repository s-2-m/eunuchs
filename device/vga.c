#include <hw/vga.h>

#ifndef _IOPORT_H
#include <hw/ioport.h>
#endif

#ifndef _STRING_H
#include <string.h>
#endif

size_t ypos;
size_t xpos;
uint8_t terminal_color;
uint16_t *terminal_buffer=(uint16_t*) VGA_BASE;

void terminal_setcolor(uint8_t color){
	terminal_color=color;
}

void updatecursor(){
  uint16_t pos = ypos * VGA_WIDTH + xpos;
  outb(0x3d4, 0x0f);
  outb(0x3d5, (uint8_t) (pos & 0xff));
  outb(0x3d4, 0x0e);
  outb(0x3d5, (uint8_t) ((pos >> 8) & 0xff));
}

void terminal_putentryat(char c, uint8_t color, size_t x, size_t y){
	const size_t index=y * VGA_WIDTH + x;
	terminal_buffer[index]=vga_entry(c, color);
}

void terminal_scroll()
{
  uint16_t *old = (uint16_t *)VGA_BASE;
  uint16_t *new = (uint16_t *)VGA_BASE + VGA_WIDTH;
  uint16_t *end = (uint16_t *)VGA_BASE + VGA_WIDTH * VGA_HEIGHT;

  while(new<end)
    *old++=*new++;

  uint16_t blank = vga_entry(' ', terminal_color);
  while(old<end)
    *old++=blank;
  ypos=VGA_HEIGHT-1;
  xpos=0;
  updatecursor();
}

void terminal_putchar(char c){
  if(c=='\n'){
    xpos=0;
    ypos++;
  }else{
    terminal_putentryat(c, terminal_color, xpos, ypos);

    xpos++;


    if(xpos>=VGA_WIDTH){
      xpos=0;
      ypos++;
    }
  }
  if(ypos==VGA_HEIGHT){
    terminal_scroll();
  }
  updatecursor();
}

void terminal_write(const char* data, size_t size){
	for(size_t i=0;i<size;i++)
		terminal_putchar(data[i]);
  updatecursor();
}

void terminal_writestring(const char* data){
	terminal_write(data, strlen(data));
}

void initTerminal(void){
	ypos=0;
	xpos=0;
	terminal_color=vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
	for(size_t y=0; y<VGA_HEIGHT; y++){
		for(size_t x=0; x<VGA_WIDTH; x++){
			const size_t index=y * VGA_WIDTH + x;
			terminal_buffer[index]=vga_entry(' ', terminal_color);
		}
	}
  updatecursor();
}
