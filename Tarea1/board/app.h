/*
 * Copyright 2022 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _APP_H_
#define _APP_H_

/*******************************************************************************
 * Definitions
 ******************************************************************************/
/*${macro:start}*/
#define BOARD_SW_GPIO        BOARD_SW3_GPIO
#define BOARD_SW_PORT        BOARD_SW3_PORT
#define BOARD_SW_GPIO_PIN    BOARD_SW3_GPIO_PIN
#define BOARD_SW_IRQ         BOARD_SW3_IRQ
#define BOARD_SW_IRQ_HANDLER BOARD_SW3_IRQ_HANDLER
#define BOARD_SW_NAME        BOARD_SW3_NAME

//testing--->
#define BOARD_SW_GPIO_2        BOARD_SW2_GPIO
#define BOARD_SW_PORT_2        BOARD_SW2_PORT
#define BOARD_SW_GPIO_PIN_2    BOARD_SW2_GPIO_PIN
#define BOARD_SW_IRQ_2         BOARD_SW2_IRQ
#define BOARD_SW_IRQ_HANDLER_2 BOARD_SW2_IRQ_HANDLER
#define BOARD_SW_NAME_2        BOARD_SW2_NAME
//<------
#define BOARD_LED_GPIO_RED  BOARD_LED_RED_GPIO
#define BOARD_LED_GPIO_PIN_RED BOARD_LED_RED_GPIO_PIN

//Homework pin
#define BOARD_LED_GPIO_GREEN     BOARD_LED_GREEN_GPIO
#define BOARD_LED_GPIO_PIN_GREEN BOARD_LED_GREEN_GPIO_PIN

#define BOARD_LED_GPIO_BLUE    BOARD_LED_BLUE_GPIO
#define BOARD_LED_GPIO_PIN_BLUE BOARD_LED_BLUE_GPIO_PIN

/*${macro:end}*/

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
/*${prototype:start}*/
void BOARD_InitHardware(void);
/*${prototype:end}*/

#endif /* _APP_H_ */
