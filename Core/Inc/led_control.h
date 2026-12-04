#ifndef LED_CONTROL_H
#define LED_CONTROL_H

#include "stm32f0xx_hal.h"
#include <stdint.h>

typedef enum {
    LED_MODE_IDLE = 0,
    LED_MODE_MOTOR_FWD,   // Yellow-Green color
    LED_MODE_MOTOR_REV,   // Pinkish-Red color
    LED_MODE_ERROR        // Active preset error
} LED_Mode_t;

typedef enum {
    LED_ERR_NONE = 0,
    LED_ERR_1,   //
    LED_ERR_2,   //
    LED_ERR_3,   //
    LED_ERR_4,   //
    LED_ERR_5,   //
    LED_ERR_6,   //
    LED_ERR_7,   //
    LED_ERR_8,   //
    LED_ERR_9,   //
    LED_ERR_10   //
} LED_Error_t;

void LED_Init(void);
void LED_RunStartup(void);
void LED_SetMotorForward(void);
void LED_SetMotorReverse(void);
void LED_SetIdle(void);
void LED_SetError(LED_Error_t err);
void LED_ClearError(void);
void LED_Task(void);

#endif
