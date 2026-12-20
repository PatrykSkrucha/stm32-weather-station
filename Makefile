CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
CFLAGS = -mcpu=cortex-m4 -mthumb -nostdlib -g -O2 -Wall -fno-tree-loop-distribute-patterns
NAME    = blink
HEADERS = stm32f401_regs.h bme280_regs.h i2c_utils.h

all: $(NAME).bin

$(NAME).elf: main.c startup.c i2c_utils.c linker.ld $(HEADERS)
	$(CC) $(CFLAGS) -T linker.ld main.c startup.c i2c_utils.c -o $@

$(NAME).bin: $(NAME).elf
	$(OBJCOPY) -O binary $< $@

flash: $(NAME).bin
	st-flash write $< 0x08000000

clean:
	rm -f $(NAME).elf $(NAME).bin

.PHONY: all flash clean