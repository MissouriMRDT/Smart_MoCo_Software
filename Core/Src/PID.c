/*
 * PID.c
 *
 *  Created on: Dec 1, 2026
 *      Author: aiden
 */


#include "PID.h"
#include "main.h"
#include <math.h>

#include <stdio.h>
#include <stdlib.h>

// PID struct for storing gains, integrals, and previous error

#define MAX_ANGLE 350
#define MIN_ANGLE 10



void pid_init(PID *pid, float Kp, float Ki, float Kd,
              float out_min, float out_max)
{
    pid->Kp = Kp;  pid->Ki = Ki;  pid->Kd = Kd;
    pid->integral = 0.0;
    pid->prev_error = 0.0;
    pid->out_min = out_min;  pid->out_max = out_max;
}


float pid_update(PID *pid, float setpoint, float measurement, float dt)
{

    float error = setpoint - measurement;

//    if (fabsf(error) < 2) return 0; //pid tolerance

    // Proportional — react to the error right now
    float P = pid->Kp * error;

    // Integral — accumulate to kill steady-state offset
    pid->integral += error * dt;
    float I = pid->Ki * pid->integral;

    // Derivative — respond to the rate of change
    float D = pid->Kd * (error - pid->prev_error) / dt;
    pid->prev_error = error;

    float output = P + I + D;


    // Clamp + anti-windup: stop integrating once saturated
    if (output > pid->out_max) {
        output = pid->out_max;
        pid->integral -= error * dt;   // undo this step's accumulation
    } else if (output < pid->out_min) {
        output = pid->out_min;
        pid->integral -= error * dt;
    }

    if (measurement >= 170.0 && output > 0) {
       output = 0;
    }

    if (measurement <= -170.0 && output < 0) {
       output = 0;
    }
    if (HAL_GPIO_ReadPin(LIM_A_GPIO_Port, LIM_A_Pin)) output = 0;
    if (fabsf(output) < 1) output = 0;

    return output;
}
