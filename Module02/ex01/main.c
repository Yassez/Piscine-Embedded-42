#include  "uart_write.h"

// ch.20
// TXEN0  -> active l'emission
// RXEN0  -> active la reception
// UDRE0  -> UDR0 est pret a recevoir une nouvelle donnee
// RXC0   -> une donnee a ete recue
// UCSZ01/UCSZ00 -> nombre de bits de donnees

// P 185 exemple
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

// P 189
void	uart_printstr(const char* str)
{
	int i = 0;
	// repeat till end of str
	while (str && str[i])
	{
		// Wait until the UART data register is ready for a new character
		while (!(UCSR0A & (1 << UDRE0)));
		UDR0 = str[i]; // send char
		i++;
	}

}

// chap 12 -> interrupt

// Handler du vecteur 11 (TIMER1_COMPA), ecrit a la main sans ISR()
void __vector_11(void) __attribute__((signal, used, externally_visible));
void __vector_11(void)
{
    uart_printstr("Hello World!\r\n");
}

int main(void)
{
    uart_init();

    TCCR1A = 0;
    TCCR1B = (1 << WGM12)                       // CTC, TOP = OCR1A
           | (1 << CS12) | (1 << CS10);         // prescaler /1024

    OCR1A = 31249;                              // (31249 + 1) / 15625 = 2 s
    TIMSK1 |= (1 << OCIE1A);                    // interruption Compare Match A

    SREG |= (1 << SREG_I);                      // active les interruptions (equivalent de sei)

    while (1)
    {
    }
}
