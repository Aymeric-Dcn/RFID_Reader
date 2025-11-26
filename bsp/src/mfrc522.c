/*
 * s25fl064l.c
 *
 *  Created on: 5 déc. 2021
 *      Author: Aymeric
 */

#include "mfrc522.h"


static uint8_t SPI_SendByte(uint8_t byte);


void BSP_MFRC522_IO_Init()
{
	// MFRC522_NSS  	-> PB8
	// MFRC522_RESET	-> PB9
	// MFRC522_INT		-> PB10

	// Enable GPIOB
	RCC->AHBENR |= RCC_AHBENR_GPIOBEN;

	// Default state (high)
	GPIOB->BSRR = GPIO_BSRR_BS_8;			// CS Pin
	GPIOB->BSRR = GPIO_BSRR_BS_9;			// Reset Pin

	// Configure the NSS pin (PB8)
	GPIOB->MODER  &= ~(GPIO_MODER_MODER8);	// PB8 as output
	GPIOB->MODER  |=   0x01 <<16U;
	GPIOB->OTYPER &= ~(GPIO_OTYPER_OT_8);	// Push-pull
	GPIOB->PUPDR  &= ~(GPIO_PUPDR_PUPDR8);	// No Pull resistor
	GPIOB->OSPEEDR |= 0x03 <<16U;			// High-speed

	// Configure the RESET pin (PB9)
	GPIOB->MODER  &= ~(GPIO_MODER_MODER9);	// PA8 as output
	GPIOB->MODER  |=   0x01 <<18U;
	GPIOB->OTYPER &= ~(GPIO_OTYPER_OT_9);	// Push-pull
	GPIOB->PUPDR  &= ~(GPIO_PUPDR_PUPDR9);	// No Pull resistor
	GPIOB->OSPEEDR |= 0x03 <<18U;			// High-speed

	// Default state (high)
	GPIOB->BSRR = GPIO_BSRR_BS_8;			// CS Pin
	GPIOB->BSRR = GPIO_BSRR_BS_9;			// Reset Pin

	// Configure the INT pin (PB10)
	GPIOB->MODER  &= ~(GPIO_MODER_MODER10);	// PB10 as input
	GPIOB->MODER  |=   0x00 <<20U;
	GPIOB->PUPDR  &= ~(GPIO_PUPDR_PUPDR10);	// No Pull resistor
}


/*
 * BSP_S25FL064L_SPI_Init()
 *
 * SPI1_SCK		-> PB3 (AF0)
 * SPI1_MISO	-> PB4 (AF0)
 * SPI1_MOSI	-> PB5 (AF0)
 */

void BSP_MFRC522_SPI_Init()
{
	// Enable GPIOB
	RCC->AHBENR |= RCC_AHBENR_GPIOBEN;

	// Configure PB3, PB4, PB5 as AF mode
	GPIOB->MODER &= ~(GPIO_MODER_MODER3_Msk | GPIO_MODER_MODER4_Msk | GPIO_MODER_MODER5_Msk);
	GPIOB->MODER |= (0x02 <<GPIO_MODER_MODER3_Pos) |(0x02 <<GPIO_MODER_MODER4_Pos) |(0x02 <<GPIO_MODER_MODER5_Pos);

	// Set to Very High-Speed
	GPIOB->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEEDR3_Msk | GPIO_OSPEEDR_OSPEEDR4_Msk | GPIO_OSPEEDR_OSPEEDR5_Msk);
	GPIOB->OSPEEDR |=  (0x03 <<6U) | (0x03 <<8U) | (0x03 <<10U);

	// No pull resistor
	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPDR3_Msk | GPIO_PUPDR_PUPDR4_Msk | GPIO_PUPDR_PUPDR5_Msk);

	// Connect to SPI1 (AF5)
	GPIOB->AFR[0] &= ~(0x00FFF000);
	GPIOB->AFR[0] |=  (0x00000000);

	// Enable SPI1 Clock
	RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;

	// Configure SPI
	// Default config -> Full-duplex, no CRC, MSB first,...
	SPI1->CR1 = 0x0000;

	// Set the baudrate to /4 -> 1MHz
	SPI1->CR1 |= 0x01 <<3;

	// Set software management of NSS
	SPI1->CR1 |= SPI_CR1_SSM;

	// Set as master (SSI must be high)
	SPI1->CR1 |= SPI_CR1_MSTR | SPI_CR1_SSI;

	// 8-bit data transfer
	SPI1->CR2 = 0x0000;

	// Set RXNE after 8-bit have been received
	SPI1->CR2 |= SPI_CR2_FRXTH;

	// Enable SPI1
	SPI1->CR1 |= SPI_CR1_SPE;
}


void BSP_MFRC522_ReadReg(mfrc522_reg_t address, uint8_t *byte)
{
	uint8_t start_address;

	// Format address for READ, first byte
	start_address = ((MFRC522_READ_BIT <<7U) | (address <<1U)) & ~((uint8_t)0x01);

	GPIOB->BSRR = GPIO_BSRR_BR_8;		// set CS (low)

	SPI_SendByte(start_address);		// Send address
	*byte = SPI_SendByte(0x00);			// Read data

	GPIOB->BSRR = GPIO_BSRR_BS_8;		// Reset CS (high)
}


void BSP_MFRC522_ReadNReg(mfrc522_reg_t address, uint8_t *buffer, uint8_t length)
{
	uint8_t start_address;

	uint8_t n;

	// Format address for READ, first byte
	start_address = ((MFRC522_READ_BIT <<7U) | (address <<1U)) & ~((uint8_t)0x01);

	GPIOB->BSRR = GPIO_BSRR_BR_8;		// set CS (low)

	SPI_SendByte(start_address);		// Send address

	n= 0;
	while(n<length)
	{
		*buffer = SPI_SendByte(start_address);	// Read (length) data
		buffer++;
		n++;
	}

	GPIOB->BSRR = GPIO_BSRR_BS_8;		// Reset CS (high)
}



void BSP_MFRC522_WriteReg(mfrc522_reg_t address, uint8_t byte)
{
	uint8_t start_address;

	// Format address for WRITE, first byte
	start_address = ((MFRC522_WRITE_BIT <<7U) | (address <<1U)) & ~((uint8_t)0x01);

	GPIOB->BSRR = GPIO_BSRR_BR_8;		// set CS (low)

	SPI_SendByte(start_address);		// Send address
	SPI_SendByte(byte);					// Send data

	GPIOB->BSRR = GPIO_BSRR_BS_8;		// Reset CS (high)
}


void BSP_MFRC522_WriteNReg(mfrc522_reg_t address, uint8_t *buffer, uint8_t length)
{
	uint8_t start_address;
	uint8_t n;


	// Format address for WRITE, first byte
	start_address = ((MFRC522_WRITE_BIT <<7U) | (address <<1U)) & ~((uint8_t)0x01);

	GPIOB->BSRR = GPIO_BSRR_BR_8;		// set CS (low)

	SPI_SendByte(start_address);		// Send address

	n= 0;
	while(n<length)
	{
		SPI_SendByte(*buffer);			// Send (length) data
		buffer++;
		n++;
	}

	GPIOB->BSRR = GPIO_BSRR_BS_8;		// Reset CS (high)
}


void BSP_MFRC522_ClearBits(mfrc522_reg_t address, uint8_t mask)
{
	uint8_t	tmp;

	BSP_MFRC522_ReadReg(address, &tmp);
	tmp &= ~mask;
	BSP_MFRC522_WriteReg(address, tmp);
}



void BSP_MFRC522_SetBits(mfrc522_reg_t address, uint8_t mask)
{
	uint8_t	tmp;

	BSP_MFRC522_ReadReg(address, &tmp);
	tmp |= mask;
	BSP_MFRC522_WriteReg(address, tmp);
}


static uint8_t SPI_SendByte(uint8_t byte)
{
	// Wait here until TXE (transmit buffer empty) is set
	while ((SPI1->SR & SPI_SR_TXE) != SPI_SR_TXE);

	// Send a single byte
	*(__IO uint8_t *)&SPI1->DR = byte;

	// Wait here until data is received
	while ((SPI1->SR & SPI_SR_RXNE) != SPI_SR_RXNE);

	// Return received byte
	return *(__IO uint8_t *)&SPI1->DR;
}

