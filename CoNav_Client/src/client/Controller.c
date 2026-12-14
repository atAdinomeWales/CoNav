#include "Controller.h"
#include "Profiles.h"
#include "XPlaneClient.h"
#include <stdio.h>


#define LONG_PRESS_US 700000

static PanelMode masterMode;
static bool altActive = false;
static const Profile *activeProfile = NULL;


static const Action *heldAction = NULL;
static uint64_t heldSince = 0;

void Controller_init(void){
    masterMode = MODE_NAV;
    Controller_set_profile(0);
    printf("Controller initialized.\n");
}

bool Controller_set_profile(int index){
    const Profile *profile = Profiles_get(index);

    if (!profile){
        printf("Profile %d not found.\n", index);
        return false;
    }

    activeProfile = profile;
    altActive = false;
    heldAction = NULL;
    printf("Profile: %s set\n", profile->name);
    return true;
}

static const Binding *find_binding(InputEvent event){
    if (!activeProfile){
        return NULL;
    }

    for (int i = 0; i < activeProfile->count; i++){
        const Binding *binding = &activeProfile->bindings[i];

        if (binding->mode == masterMode && binding->type == (int)event.type && binding->id == event.id){
            return binding;
        }
    }

    return NULL;
}

static bool send_action_command(const Action *action, int value){
    const char *up = (altActive && action->alt_up) ? action->alt_up : action->up;
    const char *down = (altActive && action->alt_down) ? action->alt_down : action->down;

    bool success = XPlaneClient_send_command((value > 0 || !down) ? up : down);

    if (success && action->toggles_alt){
        altActive = !altActive;
    }

    return success;
}


static bool release_held_action(const Action *action){
    if (action != heldAction){
        return true;
    }

    heldAction = NULL;

    if (winMicros() - heldSince < LONG_PRESS_US){
        return true;
    }

    return XPlaneClient_send_command(action->down ? action->down : action->up);
}

static bool run_action(const Action *action, int value){
    if (action->kind == ACT_DATAREF){
        return XPlaneClient_adjust_dataref(action->rref, value);
    }

    if (value == 0){
        return action->release_counts ? release_held_action(action) : true;
    }

    bool success = send_action_command(action, value);

    if (success && action->release_counts){
        heldAction = action;
        heldSince = winMicros();
    }

    return success;
}

static void set_master_mode(int value){
    if (value != MODE_NAV && value != MODE_COM){
        return;
    }

    masterMode = (PanelMode)value;
    heldAction = NULL;
    printf("Master Mode: %s\n", masterMode == MODE_COM ? "COM" : "NAV");
}

static const char *input_name(InputType type){
    switch (type){
    case INPUT_ENCODER:      return "Encoder";
    case INPUT_ENCODER_BTTN: return "Encoder button";
    case INPUT_BUTTON:       return "Button";
    case INPUT_SWITCH:       return "Switch";
    }
    return "Unknown";
}

void Controller_handle_event(InputEvent event){
    if (event.type == INPUT_SWITCH && event.id == SWITCH_MODE_MASTER){
        set_master_mode(event.value);
        return;
    }

    const Binding *binding = find_binding(event);

    if (!binding){
        printf("%s %d, value %d not assigned.\n", input_name(event.type), event.id, event.value);
        return;
    }

    run_action(&binding->action, event.value);
}