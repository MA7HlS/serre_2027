#include "Regulation.h"
#include "Ventilo.h"
#include "Pompe.h"
#include <math.h>

static Regulation_Mode modeActuel = REGULATION_AUTO;

static float temperatureMarche = 28.0f;
static float temperatureArret  = 26.0f;
static float humiditeMarche    = 30.0f;
static float humiditeArret     = 40.0f;

static uint8_t ventiloActif = 0;
static uint8_t pompeActive = 0;
static uint8_t ventiloManuel = 0;
static uint8_t pompeManuelle = 0;

static void ArreterSorties(void)
{
    ventiloActif = 0;
    pompeActive = 0;
    Ventilo_SetPourcentage(0);
    Pompe_SetPourcentage(0);
}

void Regulation_Init(void)
{
    modeActuel = REGULATION_AUTO;
    temperatureMarche = 28.0f;
    temperatureArret = 26.0f;
    humiditeMarche = 30.0f;
    humiditeArret = 40.0f;
    ventiloManuel = 0;
    pompeManuelle = 0;
    ArreterSorties();
}

void Regulation_SetMode(Regulation_Mode mode)
{
    if (mode != REGULATION_AUTO && mode != REGULATION_MANUEL)
    {
        return;
    }

    if (mode != modeActuel)
    {
        modeActuel = mode;
        ventiloManuel = 0;
        pompeManuelle = 0;
        ArreterSorties();
    }
}

uint8_t Regulation_SetSeuils(float tempMarche, float tempArret,
                            float humMarche, float humArret)
{
    if (!isfinite(tempMarche) || !isfinite(tempArret) ||
        !isfinite(humMarche) || !isfinite(humArret))
    {
        return 0;
    }

    if (tempArret >= tempMarche ||
        humMarche < 0.0f || humArret > 100.0f ||
        humMarche >= humArret)
    {
        return 0;
    }

    temperatureMarche = tempMarche;
    temperatureArret = tempArret;
    humiditeMarche = humMarche;
    humiditeArret = humArret;
    return 1;
}

void Regulation_SetManuel(uint8_t ventiloPct, uint8_t pompePct)
{
    ventiloManuel = (ventiloPct > 100U) ? 100U : ventiloPct;
    pompeManuelle = (pompePct > 100U) ? 100U : pompePct;
}

void Regulation_Update(float temperatureC, float humiditeSolPourcent)
{
    if (modeActuel == REGULATION_MANUEL)
    {
        Ventilo_SetPourcentage(ventiloManuel);
        Pompe_SetPourcentage(pompeManuelle);
        return;
    }

    /* Une temperature non numerique coupe la ventilation. */
    if (!isfinite(temperatureC))
    {
        ventiloActif = 0;
    }
    else if (temperatureC >= temperatureMarche)
    {
        ventiloActif = 1;
    }
    else if (temperatureC <= temperatureArret)
    {
        ventiloActif = 0;
    }

    /* Une humidite invalide coupe l'arrosage. */
    if (!isfinite(humiditeSolPourcent) ||
        humiditeSolPourcent < 0.0f ||
        humiditeSolPourcent > 100.0f)
    {
        pompeActive = 0;
    }
    else if (humiditeSolPourcent <= humiditeMarche)
    {
        pompeActive = 1;
    }
    else if (humiditeSolPourcent >= humiditeArret)
    {
        pompeActive = 0;
    }

    Ventilo_SetPourcentage(ventiloActif ? 100U : 0U);
    Pompe_SetPourcentage(pompeActive ? 100U : 0U);
}
