#include "Profiles.h"
#include <stddef.h>

static const Binding bindings_c172AIR[] = {
    // ENCODERS
    { MODE_NAV, INPUT_ENCODER, ENCODER1,         DATAREF     (RREFID_ALT_GENERIC) },
    { MODE_NAV, INPUT_ENCODER, ENCODER2,         DATAREF     (RREFID_OBS1_2) },
    { MODE_NAV, INPUT_ENCODER, ENCODER3,         CMD_UD      ("sim/autopilot/vertical_speed_up", "sim/autopilot/vertical_speed_down") },
    { MODE_NAV, INPUT_ENCODER, ENCODER4,         DATAREF     (RREFID_HEADING) },
    { MODE_NAV, INPUT_ENCODER_BTTN,  ENCBTTN1,   CMD         ("sim/autopilot/vertical_speed") },
    { MODE_NAV, INPUT_ENCODER_BTTN,  ENCBTTN2,   CMD         ("sim/autopilot/heading") },


    { MODE_COM, INPUT_ENCODER, ENCODER1,                    CMD_UD_ALT          ("sim/radios/stby_com1_fine_up", "sim/radios/stby_com1_fine_down",
                                                                                 "sim/radios/stby_nav1_fine_up", "sim/radios/stby_nav1_fine_down") },
    { MODE_COM, INPUT_ENCODER, ENCODER2,                    CMD_UD_ALT          ("sim/radios/stby_com1_coarse_up", "sim/radios/stby_com1_coarse_down",
                                                                                 "sim/radios/stby_nav1_coarse_up", "sim/radios/stby_nav1_coarse_down") },
    { MODE_COM, INPUT_ENCODER, ENCODER3,                    CMD_UD              ("sim/GPS/g430n1_chapter_up", "sim/GPS/g430n1_chapter_dn") },
    { MODE_COM, INPUT_ENCODER, ENCODER4,                    CMD_UD              ("sim/GPS/g430n1_page_up", "sim/GPS/g430n1_page_dn") },
    { MODE_COM, INPUT_ENCODER_BTTN,  ENCBTTN1,              CMD_TOGGLE_ALT_RLS  ("sim/GPS/g430n1_nav_com_tog", "sim/GPS/g430n1_nav_com_tog") },
    { MODE_COM, INPUT_ENCODER_BTTN,  ENCBTTN2,              CMD                 ("sim/GPS/g430n1_cursor") },

    // BUTTONS

    { MODE_NAV, INPUT_BUTTON, BTTN1,    CMD ("sim/autopilot/altitude_hold")},
    { MODE_NAV, INPUT_BUTTON, BTTN2,    CMD ("sim/flight_controls/brakes_toggle_max")},
    { MODE_NAV, INPUT_BUTTON, BTTN3,    CMD ("sim/autopilot/NAV")},
    { MODE_NAV, INPUT_BUTTON, BTTN4,    CMD ("sim/GPS/g430n1_zoom_in")},
    { MODE_NAV, INPUT_BUTTON, BTTN5,    CMD ("sim/autopilot/approach")},
    { MODE_NAV, INPUT_BUTTON, BTTN6,    CMD ("sim/GPS/g430n1_zoom_out")},

    //{ MODE_NAV, INPUT_BUTTON, BTTN7,    CMD ("")}


    { MODE_COM, INPUT_BUTTON, BTTN1,    CMD_ALT ("sim/radios/com1_standy_flip", "sim/radios/nav1_standy_flip")},
    { MODE_COM, INPUT_BUTTON, BTTN2,    CMD     ("sim/GPS/g430n1_fpl")},
    { MODE_COM, INPUT_BUTTON, BTTN3,    CMD     ("sim/GPS/g430n1_ent")},
    { MODE_COM, INPUT_BUTTON, BTTN4,    CMD     ("sim/GPS/g430n1_clr")},
    { MODE_COM, INPUT_BUTTON, BTTN5,    CMD     ("sim/GPS/g430n1_menu")},
    { MODE_COM, INPUT_BUTTON, BTTN6,    CMD     ("sim/GPS/g430n1_proc")},
    //{ MODE_COM, INPUT_BUTTON, BTTN7,    CMD   ("")},
};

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
    { MODE_COM, INPUT_ENCODER_BTTN,  ENCBTTN1,              CMD_TOGGLE_ALT_RLS  ("sim/GPS/g430n1_nav_com_tog", "sim/GPS/g430n1_nav_com_tog") },
    { MODE_COM, INPUT_ENCODER_BTTN,  ENCBTTN2,              CMD             ("sim/GPS/g430n1_cursor") },

    // BUTTONS

    { MODE_NAV, INPUT_BUTTON, BTTN1,    CMD ("sim/GPS/g430n1_cdi")},
    { MODE_NAV, INPUT_BUTTON, BTTN2,    CMD ("sim/flight_controls/brakes_toggle_max")},
    { MODE_NAV, INPUT_BUTTON, BTTN3,    CMD ("sim/autopilot/NAV")},
    { MODE_NAV, INPUT_BUTTON, BTTN4,    CMD ("sim/GPS/g430n1_zoom_in")},
    { MODE_NAV, INPUT_BUTTON, BTTN5,    CMD ("sim/autopilot/approach")},
    { MODE_NAV, INPUT_BUTTON, BTTN6,    CMD ("sim/GPS/g430n1_zoom_out")},
    //{ MODE_NAV, INPUT_BUTTON, BTTN7,    CMD ("")}


    { MODE_COM, INPUT_BUTTON, BTTN1,    CMD_ALT ("sim/radios/com1_standy_flip", "sim/radios/nav1_standy_flip")},
    { MODE_COM, INPUT_BUTTON, BTTN2,    CMD     ("sim/GPS/g430n1_fpl")},
    { MODE_COM, INPUT_BUTTON, BTTN3,    CMD     ("sim/GPS/g430n1_ent")},
    { MODE_COM, INPUT_BUTTON, BTTN4,    CMD     ("sim/GPS/g430n1_clr")},
    { MODE_COM, INPUT_BUTTON, BTTN5,    CMD     ("sim/GPS/g430n1_menu")},
    { MODE_COM, INPUT_BUTTON, BTTN6,    CMD     ("sim/GPS/g430n1_proc")},
    //{ MODE_COM, INPUT_BUTTON, BTTN7,    CMD   ("")},
};



static const Binding bindings_B738[] = {
    // ENCODERS
    { MODE_NAV, INPUT_ENCODER, ENCODER1,         CMD_UD      ("sim/autopilot/vertical_speed_up", "sim/autopilot/vertical_speed_down") },
    { MODE_NAV, INPUT_ENCODER, ENCODER2,         DATAREF     (RREFID_ALT_B738) },
    { MODE_NAV, INPUT_ENCODER, ENCODER3,         DATAREF     (RREFID_SPD_B738) },
    { MODE_NAV, INPUT_ENCODER, ENCODER4,         DATAREF     (RREFID_HEADING_B738) },
    { MODE_NAV, INPUT_ENCODER_BTTN,  ENCBTTN1,   CMD         ("laminar/B738/autopilot/vs_press") },
    { MODE_NAV, INPUT_ENCODER_BTTN,  ENCBTTN2,   CMD         ("laminar/B738/autopilot/hdg_sel_press") },

    { MODE_COM, INPUT_ENCODER, ENCODER1,                    CMD_UD      ("laminar/B738/rtp_L/freq_khz/sel_dial_up", "laminar/B738/rtp_L/freq_khz/sel_dial_dn") },
    { MODE_COM, INPUT_ENCODER, ENCODER2,                    CMD_UD      ("laminar/B738/rtp_L/freq_MHz/sel_dial_up", "laminar/B738/rtp_L/freq_MHz/sel_dial_dn") },
    { MODE_COM, INPUT_ENCODER, ENCODER3,                    CMD_UD      ("sim/radios/stby_nav1_coarse_up", "sim/radios/stby_nav1_coarse_down") },
    { MODE_COM, INPUT_ENCODER, ENCODER4,                    CMD_UD      ("sim/radios/stby_nav1_fine_up", "sim/radios/stby_nav1_fine_down") },
    { MODE_COM, INPUT_ENCODER_BTTN,  ENCBTTN1,              CMD         ("laminar/B738/rtp_L/freq_txfr/sel_switch") },
    { MODE_COM, INPUT_ENCODER_BTTN,  ENCBTTN2,              CMD         ("laminar/B738/push_button/switch_freq_nav1_press") },

    // BUTTONS

    { MODE_NAV, INPUT_BUTTON, BTTN1,    CMD ("laminar/B738/autopilot/lvl_chg_press")},
    { MODE_NAV, INPUT_BUTTON, BTTN2,    CMD ("laminar/B738/autopilot/cmd_a_press")},
    { MODE_NAV, INPUT_BUTTON, BTTN3,    CMD ("laminar/B738/autopilot/speed_press")},
    { MODE_NAV, INPUT_BUTTON, BTTN4,    CMD ("laminar/B738/autopilot/lnav_press")},
    { MODE_NAV, INPUT_BUTTON, BTTN5,    CMD ("laminar/B738/autopilot/vnav_press")},
    { MODE_NAV, INPUT_BUTTON, BTTN6,    CMD ("laminar/B738/autopilot/app_press")},
    //{ MODE_NAV, INPUT_BUTTON, BTTN7,    CMD ("")},

    { MODE_COM, INPUT_BUTTON, BTTN1,    CMD ("laminar/B738/EFIS_control/capt/map_range_up")},
    { MODE_COM, INPUT_BUTTON, BTTN2,    CMD ("sim/flight_controls/brakes_toggle_max")},
    { MODE_COM, INPUT_BUTTON, BTTN3,    CMD ("laminar/B738/EFIS_control/capt/map_range_dn")},
    { MODE_COM, INPUT_BUTTON, BTTN4,    CMD ("laminar/B738/button/fmc1_prev_page")},
    { MODE_COM, INPUT_BUTTON, BTTN5,    CMD ("laminar/B738/button/fmc1_legs")},
    { MODE_COM, INPUT_BUTTON, BTTN6,    CMD ("laminar/B738/button/fmc1_next_page")},
    //{ MODE_COM, INPUT_BUTTON, BTTN7,    CMD ("")},
};



static const Binding bindings_SR22[] = {
    // ENCODERS
    { MODE_NAV, INPUT_ENCODER, ENCODER1,         CMD_UD     ("sim/autopilot/vertical_speed_up", "sim/autopilot/vertical_speed_down") },  
    { MODE_NAV, INPUT_ENCODER, ENCODER2,         DATAREF    (RREFID_ALT_SR22) }, 
    { MODE_NAV, INPUT_ENCODER, ENCODER3,         DATAREF    (RREFID_OBS1_2) },
    { MODE_NAV, INPUT_ENCODER, ENCODER4,         DATAREF    (RREFID_HEADING) },                                           // HDG bug, same as C172
    { MODE_NAV, INPUT_ENCODER_BTTN,  ENCBTTN1,   CMD        ("sim/GPS/g1000n1_vs") },
    { MODE_NAV, INPUT_ENCODER_BTTN,  ENCBTTN2,   CMD        ("sim/GPS/g1000n1_hdg") },

    { MODE_COM, INPUT_ENCODER, ENCODER1,        CMD_UD_ALT  ("sim/GPS/g1000n1_com_inner_up", "sim/GPS/g1000n1_com_inner_down",
                                                             "sim/GPS/g1000n1_nav_inner_up", "sim/GPS/g1000n1_nav_inner_down") }, // kHz
    { MODE_COM, INPUT_ENCODER, ENCODER2,        CMD_UD_ALT  ("sim/GPS/g1000n1_com_outer_up", "sim/GPS/g1000n1_com_outer_down",
                                                             "sim/GPS/g1000n1_nav_outer_up", "sim/GPS/g1000n1_nav_outer_down") }, // MHz
    { MODE_COM, INPUT_ENCODER, ENCODER3,        CMD_UD      ("sim/GPS/g1000n3_fms_outer_up", "sim/GPS/g1000n3_fms_outer_down") },
    { MODE_COM, INPUT_ENCODER, ENCODER4,        CMD_UD      ("sim/GPS/g1000n3_fms_inner_up", "sim/GPS/g1000n3_fms_inner_down") },
    //{ MODE_COM, INPUT_ENCODER_BTTN,  ENCBTTN1, CMD ("") },
    { MODE_COM, INPUT_ENCODER_BTTN,  ENCBTTN2,  CMD         ("sim/GPS/g1000n3_cursor") },

    // BUTTONS

    { MODE_NAV, INPUT_BUTTON, BTTN1,    CMD ("sim/GPS/g1000n1_ap") },
    { MODE_NAV, INPUT_BUTTON, BTTN2,    CMD ("sim/GPS/g1000n1_fd") },
    { MODE_NAV, INPUT_BUTTON, BTTN3,    CMD ("sim/GPS/g1000n1_nav") },
    { MODE_NAV, INPUT_BUTTON, BTTN4,    CMD ("sim/GPS/g1000n1_alt") },
    { MODE_NAV, INPUT_BUTTON, BTTN5,    CMD ("sim/GPS/g1000n1_apr") },
    { MODE_NAV, INPUT_BUTTON, BTTN6,    CMD ("sim/GPS/g1000n1_flc") },
    //{ MODE_NAV, INPUT_BUTTON, BTTN7,  CMD ("sim/GPS/g1000n1_vnv") },

    { MODE_COM, INPUT_BUTTON, BTTN1,    CMD_ALT ("sim/GPS/g1000n1_com_ff", "sim/GPS/g1000n1_nav_ff") },
    { MODE_COM, INPUT_BUTTON, BTTN2,    CMD     ("sim/GPS/g1000n3_fpl") },
    { MODE_COM, INPUT_BUTTON, BTTN3,    CMD     ("sim/GPS/g1000n3_ent") },
    { MODE_COM, INPUT_BUTTON, BTTN4,    CMD     ("sim/GPS/g1000n3_clr") },
    { MODE_COM, INPUT_BUTTON, BTTN5,    CMD     ("sim/GPS/g1000n3_menu") },
    { MODE_COM, INPUT_BUTTON, BTTN6,    CMD     ("sim/GPS/g1000n3_proc") },
    //{ MODE_COM, INPUT_BUTTON, BTTN7,  CMD     ("sim/GPS/g1000n3_direct") },
};




static const Profile profiles[] = {
    { "C172 AIRFOIL", bindings_c172AIR, COUNT(bindings_c172AIR) },
    { "C172", bindings_c172, COUNT(bindings_c172) },
    { "B738", bindings_B738, COUNT(bindings_B738) },
    { "SR22", bindings_SR22, COUNT(bindings_SR22) }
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