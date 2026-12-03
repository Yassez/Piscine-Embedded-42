#include <avr/io.h>

//14.2
// ^ = XOR -> switch 0 to 1 and 0 to 1
// volatile -> to turn off any optimazation that will skip the loop
// loop to wait 500 ms for the CPU

// Hz = action/time

int main()
{
	DDRB = (1 << PB1);

	while (1)
	{
		PORTB ^= (1 << PB1);
		 for (volatile uint32_t i = 0; i < 200000; i++);
	}
}