#include  <avr/io.h>
#include <util/delay.h>

// src : shematic

#define RGB_MASK ((1 << PD5) | (1 << PD6) | (1 << PD3))   // R, G, B pins

int main(void)
{
	const uint8_t colors[7] = {
		(1 << PD5),		// red   (LED_R)
		(1 << PD6),		// green (LED_G)
		(1 << PD3),		// blue  (LED_B)
		(1 << PD5) | (1 << PD6), // yellow
		(1 << PD6) | (1 << PD3), // cyan
		(1 << PD5) | (1 << PD3), // magenta
		(1 << PD5) | (1 << PD6) | (1 << PD3) // white



	};
	const uint8_t count = sizeof(colors) / sizeof(colors[0]);
	uint8_t i = 0;

	DDRD |= RGB_MASK;	// RGB pins as outputs

	while (1)
	{
		PORTD = (PORTD & ~RGB_MASK) | colors[i]; // turn OFF current and turn ON next
		_delay_ms(1000);
		i = (i + 1) % count;
    }
}