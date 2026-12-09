/*
 * Ventilo.c
 *
 *  Created on: Nov 26, 2026
 *      Author: lazen
 */
#include "Ventilo.h"
#include "main.h"

extern TIM_HandleTypeDef htim17;

void Ventilo_SetPourcentage(uint8_t pourcentage)
{
    if (pourcentage > 100)
    {
        pourcentage = 100;
    }

    __HAL_TIM_SET_COMPARE(&htim17, TIM_CHANNEL_1, pourcentage);
}

