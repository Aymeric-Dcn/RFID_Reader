/*
 * nfc.c
 *
 *  Created on: Mar 14, 2025
 *      Author: Aymeric
 */


#include "nfc.h"



/*
 * NFC_Init()
 *
 * RC522 Module General Initializations
 */

void NFC_Init()
{
	uint8_t		resp;



	/*
	 * Default RF baudrate
	 *
	 * - 106 kBd for both TX and RX
	 * - No data inversion
	 * - No CRC during TX
	 */

	BSP_MFRC522_WriteReg(MFRC522_REG_TxModeReg, 0x00);
	BSP_MFRC522_WriteReg(MFRC522_REG_RxModeReg, 0x00);

	/*
	 * Width of the Miller modulation
	 * 0x26 is the default (reset) value
	 */

	BSP_MFRC522_WriteReg(MFRC522_REG_ModWidthReg, 0x26);

	/*
	 * Internal timer settings
	 *
	 * - Timer starts automatically at the end of the transmission
	 *   in all communication modes at all speeds
	 *
	 * - Timer clock is 27.12MHz/2 = 13.56MHz
	 * - With : 12-bit Prescaler   = 169 (+1) -> f_timer = 13.59MHz /(2*170) = 39.88kHz
	 * 		    16-bit Auto-Reload = 1000	  -> f_int = 39.88Hz -> Timer interrupt 25ms after start
	 */

	BSP_MFRC522_WriteReg(MFRC522_REG_TModeReg, 		0x80);
	BSP_MFRC522_WriteReg(MFRC522_REG_TPrescalerReg, 0xA9);
	BSP_MFRC522_WriteReg(MFRC522_REG_TReloadRegH, 	0x03);
	BSP_MFRC522_WriteReg(MFRC522_REG_TReloadRegL, 	0xE8);

	/*
	 * Force 100% ASK modulation during TX
	 */

	BSP_MFRC522_WriteReg(MFRC522_REG_TxASKReg, 0x40);

	/*
	 * General mode settings for transmitting and receiving
	 *
	 * - Transmitter can only be started if an RF field is generated
	 * - Polarity of pin MFIN is active HIGH
	 * - Preset value for the CRC coprocessor = 6363h
	 */

	BSP_MFRC522_WriteReg(MFRC522_REG_ModeReg, 0x3D);

	/*
	 *  Turn Antenna ON
	 */

	BSP_MFRC522_ReadReg(MFRC522_REG_TxControlReg, &resp);

	if ((resp & 0x03) != 0x03)
	{
		resp |= 0x03;
		BSP_MFRC522_WriteReg(MFRC522_REG_TxControlReg, resp);
	}
}


uint8_t NFC_Transceive(uint8_t *tx_buffer, uint8_t tx_length, uint8_t *rx_buffer, uint8_t *rx_length)
{
	uint8_t		resp;
	uint32_t	timeout;

	// Set MFRC522 in IDLE mode
	BSP_MFRC522_WriteReg(MFRC522_REG_CommandReg, MFRC522_CMD_Idle);

	// Clear Interrupt bits
	BSP_MFRC522_WriteReg(MFRC522_REG_ComIrqReg, 0x7F);

	// Flush FIFO
	BSP_MFRC522_WriteReg(MFRC522_REG_FIFOLevelReg, 0x80);

	// Copy tx_buffer into MFRC522 FIFO
	BSP_MFRC522_WriteNReg(MFRC522_REG_FIFODataReg, tx_buffer, tx_length);

	// Execute the TRANCEIVE command
	BSP_MFRC522_WriteReg(MFRC522_REG_CommandReg, MFRC522_CMD_Transceive);
	BSP_MFRC522_SetBits(MFRC522_REG_BitFramingReg, 0x80);

	// Loop test for an interrupt
	for(timeout = 10000; timeout>0; timeout--)
	{
		// Read for interrupt status
		BSP_MFRC522_ReadReg(MFRC522_REG_ComIrqReg, &resp);

		// Test for either Tx_IRq or Idle_IRq
		if ((resp & 0x30) != 0)
		{
			BSP_MFRC522_ReadReg(MFRC522_REG_FIFOLevelReg, &resp);
			*rx_length = resp;
			BSP_MFRC522_ReadNReg(MFRC522_REG_FIFODataReg, rx_buffer, resp);

			// Exit for-loop upon success
			break;
		}
	}

	return 0;
}





