#include <avr/io.h>
#include <util/delay.h>

// src : datasheet atm328p chap 23 - 24

#ifndef F_CPU
# define F_CPU 16000000UL
#endif

#define UART_BAUDRATE 115200UL
#define UBRR_VALUE ((F_CPU + 4UL * UART_BAUDRATE) / (8UL * UART_BAUDRATE) - 1)

void uart_init(void)
{
    UBRR0H = (uint8_t)(UBRR_VALUE >> 8);            // baud rate
    UBRR0L = (uint8_t)UBRR_VALUE;
    UCSR0A = (1 << U2X0);                           // double speed
    UCSR0B = (1 << TXEN0) | (1 << RXEN0);           // enable TX and RX
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);         // 8N1
}

void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0)));               // wait until TX buffer is empty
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

// Prints an unsigned number in decimal, without leading zeros
void print_dec(uint16_t n)
{
    char    buf[5];                                 // max 1023 -> 4 digits (5 for safety)
    uint8_t i = 0;

    if (n == 0)
    {
        uart_tx('0');
        return ;
    }
    while (n > 0)
    {
        buf[i++] = '0' + (n % 10);                  // digits come out in reverse order
        n /= 10;
    }
    while (i > 0)
        uart_tx(buf[--i]);                          // send them back in the right order
}
// ||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||

// src : shematic

#define RGB_MASK ((1 << PD5) | (1 << PD6) | (1 << PD3))   // R, G, B pins

void init_rgb(void)
{
    DDRD |= RGB_MASK;                                  // PD5, PD6, PD3 as outputs

    // Timer0: fast PWM 8 bit, non-inverting on OC0A (PD6, green) and OC0B (PD5, red)
    TCCR0A = (1 << WGM01) | (1 << WGM00) | (1 << COM0A1) | (1 << COM0B1);
    TCCR0B = (1 << CS01);                              // prescaler /8 -> ~7.8 kHz, no flicker

    // Timer2: fast PWM 8 bit, non-inverting on OC2B (PD3, blue)
    TCCR2A = (1 << WGM21) | (1 << WGM20) | (1 << COM2B1);
    TCCR2B = (1 << CS21);                              // prescaler /8
}

void set_rgb(uint8_t r, uint8_t g, uint8_t b)
{
    OCR0B = r;                                         // red   on PD5
    OCR0A = g;                                         // green on PD6
    OCR2B = b;                                         // blue  on PD3
}

void wheel(uint8_t pos)
{
    pos = 255 - pos;
    if (pos < 85)
    {
        set_rgb(255 - pos * 3, 0, pos * 3);
    }
    else if (pos < 170)
    {
        pos = pos - 85;
        set_rgb(0, pos * 3, 255 - pos * 3);
    }
    else
    {
        pos = pos - 170;
        set_rgb(pos * 3, 255 - pos * 3, 0);
    }
}

// LEDs D1..D4 on PB0, PB1, PB2, PB4 (schematic)
#define GAUGE_MASK ((1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB4))

void digital_grade(uint8_t pos)
{
	DDRB |= GAUGE_MASK;                                  // D1..D4 as outputs
    PORTB &= ~GAUGE_MASK;                                // turn all 4 LEDs off, then recompute

    if (pos >= 64)                                       // 25 %  -> D1
        PORTB |= (1 << PB0);
    if (pos >= 128)                                      // 50 %  -> D2
        PORTB |= (1 << PB1);
    if (pos >= 192)                                      // 75 %  -> D3
        PORTB |= (1 << PB2);
    if (pos == 255)                                      // 100 % -> D4
        PORTB |= (1 << PB4);
}

int main(void)
{
    uart_init();
    InitADC();
	init_rgb();
    while (1)
    {
		uint8_t	value = ReadADC();
		wheel(value);
		digital_grade(value);
        print_dec(value);
        uart_tx('\r');
        uart_tx('\n');
        _delay_ms(20);                              // refresh every 20 ms
    }
}