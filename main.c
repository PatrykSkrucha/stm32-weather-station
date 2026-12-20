#include <stdint.h>

#include "stm32f401_regs.h"
#include "bme280_regs.h"
#include "i2c_utils.h"

static volatile uint16_t dig_T1;
static volatile int16_t  dig_T2, dig_T3;

//static int32_t t_fine;


int main(void)
{
	RCC_AHB1 |= (1u << 0); //clock enable bus A
	GPIOA_MODER &= ~(3u << 10); //clear PA5 gpio register
	GPIOA_MODER |= (1u << 10); // PA5 output 

	//sensor
	RCC_AHB1 |= (1u << 1); //clock enable bus B
	GPIOB_MODER &= ~(3u << 16); //pb8 in bme280
	GPIOB_MODER &= ~(3u << 18); //pb9 in bme280
	GPIOB_MODER |= (2u << 16); //pb8 in bme280
	GPIOB_MODER |= (2u << 18); //pb9 in bme280
	GPIOB_OTYPER |= (1u << 8) | (1u << 9); //open drain output pb8 pb9
	GPIOB_AFRH &= ~((15u << 0) | (15u << 4));
	GPIOB_AFRH |= (4u << 0) | (4u << 4);

	//i2c
	RCC_APB1 |= (1u << 21); //clock on
	I2C1_CR2 &= ~(0x3Fu << 0); //freq clean
	I2C1_CR2 |= (16u << 0); //frequency 16 MHz
	I2C1_CRR &= ~(0xFFFu << 0);
	I2C1_CRR |= (80u << 0); //speed
	I2C1_TRISE &= ~(0x3F << 0);
	I2C1_TRISE |= (17 << 0); //rise time
	I2C1_CR1 |= (1 << 0); //Peripheral enable


	uint8_t chip_id = 0;
	i2c_master_read(BME280_BUS_ADDR, BME280_REG_ID, &chip_id, 1);
	//if (chip_id == BME280_CHIP_ID)




	uint8_t calib[6];
	i2c_master_read(BME280_BUS_ADDR, BME280_CALIB, calib, 6);
	
	dig_T1 = (uint16_t)(calib[1] << 8 | calib[0]);
	dig_T2 = (int16_t)(calib[3] << 8 | calib[2]);
	dig_T3 = (int16_t)(calib[5] << 8 | calib[4]);

	uint8_t cmd = 0x27;
	i2c_master_write(BME280_BUS_ADDR, BME280_MODE, &cmd, 1);
	uint8_t control = 0;
	i2c_master_read(BME280_BUS_ADDR, BME280_MODE, &control, 1);
	if (control == cmd)
	{
		while (1)
		{
			GPIOA_ODR ^= (1u << 5);
			for (volatile int i = 0; i<500000; i++);
		}
	}

	while(1);
}