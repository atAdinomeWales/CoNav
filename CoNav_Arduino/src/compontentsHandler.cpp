#include <Arduino.h>
#include "compontentsHandler.h"
#include "pinMaster.h"
#include "lcdHandler.h"

#define BTTN_DEBOUNCE_MS 25

static unsigned long switchLastAction = 0;


encoder* encoderInit(int passId, uint8_t pinClk, uint8_t pinDt, uint8_t pinSw, bool Sw){
  encoder *retEnc = (encoder *)calloc(1, sizeof(encoder));
  retEnc->id = passId;
  retEnc->pinClk = pinClk;
  retEnc->pinDt = pinDt;
  retEnc->position = 0;
  pinMode(pinClk, INPUT_PULLUP);
  pinMode(pinDt, INPUT_PULLUP);
  if (Sw){
    retEnc->pinSw = pinSw;
    pinMode(pinSw, INPUT_PULLUP);
    retEnc->hasSw = true;
    retEnc->sw = HIGH;
    retEnc->lastSw = HIGH;
  } else {
    retEnc->pinSw = 0;
    retEnc->hasSw = false;
  }

  return retEnc;
}

void encoderRead(encoder *enc){
  if(!enc){
    return;
  }
  enc->clk = digitalRead(enc->pinClk);
  enc->dt = digitalRead(enc->pinDt);
  if (enc->hasSw){
    enc->sw = digitalRead(enc->pinSw);
  }
  return;
}

void encoderReport(encoder* enc, bool positive){
  if (!enc) return;

  unsigned long now = micros();
  bool fast = (enc->lastStep != 0 && now - enc->lastStep < 40000);

  Serial.print("ENC");
  Serial.print(enc->id);
  if (positive) Serial.println(fast ? "++" : "+");
  else          Serial.println(fast ? "--" : "-");

  enc->lastStep = now;
  return;
}


//static int debug = 0;
bool encoderProcess(encoder* enc){ // Logic for rotation as per a full cycle of 4 + switch logic
  if (!enc) return false;

  int state = (enc->clk << 1) | enc->dt;
  int lastState = (enc->lastClk << 1) | enc->lastDt;

  if (state != lastState){
    if ((lastState == 3 && state == 1) || // Clk fall, Data awaits
        (lastState == 1 && state == 0) || // Data falls after clk did
        (lastState == 0 && state == 2) || // Clk raises back
        (lastState == 2 && state == 3)) { // Data follows
      enc->position++;
    } else
    if ((lastState == 3 && state == 2) ||
        (lastState == 2 && state == 0) ||
        (lastState == 0 && state == 1) ||
        (lastState == 1 && state == 3)) {
      enc->position--;
    }

    unsigned long now = micros();
    if (state == 3 && now - enc->lastTurn > 1024){
      if (enc->position >= 2){
        //Serial.print(debug++);
        encoderReport(enc, true);
      } else if (enc->position <= -2){
        //Serial.print(debug--);
        encoderReport(enc, false);
      }
      enc->position = 0;
      enc->lastTurn = now;
    } else {
      //if(state == 3) Serial.println("BOUNCEDABOUN");
    }
  }

  enc->lastClk = enc->clk;
  enc->lastDt = enc->dt;

  // Rotation logic block over

  if (enc->hasSw == false){
    return true;
  }

  if (enc->lastSw != enc->sw){
    digitalWrite(LED_BUILTIN, HIGH);
    digitalWrite(LED_BUILTIN, LOW);

    if (enc->sw == LOW){
      Serial.print("SW"); Serial.print(enc->id); Serial.println(", PRESS");
    } else if (enc->sw == HIGH){
      Serial.print("SW"); Serial.print(enc->id); Serial.println(", RELEASE");
    }

    enc->lastSw = enc->sw;
  }
  return true;
}

uint8_t encoderProcess4Select(encoder* enc, uint8_t* profile,  bool* selected){
  if (!enc) return 0;

  int state = (enc->clk << 1) | enc->dt;
  int lastState = (enc->lastClk << 1) | enc->lastDt;
  uint8_t ret = 0;

  if (state != lastState){
    if ((lastState == 3 && state == 1) || // Clk fall, Data awaits
        (lastState == 1 && state == 0) || // Data falls after clk did
        (lastState == 0 && state == 2) || // Clk raises back
        (lastState == 2 && state == 3)) { // Data follows
      enc->position++;
    } else
    if ((lastState == 3 && state == 2) ||
        (lastState == 2 && state == 0) ||
        (lastState == 0 && state == 1) ||
        (lastState == 1 && state == 3)) {
      enc->position--;
    }

    unsigned long now = micros();

      if (state == 3 && now - enc->lastTurn > 1024){
        if (enc->position >= 2 && (*profile) < NUMBER_OF_PROFILES){
          (*profile)++;
          ret = 1;
        } else if (enc->position <= -2 && (*profile) > 1){
          (*profile)--;
          ret = -1;
        }
        enc->position = 0;
        enc->lastTurn = now;
    }
  }

  enc->lastClk = enc->clk;
  enc->lastDt = enc->dt;

  // Rotation logic block over

  if (enc->hasSw == false){
    return ret;
  }

  if (enc->lastSw != enc->sw){
    if (enc->sw == LOW){
      *selected = true;
    } 
    enc->lastSw = enc->sw;
  }
  return ret;
}



switch_t* switchInit(uint8_t id, uint8_t pin){
  switch_t* sw = (switch_t*)malloc(sizeof(switch_t));
  if (!sw) return NULL;

  sw->id = id;
  sw->pin = pin;
  pinMode(pin, INPUT_PULLUP);
  sw->state = digitalRead(pin);
  sw->lastState = sw->state;

  return sw;
}

bool switchReport(switch_t* sw, bool forcedReport){
  if (!sw || sw->id == 0) return false;

  unsigned long now = micros();
  if (switchLastAction != 0 && now - switchLastAction < 100000){
    return false;
  }

  sw->state = digitalRead(sw->pin);

  if (forcedReport){
    Serial.print("SWT"); Serial.print(sw->id); Serial.print(", "); Serial.println(sw->state);
    sw->lastState = sw->state;
    return true;
  }

  if (sw->lastState != sw->state){
    Serial.print("SWT"); Serial.print(sw->id); Serial.print(", "); Serial.println(sw->state);
    sw->lastState = sw->state;
  }

  switchLastAction = now;

  return true;
}


// optional second pin, if not applicable pass pin2 PIN_NOT_APPLY
neoButton* neobttnInit(uint8_t id, uint8_t pin1, uint8_t pin2, neoBttnGrid* grid){
  neoButton* ret = (neoButton*) malloc(sizeof(neoButton));
  if (ret == NULL){
    return NULL;
  }

  ret->id = id;
  ret->lastState = 0;
  ret->state = 0;
  ret->since = 0;
  ret->pin1 = pin1;
  pinMode(pin1, INPUT_PULLUP);
  ret->pin2 = pin2;
  if (pin2 != PIN_NOT_APPLY){
    pinMode(pin2, INPUT_PULLUP);
  }

  ret->nextBttn = NULL;
  if(grid != NULL){
    if(grid->head == NULL){
      grid->head = ret;
      grid->tail = ret;
      grid->length = 1;
    } else {
      grid->tail->nextBttn = ret;
      grid->tail = ret;
      grid->length++;
    }
  }

  return ret;
}

enum bttnReports {
  NULL_BTTN   = -1,
  NO_CHANGE   = 0,
  PRESSED     = 1,
  RELEASED    = 2
};

// pressed = every pin of this button reads LOW
static bool neobttnRaw(neoButton* b){
  if (digitalRead(b->pin1) != LOW) return false;
  if (b->pin2 != PIN_NOT_APPLY && digitalRead(b->pin2) != LOW) return false;
  return true;
}

// a single-pin button is "shadowed" if a two-pin button using its pin is pressed
static bool neobttnShadowed(neoButton* b, neoBttnGrid* grid){
  if (b->pin2 != PIN_NOT_APPLY) return false;
  for (neoButton* o = grid->head; o != NULL; o = o->nextBttn){
    if (o == b || o->pin2 == PIN_NOT_APPLY) continue;
    if ((o->pin1 == b->pin1 || o->pin2 == b->pin1) && neobttnRaw(o)) return true;
  }
  return false;
}

int neobttnRead(neoButton* bttn, neoBttnGrid* grid){
  if (bttn == NULL){
    return NULL_BTTN;
  }

  uint8_t reading = neobttnRaw(bttn) && !neobttnShadowed(bttn, grid);
  unsigned long now = millis();

  if (reading != bttn->lastState){          // raw reading changed: restart the timer
    bttn->lastState = reading;
    bttn->since = now;
    return NO_CHANGE;
  }

  if (reading != bttn->state && now - bttn->since >= BTTN_DEBOUNCE_MS){
    bttn->state = reading;                  // stable long enough: accept it
    return reading ? PRESSED : RELEASED;
  }

  return NO_CHANGE;
}

void gridReport(neoBttnGrid* grid){
  if (grid == NULL || grid->head == NULL){
    return;
  }

  for (neoButton* curr = grid->head; curr != NULL; curr = curr->nextBttn){
    int v = neobttnRead(curr, grid);
    if (v == PRESSED || v == RELEASED){
      Serial.print("BTN"); Serial.print(curr->id); Serial.print(", ");
      Serial.println(v == PRESSED ? "PRESS" : "RELEASE");
    }
  }
}