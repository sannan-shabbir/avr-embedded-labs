# AVR embedded labs (ATmega16, 2022)

Register-level C programs I wrote for the ATmega16 in the microcontrollers labs of my mechatronics degree at NUST (March to May 2022, Atmel Studio 7). No Arduino layer: every peripheral is configured directly through its registers.

![build](https://github.com/sannan-shabbir/avr-embedded-labs/actions/workflows/build.yml/badge.svg)

**Status: complete (2022 coursework, archived as written).** Six programs covering the ATmega16's ADC, external and ADC interrupts, Timer0 PWM and SPI, including a two-microcontroller SPI link. All six build for the ATmega16 in CI; the original lab hardware is not part of this repository.

| Folder | What it does | Peripherals |
|---|---|---|
| `adc-range-router` | Reads ADC channel 0 (8-bit, left-adjusted) and routes the value to port B, C or D depending on whether it is below 99, below 199 or above. | ADC, GPIO |
| `int0-counter` | Increments a counter in the INT0 interrupt and shows it on port A. | External interrupt, ISR |
| `adc-pwm-dimmer` | Sets the Timer0 fast PWM duty cycle from the ADC reading inside the ADC-complete interrupt, so the PWM output follows the analog input. | ADC interrupt, Timer0 PWM |
| `spi-master-slave` | Two ATmega16s on an SPI bus: the master sends a byte, the slave answers with its own, and each shows what it received on port A. | SPI master and slave |
| `adc-over-spi` | Samples ADC channel 1 and sends each result over SPI from the ADC interrupt, combining the two previous labs. | ADC interrupt, SPI master |

## Build

```sh
sudo apt install gcc-avr avr-libc
make            # builds all six programs for the ATmega16 into build/
```

GitHub Actions builds everything on every push. Each program is under 200 bytes of flash.

## Code review, 2026

The code is kept exactly as written in 2022. Looking at it again:

- `int0-counter`: the counter shared with the ISR should be `volatile`, otherwise the compiler may keep it in a register in the main loop. The sense bits written (`ISC11`, `ISC10`) belong to INT1, so INT0 stays in its default low-level mode and keeps firing while the pin is held low; it should set `ISC01`/`ISC00` for edge counting.
- `adc-range-router`: `ADC_CALC` is called before it is declared; a prototype at the top fixes it. Newer GCC versions treat this as an error, so the Makefile builds this one file as C89 (`-std=gnu89`) to keep the 2022 code unchanged.
- `adc-over-spi`: the ISR waits for the SPI transfer to finish, which blocks other interrupts; and `DDRB = 0xFF` after the SPI setup also turns MISO into an output.
- Raw binary constants such as `ADCSRA = 0b10001101` work, but named bits (`(1<<ADEN)|(1<<ADIE)|...`) are easier to review.
