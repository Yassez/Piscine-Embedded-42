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

void uart_tx(char c)
{
	while (!(UCSR0A & (1 << UDRE0)));

	UDR0 = c;
}

// ch.20.7.1
char	uart_rx(void)
{
	// Wait until a character has been received by the UART
	while ( !(UCSR0A & (1<<RXC0)))
	;

	// Return the received character from the UART data register
	return (UDR0);
}

int		main()
{
	uart_init();

	// uart_tx('c');
	while(1)
	{
		uart_tx(uart_rx());
	}
}
