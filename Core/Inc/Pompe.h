/*
 * Pompe.h
 *
 *  Created on: Nov 26, 2026
 *      Author: lazen
 */
#ifndef POMPE_H
#define POMPE_H

#include <stdint.h>

/* Regle la commande PWM entre 0 et 100 %. */
void Pompe_SetPourcentage(uint8_t pourcentage);

#endif /* POMPE_H */
