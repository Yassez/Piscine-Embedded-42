# Piscine-Embedded-42

This folder contains all the modules I completed during the embedded systems bootcamp ("piscine embarquée").

All projects are written in C for the **ATmega328P** microcontroller (the AVR chip found on the Arduino Uno). They are built without the Arduino framework, working directly with the microcontroller's registers and peripherals, and flashed using `avr-gcc` and `avrdude`.

Each module covers a different aspect of low-level embedded programming on the ATmega328P, such as GPIO, timers, interrupts, ADC, UART, I2C/TWI, SPI, and more.

## Structure

Each subfolder corresponds to one module and contains its own source code, Makefile, and exercises.

## Requirements

- ATmega328P (Arduino Uno or compatible board)
- `avr-gcc`, `avr-libc`, `avrdude`
- `make`
