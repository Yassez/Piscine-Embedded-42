#include <avr/io.h>
#include <util/delay.h>

#ifndef F_CPU
# define F_CPU 16000000UL
#endif

#define UART_BAUDRATE 115200UL

// double-speed mode: UBRR = F_CPU / (8 * baud) - 1, rounded
#define UBRR_VALUE ((F_CPU + 4UL * UART_BAUDRATE) / (8UL * UART_BAUDRATE) - 1)

void	uart_init(void)
{
    // 115200 bauds, double speed
    UBRR0H = (uint8_t)(UBRR_VALUE >> 8);
    UBRR0L = (uint8_t)UBRR_VALUE;
    UCSR0A = (1 << U2X0);

    // Enable receiver and transmitter
    UCSR0B = (1 << TXEN0) | (1 << RXEN0);

    // 8 data bits, no parity, 1 stop bit
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);

	// NO parity && 1 end bit are default
}

void uart_tx(char c)
{
	while (!(UCSR0A & (1 << UDRE0)));

	UDR0 = c;
}

// src : datasheet atm328p chap 23 - 24

void InitADC(void)
{
    // Configure the ADC Multiplexer Selection Register (ADMUX)
    ADMUX |= (1 << REFS0)          // REFS1=0, REFS0=1: Selects AVCC as the voltage reference (with an external capacitor at AREF)
        | (1 << ADLAR)             // ADLAR=1: Left-adjusts the result. The 10-bit result is shifted left,
                                   // allowing us to read the 8 most significant bits directly from ADCH.
        | (ADMUX & 0xF0);          // Preserves the existing channel selection bits (MUX3:0) in the lower nibble.

    // Configure the ADC Control and Status Register A (ADCSRA)
    ADCSRA |= (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0) // Sets the prescaler to 128 (16 MHz / 128 = 125 kHz ADC clock)
            | (1 << ADEN);                               // Enables the ADC (ADC Enable = 1)
}

uint8_t ReadADC()
{
    // Start the analog-to-digital conversion
    ADCSRA |= (1 << ADSC);

    // Wait for the conversion to complete (ADSC automatically clears to 0 when finished)
    while (ADCSRA & (1 << ADSC));

    // Return the 8-bit result from ADCH
    // (Thanks to ADLAR = 1, ADCH contains the top 8 bits of the 10-bit conversion)
    return ADCH;
}

void	int_to_hex_str(int value)
{
	char	hexadecimal[] = "0123456789abcdef";

	uart_tx(hexadecimal[value / 16]); // high
	uart_tx(hexadecimal[value % 16]); // low
	uart_tx('\r');
	uart_tx('\n');
}

int main(void)
{
    uart_init();
    InitADC();
    while (1)
    {
		int_to_hex_str(ReadADC());
        _delay_ms(20);
    }
}
