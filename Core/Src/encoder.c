/*
 * encoder.c
 *
 *  Created on: Dec 29, 2026
 *      Author: gavin
 */

#include "encoder.h"

void initEncoder(encoderObj* encoder, TIM_HandleTypeDef* htim)
{
	encoderObj** temp = encoders;
	encodersCount++;
	encoders = malloc(sizeof(encoderObj*) * encodersCount);

	for (uint16_t i = 0; i < encodersCount - 1; i++)
	{
		encoders[i] = temp[i];
	}
	encoders[encodersCount - 1] = encoder;

	free(temp);

	encoder->htim = htim;
	encoder->count = 0;
	HAL_TIM_Encoder_Start(htim, TIM_CHANNEL_ALL);
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	for (uint16_t i = 0; i < encodersCount - 1; i++)
	{
		if (encoders[i]->htim == htim)
			encoders[i]->count = __HAL_TIM_GET_COUNTER(htim);
	}
}
