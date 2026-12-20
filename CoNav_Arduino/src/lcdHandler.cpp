#include "lcdHandler.h"

static bool backlight = true;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void backLightCall(){
  if (backlight){
    lcd.noBacklight();
  } else {
    lcd.backlight();
  }
  backlight = !backlight;
}

void LCDclearLine(uint8_t row) {
  lcd.setCursor(0, row);
  lcd.print(F("                "));
}