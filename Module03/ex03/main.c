#include <avr/io.h>
#include <util/delay.h>

// src : shematic
// datasheet : chap 15 - 18 TIMERS, chap 20 uart

#ifndef F_CPU
# define F_CPU 16000000UL
#endif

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

#define UART_BAUDRATE 115200UL
#define UBRR_VALUE ((F_CPU + 4UL * UART_BAUDRATE) / (8UL * UART_BAUDRATE) - 1)

void uart_init(void)
{
    UBRR0H = (uint8_t)(UBRR_VALUE >> 8);                         // bauds
    UBRR0L = (uint8_t)UBRR_VALUE;

    UCSR0A = (1 << U2X0);                                        // 2x speed

    UCSR0B = (1 << TXEN0) | (1 << RXEN0);       				 // TX, RX

    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);                      // 8N1
}

void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0)));                      // wait until TX buffer is empty
    UDR0 = c;                                              // writing UDR0 = transmit
}

char uart_rx(void)
{
    while (!(UCSR0A & (1 << RXC0)));                       // wait until a char is received
    return UDR0;                                           // reading UDR0 = receive buffer
}

void uart_printstr(const char *str)
{
    while (str && *str)
        uart_tx(*str++);
}

// Returns 0..15, or -1 if c is not a hex digit
static int8_t hex_value(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    return -1;
}


// Reads one line into buf. Returns its length (0xFF if overflow).
// Empty lines are ignored, so "\r\n" works too.
static uint8_t read_line(char *buf, uint8_t max)
{
    uint8_t len = 0;
    uint8_t overflow = 0;
    char    c;

    while (1)
    {
        c = uart_rx();
        uart_tx(c);								// echo so we see what we type
        if (c == '\r' || c == '\n')
        {
            if (len == 0 && !overflow)
                continue;						// skip empty line
            uart_printstr("\r\n");
			if (overflow)
				return 0xFF;
			buf[len] = '\0';
			return len;
        }
        if (len < max)
            buf[len++] = c;
        else
            overflow = 1;		// too long, keep reading until end of line
    }
}

// Parses "#RRGGBB". Returns 0 on success, -1 on error.
static int8_t parse_color(const char *s, uint8_t *rgb)
{
    uint8_t i = 0;
    int8_t  hi;
    int8_t  lo;

    if (s[0] != '#' || s[7] != '\0')
        return -1;
    while (i < 3)
    {
        hi = hex_value(s[1 + i * 2]);
        lo = hex_value(s[2 + i * 2]);
        if (hi < 0 || lo < 0)
            return -1;
        rgb[i] = (uint8_t)(hi * 16 + lo);                  // value = high * 16 + low
        i++;
    }
    return 0;
}

int main(void)
{
    char    line[8]; // form #RRGGBB
    uint8_t rgb[3];
    uint8_t len;

    uart_init();
    init_rgb();
    set_rgb(0, 0, 0);                                      // LED off at start

    while (1)
    {
        len = read_line(line, 7);
        if (len == 7 && parse_color(line, rgb) == 0)
            set_rgb(rgb[0], rgb[1], rgb[2]);               // valid: update the LED
        else
            uart_printstr("Error: use #RRGGBB\r\n");       // invalid: LED unchanged
    }
}
