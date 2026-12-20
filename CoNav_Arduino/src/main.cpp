#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "compontentsHandler.h"
#include "pinMaster.h"
#include "lcdHandler.h"

encoder *ENC1;
encoder *ENC2;
encoder *ENC3;
encoder *ENC4;

neoBttnGrid BTTN_GRID;

switch_t *SWT1;

static bool profilePicked = false;
uint8_t profileSelect = 1;

static void drawProfile() {
  char buf[17];
  snprintf(buf, sizeof(buf), "%d/%d %-12s",
           profileSelect, NUMBER_OF_PROFILES, profileNames[profileSelect - 1]);
  lcd.setCursor(0, 1);
  lcd.print(buf);
}

static void showLine(uint8_t row, const char *text) {
  lcd.setCursor(0, row);
  uint8_t i = 0;
  for (; i < 16 && text[i]; i++) lcd.write(text[i]);
  for (; i < 16; i++) lcd.write(' ');
}

static void serialPoll() {
  static char line[24];
  static uint8_t len = 0;

  while (Serial.available()) {
    char c = Serial.read();

    if (c == '\r') continue;

    if (c == '\n') {
      line[len] = '\0';
      len = 0;
      if (line[0] == 'L' && (line[1] == '0' || line[1] == '1') && line[2] == ',') {
        showLine(line[1] - '0', line + 3);
        return;
      }
    } else if (len < sizeof(line) - 1) {
      line[len++] = c;
    }
  }
}

void setup(){
  Serial.begin(9600);
  ENC1 = encoderInit(1, pENC1_CLK, pENC1_DT, pENC1_SW, true);
  ENC2 = encoderInit(2, pENC2_CLK, pENC2_DT, NO_SW, false);
  ENC3 = encoderInit(3, pENC3_CLK, pENC3_DT, NO_SW, false);
  ENC4 = encoderInit(4, pENC4_CLK, pENC4_DT, pENC4_SW, true);
  BTTN_GRID = {NULL, NULL, 0};
  neobttnInit(1, pBTN_N1, PIN_NOT_APPLY, &BTTN_GRID);
  neobttnInit(2, pBTN_N1, pBTN_N2, &BTTN_GRID);
  neobttnInit(3, pBTN_N2, PIN_NOT_APPLY, &BTTN_GRID);
  neobttnInit(4, pBTN_N2, pBTN_N3, &BTTN_GRID);
  neobttnInit(5, pBTN_N3, PIN_NOT_APPLY, &BTTN_GRID);
  neobttnInit(6, pBTN_N4, PIN_NOT_APPLY, &BTTN_GRID);
  SWT1 = switchInit(1, pSWTCH_MODE);
  switchReport(SWT1, true);
  pinMode(LED_BUILTIN, OUTPUT);

  Wire.begin();
  lcd.init();
  Wire.setClock(400000);
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print(F("Select profile"));
}

void loop() {
  if (!profilePicked) {
    static uint8_t lastShown = 0;

    encoderRead(ENC4);
    encoderProcess4Select(ENC4, &profileSelect, &profilePicked);

    if (profileSelect != lastShown) {
      lastShown = profileSelect;
      drawProfile();
    }

    if (profilePicked) {
      while (Serial.available()) Serial.read();
      LCDclearLine(0);
      lcd.setCursor(0, 0);
      lcd.print(F("Profile set"));
      Serial.print(F("PROFILE, "));
      Serial.println(profileSelect);
    }
    return;
  }

  serialPoll();

  encoderRead(ENC1);
  encoderRead(ENC2);
  encoderRead(ENC3);
  encoderRead(ENC4);
  encoderProcess(ENC1);
  encoderProcess(ENC2);
  encoderProcess(ENC3);
  encoderProcess(ENC4);
  gridReport(&BTTN_GRID);
  switchReport(SWT1, false);
}