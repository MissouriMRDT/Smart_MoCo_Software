/*
 * VNH.c
 *
 *  Created on: Dec 1, 2026
 *      Author: aiden
 */


#include "VNH.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>


#define tolerance 2500//TODO: Callibrate
#define softLimit 150

uint16_t ARR = 65535;

void DriveMotor(float speed, uint8_t mode, float currPosition) {
	//Duty Cycle = CRR/ARR

	float power_percent = fabsf(speed) / (float) 30;
	if (power_percent > 1.0) power_percent = 1.0;
	uint16_t duty_cycle = (uint16_t) (power_percent * ARR);
	printf("Duty: %d\n", duty_cycle);

	if (duty_cycle < tolerance) duty_cycle = 0;


	//HARD limits
	if (HAL_GPIO_ReadPin(LIM_A_GPIO_Port, LIM_A_Pin)) {
		HAL_GPIO_WritePin(IN_A_GPIO_Port, IN_A_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(IN_B_GPIO_Port, IN_B_Pin, GPIO_PIN_RESET);
		return;
	}

	//soft limits
	if (fabsf(currPosition) >= softLimit) {
		HAL_GPIO_WritePin(IN_A_GPIO_Port, IN_A_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(IN_B_GPIO_Port, IN_B_Pin, GPIO_PIN_RESET);
		return;
	}


	TIM14->CCR1 = duty_cycle;

	switch (mode) {
	case 0://forward
		printf("Moving Forward\n\n\n");
		HAL_GPIO_WritePin(IN_A_GPIO_Port, IN_A_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(IN_B_GPIO_Port, IN_B_Pin, GPIO_PIN_RESET);
		break;
	case 1://backward
		printf("Moving Backward\n\n\n");
		HAL_GPIO_WritePin(IN_A_GPIO_Port, IN_A_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(IN_B_GPIO_Port, IN_B_Pin, GPIO_PIN_SET);
		break;
	default:
		TIM14->CCR1 = 0;
		printf("Stopped\n\n\n");
		HAL_GPIO_WritePin(IN_A_GPIO_Port, IN_A_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(IN_B_GPIO_Port, IN_B_Pin, GPIO_PIN_RESET);
		break;
	}

}
