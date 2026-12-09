
#ifndef BUTTONS_H
#define BUTTONS_H

#include "main.h"

typedef enum
{
    BUTTON_NONE = 0,
    BUTTON_UP,          /* Bouton_Haut    */
    BUTTON_DOWN,        /* Bouton_Bas     */
    BUTTON_OK,          /* Bouton_Valider */
    BUTTON_BACK         /* Bouton_Retour  */
} button_t;


void buttons_init(void);
void buttons_update(void);
button_t buttons_get_event(void);

#endif /* BUTTONS_H */
