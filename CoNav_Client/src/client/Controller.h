#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "InputParser.h"

typedef enum {
    ENCODER_VSP = 1,
    ENCODER_BAR = 2,
    ENCODER_TRK = 3,
    ENCODER_HDG = 4,
} NavEncoderID;

typedef enum {
    ENCODER_KHZ = 1,
    ENCODER_MHZ = 2,
    ENCODER_BNAV = 3,
    ENCODER_SNAV = 4,
} ComEncoderID;

typedef enum {
    BUTTON_PUSH_CV = 1,
    BUTTON_PUSH_CRSR = 4
} NavButtonID;

typedef enum {
    BUTTON_VS = 1,
    BUTTON_HDG = 4
} ComButtonID;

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
void Controller_set_profile(int index);
void Controller_handle_event(InputEvent event);

#endif