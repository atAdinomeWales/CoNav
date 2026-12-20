#ifndef LCD_HANDLER_H
#define LCD_HANDLER_H

#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define NUMBER_OF_PROFILES 4

#define PROFILE_LIST(X) \
    X(C172A, "C172 AIR") \
    X(C172L, "C172 Lam") \
    X(B738,  "B738")     \
    X(SR22,  "SR22")

#define AS_ENUM(id, str) PROFILE_##id,
enum Profiles : uint8_t { PROFILE_LIST(AS_ENUM) PROFILE_COUNT };

#define AS_STRING(id, str) str,
const char* const profileNames[] = { PROFILE_LIST(AS_STRING) };

extern LiquidCrystal_I2C lcd;


void backLightCall();
void LCDclearLine(uint8_t row);

#endif//LCD_HANDLER_H