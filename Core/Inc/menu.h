
#ifndef MENU_H
#define MENU_H

#include "main.h"

typedef enum
{
    MENU_MODE_AUTO = 0,
    MENU_MODE_MANUAL
} menu_mode_t;

typedef struct
{
    menu_mode_t mode;
    int16_t temp_setpoint;      /* en 0,1 °C (250 = 25,0 °C) */
    uint8_t hum_setpoint;       /* en %                      */
    uint8_t pump_manual;        /* 1 = ON (mode manuel)      */
    uint8_t fan_manual;         /* 1 = ON (mode manuel)      */
} menu_config_t;

void menu_init(void);
void menu_update(int16_t temperature, uint8_t humidity);    /* temperature en 0,1 °C, humidity en % */
int menu_get_config(menu_config_t *config);                 /* 0 si OK, -1 si config == NULL */

#endif /* MENU_H */
