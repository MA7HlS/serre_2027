/*
 * Ventilo.h
 *
 *  Created on: Nov 26, 2026
 *      Author: lazen
 */


#ifndef VENTILO_H
#define VENTILO_H

#include <stdint.h>

/* Regle la commande PWM entre 0 et 100 %. */
void Ventilo_SetPourcentage(uint8_t pourcentage);

#endif /* VENTILO_H */
