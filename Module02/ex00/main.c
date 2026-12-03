#include  "uart_write.h"

// ch.20
// TXEN0  -> active l'emission
// RXEN0  -> active la reception
// UDRE0  -> UDR0 est pret a recevoir une nouvelle donnee
// RXC0   -> une donnee a ete recue
// UCSZ01/UCSZ00 -> nombre de bits de donnees

// P 185 exemple
void uart_init(void)
{
	// UART must be 115200 8N1:
// 	UBRR0 = 8; ->7.5...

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


void uart_tx(char c)
{
	// Wait until the UART data register is ready for a new character
	while (!(UCSR0A & (1 << UDRE0)));

	// Write the character to the UART data register to start transmission
	UDR0 = c;
}



int main()
{
	uart_init();
	while (1)
	{
		uart_tx('Z');
		_delay_ms(1000); // 1Hz
	}
}
