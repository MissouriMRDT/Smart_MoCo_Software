/*
 * encoder.h
 *
 *  Created on: Dec 29, 2026
 *      Author: gavin
 */

#ifndef INC_ENCODER_H_
#define INC_ENCODER_H_

#include "main.h"

typedef struct {
	TIM_HandleTypeDef* htim;
	int32_t count;
	float countsPerRev;
	float revs;
	float rads;
} encoderObj;

static uint16_t encodersCount = 0;
static encoderObj** encoders;

void initEncoder(encoderObj* encoder, TIM_HandleTypeDef* htim);
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim);

#endif /* INC_ENCODER_H_ */
