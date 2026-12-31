/*
	extra_StackWatch.c

	Test firmware for --stack-watch: moves the stack pointer from 0x2110 to 0x20F0 the way avr-gcc does it.
	Between the two halves it reads 0x2010, which must not be reported as the lowest value.
 */

#include <avr/io.h>

/*
 * This demonstrate how to use the avr_mcu_section.h file
 * The macro adds a section to the ELF file with useful
 * information for the simulator
 */
#include "avr_mcu_section.h"
AVR_MCU(16000000, "atmega2560");

int main()
{
	asm volatile(
		"cli\n"
		"ldi r24, 0x21\n"
		"ldi r25, 0x10\n"
		"out __SP_H__, r24\n"
		"out __SP_L__, r25\n"
		"ldi r24, 0x20\n"
		"ldi r25, 0xF0\n"
		"in __tmp_reg__, __SREG__\n"
		"out __SP_H__, r24\n"
		"out __SREG__, __tmp_reg__\n"
		"out __SP_L__, r25\n"
		::: "r24", "r25");
	while (1) {}
}
