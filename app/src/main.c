/*
 * main.c
 *
 *  Created on: Dec 24, 2023
 *      Author: Aymeric
 */


#include "stm32f0xx.h"
#include "main.h"
#include "bsp.h"
#include "mfrc522.h"
#include "delay.h"
#include "nfc.h"
#include "crc.h"


static void SystemClock_Config (void);


typedef struct
{
	uint8_t		card_type;
	uint8_t		uid_length;
	uint8_t		sak;
	uint8_t		uid[7];
} nfc_card_t;



// Main function
int main()
{
	uint32_t	i;

	uint8_t		resp;

	uint8_t		tx_buffer[64] = {0};

	uint8_t		rx_buffer[64] = {0};
	uint8_t		rx_length;

	uint8_t		state;

	nfc_card_t	nfc_card;
	int8_t		nfc_card_uid_length[4] = {4, 7, 10, -1};

	uint8_t		card_present;
	uint8_t		card_removal_counter;


	// Configure System Clock
	SystemClock_Config();

	// Initialize LED pin
	BSP_LED_Init();

	// Initialize User-Button pin
	BSP_PB_Init();

	// Initialize Console
	BSP_Console_Init();
	my_printf("\r\nConsole Ready\r\n");


	// Initialize FLASH memory
	my_printf("Initializing NFC Module memory\r\n");
	BSP_MFRC522_IO_Init();
	BSP_MFRC522_SPI_Init();

	// MFRC522 RESET and SPI link test
	GPIOB->BSRR = GPIO_BSRR_BR_9;
	delay_ms(100);
	GPIOB->BSRR = GPIO_BSRR_BS_9;
	delay_ms(100);

	my_printf("Getting NFC Module version = ");
	BSP_MFRC522_ReadReg(MFRC522_REG_VersionReg, &resp);
	my_printf("0x%02x\r\n", resp);

	// Perform NFC module initializations
	NFC_Init();

	state = 0;


	while(1)
	{
		delay_ms(100);

		switch (state)
		{
			case 0:
			{
				card_present = 0;

				my_printf("Now trying to find a card in the RF field\r\n");
				BSP_LED_On();

				rx_length = 0;

				tx_buffer[0] = 0x26;										// REQA
				BSP_MFRC522_WriteReg(MFRC522_REG_BitFramingReg, 0x07);
				NFC_Transceive(tx_buffer, 1, rx_buffer, &rx_length);

				if (rx_length > 0)
				{
					my_printf("RESP = %d bytes -> ", rx_length);
					for(i=0; i<rx_length; i++) my_printf(" [%02x]", rx_buffer[i]);
					my_printf("\r\n");

					nfc_card.uid_length = nfc_card_uid_length[(rx_buffer[0] & 0xC0) >>6U];

					// Move to next state
					card_present = 1;
					state = 1;
				}

				else
				{
					// my_printf("Not responding...\r\n");
					delay_ms(50);

				}

				BSP_LED_Off();

				break;
			}

			case 1:
			{
				my_printf("Anti-collision Loop : CL1\r\n");

				rx_length = 0;

				tx_buffer[0] = 0x93;
				tx_buffer[1] = 0x20;

				BSP_MFRC522_WriteReg(MFRC522_REG_BitFramingReg, 0x00);
				NFC_Transceive(tx_buffer, 2, rx_buffer, &rx_length);

				if (rx_length > 0)
				{
					my_printf("RESP = %d bytes -> ", rx_length);
					for(i=0; i<rx_length; i++) my_printf(" [%02x]", rx_buffer[i]);
					my_printf("\r\n");

					if(nfc_card.uid_length == 4)
					{
						nfc_card.uid[0] = rx_buffer[0];
						nfc_card.uid[1] = rx_buffer[1];
						nfc_card.uid[2] = rx_buffer[2];
						nfc_card.uid[3] = rx_buffer[3];
					}

					if(nfc_card.uid_length == 7)
					{
						nfc_card.uid[0] = rx_buffer[1];
						nfc_card.uid[1] = rx_buffer[2];
						nfc_card.uid[2] = rx_buffer[3];
					}

					// Move to next state
					state = 2;
				}

				else
				{
					my_printf("Not responding...\r\n");
					state = 0;
				}

				break;
			}

			case 2:
			{
				my_printf("Select : CL1\r\n");

				tx_buffer[0] = 0x93;
				tx_buffer[1] = 0x70;
				for(i=0; i<5; i++) tx_buffer[2+i] = rx_buffer[i];
				ComputeCrc(1, (char*)tx_buffer, 7, &tx_buffer[7], &tx_buffer[8]);

				BSP_MFRC522_WriteReg(MFRC522_REG_BitFramingReg, 0x00);
				NFC_Transceive(tx_buffer, 9, rx_buffer, &rx_length);

				if (rx_length > 0)
				{
					my_printf("RESP = %d bytes -> ", rx_length);
					for(i=0; i<rx_length; i++) my_printf(" [%02x]", rx_buffer[i]);
					my_printf("\r\n");

					// Move to next state

					if (nfc_card.uid_length == 4)
					{
						nfc_card.sak = rx_buffer[0];
						state = 5;
					}

					if (nfc_card.uid_length == 7) state = 3;
				}

				else
				{
					my_printf("Not responding...\r\n");
					state = 0;
				}

				break;
			}

			case 3:
			{
				my_printf("Anti-collision Loop : CL2\r\n");

				rx_length = 0;

				tx_buffer[0] = 0x95;
				tx_buffer[1] = 0x20;

				BSP_MFRC522_WriteReg(MFRC522_REG_BitFramingReg, 0x00);
				NFC_Transceive(tx_buffer, 2, rx_buffer, &rx_length);

				if (rx_length > 0)
				{
					my_printf("RESP = %d bytes -> ", rx_length);
					for(i=0; i<rx_length; i++) my_printf(" [%02x]", rx_buffer[i]);
					my_printf("\r\n");

					nfc_card.uid[3] = rx_buffer[0];
					nfc_card.uid[4] = rx_buffer[1];
					nfc_card.uid[5] = rx_buffer[2];
					nfc_card.uid[6] = rx_buffer[3];

					// Move to next state
					state = 4;
				}

				else
				{
					my_printf("Not responding...\r\n");
					state = 0;
				}

				break;
			}


			case 4:
			{
				my_printf("Select : CL2\r\n");

				tx_buffer[0] = 0x95;
				tx_buffer[1] = 0x70;
				for(i=0; i<5; i++) tx_buffer[2+i] = rx_buffer[i];
				ComputeCrc(1, (char*)tx_buffer, 7, &tx_buffer[7], &tx_buffer[8]);

				BSP_MFRC522_WriteReg(MFRC522_REG_BitFramingReg, 0x00);
				NFC_Transceive(tx_buffer, 9, rx_buffer, &rx_length);

				if (rx_length > 0)
				{
					my_printf("RESP = %d bytes -> ", rx_length);
					for(i=0; i<rx_length; i++) my_printf(" [%02x]", rx_buffer[i]);
					my_printf("\r\n");

					// Move to next state
					state = 5;
				}

				else
				{
					my_printf("Not responding...\r\n");
					state = 0;
				}

				break;
			}


			case 5:
			{
				my_printf("Done !\r\n");
				my_printf("Card ID = ");
				for(i=0; i<nfc_card.uid_length; i++) my_printf("%02x ", nfc_card.uid[i]);
				my_printf("\r\n");
				my_printf("***END***\r\n");

				my_printf("You can now remove the Card\r\n");
				state = 6;
				card_removal_counter = 0;

				break;
			}


			case 6:
			{
				// Try REQA until it is not responding anymore

				if(card_present == 1)
				{
					rx_length = 0;

					tx_buffer[0] = 0x26;										// REQA
					BSP_MFRC522_WriteReg(MFRC522_REG_BitFramingReg, 0x07);
					NFC_Transceive(tx_buffer, 1, rx_buffer, &rx_length);

					if (rx_length == 0)
					{
						card_removal_counter++;
					}

					else card_removal_counter = 0;

					if (card_removal_counter >= 10)
					{
						my_printf("Entering State 0\r\n");
						card_present = 0;
						state = 0;
					}
				}

				break;
			}

		}

	}


	/*
	// Try FIFO write/read

	BSP_MFRC522_WriteNReg(MFRC522_REG_FIFODataReg, buffer_out, 8);
	BSP_MFRC522_ReadReg(MFRC522_REG_FIFOLevelReg, &res);

	BSP_MFRC522_ReadNReg(MFRC522_REG_FIFODataReg, buffer_in, 8);
	BSP_MFRC522_ReadReg(MFRC522_REG_FIFOLevelReg, &res);

	*/

}


/*
 * 	Clock configuration for the Nucleo STM32F072RB board
 * 	HSE input Bypass Mode 			-> 8MHz
 * 	SYSCLK, AHB, APB1 			-> 48MHz
 *  	PA8 as MCO with /16 prescaler 		-> 3MHz
 *
 *  Laurent Latorre - 05/08/2017
 */
static void SystemClock_Config()
{
	uint32_t	HSE_Status;
	uint32_t	PLL_Status;
	uint32_t	SW_Status;
	uint32_t	timeout = 0;
	timeout = 1000000;
	// Start HSE in Bypass Mode
	RCC->CR |= RCC_CR_HSEBYP;
	RCC->CR |= RCC_CR_HSEON;
	// Wait until HSE is ready
	do
	{
		HSE_Status = RCC->CR & RCC_CR_HSERDY_Msk;
		timeout--;
	} while ((HSE_Status == 0) && (timeout > 0));
	// Select HSE as PLL input source
	RCC->CFGR &= ~RCC_CFGR_PLLSRC_Msk;
	RCC->CFGR |= (0x02 <<RCC_CFGR_PLLSRC_Pos);
	// Set PLL PREDIV to /1
	RCC->CFGR2 = 0x00000000;
	// Set PLL MUL to x6
	RCC->CFGR &= ~RCC_CFGR_PLLMUL_Msk;
	RCC->CFGR |= (0x04 <<RCC_CFGR_PLLMUL_Pos);
	// Enable the main PLL
	RCC-> CR |= RCC_CR_PLLON;
	// Wait until PLL is ready
	do
	{
		PLL_Status = RCC->CR & RCC_CR_PLLRDY_Msk;
		timeout--;
	} while ((PLL_Status == 0) && (timeout > 0));
        // Set AHB prescaler to /1
	RCC->CFGR &= ~RCC_CFGR_HPRE_Msk;
	RCC->CFGR |= RCC_CFGR_HPRE_DIV1;
	//Set APB1 prescaler to /1
	RCC->CFGR &= ~RCC_CFGR_PPRE_Msk;
	RCC->CFGR |= RCC_CFGR_PPRE_DIV1;
	// Enable FLASH Prefetch Buffer and set Flash Latency
	FLASH->ACR = FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY;
	/* --- Until this point, MCU was still clocked by HSI at 8MHz ---*/
	/* --- Switching to PLL at 48MHz Now!  Fasten your seat belt! ---*/
	// Select the main PLL as system clock source
	RCC->CFGR &= ~RCC_CFGR_SW;
	RCC->CFGR |= RCC_CFGR_SW_PLL;
	// Wait until PLL becomes main switch input
	do
	{
		SW_Status = (RCC->CFGR & RCC_CFGR_SWS_Msk);
		timeout--;
	} while ((SW_Status != RCC_CFGR_SWS_PLL) && (timeout > 0));
	/* --- Here we go! ---*/
	/*--- Use PA8 as MCO output at 48/16 = 3MHz ---*/
	// Set MCO source as SYSCLK (48MHz)
	RCC->CFGR &= ~RCC_CFGR_MCO_Msk;
	RCC->CFGR |=  RCC_CFGR_MCOSEL_SYSCLK;
	// Set MCO prescaler to /16 -> 3MHz
	RCC->CFGR &= ~RCC_CFGR_MCOPRE_Msk;
	RCC->CFGR |=  RCC_CFGR_MCOPRE_DIV16;
	// Enable GPIOA clock
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
	// Configure PA8 as Alternate function
	GPIOA->MODER &= ~GPIO_MODER_MODER8_Msk;
	GPIOA->MODER |= (0x02 <<GPIO_MODER_MODER8_Pos);
	// Set to AF0 (MCO output)
	GPIOA->AFR[1] &= ~(0x0000000F);
	GPIOA->AFR[1] |=  (0x00000000);
	// Update SystemCoreClock global variable
	SystemCoreClockUpdate();
}
