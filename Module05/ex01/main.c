#include <avr/io.h>
#include <util/delay.h>

// src : datasheet atm328p chap 23 - 24

#ifndef F_CPU
# define F_CPU 16000000UL
#endif

#define UART_BAUDRATE 115200UL
#define UBRR_VALUE ((F_CPU + 4UL * UART_BAUDRATE) / (8UL * UART_BAUDRATE) - 1)

#define ADC_POT 0                                   // PC0 -> RV1
#define ADC_LDR 1                                   // PC1 -> R14
#define ADC_NTC 2                                   // PC2 -> R20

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

void InitADC(void)
{
    ADMUX  = (1 << REFS0)                           // AVCC reference
           | (1 << ADLAR);                          // left adjust: 8 MSB are in ADCH
    ADCSRA = (1 << ADEN)                            // enable ADC
           | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);   // prescaler /128 -> 125 kHz
    DIDR0  = (1 << ADC0D) | (1 << ADC1D) | (1 << ADC2D);   // disable digital buffers on PC0..PC2
}

uint8_t ReadADC(uint8_t channel)
{
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);      // select channel, keep REFS/ADLAR bits
    ADCSRA |= (1 << ADSC);                          // start conversion
    while (ADCSRA & (1 << ADSC))                    // wait until ADSC returns to 0
        ;
    return ADCH;                                    // 8-bit result (0..255)
}

void int_to_hex_str(uint8_t value)
{
    const char hexadecimal[] = "0123456789abcdef";

    uart_tx(hexadecimal[value >> 4]);               // high nibble
    uart_tx(hexadecimal[value & 0x0F]);             // low nibble
}

int main(void)
{
    uart_init();
    InitADC();
    while (1)
    {
        int_to_hex_str(ReadADC(ADC_POT));
        uart_tx(',');
        uart_tx(' ');
        int_to_hex_str(ReadADC(ADC_LDR));
        uart_tx(',');
        uart_tx(' ');
        int_to_hex_str(ReadADC(ADC_NTC));
        uart_tx('\r');
        uart_tx('\n');
        _delay_ms(20);                              // refresh every 20 ms
    }
}