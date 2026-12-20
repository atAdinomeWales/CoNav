#include "Display.h"
#include "Controller.h"
#include "Profiles.h"
#include "XPlaneClient.h"
#include "SerialPortWin.h"
#include <stdio.h>
#include <string.h>

#define DISPLAY_START_DELAY_MS 2500
#define DISPLAY_INTERVAL_MS 200

static int profileIndex = 0;
static PanelMode mode = MODE_NAV;

static char sent[2][17];
static char wanted[2][17];
static DWORD startTime = 0;
static DWORD lastSend = 0;
static bool started = false;

void Display_set_profile(int index){
    profileIndex = index;
    memset(sent, 0, sizeof(sent));
}

void Display_note_event(InputEvent event){
    if (event.type == INPUT_SWITCH && event.id == SWITCH_MODE_MASTER
        && (event.value == MODE_NAV || event.value == MODE_COM)){
        mode = (PanelMode)event.value;
    }
}

static void build_lines(void){
    const Profile *profile = Profiles_get(profileIndex);
    float value;

    if (mode == MODE_COM){
        snprintf(wanted[0], sizeof(wanted[0]), "COM mode");
    } else {
        RREFID id = (profile && strcmp(profile->name, "B738") == 0) ? RREFID_HEADING_B738 : RREFID_HEADING;

        if (XPlaneClient_get_value(id, &value)){
            snprintf(wanted[0], sizeof(wanted[0]), "NAV  HDG %03d", ((int)(value + 0.5f)) % 360);
        } else {
            snprintf(wanted[0], sizeof(wanted[0]), "NAV  HDG ---");
        }
    }

    if (!XPlaneClient_get_value(RREFID_HEADING, &value)){
        snprintf(wanted[1], sizeof(wanted[1]), "No X-Plane data");
    } else {
        snprintf(wanted[1], sizeof(wanted[1]), "%s", profile ? profile->name : "?");
    }
}

void Display_update(void){
    DWORD now = GetTickCount();

    if (!started){
        started = true;
        startTime = now;
        return;
    }

    if (now - startTime < DISPLAY_START_DELAY_MS || now - lastSend < DISPLAY_INTERVAL_MS){
        return;
    }

    build_lines();

    for (int row = 0; row < 2; row++){
        if (strcmp(wanted[row], sent[row]) != 0){
            char line[32];
            snprintf(line, sizeof(line), "L%d,%s", row, wanted[row]);

            if (SerialPort_write_line(line)){
                memcpy(sent[row], wanted[row], sizeof(sent[row]));
            }

            lastSend = now;
            return;
        }
    }
}