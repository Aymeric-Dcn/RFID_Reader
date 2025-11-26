/*
 * crc.c
 *
 *  Created on: Mar 14, 2025
 *      Author: Aymeric
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define CRC_A 	1
#define CRC_B 	2

unsigned short UpdateCrc(unsigned char ch, unsigned short *lpwCrc)
{
	ch = (ch^(unsigned char)((*lpwCrc) & 0x00FF));
	ch = (ch^(ch<<4));
	*lpwCrc = (*lpwCrc >> 8)^((unsigned short)ch << 8)^((unsigned
			short)ch<<3)^((unsigned short)ch>>4);
	return(*lpwCrc);
}

void ComputeCrc(int CRCType, char *Data, int Length, unsigned char *TransmitFirst, unsigned char *TransmitSecond)
{
	unsigned char chBlock;
	unsigned short wCrc;

	switch(CRCType)
	{
		case CRC_A:
			wCrc = 0x6363; // ITU-V.41
			break;

		case CRC_B:
			wCrc = 0xFFFF; // ISO 3309
			break;

		default:
			return;
	}

	do
	{
		chBlock = *Data++;
		UpdateCrc(chBlock, &wCrc);
	} while (--Length);

	if (CRCType == CRC_B) wCrc = ~wCrc; // ISO 3309

	*TransmitFirst = (unsigned char) (wCrc & 0xFF);
	*TransmitSecond = (unsigned char) ((wCrc >> 8) & 0xFF);

	return;
}
