#include <avr/io.h>
#include <util/twi.h>
#include <util/delay.h>
#include <stdlib.h>                             // dtostrf() only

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

void uart_printstr(const char *str)
{
    while (*str)
        uart_tx(*str++);
}

// Prints a float with a fixed number of decimals
void print_float(float value, uint8_t decimals)
{
    char buf[12];

    dtostrf(value, 1, decimals, buf);           // width 1 = no padding
    uart_printstr(buf);
}

/* ---------- I2C ---------- */

#define AHT20_ADDR 0x38                         // 7-bit address
#define SLA_W ((AHT20_ADDR << 1) | TW_WRITE)    // 0x70
#define SLA_R ((AHT20_ADDR << 1) | TW_READ)     // 0x71

#define I2C_FREQ      100000UL
#define TWI_PRESCALER 1UL
#define TWBR_VALUE ((F_CPU / I2C_FREQ - 16UL) / (2UL * TWI_PRESCALER))

uint8_t data[7];                                // last frame: status, 5 data bytes, CRC

void i2c_init(void)
{
    TWSR = 0;                                   // prescaler = 1
    TWBR = (uint8_t)TWBR_VALUE;                 // 100 kHz -> ~72
    TWCR = (1 << TWEN);                         // enable the TWI peripheral
}

void i2c_start(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);   // send START
    while (!(TWCR & (1 << TWINT)));
}

void i2c_stop(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);   // send STOP
}

void i2c_write(unsigned char c)
{
    TWDR = c;
    TWCR = (1 << TWINT) | (1 << TWEN);                  // start the transmission
    while (!(TWCR & (1 << TWINT)));
}

// Reads the 7 bytes of a measurement into data[]
void i2c_read(void)
{
    uint8_t i = 0;

    while (i < 7)
    {
        if (i < 6)
            TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);   // ACK
        else
            TWCR = (1 << TWINT) | (1 << TWEN);                 // NACK on the last byte
        while (!(TWCR & (1 << TWINT)));
        data[i] = TWDR;
        i++;
    }
}

int main(void)
{
    float    temp[3] = {0, 0, 0};               // last 3 temperatures
    float    hum[3]  = {0, 0, 0};               // last 3 humidities
    uint8_t  count = 0;                         // valid measurements so far (max 3)
    uint8_t  i;
    uint32_t raw;
    float    sum_t;
    float    sum_h;

    uart_init();
    i2c_init();
    _delay_ms(100);                             // AHT20 power-up time

    while (1)
    {
        // 1) trigger a measurement
        i2c_start();
        i2c_write(SLA_W);
        i2c_write(0xAC);
        i2c_write(0x33);
        i2c_write(0x00);
        i2c_stop();

        // 2) wait for the measurement (datasheet: >= 80 ms)
        _delay_ms(80);

        // 3) read the 7 bytes
        i2c_start();
        i2c_write(SLA_R);
        i2c_read();
        i2c_stop();

        // 4) shift the old values, then store the new ones in the last slot
        temp[0] = temp[1];
        temp[1] = temp[2];
        hum[0]  = hum[1];
        hum[1]  = hum[2];

        raw = ((uint32_t)data[1] << 12) | ((uint32_t)data[2] << 4) | (data[3] >> 4);
        hum[2] = raw * 100.0f / 1048576.0f;                 // humidity in %, 2^20 = 1048576

        raw = ((uint32_t)(data[3] & 0x0F) << 16) | ((uint32_t)data[4] << 8) | data[5];
        temp[2] = raw * 200.0f / 1048576.0f - 50.0f;        // temperature in C

        if (count < 3)
            count++;                            // 1st: avg of 1, 2nd: avg of 2, then 3

        // 5) average of the last 'count' values (the valid ones are at the end)
        sum_t = 0;
        sum_h = 0;
        i = 3 - count;
        while (i < 3)
        {
            sum_t += temp[i];
            sum_h += hum[i];
            i++;
        }

        // 6) display
        uart_printstr("Temperature: ");
        print_float(sum_t / count, 2);          // resolution 0.01 C -> 2 decimals
        uart_printstr("C, Humidity: ");
        print_float(sum_h / count, 1);          // resolution 0.024 % -> rounded up to 0.1 -> 1 decimal
        uart_printstr("%\r\n");

        _delay_ms(1920);                        // ~2 s per cycle
    }
}