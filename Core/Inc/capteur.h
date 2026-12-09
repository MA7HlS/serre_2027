
#ifndef CAPTEUR_H
#define CAPTEUR_H

#include "main.h"

#define ADC_MAX_VAL         4095.0f
#define VREF_VOLTS          3.30f

#define MOIST_V_DRY         2.08f   /* tension sol sec / air (0 %)      */
#define MOIST_V_WET         1.24f   /* tension dans l'eau (100 %)       */

#define TEMP_V_AT_0C        0.50f   /* tension du TMP235 à 0 °C         */
#define TEMP_SLOPE_V_PER_C  0.01f   /* 10 mV / °C                       */
#define TEMP_OFFSET_C       0.0f    /* correction après étalonnage      */

void Capteur_Init(ADC_HandleTypeDef *hadc);     /* calibre l'ADC */
float Capteur_LireTemperature(void);            /* en °C         */
float Capteur_LireHumidite(void);               /* en %, 0 à 100 */
float Capteur_LireTensionHumidite(void);        /* en V          */
float Capteur_LireTensionTemperature(void);     /* en V          */

#endif /* CAPTEUR_H */
