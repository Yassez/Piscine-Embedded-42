#include <avr/io.h>
#include <util/twi.h>
#include <util/delay.h>

#ifndef F_CPU
# define F_CPU 16000000UL
#endif

// src : chap 22

/* ---------- UART ---------- */

#define UART_BAUDRATE 115200UL
#define UBRR_VALUE ((F_CPU + 4UL * UART_BAUDRATE) / (8UL * UART_BAUDRATE) - 1)

void uart_init(void)
{
    UBRR0H = (uint8_t)(UBRR_VALUE >> 8);
    UBRR0L = (uint8_t)UBRR_VALUE;
    UCSR0A = (1 << U2X0);                       // double speed
    UCSR0B = (1 << TXEN0);                      // TX only
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);     // 8N1
}

void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0)));           // wait until TX buffer is empty
    UDR0 = c;
}

// Prints one byte as 2 hex digits followed by a space
void print_hex_value(char c)
{
    const char hex[] = "0123456789ABCDEF";

    uart_tx(hex[((uint8_t)c) >> 4]);            // high
    uart_tx(hex[((uint8_t)c) & 0x0F]);          // low
    uart_tx(' ');
}

/* ---------- I2C ---------- */

// TWBR	Définit la fréquence d'horloge SCL en mode maître.
// TWSR	Contient le statut de la communication et le préscaler.
// TWCR	Contrôle le périphérique TWI : START, STOP, activation, acquittement.
// TWDR	Contient l'octet de données ou l'adresse transmise/reçue.
// TWAR	Définit l'adresse propre du microcontrôleur en mode esclave.

#define AHT20_ADDR 0x38                         // 7-bit address
#define SLA_W ((AHT20_ADDR << 1) | TW_WRITE)    // 0x70
#define SLA_R ((AHT20_ADDR << 1) | TW_READ)     // 0x71

#define I2C_FREQ      100000UL
#define TWI_PRESCALER 1UL
// SCL = F_CPU / (16 + 2 * TWBR * prescaler)  ->  TWBR = (F_CPU / SCL - 16) / (2 * prescaler) = 72
#define TWBR_VALUE ((F_CPU / I2C_FREQ - 16UL) / (2UL * TWI_PRESCALER))

void i2c_init(void)
{
    TWSR = 0;                                   // prescaler = 1
    TWBR = (uint8_t)TWBR_VALUE;                 // 100 kHz
    TWCR = (1 << TWEN);                         // enable the TWI peripheral
}

void i2c_start(void)
{
    // Send START
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));

    // Print START status
    print_hex_value(TWSR & 0xF8);
    uart_tx('\r');
    uart_tx('\n');

    // Send AHT20 address
    TWDR = SLA_W;
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));

    // Print address transmission status
    print_hex_value(TWSR & 0xF8);
    uart_tx('\r');
    uart_tx('\n');
}

void i2c_stop(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);   // send STOP
}

int main(void)
{
    uart_init();
    i2c_init();
	i2c_start();
	i2c_stop();

    while (1)
	{};
}