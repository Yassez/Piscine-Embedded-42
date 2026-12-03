#ifndef UART_WRITE_H
# define UART_WRITE_H

#ifndef F_CPU
# define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>



#define UART_BAUDRATE 115200UL

// double-speed mode: UBRR = F_CPU / (8 * baud) - 1, rounded
#define UBRR_VALUE ((F_CPU + 4UL * UART_BAUDRATE) / (8UL * UART_BAUDRATE) - 1)

void	uart_init(void);
void	uart_tx(char c);

char	uart_rx(void);

#endif