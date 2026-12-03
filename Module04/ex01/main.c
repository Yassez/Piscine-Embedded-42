#include <avr/io.h>

#define TOP  1000                    // Timer1 TOP (ICR1) = 100 % duty
#define STEP 2                       // duty step per interrupt (500 steps up, 500 down)

void set_Timer0(void)
{
    // Timer0: CTC mode, prescaler /64 -> 250 kHz, OCR0A = 249 -> 1 kHz interrupt (1 ms)
    TCCR0A = (1 << WGM01);
    TCCR0B = (1 << CS01) | (1 << CS00);
    OCR0A  = 249;
    TIMSK0 |= (1 << OCIE0A);         // enable Compare Match A interrupt
}

void set_Timer1(void)
{
    // Timer1: fast PWM mode 14 (TOP = ICR1), non-inverting on OC1A (PB1)
    TCCR1A = (1 << WGM11) | (1 << COM1A1);
    TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11);   // prescaler /8

    ICR1  = TOP;                     // 16 MHz / 8 / 1001 ~ 2 kHz, no visible flicker
    OCR1A = 0;                       // start at 0 %
}

// TIMER0_COMPA: datasheet vector 15 -> avr-libc __vector_14 (datasheet number - 1)
void __vector_14(void) __attribute__((signal, used, externally_visible));
void __vector_14(void)
{
    static uint16_t duty = 0;        // current duty cycle, kept between calls
    static uint8_t  up   = 1;        // 1 = increasing, 0 = decreasing

    if (up)
    {
        duty += STEP;
        if (duty >= TOP)
        {
            duty = TOP;              // 100 %
            up = 0;
        }
    }
    else
    {
        if (duty <= STEP)
        {
            duty = 0;                // 0 %
            up = 1;
        }
        else
            duty -= STEP;
    }
    OCR1A = duty;                    // new duty cycle (applied at next BOTTOM)
}

int main(void)
{
    DDRB |= (1 << PB1);              // PB1 (OC1A) as output

    set_Timer1();
    set_Timer0();

    SREG |= (1 << SREG_I);           // global interrupt enable (same as sei())

    while (1)
        ;                            // everything is done by the Timer0 interrupt
}