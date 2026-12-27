CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
CFLAGS = -mcpu=cortex-m4 -mthumb -nostdlib -g -O0 -Wall -fno-tree-loop-distribute-patterns -Iinc
NAME    = blink
INC_DIR = inc
HEADERS = $(addprefix $(INC_DIR)/, stm32f401_regs.h bme280_regs.h i2c_utils.h oled_regs.h)
SRC_DIR = src
SRC = main.c startup.c i2c_utils.c
OBJ_DIR = obj
OBJS = $(addprefix $(OBJ_DIR)/, $(SRC:.c=.o))

all: $(NAME).bin

$(NAME).elf: $(OBJS) linker.ld
	$(CC) $(CFLAGS) -T linker.ld $(OBJS) -o $@

$(NAME).bin: $(NAME).elf
	$(OBJCOPY) -O binary $< $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $@

flash: $(NAME).bin
	st-flash write $< 0x08000000

clean:
	rm -rf $(NAME).elf $(NAME).bin $(OBJ_DIR)

re: clean all

.PHONY: all flash clean re