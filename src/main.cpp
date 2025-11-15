#include <Arduino.h>
#include <LiquidCrystal.h>

#include "config.h"
#include "queue.hpp"
#include "display_modes.hpp"



#define MINUTE_IN_MS 60000                        // Milliseconds in 1 minute
#define AVG_LOG_COUNT (MINUTE_IN_MS / LOG_PERIOD) // Sample count of average measurement buffer

// A multiplier to predict the actual CPM only using the counts of a shorter time (quick)
const float quickToFullMinuteMultiplier = (float)MINUTE_IN_MS / (LOG_PERIOD * QUICK_LOG_COUNT);
// Converts the uSv/h radiation to uSv/[LOG_PERIOD]
const float radiationQuickToDoseMultiplier = (float)LOG_PERIOD / (MINUTE_IN_MS * 60);


unsigned long previousMillis; // Timestamp of the latest log event


uint16_t counts = 0;     // Count of GM Tube interrupts
bool changeMode = false; // Was the mode button pressed

float accumulatedDose = 0; // Dose accumulated since startup

Queue<uint16_t, QUICK_LOG_COUNT> cpmPerSecondsQuick; // Quick measurement buffer
Queue<uint16_t, AVG_LOG_COUNT> cpmPerSecondsAvg;     // Full minute (avg) measurement buffer

const uint8_t pinGeiger = 2; // Geiger VIN pin
const uint8_t pinButton = 3; // Mode button pin

const int rs = 12, en = 11, d4 = 4, d5 = 5, d6 = 6, d7 = 7; // LCD pins
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// Micro prefix character
byte customChar_micro[8] = {
    0b00000,
    0b00000,
    0b10001,
    0b10001,
    0b10001,
    0b11001,
    0b10110,
    0b10000 };



// ==== Function delcarations ==================================

void logAndUpdate();

void updateDangerLvl(float radiation_uSvH);

void updateLoadingScreen();



// ==== Interrupts ==================================

/// @brief Counter interrupt
void tube_impulse_irq()
{
    counts++;
}

/// @brief Change mode button interrupt
void change_mode_irq()
{
    changeMode = true;
}



// ===================================================

void setup()
{
    lcd.begin(16, 2);

    lcd.createChar(0, customChar_micro);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("AWAITING DATA...");
    updateLoadingScreen();

    Serial.begin(9600);

    attachInterrupt(digitalPinToInterrupt(pinGeiger), tube_impulse_irq, FALLING);
    attachInterrupt(digitalPinToInterrupt(pinButton), change_mode_irq, RISING);

    Serial.println("started");

    //pinMode(pinBuzzer, OUTPUT);
    //tone(pinBuzzer, 1000, 500);
}



void loop()
{
    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis > LOG_PERIOD)
    {
        Serial.print("still running - ");
        Serial.println(currentMillis);
        previousMillis = currentMillis;
        logAndUpdate();
    }
}



/// @brief Log current CPM, do calculations and update display
void logAndUpdate()
{
    // log current counts of the past LOG_PERIOD
    cpmPerSecondsQuick.add(counts);
    cpmPerSecondsAvg.add(counts);
    counts = 0;

    uint32_t hoursUntilDanger = 0; // Max number of hours before reaching high risk in current radiation


    // quick measure radiation (reduced sample size)
    uint16_t cpmQuick = 0;            // CPM predicted by the quick buffer
    float radiationQuick_uSvH = -1.f; // Radiation in uSv/h predicted by the quick buffer
    if (cpmPerSecondsQuick.isReady())
    {
        for (size_t i = 0; i < QUICK_LOG_COUNT; i++)
            cpmQuick += cpmPerSecondsQuick[i];
        cpmQuick *= quickToFullMinuteMultiplier; // predict the actual (full minute) CPM

        radiationQuick_uSvH = (float)cpmQuick / USVH_PER_CPM;

        // calculate hoursUntilDanger
        if (radiationQuick_uSvH > AVERAGE_BACKGROUND_RADIATION)
            hoursUntilDanger = (uint32_t)(DANGEROUS_DOSE / (radiationQuick_uSvH - AVERAGE_BACKGROUND_RADIATION));

        accumulatedDose += radiationQuick_uSvH * radiationQuickToDoseMultiplier; // add dose within [LOG_PERIOD]

        updateDangerLvl(radiationQuick_uSvH);
    }


    // Measure average radiation within the last minute
    uint16_t cpmAvg = 0;            // CPM by the full minute buffer
    float radiationAvg_uSvH = -1.f; // Radiation in uSv/h by the full minute buffer
    if (cpmPerSecondsAvg.isReady())
    {
        for (size_t i = 0; i < AVG_LOG_COUNT; i++)
            cpmAvg += cpmPerSecondsAvg[i];

        radiationAvg_uSvH = (float)cpmAvg / USVH_PER_CPM;
    }


    if (cpmPerSecondsQuick.isReady()) // quick buffer ready
    {
        displayMode_update(&changeMode); // change display mode, if the button was pressed

        bool avgReady = cpmPerSecondsAvg.isReady(); // Is the average buffer ready

        switch (currMode)
        {
        case MODE_QUICK:
            displayMode_Quick(lcd, cpmQuick, radiationQuick_uSvH); // quick radiation
            break;
        case MODE_AVG:
            displayMode_Avg(lcd, cpmAvg, radiationAvg_uSvH, avgReady); // avg radiation
            break;
        case MODE_DOSE:
            displayMode_Dose(lcd, accumulatedDose, hoursUntilDanger); // dose and max duration before high risk
            break;
        case MODE_DANGER:
            displayMode_Danger(lcd, avgReady); // danger level
            break;
        }

        if (!avgReady)
            updateLoadingDots();

    }
    else // quick buffer is not ready
        updateLoadingScreen();
}



/// @brief Update the current danger level
/// @param radiation_uSvH The current radiation in uSv/h
void updateDangerLvl(float radiation_uSvH)
{
    if (radiation_uSvH < 0.21f)
        dangerLevel = DANGER_NOMINAL;
    else if (radiation_uSvH < 0.5f)
        dangerLevel = DANGER_LOW;
    else if (radiation_uSvH < 1.25f)
        dangerLevel = DANGER_MEDIUM;
    else if (radiation_uSvH < 3.f)
        dangerLevel = DANGER_HIGH;
    else if (radiation_uSvH < 10.f)
        dangerLevel = DANGER_EXTREME;
    else
        dangerLevel = DANGER_CRITICAL;
}



/// @brief Update loading screen by displaying number of ready samples in quick buffer
void updateLoadingScreen()
{
    lcd.setCursor(0, 1);
    lcd.print(cpmPerSecondsQuick.getSize());
    lcd.print(" / ");
    lcd.print(QUICK_LOG_COUNT);
    lcd.print(" samples ");
}