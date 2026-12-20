
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>

#include "SerialPortWin.h"
#include "InputParser.h"
#include "Controller.h"
#include "XPlaneClient.h"
#include "Display.h"

#define CONAV_USB_PORT "COM5"

static int wait_for_retry_or_exit(void){
    int key;

    printf("\n[R] Retry connection\n");
    printf("[ESC] Exit\n");

    while (1) {
        key = _getch();

        if (key == 'r' || key == 'R') {
            return 1;
        }

        if (key == 27) {
            return 0;
        }
    }
}


void changeProfile(void){
    printf("Select profile\n 1. C172 AIRFOIL\n 2. C172\n 3. B738\n 4. SR22\n");
    fflush(stdout);

    int c = _getch();
    bool set = false;

    if (c >= '1' && c <= '4'){
        set = Controller_set_profile(c - '1');
        if (set) Display_set_profile(c - '1');
    }

    if(!set) printf("Failed to set profile\n");
}

int main(void){
    char message[128];
    InputEvent event;

    while (!SerialPort_connect(CONAV_USB_PORT, 9600)) {

        printf("\nFailed to connect to Arduino on %s.\n", CONAV_USB_PORT);

        if (!wait_for_retry_or_exit()) {
            return 0;
        }

        printf("\nRetrying Arduino connection...\n");
    }
    printf("Arduino connected. Press 'C' to change profile\n");

    while (!XPlaneClient_init("127.0.0.1", XPLANE_UDP_PORT)) {
        printf("\nFailed to initialize X-Plane UDP client.\n");

        if (!wait_for_retry_or_exit()) {
            SerialPort_disconnect();
            return 0;
        }

        printf("\nRetrying X-Plane connection...\n");
    }

    Controller_init();
    printf("\nCoNav connected. Press ESC to exit.\n");

    while (SerialPort_is_connected()) {
        if (_kbhit()) {
            int key = _getch();

            if (key == 27) {
                break;
            }
            else if (key == 'c' || key == 'C') {
                changeProfile();
            }
        }

        XPlaneClient_poll();

        if (SerialPort_read_line(message, sizeof(message))) {
            if (InputParser_parse(message, &event)) {
                Display_note_event(event);
                Controller_handle_event(event);
            }
            else if (strncmp(message, "PROFILE, ", 9) == 0) {
                int index = atoi(message + 9) - 1;

                if (Controller_set_profile(index)) {
                    Display_set_profile(index);
                }
            }
            else {
                printf("Unknown input: %s\n", message);
            }
        }

        Display_update();

        Sleep(1);
    }

    XPlaneClient_close();
    SerialPort_disconnect();

    printf("\nCoNav shut down.\n");

    return 0;
}