/*
 * s25fl064l.h
 *
 *  Created on: 5 déc. 2021
 *      Author: Laurent
 */

#ifndef SRC_S25FL064L_H_
#define SRC_S25FL064L_H_

#include "stm32f0xx.h"


#define		MFRC522_READ_BIT	1
#define		MFRC522_WRITE_BIT	0

typedef enum {

	MFRC522_REG_CommandReg 		= 0x01, 		// Starts and stops command execution
	MFRC522_REG_ComlEnReg 		= 0x02, 		// Enable and disable interrupt request control bits
	MFRC522_REG_DivlEnReg 		= 0x03, 		// Enable and disable interrupt request control bits
	MFRC522_REG_ComIrqReg 		= 0x04, 		// Interrupt request bits
	MFRC522_REG_DivIrqReg 		= 0x05, 		// Interrupt request bits
	MFRC522_REG_ErrorReg 		= 0x06, 		// Error bits showing the error status of the last command	executed
	MFRC522_REG_Status1Reg		= 0x07,			// Communication status bits
	MFRC522_REG_Status2Reg 		= 0x08, 		// Receiver and transmitter status bits

	MFRC522_REG_FIFODataReg 	= 0x09, 		// Input and output of 64 byte FIFO buffer
	MFRC522_REG_FIFOLevelReg 	= 0x0A, 		// Number of bytes stored in the FIFO buffer
	MFRC522_REG_WaterLevelReg 	= 0x0B, 		// Level for FIFO underflow and overflow warning
	MFRC522_REG_ControlReg 		= 0x0C, 		// Miscellaneous control registers
	MFRC522_REG_BitFramingReg 	= 0x0D, 		// Adjustments for bit-oriented frames
	MFRC522_REG_CollReg 		= 0x0E, 		// Bit position of the first bit-collision detected on the RF interface

	MFRC522_REG_ModeReg 		= 0x11, 		// Defines general modes for transmitting and receiving
	MFRC522_REG_TxModeReg 		= 0x12, 		// Defines transmission data rate and framing
	MFRC522_REG_RxModeReg 		= 0x13, 		// Defines reception data rate and framing
	MFRC522_REG_TxControlReg 	= 0x14, 		// Controls the logical behavior of the antenna driver pins TX1 and TX2
	MFRC522_REG_TxASKReg 		= 0x15, 		// Controls the setting of the transmission modulation
	MFRC522_REG_TxSelReg 		= 0x16, 		// Selects the internal sources for the antenna driver
	MFRC522_REG_RxSelReg 		= 0x17, 		// Selects internal receiver settings
	MFRC522_REG_RxThresholdReg 	= 0x18, 		// Selects thresholds for the bit decoder
	MFRC522_REG_DemodReg 		= 0x19, 		// Defines demodulator settings
	MFRC522_REG_MfTxReg 		= 0x1C, 		// Controls some MIFARE communication transmit parameters
	MFRC522_REG_MfRxReg 		= 0x1D, 		// Controls some MIFARE communication receive parameters
	MFRC522_REG_SerialSpeedReg 	= 0x1F, 		// Selects the speed of the serial UART interface


	MFRC522_REG_ModWidthReg		= 0x24,			// Controls the ModWidth setting

	MFRC522_REG_RFCfgReg 		= 0x26, 		// Configures the receiver gain
	MFRC522_REG_GsNReg 			= 0x27, 		// Selects the conductance of the antenna driver pins TX1 and TX2 for modulation
	MFRC522_REG_CWGsPReg 		= 0x28, 		// Defines the conductance of the p-driver output during periods of no modulation
	MFRC522_REG_ModGsPReg 		= 0x29, 		// Defines the conductance of the p-driver output during	periods of modulation
	MFRC522_REG_TModeReg 		= 0x2A, 		// Defines settings for the internal timer
	MFRC522_REG_TPrescalerReg 	= 0x2B,  		//
	MFRC522_REG_TReloadRegH     = 0x2C,    	// defines the 16-bit timer reload value
	MFRC522_REG_TReloadRegL     = 0x2D,
	MFRC522_REG_TCounterValueRegH = 0x2E,    	// shows the 16-bit timer value
	MFRC522_REG_TCounterValueRegL = 0x2F,




	MFRC522_REG_VersionReg		= 0x37			// shows the software version

} mfrc522_reg_t;



typedef enum {
	MFRC522_CMD_Idle		= 0x0,			// no action, cancels current command execution
	MFRC522_CMD_Mem			= 0x1,			// stores 25 bytes into the internal buffer
	MFRC522_CMD_GenRandID	= 0x2,			// generates a 10-byte random ID number
	MFRC522_CMD_CalcCRC		= 0x3,			// activates the CRC coprocessor or performs a self test
	MFRC522_CMD_Transmit	= 0x4,			// transmits data from the FIFO buffer
	MFRC522_CMD_NoCmdChange = 0x7,			// no command change, can be used to modify the	CommandReg register bits without affecting the command,	for example, the PowerDown bit
	MFRC522_CMD_Receive		= 0x8,			// activates the receiver circuits
	MFRC522_CMD_Transceive	= 0xC,			// transmits data from FIFO buffer to antenna and automatically	activates the receiver after transmission
											// - 1101 reserved for future use
	MFRC522_CMD_MFAuthent 	= 0xE, 			// performs the MIFARE standard authentication as a reader
	MFRC522_CMD_SoftReset 	= 0xF 			// resets the MFRC522

} mfrc522_cmd_t;;




void 	BSP_MFRC522_IO_Init 		(void);
void 	BSP_MFRC522_SPI_Init		(void);

void 	BSP_MFRC522_ReadReg			(mfrc522_reg_t address, uint8_t *byte);
void 	BSP_MFRC522_WriteReg		(mfrc522_reg_t address, uint8_t byte);
void 	BSP_MFRC522_ClearBits		(mfrc522_reg_t address, uint8_t mask);
void 	BSP_MFRC522_SetBits			(mfrc522_reg_t address, uint8_t mask);

void 	BSP_MFRC522_WriteNReg		(mfrc522_reg_t address, uint8_t *buffer, uint8_t length);
void 	BSP_MFRC522_ReadNReg		(mfrc522_reg_t address, uint8_t *buffer, uint8_t length);


#endif /* SRC_S25FL064L_H_ */
