#ifndef PROFILES_H
#define PROFILES_H

#include <stdbool.h>
#include "Controller.h"
#include "XPlaneClient.h"

typedef enum {
    ACT_COMMAND,
    ACT_DATAREF
} ActionKind;

typedef struct {
    ActionKind kind;
    const char *up;
    const char *down;
    const char *alt_up;
    const char *alt_down;
    bool toggles_alt;
    RREFID rref;
} Action;

typedef struct {
    PanelMode mode;
    int type;
    int id;
    Action action;
} Binding;

typedef struct {
    const char *name;
    const Binding *bindings;
    int count;
} Profile;

#define CMD(c)                      { .kind = ACT_COMMAND, .up = (c) }
#define CMD_UD(u, d)                { .kind = ACT_COMMAND, .up = (u), .down = (d) }
#define CMD_UD_ALT(u, d, au, ad)    { .kind = ACT_COMMAND, .up = (u), .down = (d), .alt_up = (au), .alt_down = (ad) }
#define CMD_TOGGLE_ALT(c)           { .kind = ACT_COMMAND, .up = (c), .toggles_alt = true }
#define DATAREF(r)                  { .kind = ACT_DATAREF, .rref = (r) }

const Profile *Profiles_get(int index);
int Profiles_count(void);

#endif