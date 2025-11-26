/*
 * bsp.h
 *
 *  Created on: Feb 23, 2024
 *      Author: Laurent
 */

#ifndef INC_BSP_H_
#define INC_BSP_H_

#include "stm32f0xx.h"

/*
 * LED driver functions
 */

void		BSP_LED_Init		(void);
void		BSP_LED_On			(void);
void		BSP_LED_Off			(void);
void		BSP_LED_Toggle		(void);

void 		BSP_LED_PWM_Init	(void);
void 		BSP_LED_PWM_Set		(uint16_t duty_cycle);


/*
 * Push-Button driver functions
 */

void       	BSP_PB_Init			(void);
uint8_t    	BSP_PB_GetState		(void);

uint8_t		BSP_PB_IsPressed	(uint32_t debounce);
uint8_t 	BSP_PB_IsReleased	(uint32_t debounce);

/*
 * Console functions
 */

void 		BSP_Console_Init	(void);


/*
 * Timebase functions
 */

void 	BSP_TIMER_Timebase_Init	(void);


#endif /* INC_BSP_H_ */
