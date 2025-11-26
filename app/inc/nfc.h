/*
 * nfc.h
 *
 *  Created on: Mar 14, 2025
 *      Author: Laurent
 */

#ifndef INC_NFC_H_
#define INC_NFC_H_


#include "stm32f0xx.h"
#include "mfrc522.h"


void 	NFC_Init		(void);
uint8_t NFC_Transceive	(uint8_t *tx_buffer, uint8_t tx_length, uint8_t *rx_buffer, uint8_t *rx_length);



#endif /* INC_NFC_H_ */
