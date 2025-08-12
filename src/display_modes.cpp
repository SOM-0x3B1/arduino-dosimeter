#include "display_modes.hpp"

#include <Arduino.h>


uint8_t cdot = 0;                                                                                // Index of current frame of the loading dots animation
const char* loadingDotsAnimation[4] = { "   ", ".  ", ".. ", "..." };                              // Frames of the loading dots animation
const char* dangerLevelLabels[6] = { "nominal", "low", "medium", "high", "EXTREME", "!CRITCAL!" }; // Labels for each danger level

Mode currMode = MODE_QUICK;               // Current display mode
DangerLevel dangerLevel = DANGER_NOMINAL; // Current danger level



void printLoadingDots(LiquidCrystal& lcd);



/// @brief Cycle through the display mode when the button was pressed
/// @param changeMode Was the button pressed
void displayMode_update(bool* changeMode)
{
    if (*changeMode)
    {
        if (currMode == MODE_DANGER)
            currMode = MODE_QUICK; // reset
        else
            currMode = (Mode)(currMode + 1); // increment

        *changeMode = false;
    }
}



/// @brief Display fullscreen info about the >quick< measurement buffer
/// @param lcd Target LiquidCrystal display
/// @param cpmQuick Current quick (predicted) CPM
/// @param radiationQuick_Sv Current quick (predicted) radiation
void displayMode_Quick(LiquidCrystal& lcd, uint16_t cpmQuick, float radiationQuick_Sv)
{
    lcd.clear();

    lcd.print(cpmQuick);
    lcd.print(" CPM");

    lcd.setCursor(9, 0);
    lcd.print(">quick<");

    lcd.setCursor(0, 1);
    lcd.print(radiationQuick_Sv);
    lcd.print(" ");
    lcd.write((byte)0); // write custom micro character
    lcd.print("Sv/h");
}



/// @brief Display fullscreen info about the >average< measurement buffer
/// @param lcd Target LiquidCrystal display
/// @param cpmAvg Current average CPM
/// @param radiationAvg_uSvh Current average radiation
/// @param avgReady Is the average buffer ready
void displayMode_Avg(LiquidCrystal& lcd, uint16_t cpmAvg, float radiationAvg_uSvh, bool avgReady)
{
    lcd.clear();

    if (avgReady)
        lcd.print(cpmAvg);
    else
        printLoadingDots(lcd);
    lcd.print(" CPM");

    lcd.setCursor(11, 0);
    lcd.print(">avg<");

    lcd.setCursor(0, 1);
    if (avgReady)
        lcd.print(radiationAvg_uSvh);
    else
        printLoadingDots(lcd);

    lcd.print(" ");
    lcd.write((byte)0); // write custom micro character
    lcd.print("Sv/h");
}



/// @brief Display fullscreen info about the accumulated dose (since restart) and max safe duration of safe
/// @param lcd Target LiquidCrystal display
/// @param dose Accumulated dose
/// @param hoursUntilDanger Max number of hours before reaching statistically significant risk in current radiation
void displayMode_Dose(LiquidCrystal& lcd, float dose, uint32_t hoursUntilDanger)
{
    lcd.clear();

    lcd.setCursor(0, 0);

    if (hoursUntilDanger == 0)
        lcd.print('-');
    else if (hoursUntilDanger <= 72) // < 3 days
    {
        lcd.print((int)hoursUntilDanger);
        lcd.print("h");
    }
    else if (hoursUntilDanger <= 8760) // < 1 year
    {
        lcd.print((int)(hoursUntilDanger / 24));
        lcd.print("d");
    }
    else if (hoursUntilDanger < 438000) // < 50 years
    {
        lcd.print((float)hoursUntilDanger / 24 / 365, 1);
        lcd.print("y");
    }
    else
    {
        lcd.print((int)(hoursUntilDanger / 24 / 365));
        lcd.print("y");
    }

    lcd.setCursor(0, 1);
    lcd.print(dose, 5);
    lcd.print(" ");
    lcd.write((byte)0); // write custom micro character
    lcd.print("Sv");

    lcd.setCursor(10, 0);
    lcd.print(">dose<");
}



/// @brief Display fullscreen info about the current danger level
/// @param lcd Target LiquidCrystal display
/// @param avgReady Is the average buffer ready
void displayMode_Danger(LiquidCrystal& lcd, bool avgReady)
{
    lcd.clear();

    lcd.setCursor(0, 1);

    lcd.print(dangerLevelLabels[(int)dangerLevel]);

    lcd.setCursor(10, 0);
    lcd.print(">risk<");
}



/// @brief Print the current "frame" of the loading dots animation
void printLoadingDots(LiquidCrystal& lcd)
{
    lcd.print(loadingDotsAnimation[cdot]);
}

/// @brief Cycle through the loading dots animation frames
void updateLoadingDots()
{
    cdot++;
    if (cdot > 3)
        cdot = 0;
}