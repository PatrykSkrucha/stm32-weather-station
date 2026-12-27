# stm32-weather-station

Bare-metal weather station on the STM32F401RE (Nucleo-F401RE), written from
scratch without HAL or CMSIS. The STM32 reads a BME280 sensor over I2C and
shows the results on an OLED display. Later an ESP32-C6, connected over UART,
will send the data over Wi-Fi (MQTT).

## What works
- Startup: vector table, Reset_Handler with .data/.bss init, custom linker.ld
- GPIO: LED on PA5 (LD2), blink loop
- I2C1 master (PB8 = SCL, PB9 = SDA, 100 kHz): read and write, polling with
  timeouts and error handling (BERR, ARLO, AF)
- BME280: chip ID (0x60), calibration readout, writing ctrl_meas

## In progress
- BME280 temperature readout (0xFA) and compensation

## Layout
| File | Purpose |
|------|---------|
| `linker.ld` | Memory map (512K flash, 96K RAM) |
| `startup.c` | Vector table and Reset_Handler |
| `stm32f401_regs.h` | Register addresses and bit definitions |
| `i2c_utils.c/.h` | I2C1 read/write driver |
| `bme280.h` | BME280 register map |
| `main.c` | Application |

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
- [ ] BME280 temperature, pressure, humidity
- [ ] OLED display (SSD1306)
- [ ] UART link to ESP32, MQTT

## References
- RM0368: STM32F401 reference manual
- UM1724: Nucleo-64 user manual
- BME280 datasheet (BST-BME280-DS001)

## Credits
- 5x7 font from [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library), BSD 2-Clause, see `licenses/Adafruit-GFX-LICENSE.txt`