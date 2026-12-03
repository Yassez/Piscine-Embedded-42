#include <avr/io.h>
#include <util/delay.h>

// src : shematic
// datasheet : chap 15 - 18 TIMERS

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

int main(void)
{
    uint8_t i = 0;

    init_rgb();
    while (1)
    {
        wheel(i);
        _delay_ms(10);                                 // ~2.5 s for a full turn of the wheel
        i++;                                           // uint8_t wraps 255 -> 0
    }
}