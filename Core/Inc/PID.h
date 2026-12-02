/*
 * PID.h
 *
 *  Created on: Dec 1, 2026
 *      Author: aiden
 */

#ifndef INC_PID_H_
#define INC_PID_H_

#include "main.h"

typedef struct {
    float Kp, Ki, Kd;        // gains
    float integral;          // accumulated error
    float prev_error;        // for the derivative term
    float out_min, out_max;   // actuator limits
} PID;
void pid_init(PID *pid, float Kp, float Ki, float Kd,
              float out_min, float out_max);
float pid_update(PID *pid, float setpoint, float measurement, float dt);





#endif /* INC_PID_H_ */
