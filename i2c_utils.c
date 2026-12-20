#include <stdint.h>
#include "stm32f401_regs.h"

static int timeout_flag(uint32_t bit)
{
	uint32_t counter = 100000;
	while (!(I2C1_SR1 & bit))
	{
		if (I2C1_SR1 & I2C1_SR1_ERR)
		{
			I2C1_SR1 &= ~(I2C1_SR1_ERR);
			return (1);
		}
		if (--counter == 0)
			return (1);
	}
	return (0);
}

int i2c_master_write(uint8_t dev_addr, uint8_t reg, uint8_t *buf, uint32_t len)
{
	if (len == 0)
		return (1);
	I2C1_CR1 |= I2C1_CR1_START;
	if (timeout_flag(I2C1_SR1_SB))
	{
		I2C1_CR1 |= I2C1_CR1_STOP;
		return (1);
	}
	I2C1_DR = dev_addr << 1;
	if (timeout_flag(I2C1_SR1_ADDR))
	{
		I2C1_CR1 |= I2C1_CR1_STOP;
		return (1);
	}
	(void)I2C1_SR1;
	(void)I2C1_SR2;
	I2C1_DR = reg;
	if (timeout_flag(I2C1_SR1_TXE))
	{
		I2C1_CR1 |= I2C1_CR1_STOP;
		return (1);
	}
	for (uint32_t i = 0; i < len; i++) 
	{
		I2C1_DR = buf[i];
		if (i == len - 1)
		{
			if (timeout_flag(I2C1_SR1_BTF))
			{
				I2C1_CR1 |= I2C1_CR1_STOP;
				return (1);
			}
			I2C1_CR1 |= I2C1_CR1_STOP;
		}
		else if (timeout_flag(I2C1_SR1_TXE))
		{
			I2C1_CR1 |= I2C1_CR1_STOP;
			return (1);
		}
	}
	return (0);
}

int i2c_master_read(uint8_t dev_addr,uint8_t reg,uint8_t *buf,uint32_t len)
{
	I2C1_CR1 |= I2C1_CR1_START;
	if (timeout_flag(I2C1_SR1_SB))
	{
		I2C1_CR1 |= I2C1_CR1_STOP;
		return (1);
	}
	I2C1_DR = dev_addr << 1;
	if (timeout_flag(I2C1_SR1_ADDR))
	{
		I2C1_CR1 |= I2C1_CR1_STOP;
		return (1);
	}
	(void)I2C1_SR1;
	(void)I2C1_SR2;
	I2C1_DR = reg;
	if (timeout_flag(I2C1_SR1_BTF))
	{
		I2C1_CR1 |= I2C1_CR1_STOP;
		return (1);
	}
	I2C1_CR1 |= I2C1_CR1_START;
	if (timeout_flag(I2C1_SR1_SB))
	{
		I2C1_CR1 |= I2C1_CR1_STOP;
		return (1);
	}
	I2C1_DR = (dev_addr << 1) | 1;
	if (timeout_flag(I2C1_SR1_ADDR))
	{
		I2C1_CR1 |= I2C1_CR1_STOP;
		return (1);
	}
	if (len == 1)
	{
		I2C1_CR1 &= ~(I2C1_CR1_ACK);
		(void)I2C1_SR1;
		(void)I2C1_SR2;
		I2C1_CR1 |= I2C1_CR1_STOP;
	}
	else
	{
		I2C1_CR1 |= (I2C1_CR1_ACK);
		(void)I2C1_SR1;
		(void)I2C1_SR2;
	}
	for (uint32_t i = 0; i < len; i++) 
	{
		if (timeout_flag(I2C1_SR1_RXNE))
		{
			I2C1_CR1 &= ~(I2C1_CR1_ACK);
			I2C1_CR1 |= I2C1_CR1_STOP;
			return (1);
		}
		if (len > 1 && i == len - 2)
		{
			I2C1_CR1 &= ~(I2C1_CR1_ACK);
			I2C1_CR1 |= I2C1_CR1_STOP;
		}
		buf[i] = I2C1_DR;
	}

	return (0);
}