#include <stdint.h>

#include "stm32f401_regs.h"
#include "bme280_regs.h"
#include "i2c_utils.h"

static volatile uint16_t dig_T1;
static volatile int16_t  dig_T2, dig_T3;

static int32_t t_fine;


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
}

int main(void)
{
	RCC_AHB1ENR |= (1u << 0); //clock enable bus A
	GPIOA_MODER &= ~(3u << 10); //clear PA5 gpio register
	GPIOA_MODER |= (1u << 10); // PA5 output 

	//__asm volatile("udf #0"); HardFault

	RCC_AHB1ENR |= (1u << 2); // clock bus C
	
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
	I2C1_CR2 |= (16u << 0); //frequency 16 MHz
	I2C1_CRR &= ~(0xFFFu << 0);
	I2C1_CRR |= (80u << 0); //speed
	I2C1_TRISE &= ~(0x3Fu << 0);
	I2C1_TRISE |= (17u << 0); //rise time
	I2C1_CR1 |= (1u << 0); //Peripheral enable

	//exti
	RCC_APB2ENR |= (1u << 14); //syscfn clock
	SYSCFG_EXTICR4 &= ~(0xFu << 4);
	SYSCFG_EXTICR4 |= (2u << 4);
	EXTI_FTSR |= (1u << 13);
	EXTI_IMR |= (1u << 13);
	NVIC_ISER1 = (1u << 8);

	uint8_t chip_id = 0;
	i2c_master_read(BME280_BUS_ADDR, BME280_REG_ID, &chip_id, 1);
	//if (chip_id == BME280_CHIP_ID)




	uint8_t calib[6];
	i2c_master_read(BME280_BUS_ADDR, BME280_CALIB, calib, 6);
	
	dig_T1 = (uint16_t)(calib[1] << 8 | calib[0]);
	dig_T2 = (int16_t)(calib[3] << 8 | calib[2]);
	dig_T3 = (int16_t)(calib[5] << 8 | calib[4]);

	uint8_t cmd = BME280_FORCED_MODE;
	while (1)
	{
		uint8_t temp[3];
		i2c_master_write(BME280_BUS_ADDR, BME280_MODE, &cmd, 1);
		for (volatile int i = 0; i < 16000; i++);
		i2c_master_read(BME280_BUS_ADDR, BME280_TEMP, temp, 3);
		int32_t adc_T = ((int32_t)temp[0] << 12) | ((int32_t)temp[1] << 4) | (temp[2] >> 4);
		volatile int32_t compensatie = compensate_T(adc_T);
		GPIOA_ODR ^= (1u << 5);
		for (volatile int i = 0; i < 3200000; i++);
	}
}