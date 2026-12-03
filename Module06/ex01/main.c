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
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);   // send START
    while (!(TWCR & (1 << TWINT)));                     // wait until it is sent
}

void i2c_stop(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);   // send STOP
}

// Sends the content of TWDR (address or data byte)
void i2c_write(unsigned char data)
{
    TWDR = data;                                        // load the byte
    TWCR = (1 << TWINT) | (1 << TWEN);                  // start the transmission
    while (!(TWCR & (1 << TWINT)));                     // wait until it is sent
}

// Reads the 7 bytes of a measurement and prints each TWDR content
void i2c_read(void)
{
    uint8_t i = 0;

    while (i < 7)
    {
        if (i < 6)
            TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);   // receive, answer ACK
        else
            TWCR = (1 << TWINT) | (1 << TWEN);                 // last byte: answer NACK
        while (!(TWCR & (1 << TWINT)));                        // wait for the byte
        print_hex_value(TWDR);                                 // print it unmodified
        i++;
    }
    uart_tx('\r');
    uart_tx('\n');
}

int main(void)
{
    uart_init();
    i2c_init();
    _delay_ms(100);                             // AHT20 power-up time (>= 40 ms)

    while (1)
    {
        // 1) trigger a measurement: 0xAC 0x33 0x00
        i2c_start();
        i2c_write(SLA_W);
        i2c_write(0xAC);
        i2c_write(0x33);
        i2c_write(0x00);
        i2c_stop();

        // 2) wait for the measurement (datasheet: >= 80 ms)
        _delay_ms(80);

        // 3) read the 7 bytes: status, 5 data bytes, CRC
        i2c_start();
        i2c_write(SLA_R);                       // expected status 0x40 (SLA+R ACK)
        i2c_read();
        i2c_stop();

        // 4) wait before the next measurement
        _delay_ms(2000);
    }
}