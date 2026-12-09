#ifndef REGULATION_H
#define REGULATION_H

#include <stdint.h>

typedef enum
{
    REGULATION_AUTO = 0,
    REGULATION_MANUEL
} Regulation_Mode;

/* A appeler apres le demarrage des deux PWM. */
void Regulation_Init(void);

void Regulation_SetMode(Regulation_Mode mode);

/* Renvoie 1 si les seuils sont acceptes, sinon 0.
 * Temperature : arret < marche.
 * Humidite : 0 <= marche < arret <= 100.
 */
uint8_t Regulation_SetSeuils(float tempMarche, float tempArret,
                            float humMarche, float humArret);

/* Commandes manuelles limitees a 100 %. */
void Regulation_SetManuel(uint8_t ventiloPct, uint8_t pompePct);

/* A appeler regulierement dans la boucle principale.
 * Mesures en degres Celsius et en % d'humidite du sol.
 */
void Regulation_Update(float temperatureC, float humiditeSolPourcent);

#endif /* REGULATION_H */
