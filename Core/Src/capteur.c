
#include "capteur.h"
#include <math.h>

static ADC_HandleTypeDef *s_hadc = NULL;

static float lire_tension_canal(uint32_t channel)      /* tension en V sur un canal ADC */
{
    ADC_ChannelConfTypeDef config = {0};
    float volts = NAN;

    if (s_hadc == NULL)
    {
        return NAN;
    }

    config.Channel = channel;
    config.Rank = ADC_REGULAR_RANK_1;
    config.SamplingTime = ADC_SAMPLINGTIME_COMMON_1;

    if ((HAL_ADC_ConfigChannel(s_hadc, &config) != HAL_OK) || (HAL_ADC_Start(s_hadc) != HAL_OK))
    {
        return NAN;
    }
    if (HAL_ADC_PollForConversion(s_hadc, 10) == HAL_OK)
    {
        volts = ((float)HAL_ADC_GetValue(s_hadc) / ADC_MAX_VAL) * VREF_VOLTS;
    }
    HAL_ADC_Stop(s_hadc);
    return volts;
}

void Capteur_Init(ADC_HandleTypeDef *hadc)
{
    s_hadc = hadc;
    if (s_hadc != NULL)
    {
        if (HAL_ADCEx_Calibration_Start(s_hadc) != HAL_OK)
        {
            s_hadc = NULL;
        }
    }
}

float Capteur_LireTemperature(void)             /* PB0 : ADC1_IN8 */
{
    float volts = lire_tension_canal(ADC_CHANNEL_8);

    return ((volts - TEMP_V_AT_0C) / TEMP_SLOPE_V_PER_C) + TEMP_OFFSET_C;
}

float Capteur_LireHumidite(void)                /* PB1 : ADC1_IN9 */
{
    float volts = lire_tension_canal(ADC_CHANNEL_9);
    float hum = ((MOIST_V_DRY - volts) / (MOIST_V_DRY - MOIST_V_WET)) * 100.0f;

    if (hum < 0.0f)
    {
        hum = 0.0f;
    }
    if (hum > 100.0f)
    {
        hum = 100.0f;
    }
    return hum;
}

float Capteur_LireTensionHumidite(void)
{
    return lire_tension_canal(ADC_CHANNEL_9);
}

float Capteur_LireTensionTemperature(void)
{
    return lire_tension_canal(ADC_CHANNEL_8);
}
