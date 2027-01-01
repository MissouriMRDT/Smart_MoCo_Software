/*
 * encoder.h
 *
 *  Created on: Dec 29, 2026
 *      Author: gavin
 */

#ifndef INC_ENCODER_H_
#define INC_ENCODER_H_

#include "main.h"

#define PI 3.14159265358979323846

typedef enum {
	QUADRATURE_ENCODER,
	ABSOLUTE_ENCODER
} ENCODER_TYPE;

typedef struct {
	ENCODER_TYPE type;
	TIM_HandleTypeDef* htim;
	float rads;
	float vel;
	int64_t prevSample;
	union {
		struct {
			int32_t count;
			float countsPerRev;
			float revs;
		};
		struct {
			float encoderLow;
			float encoderHigh;
			float offset;
		};
	};
} encoderObj;

static uint16_t encodersCount = 0;
static encoderObj** encoders;

void initQuadratureEncoder(encoderObj* encoder, TIM_HandleTypeDef* htim, float countsPerRev);
void initAbsoluteEncoder(encoderObj* encoder, TIM_HandleTypeDef* htim, float encoderLow, float encoderHigh, float offset);

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim);

#endif /* INC_ENCODER_H_ */
