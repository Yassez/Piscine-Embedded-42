#include <avr/io.h>
#include <util/delay.h>

// src : datasheet atm328p chap 23 - 24

#ifndef F_CPU
# define F_CPU 16000000UL
#endif

#define UART_BAUDRATE 115200UL
#define UBRR_VALUE ((F_CPU + 4UL * UART_BAUDRATE) / (8UL * UART_BAUDRATE) - 1)

#define ADC_TEMP 8                                  // MUX3:0 = 1000 -> internal temperature sensor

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
    ADMUX  = (1 << REFS1) | (1 << REFS0);           // internal 1.1V reference, ADLAR = 0 (10 bit, right-adjusted)
    ADCSRA = (1 << ADEN)                            // enable ADC
           | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);   // prescaler /128 -> 125 kHz
}

uint16_t ReadADC(uint8_t channel)
{
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);      // select channel, keep REFS/ADLAR bits
    ADCSRA |= (1 << ADSC);                          // start conversion
    while (ADCSRA & (1 << ADSC))                    // wait until ADSC returns to 0
        ;
    return ADC;                                     // 10-bit result (0..1023)
}

// Single-point calibration: the internal sensor is not factory calibrated
// (datasheet 24.5.2). Measured on this chip: raw ADC ~375 (~403 mV) at ~25 C,
// the datasheet curve gives ~106 C -> offset = 25 - 106 = -80 (approx.)
#define TEMP_OFFSET (-80)

int16_t adc_to_celsius(uint16_t adc)
{
    return (int16_t)(((int32_t)adc - 225) * 130 / 129 - 45 + TEMP_OFFSET);
}

// Prints a signed number in decimal
void print_dec(int16_t n)
{
    char     buf[6];
    uint8_t  i = 0;
    uint16_t u;

    if (n < 0)
    {
        uart_tx('-');
        u = (uint16_t)(-n);                         // work on the absolute value
    }
    else
        u = (uint16_t)n;
    if (u == 0)
    {
        uart_tx('0');
        return ;
    }
    while (u > 0)
    {
        buf[i++] = '0' + (u % 10);                  // digits come out in reverse order
        u /= 10;
    }
    while (i > 0)
        uart_tx(buf[--i]);                          // send them back in the right order
}

int main(void)
{
    uart_init();
    InitADC();

    ReadADC(ADC_TEMP);                              // dummy read: first conversion after a reference change is unreliable
    _delay_ms(10);                                  // let the bandgap reference settle

    while (1)
    {
        print_dec(adc_to_celsius(ReadADC(ADC_TEMP)));
        uart_tx('\r');
        uart_tx('\n');
        _delay_ms(20);                              // refresh every 20 ms
    }
}