/*
 * led_control.c
 *
 *  Created on: Dec 1, 2026
 *      Author: kellydimovitz
 */


#include "led_control.h"

extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim16;
extern TIM_HandleTypeDef htim17;

#define COLOR_OFF          0,   0,   0
#define COLOR_IDLE         0,  15,   0   // Dim green standby
#define COLOR_YELLOW_GREEN 220, 95,  0   // Motor Forward
#define COLOR_PINK_RED     255,  0, 55   // Motor Reverse

typedef struct {
    uint8_t  r;
    uint8_t  g;
    uint8_t  b;
    uint16_t on_ms;
    uint16_t off_ms;
    uint8_t  pulses;
    uint16_t pause_ms;
} ErrorPattern_t;

static const ErrorPattern_t error_presets[11] = {
    [LED_ERR_NONE] = {   0,   0,   0,   0,   0, 0,    0 },
    [LED_ERR_1]    = { 255,   0,   0, 200, 200, 1,  800 }, // Red: 1 blink
    [LED_ERR_2]    = { 255,   0,   0, 200, 200, 2,  800 }, // Red: 2 blinks
    [LED_ERR_3]    = { 255,   0,   0, 200, 200, 3,  800 }, // Red: 3 blinks
    [LED_ERR_4]    = { 255,  45,   0, 200, 200, 1,  800 }, // Amber: 1 blink
    [LED_ERR_5]    = { 255,  45,   0, 200, 200, 2,  800 }, // Amber: 2 blinks
    [LED_ERR_6]    = {   0,   0, 255, 200, 200, 1,  800 }, // Blue: 1 blink
    [LED_ERR_7]    = {   0,   0, 255, 200, 200, 2,  800 }, // Blue: 2 blinks
    [LED_ERR_8]    = {   0, 120, 255, 200, 200, 2,  800 }, // Cyan: 2 blinks
    [LED_ERR_9]    = { 255,   0, 180, 200, 200, 3,  800 }, // Magenta: 3 blinks
    [LED_ERR_10]   = { 255, 110, 255,  80,  80, 1,   80 }  // White: Fast strobe
};

static LED_Mode_t  current_mode  = LED_MODE_IDLE;
static LED_Error_t active_error  = LED_ERR_NONE;

static uint32_t last_tick     = 0;
static uint8_t  pulse_counter = 0;
static uint8_t  led_is_on     = 0;

static void Set_Raw_RGB(uint8_t r, uint8_t g, uint8_t b) {
    __HAL_TIM_SET_COMPARE(&htim3,  TIM_CHANNEL_2, r);
    __HAL_TIM_SET_COMPARE(&htim16, TIM_CHANNEL_1, g);
    __HAL_TIM_SET_COMPARE(&htim17, TIM_CHANNEL_1, b);
}

void LED_Init(void) {
    Set_Raw_RGB(COLOR_OFF);
    current_mode = LED_MODE_IDLE;
    active_error = LED_ERR_NONE;
}

void LED_RunStartup(void) {
    Set_Raw_RGB(255, 0, 0);    // Red check
    HAL_Delay(150);
    Set_Raw_RGB(0, 120, 0);    // Green check
    HAL_Delay(150);
    Set_Raw_RGB(0, 0, 255);    // Blue check
    HAL_Delay(150);

    // Smooth white fade-out into Idle
    for (int i = 100; i >= 0; i -= 5) {
        Set_Raw_RGB((uint8_t)(i * 2.5), (uint8_t)(i * 1.1), (uint8_t)(i * 2.5));
        HAL_Delay(15);
    }
    LED_SetIdle();
}

void LED_SetMotorForward(void) {
    if (current_mode == LED_MODE_ERROR) return;
    current_mode = LED_MODE_MOTOR_FWD;
    Set_Raw_RGB(COLOR_YELLOW_GREEN);
}

void LED_SetMotorReverse(void) {
    if (current_mode == LED_MODE_ERROR) return;
    current_mode = LED_MODE_MOTOR_REV;
    Set_Raw_RGB(COLOR_PINK_RED);
}

void LED_SetIdle(void) {
    if (current_mode == LED_MODE_ERROR) return;
    current_mode = LED_MODE_IDLE;
    Set_Raw_RGB(COLOR_IDLE);
}

void LED_SetError(LED_Error_t err) {
    if (err == LED_ERR_NONE || err > LED_ERR_10) {
        LED_ClearError();
        return;
    }
    active_error  = err;
    current_mode  = LED_MODE_ERROR;
    pulse_counter = 0;
    led_is_on     = 1;
    last_tick     = HAL_GetTick();

    const ErrorPattern_t *p = &error_presets[active_error];
    Set_Raw_RGB(p->r, p->g, p->b);
}

void LED_ClearError(void) {
    active_error = LED_ERR_NONE;
    current_mode = LED_MODE_IDLE;
    Set_Raw_RGB(COLOR_IDLE);
}

void LED_Task(void) {
    if (current_mode != LED_MODE_ERROR || active_error == LED_ERR_NONE) {
        return;
    }

    const ErrorPattern_t *p = &error_presets[active_error];
    uint32_t now = HAL_GetTick();

    if (led_is_on) {
        if ((now - last_tick) >= p->on_ms) {
            Set_Raw_RGB(COLOR_OFF);
            led_is_on = 0;
            last_tick = now;
            pulse_counter++;
        }
    } else {
        uint32_t wait_time = (pulse_counter >= p->pulses) ? p->pause_ms : p->off_ms;
        if ((now - last_tick) >= wait_time) {
            if (pulse_counter >= p->pulses) {
                pulse_counter = 0;
            }
            Set_Raw_RGB(p->r, p->g, p->b);
            led_is_on = 1;
            last_tick = now;
        }
    }
}
