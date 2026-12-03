NAME = setup

CC = avr-gcc # compilateur
OBJCOPY = avr-objcopy # type obj created
AVRDUDE = avrdude # logiciel for the data transfert

MCU = atmega328p
F_CPU = 16000000UL # frequence

PROGRAMMER = arduino
PORT = /dev/ttyUSB0
BAUD = 115200 # transfert speeds

CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os

all: hex flash

hex: main.bin
	$(OBJCOPY) -O ihex main.bin main.hex

main.bin: main.c
	$(CC) $(CFLAGS) -o main.bin main.c

flash: main.hex
	$(AVRDUDE) -F -V -c $(PROGRAMMER) -p $(MCU) -P $(PORT) -b $(BAUD) -U flash:w:main.hex:i

clean:
	rm -f main.hex main.bin

.PHONY: all hex flash clean