#pragma once

#include <LiquidCrystal.h>


typedef enum Mode
{
    MODE_QUICK = 0,
    MODE_AVG = 1,
    MODE_DOSE = 2,
    MODE_DANGER = 3,
} Mode;

extern Mode currMode;

typedef enum DangerLevel
{
    DANGER_NOMINAL = 0,
    DANGER_LOW = 1,
    DANGER_MEDIUM = 2,
    DANGER_HIGH = 3,
    DANGER_EXTREME = 4,
    DANGER_CRITICAL = 5
} DangerLevel;

extern DangerLevel dangerLevel;


void displayMode_update(bool* changeMode);


void displayMode_Quick(LiquidCrystal& lcd, uint16_t cpmQuick, float radiationQuick_Sv);

void displayMode_Avg(LiquidCrystal& lcd, uint16_t cpmAvg, float radiationAvg_uSvh, bool avgReady);

void displayMode_Dose(LiquidCrystal& lcd, float dose, uint32_t hoursUntilDanger);

void displayMode_Danger(LiquidCrystal& lcd, bool avgReady);


void updateLoadingDots();