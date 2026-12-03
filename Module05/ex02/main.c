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
    ADMUX  = (1 << REFS0);                          // AVCC reference, ADLAR = 0: right-adjusted 10 bit
    ADCSRA = (1 << ADEN)                            // enable ADC
           | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);   // prescaler /128 -> 125 kHz
    DIDR0  = (1 << ADC0D) | (1 << ADC1D) | (1 << ADC2D);   // disable digital buffers on PC0..PC2
}

uint16_t ReadADC(uint8_t channel)
{
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);      // select channel, keep REFS/ADLAR bits
    ADCSRA |= (1 << ADSC);                          // start conversion
    while (ADCSRA & (1 << ADSC))                    // wait until ADSC returns to 0
        ;
    return ADC;                                     // 10-bit result (0..1023)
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

int main(void)
{
    uart_init();
    InitADC();
    while (1)
    {
        print_dec(ReadADC(ADC_POT));
        uart_tx(',');
        uart_tx(' ');
        print_dec(ReadADC(ADC_LDR));
        uart_tx(',');
        uart_tx(' ');
        print_dec(ReadADC(ADC_NTC));
        uart_tx('\r');
        uart_tx('\n');
        _delay_ms(20);                              // refresh every 20 ms
    }
}