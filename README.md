# Serre intelligente – Projet Microcontrôleur

Démonstrateur de mini serre automatisée, réalisé sur une carte NUCLEO-G031K8 (STM32G031K8) dans le cadre du module Microcontrôleur du cycle ingénieur (CESI, 2025-2026).

Le système mesure la température de l'air et l'humidité du sol, puis commande un ventilateur et une pompe d'arrosage. Il fonctionne sans ordinateur : un écran LCD et quatre boutons permettent de consulter les mesures, de régler les consignes et de passer en commande manuelle.

**Équipe :** Loris · Mathis · Rémi

---

## Fonctionnalités

- Mesure de la température (capteur analogique TMP235) et de l'humidité du sol (capteur capacitif).
- Régulation automatique à hystérésis du ventilateur et de la pompe, avec consignes réglables.
- Mode manuel : activation de la pompe et du ventilateur depuis le menu.
- Interface locale : écran LCD 16x2 (HD44780, mode 4 bits) et 4 boutons avec anti-rebond et répétition automatique.

## Matériel

| Élément | Référence / rôle |
|---|---|
| Carte | NUCLEO-G031K8 (horloge 16 MHz, oscillateur interne HSI) |
| Température | TMP235 (10 mV/°C, 0,5 V à 0 °C), alimenté en 3,3 V |
| Humidité du sol | Capteur capacitif analogique |
| Écran | LCD 16x2 compatible HD44780 |
| Interface | 4 boutons poussoirs (Haut, Bas, Valider, Retour) |
| Puissance | Module L298N (deux voies) |
| Actionneurs | Pompe à eau (5 V) et ventilateur |

## Affectation des broches

| Fonction | Broche | Détail |
|---|---|---|
| Température | PB0 | ADC1_IN8 |
| Humidité | PB1 | ADC1_IN9 |
| Pompe | PB8 | PWM, TIM16 canal 1, vers IN1 du L298N |
| Ventilateur | PB9 | PWM, TIM17 canal 1, vers IN3 du L298N |
| LCD RS / E | PB3 / PB4 | R/W relié à la masse |
| LCD D4 / D5 / D6 / D7 | PB5 / PB6 / PB7 / PA8 | mode 4 bits |
| Bouton Haut / Bas | PA0 / PA1 | entrées avec pull-up, appui = niveau bas |
| Bouton Valider / Retour | PA4 / PA5 | entrées avec pull-up, appui = niveau bas |
| Liaison série | PA2 / PA3 | USART2 (port série virtuel de la carte) |
| LED témoin | PC6 (LD3) | change d'état à chaque mesure |

## Organisation du code

Le code est découpé par responsabilité : un couple `.c` / `.h` par fonction.

| Fichiers | Rôle |
|---|---|
| `main.c` | Initialisation des périphériques et boucle principale |
| `capteur.c` / `capteur.h` | Calibration de l'ADC, lecture des tensions, conversion en °C et en % |
| `regulation.c` / `Regulation.h` | Modes auto et manuel, seuils, hystérésis |
| `menu.c` / `menu.h` | Machine à états du menu, configuration utilisateur, affichage |
| `buttons.c` / `buttons.h` | Lecture des boutons, anti-rebond, répétition |
| `lcd.c` / `lcd.h` | Pilote de l'écran en mode 4 bits |
| `Pompe.c` / `Pompe.h` | Commande PWM de la pompe (0 à 100 %) |
| `Ventilo.c` / `Ventilo.h` | Commande PWM du ventilateur (0 à 100 %) |
| `stm32g0xx_*`, `system_stm32g0xx.c`, `syscalls.c`, `sysmem.c` | Fichiers générés par STM32CubeIDE / CubeMX |

Les fichiers modifiables par l'équipe sont ceux du tableau, hors dernière ligne.

### Principe de la boucle principale

1. Lecture des boutons (une lecture toutes les 10 ms).
2. Toutes les 500 ms : mesure de la température et de l'humidité, changement d'état de la LED, envoi du message série.
3. Mise à jour du menu et de l'écran.
4. Lecture de la configuration du menu, calcul des seuils, transmission du mode et des commandes manuelles.
5. Régulation : commande de la pompe et du ventilateur.

Les mesures circulent entre modules sous forme de dixièmes de degré (`int16_t`, 25,3 °C = 253) et de pourcentage entier (`uint8_t`). En cas de mesure invalide, `INT16_MIN` et `255` sont transmis et l'écran affiche `ERR`.

## Régulation automatique

Les consignes sont réglables depuis le menu ; les seuils de marche en sont déduits.

| Actionneur | Mise en marche (100 %) | Arrêt (0 %) | Valeurs par défaut |
|---|---|---|---|
| Ventilateur | température ≥ consigne + 2 °C | température ≤ consigne | 28 °C / 26 °C |
| Pompe | humidité ≤ consigne − 10 points | humidité ≥ consigne | 30 % / 40 % |

Entre les deux seuils, l'état précédent est conservé (hystérésis). Une mesure invalide coupe l'actionneur concerné. Le changement de mode arrête la pompe et le ventilateur.

## Utilisation

Écran d'accueil :* température, humidité et mode courant. `Valider` ouvre le menu.

| Entrée du menu | Réglage |
|---|---|
| Mode | Auto / Manuel |
| Consigne temp. | 10 à 40 °C, pas de 0,5 °C (défaut 26 °C) |
| Consigne hum. | 10 à 100 %, pas de 5 % (défaut 40 %) |
| Cmd manuelle | Pompe et ventilateur ON / OFF (mode Manuel uniquement) |

- `Haut` / `Bas` : choisir une entrée ou modifier une valeur (maintien : répétition automatique).
- `Valider` : entrer dans une entrée ou enregistrer le réglage.
- `Retour` : annuler et revenir à l'écran précédent.
- Sans appui pendant 30 s, l'écran revient à l'accueil.


