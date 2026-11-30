#include "Controller.h"
#include "Profiles.h"
#include "XPlaneClient.h"
#include <stdio.h>

static PanelMode masterMode;
static bool altActive = false;
static Profile *activeProfile = NULL;

void Controller_init(void){
    masterMode = MODE_NAV;
    altActive = false;
    Controller_set_profile(0);
    printf("Controller initialized.\n");
}

bool Controller_set_profile(int index){
    Profile *profile = Profiles_get(index);

    if (!profile){
        printf("Profile %d not found.\n", index);
        return false;
    }

    activeProfile = profile;
    altActive = false;
    printf("Profile: %s\n", profile->name);
    return true;
}

static const Binding *find_binding(InputEvent event){
    if (!activeProfile){
        return NULL;
    }

    for (int i = 0; i < activeProfile->count; i++){
        const Binding *binding = &activeProfile->bindings[i];

        if (binding->mode == masterMode && binding->type == (int)event.type && binding->id == (int)event.id){
            return binding;
        }
    }

    return NULL;
}

static bool run_action(const Action *action, int value){
    if (value == 0){
        return true;
    }

    if (action->kind == ACT_DATAREF){
        return XPlaneClient_adjust_dataref(action->rref, value);
    }

    const char *up = (altActive && action->alt_up) ? action->alt_up : action->up;
    const char *down = (altActive && action->alt_down) ? action->alt_down : action->down;
    const char *command = (value > 0 || !down) ? up : down;

    bool success = XPlaneClient_send_command(command);

    if (success && action->toggles_alt){
        altActive = !altActive;
    }

    return success;
}

static bool handle_input(InputEvent event){
    const Binding *binding = find_binding(event);

    if (!binding){
        switch (event.type){
        case INPUT_ENCODER:
            printf("Encoder");
            break;
        case INPUT_ENCODER_BTTN:
            printf("Encoder button");
            break;
        case INPUT_BUTTON:
            printf("Button");
            break;
        case INPUT_SWITCH:
            if (event.id == 1) return false;
            printf("Switch ID:");
            break;    
        }
        printf(" %i, Value %i input not assigned.\n", event.id, event.value);
        return false;
    }

    if (event.type == INPUT_BUTTON && event.value == 1){
        return run_action(&binding->action, 1);
    } else {
        return run_action(&binding->action, event.value);
    }
}

void Controller_handle_event(InputEvent event){
    if (event.type >= 0){
        handle_input(event);
    }

    if (event.type == INPUT_SWITCH) {
        if (event.id == SWITCH_MODE_MASTER) {
            if (event.value == MODE_COM){
                masterMode = MODE_COM;
                printf("Master Mode: COM\n");
            } else if (event.value == MODE_NAV){
                masterMode = MODE_NAV;
                printf("Master Mode: NAV\n");
            }
        }
    }
}