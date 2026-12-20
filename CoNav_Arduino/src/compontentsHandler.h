#ifndef COMPONENTS_HANDLER
#define COMPONENTS_HANDLER

#include <Arduino.h>

typedef struct {
  int id;
  unsigned long lastStep;
  unsigned long lastTurn;
  bool hasSw;
  uint8_t pinClk, pinDt, pinSw;
  int clk, dt, sw;
  int lastClk, lastDt, lastSw;
  int position;
  int8_t pending; // 0 = not pending, -1 is an - turn pending, same for 1 + turn.
  uint8_t history;
} encoder;

typedef struct {
  uint8_t pin;
  uint8_t state;
  uint8_t lastState;
  uint8_t id;
} switch_t;


typedef struct neoButton neoButton;

struct neoButton {
  uint8_t pin1;
  uint8_t pin2;
  uint8_t id;
  uint8_t state;        // debounced state (1 = pressed)
  uint8_t lastState;    // last raw reading
  unsigned long since;  // when the raw reading last changed

  neoButton* nextBttn;
};

typedef struct {
  neoButton* head;
  neoButton* tail;
  uint8_t length;
} neoBttnGrid;


encoder* encoderInit(int passId, uint8_t pinClk, uint8_t pinDt, uint8_t pinSw, bool Sw);
void encoderRead(encoder *enc);
void encoderReport(encoder* enc, bool positive);
bool encoderProcess(encoder* enc);
uint8_t encoderProcess4Select(encoder* enc, uint8_t *profile,  bool *selected);

switch_t* switchInit(uint8_t id, uint8_t pin);
bool switchReport(switch_t* sw, bool forcedReport);

neoButton* neobttnInit(uint8_t id, uint8_t pin1, uint8_t pin2, neoBttnGrid* grid);
int neobttnRead(neoButton* bttn, neoBttnGrid* grid);
void gridReport(neoBttnGrid* grid);


#endif//COMPONENTS_HANDLER