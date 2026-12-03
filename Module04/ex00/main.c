#include <avr/io.h>
#include <util/delay.h>

#ifndef F_CPU
# define F_CPU 16000000UL
#endif

// INT0 = datasheet vector 2 -> avr-libc __vector_1 (datasheet number - 1)
void __vector_1(void) __attribute__((signal, used, externally_visible));
void __vector_1(void)
{
	static uint8_t pressed = 0; // help the debounce (static )

	pressed ^= 1;
	if (pressed)
		PORTB ^= (1 << PB0);            // toggle LED D1

	_delay_ms(20);                  // wait for the contact bounce to end

    EIFR |= (1 << INTF0);           // clear pending INT0 flag (write 1 to clear)
}

int main(void)
{
    DDRB |= (1 << PB0);             // LED D1 (PB0) -> output
    DDRD &= ~(1 << PD2);            // SW1 (PD2) -> input (external pull-up on the board)

	EICRA = (1 << ISC00);           // ISC01:ISC00 = 01 -> which logical change
    EIMSK |= (1 << INT0);           // enable external interrupt INT0

    SREG |= (1 << SREG_I);          // global interrupt enable (same as sei())

    while (1)
        ;                           // everything is done in the interrupt
}