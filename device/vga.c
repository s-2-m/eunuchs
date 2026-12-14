#include <hw/vga.h>
#include <hw/ioport.h>

size_t ypos;
size_t xpos;
uint8_t terminal_color;
uint16_t *terminal_buffer=(uint16_t*) VGA_BASE;

void initTerminal(void){
	ypos=0;
	xpos=0;
	terminal_color=vga_entry_color(VGA_COLOR_LIGHT_GREY,VGA_COLOR_BLACK);
	for(size_t y=0; y<VGA_HEIGHT; y++){
		for(size_t x=0; x<VGA_WIDTH; x++){
			const size_t index=y * VGA_WIDTH + x;
			terminal_buffer[index]=vga_entry(' ', terminal_color);
		}
	}
}

void terminal_setcolor(uint8_t color){
	terminal_color=color;
}

void terminal_putentryat(char c, uint8_t color, size_t x, size_t y){
	const size_t index=y * VGA_WIDTH + x;
	terminal_buffer[index]=vga_entry(c, color);
}

void terminal_scroll()
{
  uint16_t *end = (uint16_t *)VGA_BASE + VGA_WIDTH * VGA_HEIGHT;
  uint16_t *old = (uint16_t *)VGA_BASE;
  uint16_t *new = (uint16_t *)VGA_BASE + VGA_WIDTH;
  while(new<end)
    *old++=*new++;
  while(old<end)
    *old++=0x0000;
  ypos=VGA_HEIGHT-1;
}

void terminal_putchar(char c){
	unsigned char uc=c;
	if(c=='\n'){
		xpos=0;
		ypos++;
		if(ypos==VGA_HEIGHT){
			terminal_scroll();
		}
	}else{
		terminal_putentryat(uc, terminal_color, xpos, ypos);
		if(++xpos==VGA_WIDTH){
			xpos=0;
			if(++ypos==VGA_HEIGHT){
        terminal_scroll();
			}
		}
	}
}

void terminal_write(const char* data, size_t size){
	for(size_t i=0;i<size;i++)
		terminal_putchar(data[i]);
}

void terminal_writestring(const char* data){
	terminal_write(data, strlen(data));
}
