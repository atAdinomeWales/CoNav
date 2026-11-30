#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "InputParser.h"

typedef enum {
    ENCODER1 = 1,
    ENCODER2 = 2,
    ENCODER3 = 3,
    ENCODER4 = 4,
} EncoderID;

typedef enum {
    ENCBTTN1 = 1,
    ENCBTTN2 = 4
} EncoderButtonID;

typedef enum {
    NO_BUTTON,
    BTTN1,
    BTTN2,
    BTTN3,
    BTTN4,
    BTTN5,
    BTTN6,
    BTTN7
} ButtonID;

typedef enum {
    SWITCH_MODE_MASTER = 1
} SwitchID;

typedef enum {
    MODE_NAV,
    MODE_COM
} PanelMode;


// FUNCTIONS

void Controller_init(void);
bool Controller_set_profile(int index);
void Controller_handle_event(InputEvent event);

#endif