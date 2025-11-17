#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Check if the compiler thinks you are targeting the wrong operating system. */
#if defined(__linux__)
#error "You are not using a cross-compiler, you will most certainly run into trouble"
#endif

/* This tutorial will only work for the 32-bit ix86 targets. */
#if !defined(__i386__)
#error "This tutorial needs to be compiled with a ix86-elf compiler"
#endif

/* Hardware text mode color constants. */
enum vga_color {
	VGA_COLOR_BLACK = 0,
	VGA_COLOR_BLUE = 1,
	VGA_COLOR_GREEN = 2,
	VGA_COLOR_CYAN = 3,
	VGA_COLOR_RED = 4,
	VGA_COLOR_MAGENTA = 5,
	VGA_COLOR_BROWN = 6,
	VGA_COLOR_LIGHT_GREY = 7,
	VGA_COLOR_DARK_GREY = 8,
	VGA_COLOR_LIGHT_BLUE = 9,
	VGA_COLOR_LIGHT_GREEN = 10,
	VGA_COLOR_LIGHT_CYAN = 11,
	VGA_COLOR_LIGHT_RED = 12,
	VGA_COLOR_LIGHT_MAGENTA = 13,
	VGA_COLOR_LIGHT_BROWN = 14,
	VGA_COLOR_WHITE = 15,
};

static inline uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg){
	return fg | bg << 4;
}
static inline uint16_t vga_entry(unsigned char uc, uint8_t color){
	return (uint16_t)uc | (uint16_t) color << 8;
}
size_t strlen(const char *str){
	size_t len = 0;
	while(str[len]) len++;
	return len;
}

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000



size_t terminalRow;
size_t terminalColumn;
uint8_t terminalColor;
uint16_t *terminalBuffer = (uint16_t*)VGA_MEMORY;

void InitTerminal(void){
	terminalRow = 0;
	terminalColumn = 0;
	terminalColor = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
	for(size_t y = 0; y < VGA_HEIGHT; ++y){
		for(size_t x = 0; x < VGA_WIDTH; ++x){
			const size_t index = y * VGA_WIDTH + x;
			terminalBuffer[index] = vga_entry(' ', terminalColor);
		}
	}
}
void TerminalSetColor(uint8_t color){
	terminalColor = color;
}
void TerminalPutEntryAt(char c, uint8_t color, size_t x, size_t y){
	if(c == '\n'){
		terminalColumn = 0;
		terminalRow += 1;
		if(terminalRow ==  VGA_HEIGHT){
			terminalRow = 0;
		}
	}
	else{
		const size_t index = y * VGA_WIDTH + x;
		terminalBuffer[index] = vga_entry(c, color);
	}
}
void TerminalPutChar(char c){
	TerminalPutEntryAt(c, terminalColor, terminalColumn, terminalRow);
	if(++terminalColumn == VGA_WIDTH){
		terminalColumn = 0;
		if(++terminalRow == VGA_HEIGHT){
			terminalRow = 0;
		}
	}
}
void TerminalWrite(const char *data, size_t size){
	for(size_t i = 0; i < size; i++){
		TerminalPutChar(data[i]);
	}
}
void TerminalWriteString(const char *data){
	TerminalWrite(data, strlen(data));
}

void kernel_main(void){
	InitTerminal();
	TerminalWriteString("Hello world!\nHow are you?\nwatchu doin?");
}
