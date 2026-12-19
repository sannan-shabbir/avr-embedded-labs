# Builds every lab for the ATmega16 with avr-gcc (sudo apt install gcc-avr avr-libc).
MCU   ?= atmega16
F_CPU ?= 1000000UL
FLAGS  = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall
OUT    = build
ELF    = $(OUT)/adc-range-router.elf $(OUT)/int0-counter.elf $(OUT)/adc-pwm-dimmer.elf \
         $(OUT)/spi-master.elf $(OUT)/spi-slave.elf $(OUT)/adc-over-spi.elf

all: $(ELF)
	@avr-size $(ELF)

$(OUT):
	mkdir -p $(OUT)
# Kept as written in 2022: ADC_CALC is used before it is declared, which newer
# GCC versions reject unless the file is compiled as C89 (gnu89).
$(OUT)/adc-range-router.elf: adc-range-router/main.c | $(OUT)
	avr-gcc $(FLAGS) -std=gnu89 -o $@ $<
$(OUT)/int0-counter.elf: int0-counter/main.cpp | $(OUT)
	avr-g++ $(FLAGS) -o $@ $<
$(OUT)/adc-pwm-dimmer.elf: adc-pwm-dimmer/main.c | $(OUT)
	avr-gcc $(FLAGS) -o $@ $<
$(OUT)/spi-master.elf: spi-master-slave/master.c | $(OUT)
	avr-gcc $(FLAGS) -o $@ $<
$(OUT)/spi-slave.elf: spi-master-slave/slave.c | $(OUT)
	avr-gcc $(FLAGS) -o $@ $<
$(OUT)/adc-over-spi.elf: adc-over-spi/main.c | $(OUT)
	avr-gcc $(FLAGS) -o $@ $<

clean:
	rm -rf $(OUT)
.PHONY: all clean
