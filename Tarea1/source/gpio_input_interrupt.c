/*
 * Copyright (c) 2015, Freescale Semiconductor, Inc.
 * Copyright 2016-2018, 2023 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_debug_console.h"
#if defined(FSL_FEATURE_SOC_PORT_COUNT) && (FSL_FEATURE_SOC_PORT_COUNT)
#include "fsl_port.h"
#endif
#include "fsl_gpio.h"
#include "fsl_common.h"
#include "app.h"
#include "pin_mux.h"
#include "board.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/
/* Whether the SW button is pressed */
volatile bool g_Button1 = false;
volatile bool g_Button2 = false;


/*******************************************************************************
 * Code
 ******************************************************************************/
/*!
 * @brief Interrupt service fuction of switch.
 *
 * This function toggles the LED
 */
void BOARD_SW_IRQ_HANDLER(void)
{
//store pin that raised interrupt
uint32_t interrupts = GPIO_GpioGetInterruptFlags(BOARD_SW3_GPIO); //GPI0

#if (defined(FSL_FEATURE_PORT_HAS_NO_INTERRUPT) && FSL_FEATURE_PORT_HAS_NO_INTERRUPT) || \
    (!defined(FSL_FEATURE_SOC_PORT_COUNT))
    /* Clear external interrupt flag. */
    GPIO_GpioClearInterruptFlags(BOARD_SW_GPIO, 1U << BOARD_SW_GPIO_PIN);
    GPIO_GpioClearInterruptFlags(BOARD_SW_GPIO, 1U << BOARD_SW_GPIO_PIN_2);

#else
    /* Clear external interrupt flag. */
    GPIO_PortClearInterruptFlags(BOARD_SW_GPIO, 1U << BOARD_SW_GPIO_PIN);
    GPIO_PortClearInterruptFlags(BOARD_SW_GPIO, 1U << BOARD_SW_GPIO_PIN_2);

#endif
    /* Change state of button. */
        if (interrupts & (1U << BOARD_SW_GPIO_PIN))
        {
        	g_Button1 = true;
        }

        if (interrupts & (1U << BOARD_SW_GPIO_PIN_2))
        {
        	g_Button2 = true;
        }
    SDK_ISR_EXIT_BARRIER;
}

/*!
 * @brief Main function
 */


#define MAX_TASKS 10
#define NAME_LENGTH 20

typedef enum { READY, RUNNING, DELETED } TaskState;

typedef struct {
    uint8_t id;
    char name[NAME_LENGTH];
    void (*task_func)(void);
    uint32_t burstTime;
    TaskState state;
} Task;

typedef struct {
    Task pool[MAX_TASKS];
    uint8_t count;
} Scheduler;
void initScheduler(Scheduler* s);
bool addTask(Scheduler* s, uint8_t id, void (*func)(void), const char* name, uint32_t burstTime);
void deleteTask(Scheduler* s, uint8_t id);
void runScheduler(Scheduler* s);
Scheduler s;
void task1(void);
void task2(void);
void task3(void);
void task4(void);
void task5(void);
void task6(void);
void task7(void);
void task8(void);
void task9(void);



void initScheduler(Scheduler* s) {
    s->count = 0;
}
bool addTask(Scheduler* s, uint8_t id, void (*func)(void), const char* name, uint32_t burstTime) {
    if (s->count >= MAX_TASKS) {
        PRINTF("\r\n Not enough memory \r\n");
        return false;
    }

    s->pool[s->count].id = id;
    s->pool[s->count].task_func = func;
    s->pool[s->count].state = READY;
    strncpy(s->pool[s->count].name, name, NAME_LENGTH - 1);
    s->pool[s->count].burstTime = burstTime;
    s->count++;
    return true;
}
void deleteTask(Scheduler* s, uint8_t id) {
    //search task by its id and change its state
    for (int i = 0; i < s->count; i++) {
        if (s->pool[i].id == id) {
        	s->pool[i].state = DELETED;
            PRINTF("\r\n task %d deleted \r\n", id);
        	return;
        }
    }

}
void runScheduler(Scheduler* s) {
    while (s->count > 0){
	PRINTF("\n FIFO scheduler start lap \n");
    for (int i = 0; i < s->count; i++) {
        if (s->pool[i].state == READY) {
            s->pool[i].state = RUNNING;
            SDK_DelayAtLeastUs(s->pool[i].burstTime, SystemCoreClock);
            s->pool[i].task_func();
            if(s->pool[i].state != DELETED){
            	s->pool[i].state = READY;
            }
        }
    }
    //remove deleted tasks
    for (int i = 0; i < s->count; i++) {
		if (s->pool[i].state == DELETED) {
			for (int j = i; j < s->count - 1; j++) {
				s->pool[j] = s->pool[j + 1];
			}
			s->count--;
			i--;
		}
	}
	PRINTF("\n FIFO scheduler end lap \n");
    }
}
void task1(void) {
    PRINTF("\r\nTask 1: Hello from T1\r\n");
    LED_BLUE_TOGGLE();
    deleteTask(&s, 2);
    if(g_Button1){
    	addTask(&s, 2, task2, "task2",100000);
    	LED_RED_ON();
    }

}
void task2(void) {
    PRINTF("\r\nTask 2: Hello from T2\r\n");
    LED_GREEN_ON();
    deleteTask(&s, 1);
    deleteTask(&s, 2);
    deleteTask(&s, 3);
    deleteTask(&s, 4);
    deleteTask(&s, 5);
    deleteTask(&s, 6);
    deleteTask(&s, 7);
}
void task3(void) {
    PRINTF("\r\nTask 3: Hello from T3\r\n");
    LED_BLUE_TOGGLE();
}
void task4(void) {
    PRINTF("\r\nTask 4: Hello from T4\r\n");
    LED_BLUE_TOGGLE();

}
void task5(void) {
    PRINTF("\r\nTask 5: Hello from T5\r\n");
    LED_BLUE_TOGGLE();
}
void task6(void) {
    PRINTF("\r\nTask 6: Hello from T6\r\n");
    LED_BLUE_TOGGLE();

}
void task7(void) {
    PRINTF("\r\nTask 7: Hello from T7\r\n");
    LED_BLUE_TOGGLE();

}

int main(void)
{
    /* Define the init structure for the input switch pin */
    gpio_pin_config_t sw_config = {
        kGPIO_DigitalInput,
        0,
    };

    /* Define the init structure for the output LED pin */
    gpio_pin_config_t led_config = {
        kGPIO_DigitalOutput,
        1,
    };

    BOARD_InitHardware();

    PRINTF("MCUX SDK version: %s\r\n", MCUXSDK_VERSION_FULL_STR);

    /* Print a note to terminal. */
    PRINTF("\r\n GPIO Driver example\r\n");
    PRINTF("\r\n Press %s to turn on/off a LED \r\n", BOARD_SW_NAME);

/* Init input switch GPIO. */
#if (defined(FSL_FEATURE_PORT_HAS_NO_INTERRUPT) && FSL_FEATURE_PORT_HAS_NO_INTERRUPT) || \
    (!defined(FSL_FEATURE_SOC_PORT_COUNT))
    GPIO_SetPinInterruptConfig(BOARD_SW_GPIO, BOARD_SW_GPIO_PIN, kGPIO_InterruptFallingEdge);
    GPIO_SetPinInterruptConfig(BOARD_SW_GPIO, BOARD_SW_GPIO_PIN_2, kGPIO_InterruptFallingEdge);
#else
    //PORT_SetPinInterruptConfig(BOARD_SW_PORT, BOARD_SW_GPIO_PIN, kPORT_InterruptFallingEdge);
    PORT_SetPinInterruptConfig(BOARD_SW_PORT, BOARD_SW_GPIO_PIN_2, kPORT_InterruptFallingEdge);
#endif
    EnableIRQ(BOARD_SW_IRQ);
    GPIO_PinInit(BOARD_SW_GPIO, BOARD_SW_GPIO_PIN, &sw_config);
    GPIO_PinInit(BOARD_SW_GPIO, BOARD_SW_GPIO_PIN_2, &sw_config);



    /* Init output LED GPIO. */
    GPIO_PinInit(BOARD_LED_GPIO_RED, BOARD_LED_GPIO_PIN_RED, &led_config); //red
    GPIO_PinInit(BOARD_LED_GPIO_GREEN, BOARD_LED_GPIO_PIN_GREEN, &led_config); //green
    GPIO_PinInit(BOARD_LED_GPIO_BLUE, BOARD_LED_GPIO_PIN_BLUE, &led_config);

	initScheduler(&s);

    addTask(&s, 1, task1,"task1",1000000);
    addTask(&s, 2, task2,"task2",1000000);
    addTask(&s, 3, task3,"task3",1000000);
    addTask(&s, 4, task4,"task4",1000000);
    addTask(&s, 5, task5,"task5",1000000);
    addTask(&s, 6, task6,"task6",1000000);
    addTask(&s, 7, task7,"task7",1000000);

    runScheduler(&s);
    while (1);

}
