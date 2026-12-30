# stm32-weather-station

Bare-metal weather station on the STM32F401RE (Nucleo-F401RE), written from
scratch without HAL or CMSIS. The STM32 reads the temperature from a BME280
sensor over I2C and shows it on an OLED display. Later an ESP32-C6, connected over UART,
will send the data over Wi-Fi (MQTT).

## What works
- Startup: vector table with weak default handlers, Reset_Handler with
  .data/.bss init, custom linker.ld
- Clock: 84 MHz from the PLL (HSI 16 MHz, M = 16, N = 336, P = 4), 2 flash wait
  states, APB1 at 42 MHz
- GPIO: LED on PA5 (LD2), toggled on every measurement
- SysTick: 1 ms time base from the 84 MHz core clock, used for `delay_ms()` and
  for timing the main loop
- Non-blocking main loop: measures every 2 s and checks the button in between
- I2C1 master (PB8 = SCL, PB9 = SDA, 100 kHz): read and write, polling with
  timeouts and error handling (BERR, ARLO, AF)
- BME280 (0x76): calibration readout, periodic temperature measurement in
  forced mode, fixed-point compensation
- SSD1306 OLED (0x3C, 128x64): framebuffer and 5x7 font, shows the current
  temperature
- User button B1 (PC13): EXTI interrupt, turns the display on and off
- HardFault_Handler: fast LED blink instead of a silent hang

## Layout
| File | Purpose |
|------|---------|
| `linker.ld` | Memory map (512K flash, 96K RAM) |
| `src/startup.c` | Vector table and Reset_Handler |
| `src/main.c` | Application: init, measurement loop, display, interrupt handlers |
| `src/i2c_utils.c`, `inc/i2c_utils.h` | I2C1 read/write driver |
| `inc/stm32f401_regs.h` | Register addresses and bit definitions |
| `inc/bme280_regs.h` | BME280 register map |
| `inc/oled_regs.h` | SSD1306 commands |
| `inc/font5x7.h` | 5x7 font (Adafruit GFX) |

## Build & flash
Requires `arm-none-eabi-gcc` and `stlink-tools`.

```
make          # build blink.elf / blink.bin
make flash    # flash with st-flash
```

Debug: run `st-util` in one terminal, then
`gdb-multiarch blink.elf` and `target extended-remote :4242`.

## Roadmap
- [x] Startup code, GPIO, I2C driver
- [x] BME280 temperature
- [x] OLED display (SSD1306)
- [x] Button interrupt (EXTI)
- [x] SysTick time base, non-blocking main loop
- [x] 84 MHz system clock (PLL)
- [ ] BME280 pressure and humidity
- [ ] UART link to ESP32, MQTT

## References
- RM0368: STM32F401 reference manual
- PM0214: Cortex-M4 programming manual (SysTick, NVIC)
- UM1724: Nucleo-64 user manual
- BME280 datasheet (BST-BME280-DS001)
- SSD1306 datasheet

## Credits
- 5x7 font from [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library), BSD 2-Clause, see `licenses/Adafruit-GFX-LICENSE.txt`
