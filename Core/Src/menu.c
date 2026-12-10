
#include "menu.h"
#include "lcd.h"
#include "buttons.h"
#include <stdio.h>

#define TEMP_MIN        100     /* 10,0 °C */
#define TEMP_MAX        400     /* 40,0 °C */
#define TEMP_STEP       5
#define HUM_MIN         10     /* marge pour l hysteresis de 10 points */
#define HUM_MAX         100
#define HUM_STEP        5
#define REFRESH_MS      500
#define TIMEOUT_MS      30000   /* retour accueil après 30 s sans appui */
#define NB_ITEMS        4

typedef enum
{
    SCREEN_HOME = 0,
    SCREEN_MENU,
    SCREEN_MODE,
    SCREEN_TEMP,
    SCREEN_HUM,
    SCREEN_MANUAL
} screen_t;

static const char *item_name[NB_ITEMS] = {"Mode", "Consigne temp.", "Consigne hum.", "Cmd manuelle"};
static const screen_t item_screen[NB_ITEMS] = {SCREEN_MODE, SCREEN_TEMP, SCREEN_HUM, SCREEN_MANUAL};

static screen_t screen;
static uint8_t item;                /* entrée choisie dans le menu     */
static uint8_t device;              /* manuel : 0 = pompe, 1 = ventilo */
static menu_config_t config;        /* configuration validée           */
static menu_config_t draft;         /* copie modifiée pendant un réglage */
static int16_t meas_temp;
static uint8_t meas_hum;
static uint32_t t_activity;
static uint32_t t_refresh;
static uint8_t redraw;

static void format_temp(char *text, uint8_t size, int16_t value)    /* 253 -> "25.3" */
{
    if (value == INT16_MIN)
    {
        snprintf(text, size, "ERR");
        return;
    }
    const char *sign = "";

    if (value < 0)
    {
        sign = "-";
        value = (int16_t)(-value);
    }
    snprintf(text, size, "%s%d.%d", sign, value / 10, value % 10);
}

static void show(void)
{
    char l1[20] = "";
    char l2[20] = "";
    char t[10];

    switch (screen)
    {
    case SCREEN_HOME:
        format_temp(t, sizeof(t), meas_temp);
        if (meas_hum == UINT8_MAX)
            snprintf(l1, sizeof(l1), "T:%sC H:ERR", t);
        else
            snprintf(l1, sizeof(l1), "T:%sC H:%3d%%", t, meas_hum);
        snprintf(l2, sizeof(l2), "%-8s OK:Menu", (config.mode == MENU_MODE_AUTO) ? "Auto" : "Manuel");
        break;
    case SCREEN_MENU:
        snprintf(l1, sizeof(l1), "-- MENU --");
        snprintf(l2, sizeof(l2), "> %s", item_name[item]);
        break;
    case SCREEN_MODE:
        snprintf(l1, sizeof(l1), "Mode");
        snprintf(l2, sizeof(l2), "<  %s  >", (draft.mode == MENU_MODE_AUTO) ? "Auto" : "Manuel");
        break;
    case SCREEN_TEMP:
        format_temp(t, sizeof(t), draft.temp_setpoint);
        snprintf(l1, sizeof(l1), "Consigne temp.");
        snprintf(l2, sizeof(l2), "<  %s C  >", t);
        break;
    case SCREEN_HUM:
        snprintf(l1, sizeof(l1), "Consigne hum.");
        snprintf(l2, sizeof(l2), "<  %d %%  >", draft.hum_setpoint);
        break;
    case SCREEN_MANUAL:
        if (config.mode == MENU_MODE_AUTO)
        {
            snprintf(l1, sizeof(l1), "Mode Auto actif");
            snprintf(l2, sizeof(l2), "Retour: quitter");
        }
        else
        {
            snprintf(l1, sizeof(l1), "%cPompe  : %s", (device == 0) ? '>' : ' ', config.pump_manual ? "ON" : "OFF");
            snprintf(l2, sizeof(l2), "%cVentil.: %s", (device == 1) ? '>' : ' ', config.fan_manual ? "ON" : "OFF");
        }
        break;
    }
    lcd_write_line(0, l1);
    lcd_write_line(1, l2);
}

static void handle(button_t b)
{
    switch (screen)
    {
    case SCREEN_HOME:
        if (b == BUTTON_OK)
        {
            item = 0;
            screen = SCREEN_MENU;
        }
        break;

    case SCREEN_MENU:
        if (b == BUTTON_UP)
        {
            item = (uint8_t)((item + NB_ITEMS - 1) % NB_ITEMS);
        }
        else if (b == BUTTON_DOWN)
        {
            item = (uint8_t)((item + 1) % NB_ITEMS);
        }
        else if (b == BUTTON_BACK)
        {
            screen = SCREEN_HOME;
        }
        else if (b == BUTTON_OK)
        {
            draft = config;
            device = 0;
            screen = item_screen[item];
        }
        break;

    case SCREEN_MODE:
        if ((b == BUTTON_UP) || (b == BUTTON_DOWN))
        {
            draft.mode = (draft.mode == MENU_MODE_AUTO) ? MENU_MODE_MANUAL : MENU_MODE_AUTO;
        }
        else if (b == BUTTON_OK)
        {
            config.mode = draft.mode;
            config.pump_manual = 0;     /* sécurité : tout à l'arrêt */
            config.fan_manual = 0;
            screen = SCREEN_MENU;
        }
        else if (b == BUTTON_BACK)
        {
            screen = SCREEN_MENU;
        }
        break;

    case SCREEN_TEMP:
        if ((b == BUTTON_UP) && (draft.temp_setpoint < TEMP_MAX))
        {
            draft.temp_setpoint += TEMP_STEP;
        }
        else if ((b == BUTTON_DOWN) && (draft.temp_setpoint > TEMP_MIN))
        {
            draft.temp_setpoint -= TEMP_STEP;
        }
        else if (b == BUTTON_OK)
        {
            config.temp_setpoint = draft.temp_setpoint;
            screen = SCREEN_MENU;
        }
        else if (b == BUTTON_BACK)
        {
            screen = SCREEN_MENU;
        }
        break;

    case SCREEN_HUM:
        if ((b == BUTTON_UP) && (draft.hum_setpoint < HUM_MAX))
        {
            draft.hum_setpoint += HUM_STEP;
        }
        else if ((b == BUTTON_DOWN) && (draft.hum_setpoint > HUM_MIN))
        {
            draft.hum_setpoint -= HUM_STEP;
        }
        else if (b == BUTTON_OK)
        {
            config.hum_setpoint = draft.hum_setpoint;
            screen = SCREEN_MENU;
        }
        else if (b == BUTTON_BACK)
        {
            screen = SCREEN_MENU;
        }
        break;

    case SCREEN_MANUAL:
        if (b == BUTTON_BACK)
        {
            screen = SCREEN_MENU;
        }
        else if (config.mode == MENU_MODE_MANUAL)
        {
            if ((b == BUTTON_UP) || (b == BUTTON_DOWN))
            {
                device = (device == 0) ? 1 : 0;
            }
            else if (b == BUTTON_OK)
            {
                if (device == 0)
                {
                    config.pump_manual = (config.pump_manual == 0) ? 1 : 0;
                }
                else
                {
                    config.fan_manual = (config.fan_manual == 0) ? 1 : 0;
                }
            }
        }
        break;
    }
}

void menu_init(void)
{
    config.mode = MENU_MODE_AUTO;
    config.temp_setpoint = 260;     /* 26,0 °C : marche a 28, arret a 26 */
    config.hum_setpoint = 40;       /* 40 %    */
    config.pump_manual = 0;
    config.fan_manual = 0;
    draft = config;

    screen = SCREEN_HOME;
    item = 0;
    device = 0;
    meas_temp = 0;
    meas_hum = 0;

    lcd_init();
    buttons_init();

    t_activity = HAL_GetTick();
    t_refresh = t_activity;
    redraw = 1;
}

void menu_update(int16_t temperature, uint8_t humidity)
{
    uint32_t now = HAL_GetTick();
    button_t b;

    meas_temp = temperature;
    meas_hum = humidity;

    b = buttons_get_event();
    while (b != BUTTON_NONE)
    {
        t_activity = now;
        handle(b);
        redraw = 1;
        b = buttons_get_event();
    }

    if ((screen != SCREEN_HOME) && ((now - t_activity) >= TIMEOUT_MS))
    {
        screen = SCREEN_HOME;
        redraw = 1;
    }
    if ((screen == SCREEN_HOME) && ((now - t_refresh) >= REFRESH_MS))
    {
        redraw = 1;
    }

    if (redraw == 1)
    {
        show();
        t_refresh = now;
        redraw = 0;
    }
}

int menu_get_config(menu_config_t *out)
{
    if (out == NULL)
    {
        return -1;
    }
    *out = config;
    return 0;
}
