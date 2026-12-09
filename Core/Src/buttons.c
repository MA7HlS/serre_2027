
#include "buttons.h"

#define SAMPLE_MS        10     /* période de lecture                  */
#define DEBOUNCE_COUNT   3      /* lectures identiques pour valider    */
#define REPEAT_DELAY_MS  500    /* maintien avant répétition (Haut/Bas) */
#define REPEAT_MS        150    /* période de répétition               */
#define NB               5      /* cases 1 à 4 = boutons, case 0 inutilisée */

static GPIO_TypeDef *const port[NB] = {NULL, Bouton_Haut_GPIO_Port, Bouton_Bas_GPIO_Port,
                                       Bouton_Valider_GPIO_Port, Bouton_Retour_GPIO_Port};
static const uint16_t pin[NB] = {0, Bouton_Haut_Pin, Bouton_Bas_Pin,
                                 Bouton_Valider_Pin, Bouton_Retour_Pin};

static uint8_t  pressed[NB];    /* état validé (1 = appuyé)  */
static uint8_t  count[NB];      /* lectures différentes de suite */
static uint8_t  event[NB];      /* appui pas encore traité   */
static uint32_t t_press[NB];
static uint32_t t_repeat[NB];
static uint32_t t_sample;

void buttons_init(void)
{
    uint8_t i;

    for (i = 0; i < NB; i++)
    {
        pressed[i] = 0;
        count[i] = 0;
        event[i] = 0;
    }
    t_sample = HAL_GetTick();
}

void buttons_update(void)
{
    uint32_t now = HAL_GetTick();
    uint8_t b;
    uint8_t reading;

    if ((now - t_sample) < SAMPLE_MS)
    {
        return;
    }
    t_sample = now;

    for (b = BUTTON_UP; b <= BUTTON_BACK; b++)
    {
        reading = (HAL_GPIO_ReadPin(port[b], pin[b]) == GPIO_PIN_RESET);   /* actif à 0 */

        if (reading != pressed[b])
        {
            count[b]++;
            if (count[b] >= DEBOUNCE_COUNT)
            {
                pressed[b] = reading;
                count[b] = 0;
                if (reading == 1)
                {
                    event[b] = 1;
                    t_press[b] = now;
                    t_repeat[b] = now;
                }
            }
        }
        else
        {
            count[b] = 0;
            if ((reading == 1) && ((b == BUTTON_UP) || (b == BUTTON_DOWN)) &&
                ((now - t_press[b]) >= REPEAT_DELAY_MS) && ((now - t_repeat[b]) >= REPEAT_MS))
            {
                event[b] = 1;
                t_repeat[b] = now;
            }
        }
    }
}

button_t buttons_get_event(void)
{
    uint8_t b;

    for (b = BUTTON_UP; b <= BUTTON_BACK; b++)
    {
        if (event[b] == 1)
        {
            event[b] = 0;
            return (button_t)b;
        }
    }
    return BUTTON_NONE;
}
