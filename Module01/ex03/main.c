
// here we just eed to implement what we did in Module00
// and modify OCR1A like we need to

// card shematic pdf
// SW1 = PD4, SW2 = PD4 (inputs, external pull-ups)

#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
	DDRD &= ~(1 << PD2);
	DDRD &= ~(1 << PD4);

    DDRB |= (1 << PB1);          // PB1 (= OC1A)

    TCCR1A = (1 << WGM11) | (1 << COM1A1);

    TCCR1B = (1 << WGM13) | (1 << WGM12)
           | (1 << CS12);    // prescaler /256


	// frequence
	ICR1 = 62499;

	// Duty Cycle
    OCR1A = 6245;

	uint16_t d = 6250;
    while (1)
    {
		if (!(PIND & (1 << PD2)))
		{
			_delay_ms(20);
			if (!(PIND & (1 << PD2)))
			{
				if (d > 56249)
					d = ICR1;
				else
					d += 6250;

				OCR1A = d;

				while (!(PIND & (1 << PD2)));

				_delay_ms(20);
			}
		}
		else if (!(PIND & (1 << PD4)))
		{
			_delay_ms(20);
			if (!(PIND & (1 << PD4)))
			{
				d -= 6250;
				if (d > 6250) // to prevent form underflow in unint16_t
					d -= 6250;
				else
					d = 6250;

				OCR1A = d;

				while (!(PIND & (1 << PD4)));

				_delay_ms(20);
			}
		}
    }
}

