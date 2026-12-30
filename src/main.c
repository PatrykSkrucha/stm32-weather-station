#include <stdint.h>

#include "stm32f401_regs.h"
#include "bme280_regs.h"
#include "i2c_utils.h"
#include "oled_regs.h"
#include "font5x7.h"

static volatile uint16_t 	dig_T1;
static volatile int16_t  	dig_T2, dig_T3;

static int32_t				t_fine;
static uint8_t				oled_array[1024];
volatile static uint8_t		button_pressed = 0;
static uint8_t				oled_status = OLED_DISPLAY_ON;
volatile static uint32_t	ticks;

void pll_init(void)
{
	FLASH_ACR |= (2u << 0);
	//M, N, P clean
	RCC_PLLCFGR &= ~(0x7FFF << 0); // N & M
	RCC_PLLCFGR &= ~(3u << 16);
	//M = 16, N = 336, P = 4 -> 84MHz
	RCC_PLLCFGR |= (16u << 0);
	RCC_PLLCFGR |= (336u << 6);
	RCC_PLLCFGR |= (1u << 16);
	RCC_CR |= (1u << 24);
	while (!(RCC_CR & PLLRDY));
	//lowering the speed for i2c(48MHz max):
	RCC_CFGR |= (4u << 10);
	RCC_CFGR |= (1u << 1);
	while (!(RCC_CFGR & (2u << 2)));
}

static void oled_text(uint32_t page, uint32_t col, const char *s)
{
	for (; *s && col + 5 <= 128; s++, col += 6)
		for (uint32_t k = 0; k < 5; k++)
			oled_array[page * 128 + col + k] = font[(uint8_t)*s * 5 + k];
}

int32_t compensate_T(int32_t adc_T)
{
    int32_t var1, var2;
    var1 = ((((adc_T >> 3) - ((int32_t)dig_T1 << 1))) * ((int32_t)dig_T2)) >> 11;
    var2 = (((((adc_T >> 4) - ((int32_t)dig_T1)) * ((adc_T >> 4) - ((int32_t)dig_T1))) >> 12)
            * ((int32_t)dig_T3)) >> 14;
    t_fine = var1 + var2;
    return (t_fine * 5 + 128) >> 8;
}

void HardFault_Handler(void)
{
	while (1)
	{
		GPIOA_ODR ^= (1u << 5);
		for (volatile int i = 0; i < 50000; i++);
	}

}

void EXTI15_10_IRQHandler(void)
{
	EXTI_PR |= (1u << 13);
	GPIOA_ODR ^= (1u << 5);
	button_pressed = 1;
}

static void temp_to_str(int32_t t, char *buf)
{
	uint32_t i = 0;

	if (t < 0)
	{
		buf[i++] = '-';
		t = -t;                      
	}
	int32_t deg  = t / 100;          
	int32_t frac = t % 100;          

	if (deg >= 10)
		buf[i++] = deg / 10 + '0';   
	buf[i++] = deg % 10 + '0';       
	buf[i++] = '.';
	buf[i++] = frac / 10 + '0';      
	buf[i++] = frac % 10 + '0';      
	buf[i] = '\0';                   
}

void SysTick_Handler(void) {ticks++;}

static void delay_ms(uint32_t ms)
{
	uint32_t start = ticks;
	while (ticks - start < ms);
}

int main(void)
{
	pll_init();
	//LED2
	RCC_AHB1ENR |= (1u << 0); //clock enable bus A
	GPIOA_MODER &= ~(3u << 10); //clear PA5 gpio register
	GPIOA_MODER |= (1u << 10); // PA5 output 

	//__asm volatile("udf #0"); HardFault

	RCC_AHB1ENR |= (1u << 2); // clock bus C BUTTON B1
	
	//sensor
	RCC_AHB1ENR |= (1u << 1); //clock enable bus B
	GPIOB_MODER &= ~(3u << 16); //pb8 in bme280
	GPIOB_MODER &= ~(3u << 18); //pb9 in bme280
	GPIOB_MODER |= (2u << 16); //pb8 in bme280
	GPIOB_MODER |= (2u << 18); //pb9 in bme280
	GPIOB_OTYPER |= (1u << 8) | (1u << 9); //open drain output pb8 pb9
	GPIOB_AFRH &= ~((15u << 0) | (15u << 4));
	GPIOB_AFRH |= (4u << 0) | (4u << 4);

	//i2c
	RCC_APB1ENR |= (1u << 21); //clock on
	I2C1_CR2 &= ~(0x3Fu << 0); //freq clean
	I2C1_CR2 |= (42u << 0); //frequency 16 MHz
	I2C1_CRR &= ~(0xFFFu << 0);
	I2C1_CRR |= (210u << 0); //speed
	I2C1_TRISE &= ~(0x3Fu << 0);
	I2C1_TRISE |= (43u << 0); //rise time
	I2C1_CR1 |= (1u << 0); //Peripheral enable

	//exti
	RCC_APB2ENR |= (1u << 14); //syscfn clock
	SYSCFG_EXTICR4 &= ~(0xFu << 4);
	SYSCFG_EXTICR4 |= (2u << 4);
	EXTI_FTSR |= (1u << 13);
	EXTI_IMR |= (1u << 13);
	NVIC_ISER1 = (1u << 8);

	//SysTick
	STK_LOAD = 84000 - 1u;
	STK_VAL = 0;
	STK_CTRL |= (0x7 << 0);

	uint8_t calib[6];
	i2c_master_read(BME280_BUS_ADDR, BME280_CALIB, calib, 6);
	
	dig_T1 = (uint16_t)(calib[1] << 8 | calib[0]);
	dig_T2 = (int16_t)(calib[3] << 8 | calib[2]);
	dig_T3 = (int16_t)(calib[5] << 8 | calib[4]);

	uint8_t cmd = BME280_FORCED_MODE;

	//OLED
	uint8_t oled_cmd[] = {OLED_CHARGE_PUMP, OLED_CHARGE_PUMP_ON,
	                      OLED_ADDR_MODE, OLED_CTRL_CMD, 
	                      OLED_SET_COLUMNS, 0, 127,
	                      OLED_SET_PAGES, 0, 7,
	                      OLED_SEGMENT_REMAP, OLED_COM_SCAN_DIRECTION, OLED_SHOW_RAM};
	i2c_master_write(OLED_BUS_ADDR, OLED_CTRL_CMD, oled_cmd, sizeof(oled_cmd));
	i2c_master_write(OLED_BUS_ADDR, OLED_CTRL_DATA, oled_array, sizeof(oled_array));

	uint8_t on = OLED_DISPLAY_ON;
	i2c_master_write(OLED_BUS_ADDR, OLED_CTRL_CMD, &on, 1);
	uint32_t last_measure = ticks - 2000;
	while (1)
	{
		if (ticks - last_measure >= 2000)
		{
			last_measure = ticks;
			uint8_t temp[3];
			i2c_master_write(BME280_BUS_ADDR, BME280_MODE, &cmd, 1);
			delay_ms(10);
			i2c_master_read(BME280_BUS_ADDR, BME280_TEMP, temp, 3);
			int32_t adc_T = ((int32_t)temp[0] << 12) | ((int32_t)temp[1] << 4) | (temp[2] >> 4);
			volatile int32_t compensatie = compensate_T(adc_T);
			char buf[8];
			temp_to_str(compensatie, buf);
			oled_text(3, 46, buf);
			i2c_master_write(OLED_BUS_ADDR, OLED_CTRL_DATA, oled_array, sizeof(oled_array));
			GPIOA_ODR ^= (1u << 5);
		}
		if (button_pressed)
		{
			oled_status ^= 1u;       // AF <-> AE
			i2c_master_write(OLED_BUS_ADDR, OLED_CTRL_CMD, &oled_status, 1);
			delay_ms(30);
			button_pressed = 0;
		}
	}
}