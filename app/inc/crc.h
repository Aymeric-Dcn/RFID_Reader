/*
 * crc.h
 *
 *  Created on: Mar 14, 2025
 *      Author: Laurent
 */

#ifndef INC_CRC_H_
#define INC_CRC_H_


unsigned short 	UpdateCrc	(unsigned char ch, unsigned short *lpwCrc);
void 			ComputeCrc	(int CRCType, char *Data, int Length, unsigned char *TransmitFirst, unsigned char *TransmitSecond);


#endif /* INC_CRC_H_ */
