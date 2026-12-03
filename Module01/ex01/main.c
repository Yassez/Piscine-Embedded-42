// 15 TIMER0 && 16 TIMER1

// n -> which timer

// TCCRnA / TCCRnB = timer configuration
// OCRnA = Output Compare Register A
// OCRnB = Output Compare Register B

// To configure a Timer, you need to:
// - Set WGMn2:0 -> select the timer mode
//   (Normal, CTC, Fast PWM, etc.)
//   These bits are split between TCCRnA and TCCRnB.
//
// - Set COMnA1:0 -> define what happens to OCnA on a Compare Match.
//   In our case, COM1A0 toggles OC1A on Compare Match.
//
// - Set CSn2:0 -> select the clock source / prescaler.
//
// - Set OCRnA -> value used for the Compare Match.
//   In CTC mode, OCR1A defines TOP.
//   When TCNT1 reaches OCR1A, a Compare Match occurs
//   and TCNT1 is cleared to 0.

#include <avr/io.h>

int main(void)
{
    DDRB |= (1 << PB1);          // PB1 (= OC1A) in output (src = shematic)

    TCCR1A = (1 << COM1A0);      // COM1A1:0 = 01 : toggle OC1A on match
    TCCR1B = (1 << WGM12)        // CTC, TOP = OCR1A
           | (1 << CS12);        // prescaler = /256

    OCR1A = 31249;               // 500 ms at 16 MHz

    while (1)
    {
    }
}