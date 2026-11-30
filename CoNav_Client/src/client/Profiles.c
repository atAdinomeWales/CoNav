#include "Profiles.h"
#include <stddef.h>

static const Binding bindings_c172[] = {
    // ENCODERS
    { MODE_NAV, INPUT_ENCODER, ENCODER_VSP,         CMD_UD      ("sim/autopilot/vertical_speed_up", "sim/autopilot/vertical_speed_down") },
    { MODE_NAV, INPUT_ENCODER, ENCODER_TRK,         DATAREF     (RREFID_OBS1_2) },
    { MODE_NAV, INPUT_ENCODER, ENCODER_HDG,         DATAREF     (RREFID_HEADING) },
    { MODE_NAV, INPUT_ENCODER, ENCODER_BAR,         CMD_UD      ("sim/instruments/barometer_up" , "sim/instruments/barometer_down") },
    { MODE_NAV, INPUT_ENCODER_BTTN,  BUTTON_VS,     CMD         ("sim/autopilot/vertical_speed") },
    { MODE_NAV, INPUT_ENCODER_BTTN,  BUTTON_HDG,    CMD         ("sim/autopilot/heading") },


    { MODE_COM, INPUT_ENCODER, ENCODER_KHZ,                 CMD_UD_ALT      ("sim/radios/stby_com1_fine_up", "sim/radios/stby_com1_fine_down",
                                                                             "sim/radios/stby_nav1_fine_up", "sim/radios/stby_nav1_fine_down") },
    { MODE_COM, INPUT_ENCODER, ENCODER_MHZ,                 CMD_UD_ALT      ("sim/radios/stby_com1_coarse_up", "sim/radios/stby_com1_coarse_down",
                                                                             "sim/radios/stby_nav1_coarse_up", "sim/radios/stby_nav1_coarse_down") },
    { MODE_COM, INPUT_ENCODER, ENCODER_SNAV,                CMD_UD          ("sim/GPS/g430n1_page_up", "sim/GPS/g430n1_page_dn") },
    { MODE_COM, INPUT_ENCODER, ENCODER_BNAV,                CMD_UD          ("sim/GPS/g430n1_chapter_up", "sim/GPS/g430n1_chapter_dn") },
    { MODE_COM, INPUT_ENCODER_BTTN,  BUTTON_PUSH_CV,        CMD_TOGGLE_ALT  ("sim/GPS/g430n1_nav_com_tog") },
    { MODE_COM, INPUT_ENCODER_BTTN,  BUTTON_PUSH_CRSR,      CMD             ("sim/GPS/g430n1_cursor") },

    // BUTTONS

    //{ MODE_NAV, INPUT_BUTTON, BTTN1,    CMD ("")},
    { MODE_NAV, INPUT_BUTTON, BTTN2,    CMD ("sim/flight_controls/brakes_toggle_max")},
    { MODE_NAV, INPUT_BUTTON, BTTN3,    CMD ("sim/GPS/g430n1_cdi")},
    //{ MODE_NAV, INPUT_BUTTON, BTTN4,    CMD ("")},
    //{ MODE_NAV, INPUT_BUTTON, BTTN5,    CMD ("")},
    //{ MODE_NAV, INPUT_BUTTON, BTTN6,    CMD ("")},
    //{ MODE_NAV, INPUT_BUTTON, BTTN7,    CMD ("")}


    //{ MODE_COM, INPUT_BUTTON, BTTN1,    CMD ("")},
    { MODE_COM, INPUT_BUTTON, BTTN2,    CMD ("sim/GPS/g430n1_fpl")},
    { MODE_COM, INPUT_BUTTON, BTTN3,    CMD ("sim/GPS/g430n1_ent")},
    //{ MODE_COM, INPUT_BUTTON, BTTN4,    CMD ("")},
    //{ MODE_COM, INPUT_BUTTON, BTTN5,    CMD ("")},
    //{ MODE_COM, INPUT_BUTTON, BTTN6,    CMD ("")},
    //{ MODE_COM, INPUT_BUTTON, BTTN7,    CMD ("")},
};

#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

static const Profile profiles[] = {
    { "C172", bindings_c172, COUNT(bindings_c172) },
    { "B737", bindings_c172, COUNT(bindings_c172) },
    { "SR22", bindings_c172, COUNT(bindings_c172) },
};

static int Profiles_count(void){
    return COUNT(profiles);
}

const Profile *Profiles_get(int index){
    if (index < 0 || index >= Profiles_count()){
        return NULL;
    }

    return &profiles[index];
}