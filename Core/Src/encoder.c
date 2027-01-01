/*
 * encoder.c
 *
 *  Created on: Dec 29, 2026
 *      Author: gavin
 */

#include "encoder.h"

void addToEncoders(encoderObj* encoder);

void initQuadratureEncoder(encoderObj* encoder, TIM_HandleTypeDef* htim, float countsPerRev)
{
	addToEncoders(encoder);

	encoder->countsPerRev = countsPerRev;
	encoder->type = QUADRATURE_ENCODER;
	encoder->htim = htim;
	encoder->count = 0;
	HAL_TIM_Encoder_Start(htim, TIM_CHANNEL_ALL);
}

void initAbsoluteEncoder(encoderObj* encoder, TIM_HandleTypeDef* htim, float encoderLow, float encoderHigh, float offset)
{
	addToEncoders(encoder);

	encoder->type = ABSOLUTE_ENCODER;
	encoder->htim = htim;
	encoder->encoderLow = encoderLow;
	encoder->encoderHigh = encoderHigh;
	encoder->offset = offset;
	HAL_TIM_IC_Start_IT(htim, TIM_CHANNEL_1);
	HAL_TIM_IC_Start(htim, TIM_CHANNEL_2);
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	for (uint16_t i = 0; i < encodersCount - 1; i++)
	{
		if (encoders[i]->htim == htim)
		{
			float prevRads = encoders[i]->rads;

			if (encoders[i]->type == QUADRATURE_ENCODER)
			{
				encoders[i]->count = __HAL_TIM_GET_COUNTER(htim);

				encoders[i]->revs = encoders[i]->count / encoders[i]->countsPerRev;
				encoders[i]->rads = encoders[i]->revs * PI * 2.;
			}
			else
			{
				uint32_t period_us = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
				if (period_us > 0)
				{
					encoders[i]->rads = ((period_us - encoders[i]->encoderLow) /
							(encoders[i]->encoderHigh - encoders[i]->encoderLow)) * PI * 2.;
					encoders[i]->rads -= encoders[i]->offset;
					encoders[i]->rads = fmodf(encoders[i]->rads, PI * 2.);

					if (encoders[i]->rads > PI) {
						encoders[i]->rads -= PI * 2.;
					}
					else if (encoders[i]->rads < -PI) {
						encoders[i]->rads += PI * 2.;
					}
				}
			}

			if (encoders[i]->prevSample != -1)
			{
				encoders[i]->vel = (encoders[i]->rads - prevRads) / (HAL_GetTick() - encoders[i]->prevSample);
			}
			encoders[i]->prevSample = HAL_GetTick();
		}
	}
}

void addToEncoders(encoderObj* encoder)
{
	encoderObj** temp = encoders;
	encodersCount++;
	encoders = malloc(sizeof(encoderObj*) * encodersCount);

	for (uint16_t i = 0; i < encodersCount - 1; i++)
	{
		encoders[i] = temp[i];
	}
	encoders[encodersCount - 1] = encoder;
	encoder->prevSample = -1;

	free(temp);
}
