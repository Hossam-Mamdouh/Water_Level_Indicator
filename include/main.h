#ifndef MAIN_H
#define MAIN_H

// System includes
#include "arduino_secrets.h"    // Arduino IoT Cloud secrets (SSID, PASS, etc.)
#include "thingProperties.h"    // Arduino IoT Cloud Thing properties
#include <Wire.h>               // I2C communication control library.
#include <LiquidCrystal_I2C.h>  // LCD control library via I2C.

// Pin definitions
#define Mode_Button 39  // Manual or automatic mode button.
#define Pump_Button 36  // Pump control button.
#define INC_Button 34   // Increase button for changing values.
#define DEC_Button 35   // Decrease button for changing values.
#define OK_Button 32    // Confirm button.
#define trig 16         // Trigger pin for distance sensor.
#define echo 18         // Echo pin for distance sensor.
#define Buzzer 17       // Buzzer pin (sound).
#define Relay_Pin 4     // Relay control pin for the pump.
#define LED_100 33      // LED to indicate 100% water level.
#define LED_80 27       // LED to indicate 80% water level.
#define LED_70 26       // LED to indicate 70% water level.
#define LED_50 25       // LED to indicate 50% water level.
#define LED_30 23       // LED to indicate 30% water level.
#define LED_20 14       // LED to indicate 20% water level.
#define LED_10 13       // LED to indicate 10% water level.

// Function prototypes
void Get_Distance(void);                // Measure distance using the Ultrasonic sensor.
void Display(int Level, int Distance);  // Display water level and distance on LCD.
void Level_Up(void);                    // Increase the maximum water level setting.
void Level_Down(void);                  // Decrease the maximum water level setting.
void Empty(void);                       // Handle empty tank scenario.

#endif // MAIN_H