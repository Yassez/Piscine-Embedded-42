#include "uart_write.h"

// ch.20

void uart_init(void)
{
    UBRR0H = (uint8_t)(UBRR_VALUE >> 8);                         // bauds
    UBRR0L = (uint8_t)UBRR_VALUE;

    UCSR0A = (1 << U2X0);                                        // 2x speed

    UCSR0B = (1 << TXEN0) | (1 << RXEN0) | (1 << RXCIE0);        // TX, RX, interruption RX

    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);                      // 8N1
}

void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = c;
}

// chap 12 ->interuption

// Vecteur (19 - 1) 18 = USART_RX (RX Complete)
void __vector_18(void) __attribute__((signal, used, externally_visible));
void __vector_18(void)
{
    char c = UDR0;  // reading UDR0 clears the RXC0 flag

    if (c >= 'a' && c <= 'z') // min to MAJ
        c -= 32;
    else if (c >= 'A' && c <= 'Z') // MAJ to min
        c += 32;

    uart_tx(c); // send
}

int main(void)
{
    uart_init();
    SREG |= (1 << SREG_I);
	// uart_tx('r');
    while (1)
        ;
}