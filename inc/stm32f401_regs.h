#ifndef STM32F401_REGS_H
#define STM32F401_REGS_H

//bases
#define RCC_BASE		0x40023800
#define I2C1_BASE		0x40005400
#define SYSCFG_BASE		0x40013800
#define EXTI_BASE		0x40013C00


#define RCC_AHB1ENR		(*(volatile uint32_t *) (RCC_BASE + 0x30))
#define GPIOA_MODER		(*(volatile uint32_t *) (0x40020000))
#define GPIOA_ODR		(*(volatile uint32_t *) (0x40020000 + 0x14))
//sensor	
#define GPIOB_MODER		(*(volatile uint32_t *) (0x40020400))
#define GPIOB_ODR		(*(volatile uint32_t *) (0x40020400 + 0x14))
#define GPIOB_OTYPER	(*(volatile uint32_t *) (0x40020400 + 0x04))
#define GPIOB_AFRH		(*(volatile uint32_t *) (0x40020400 + 0x24))

//i2c
#define RCC_APB1ENR		(*(volatile uint32_t *) (RCC_BASE + 0x40))
#define I2C1_CR2		(*(volatile uint32_t *) (I2C1_BASE + 0x04))
#define I2C1_CR1		(*(volatile uint32_t *) (I2C1_BASE + 0x00))
#define I2C1_CRR		(*(volatile uint32_t *) (I2C1_BASE + 0x1C))
#define I2C1_SR1		(*(volatile uint32_t *) (I2C1_BASE + 0x14))
#define I2C1_SR2		(*(volatile uint32_t *) (I2C1_BASE + 0x18))
#define I2C1_DR			(*(volatile uint32_t *) (I2C1_BASE + 0x10))
#define I2C1_TRISE		(*(volatile uint32_t *) (I2C1_BASE + 0x20))


//i2c register bits
#define I2C1_SR1_SB		(1u << 0)
#define I2C1_SR1_ADDR	(1u << 1)
#define I2C1_SR1_RXNE	(1u << 6)
#define I2C1_SR1_TXE	(1u << 7)
#define I2C1_SR1_BTF	(1u << 2)

#define I2C1_CR1_ACK	(1u << 10)
#define I2C1_CR1_START	(1u << 8)
#define I2C1_CR1_STOP	(1u << 9)

#define I2C1_SR1_BERR	(1u << 8)
#define I2C1_SR1_ARLO	(1u << 9)
#define I2C1_SR1_AF		(1u << 10)
#define I2C1_SR1_ERR	(I2C1_SR1_BERR | I2C1_SR1_ARLO | I2C1_SR1_AF)

//EXTI
#define RCC_APB2ENR		(*(volatile uint32_t *) (RCC_BASE + 0x44))
#define SYSCFG_EXTICR4	(*(volatile uint32_t *) (SYSCFG_BASE + 0x14))
#define EXTI_FTSR		(*(volatile uint32_t *) (EXTI_BASE + 0x0C))
#define EXTI_IMR		(*(volatile uint32_t *) (EXTI_BASE + 0x00))
#define EXTI_PR			(*(volatile uint32_t *) (EXTI_BASE + 0x14))
#define NVIC_ISER1		(*(volatile uint32_t *) (0xE000E104))

//SysTick timer
#define STK_CTRL		(*(volatile uint32_t *) (0xE000E010))
#define STK_LOAD		(*(volatile uint32_t *) (0xE000E014))
#define STK_VAL			(*(volatile uint32_t *) (0xE000E018))

//flash
#define FLASH_BASE 		0x40023C00
#define FLASH_ACR		(*(volatile uint32_t *) (FLASH_BASE + 0x00))
#define RCC_PLLCFGR		(*(volatile uint32_t *) (RCC_BASE + 0x04))
#define RCC_CR			(*(volatile uint32_t *) (RCC_BASE + 0x00))
#define PLLRDY			(1u << 25)
#define RCC_CFGR		(*(volatile uint32_t *) (RCC_BASE + 0x08))

#endif