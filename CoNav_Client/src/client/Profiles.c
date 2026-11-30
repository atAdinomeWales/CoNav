#include "Profiles.h"
#include <stddef.h>

#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

static const Binding bindings_c172[] = {
    // ENCODERS
    { MODE_NAV, INPUT_ENCODER, ENCODER1,         CMD_UD      ("sim/autopilot/vertical_speed_up", "sim/autopilot/vertical_speed_down") },
    { MODE_NAV, INPUT_ENCODER, ENCODER2,         DATAREF     (RREFID_OBS1_2) },
    { MODE_NAV, INPUT_ENCODER, ENCODER3,         CMD_UD      ("sim/instruments/barometer_up" , "sim/instruments/barometer_down") },
    { MODE_NAV, INPUT_ENCODER, ENCODER4,         DATAREF     (RREFID_HEADING) },
    { MODE_NAV, INPUT_ENCODER_BTTN,  ENCBTTN1,   CMD         ("sim/autopilot/vertical_speed") },
    { MODE_NAV, INPUT_ENCODER_BTTN,  ENCBTTN2,   CMD         ("sim/autopilot/heading") },


    { MODE_COM, INPUT_ENCODER, ENCODER1,                    CMD_UD_ALT      ("sim/radios/stby_com1_fine_up", "sim/radios/stby_com1_fine_down",
                                                                             "sim/radios/stby_nav1_fine_up", "sim/radios/stby_nav1_fine_down") },
    { MODE_COM, INPUT_ENCODER, ENCODER2,                    CMD_UD_ALT      ("sim/radios/stby_com1_coarse_up", "sim/radios/stby_com1_coarse_down",
                                                                             "sim/radios/stby_nav1_coarse_up", "sim/radios/stby_nav1_coarse_down") },
    { MODE_COM, INPUT_ENCODER, ENCODER3,                    CMD_UD          ("sim/GPS/g430n1_chapter_up", "sim/GPS/g430n1_chapter_dn") },
    { MODE_COM, INPUT_ENCODER, ENCODER4,                    CMD_UD          ("sim/GPS/g430n1_page_up", "sim/GPS/g430n1_page_dn") },
    { MODE_COM, INPUT_ENCODER_BTTN,  ENCBTTN1,              CMD_TOGGLE_ALT  ("sim/GPS/g430n1_nav_com_tog") },
    { MODE_COM, INPUT_ENCODER_BTTN,  ENCBTTN2,              CMD             ("sim/GPS/g430n1_cursor") },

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


static const Binding bindings_B738[] = {
    // ENCODERS
    { MODE_NAV, INPUT_ENCODER, ENCODER1,         CMD_UD      ("sim/autopilot/vertical_speed_up", "sim/autopilot/vertical_speed_down") },
    { MODE_NAV, INPUT_ENCODER, ENCODER2,         DATAREF     (RREFID_ALT_B738) },
    { MODE_NAV, INPUT_ENCODER, ENCODER3,         DATAREF     (RREFID_SPD_B738) },
    { MODE_NAV, INPUT_ENCODER, ENCODER4,         DATAREF     (RREFID_HEADING_B738) },
    { MODE_NAV, INPUT_ENCODER_BTTN,  ENCBTTN1,   CMD         ("laminar/B738/autopilot/vs_press") },
    { MODE_NAV, INPUT_ENCODER_BTTN,  ENCBTTN2,   CMD         ("laminar/B738/autopilot/hdg_sel_press") },

    { MODE_COM, INPUT_ENCODER, ENCODER2,                 CMD_UD_ALT      ("laminar/B738/rtp_L/freq_khz/sel_dial_up", "laminar/B738/rtp_L/freq_khz/sel_dial_dn",
                                                                             "sim/radios/stby_nav1_fine_up", "sim/radios/stby_nav1_fine_down") },
    { MODE_COM, INPUT_ENCODER, ENCODER1,                 CMD_UD_ALT      ("laminar/B738/rtp_L/freq_MHz/sel_dial_up", "laminar/B738/rtp_L/freq_MHz/sel_dial_dn",
                                                                             "sim/radios/stby_nav1_coarse_up", "sim/radios/stby_nav1_coarse_down") },
    //{ MODE_COM, INPUT_ENCODER, ENCODER_SNAV,                CMD_UD          ("laminar/B738/button/fmc1_next_page", "laminar/B738/button/fmc1_prev_page") },
    //{ MODE_COM, INPUT_ENCODER, ENCODER_BNAV,                CMD_UD          ("laminar/B738/EFIS_control/capt/map_range_up", "laminar/B738/EFIS_control/capt/map_range_dn") },
    //{ MODE_COM, INPUT_ENCODER_BTTN,  BUTTON_PUSH_CV,        CMD_TOGGLE_ALT  ("sim/none/none") },
    //{ MODE_COM, INPUT_ENCODER_BTTN,  BUTTON_PUSH_CRSR,      CMD             ("laminar/B738/button/fmc1_clr") },

    // BUTTONS
    { MODE_NAV, INPUT_BUTTON, BTTN1,    CMD ("laminar/B738/autopilot/alt_hld_press")},
    { MODE_NAV, INPUT_BUTTON, BTTN2,    CMD ("sim/flight_controls/brakes_toggle_max")},
    { MODE_NAV, INPUT_BUTTON, BTTN3,    CMD ("laminar/B738/autopilot/lnav_press")},
    { MODE_NAV, INPUT_BUTTON, BTTN4,    CMD ("laminar/B738/autopilot/vnav_press")},
    { MODE_NAV, INPUT_BUTTON, BTTN5,    CMD ("laminar/B738/autopilot/app_press")},
    { MODE_NAV, INPUT_BUTTON, BTTN6,    CMD ("laminar/B738/autopilot/vorloc_press")},
    { MODE_NAV, INPUT_BUTTON, BTTN7,    CMD ("laminar/B738/autopilot/cmd_a_press")},

    //{ MODE_COM, INPUT_BUTTON, BTTN1,    CMD ("")},
    { MODE_COM, INPUT_BUTTON, BTTN2,    CMD ("laminar/B738/button/fmc1_rte")},
    { MODE_COM, INPUT_BUTTON, BTTN3,    CMD ("laminar/B738/button/fmc1_exec")},
    //{ MODE_COM, INPUT_BUTTON, BTTN4,    CMD ("")},
    //{ MODE_COM, INPUT_BUTTON, BTTN5,    CMD ("")},
    //{ MODE_COM, INPUT_BUTTON, BTTN6,    CMD ("")},
    //{ MODE_COM, INPUT_BUTTON, BTTN7,    CMD ("")},
};

static const Profile profiles[] = {
    { "C172", bindings_c172, COUNT(bindings_c172) },
    { "B738", bindings_B738, COUNT(bindings_B738) },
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