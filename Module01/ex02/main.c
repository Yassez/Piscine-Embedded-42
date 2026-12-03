// 15.7.3 Fast PWM Mode
// We use Fast PWM mode.
// WGM13:0 = 1110 -> Fast PWM, TOP = ICR1

// OCR1A is the Compare Match register for channel A.
// ICR1 defines TOP, therefore it defines the PWM period/frequency.

// Duty Cycle:
// In Fast PWM mode 14, non-inverting mode:
// DC = OCR1A / ICR1 × 100

#include <avr/io.h>

int main(void)
{
    DDRB |= (1 << PB1);          // PB1 (= OC1A)

    // Fast PWM mode 14: WGM13:0 = 1110
    // TOP = ICR1
    // Non-inverting PWM on OC1A: COM1A1:0 = 10
    TCCR1A = (1 << WGM11) | (1 << COM1A1);

    TCCR1B = (1 << WGM13) | (1 << WGM12)
           | (1 << CS12);       // prescaler = /256

    // Frequency = 1 Hz
    ICR1 = 62499;

    // Duty cycle = 10 %
    OCR1A = 6250;

    while (1)
    {
    }
}