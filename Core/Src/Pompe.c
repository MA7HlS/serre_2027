/*
 * Pompe.c
 *
 *  Created on: Nov 26, 2026
 *      Author: lazen
 */
#include "Pompe.h"
#include "main.h"

extern TIM_HandleTypeDef htim16;

void Pompe_SetPourcentage(uint8_t pourcentage)
{
    if (pourcentage > 100)
    {
        pourcentage = 100;
    }

    __HAL_TIM_SET_COMPARE(&htim16, TIM_CHANNEL_1, pourcentage);
}

