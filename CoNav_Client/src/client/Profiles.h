#ifndef PROFILES_H
#define PROFILES_H

#include <stdbool.h>
#include "Controller.h"
#include "XPlaneClient.h"


#define COUNT(a)                    ((int)(sizeof(a) / sizeof((a)[0])))
#define CMD(c)                      { .kind = ACT_COMMAND, .up = (c) }
#define CMD_ALT(c, ac)              { .kind = ACT_COMMAND, .up = (c), .alt_up = (ac) }
#define CMD_UD(u, d)                { .kind = ACT_COMMAND, .up = (u), .down = (d) }
#define CMD_UD_ALT(u, d, au, ad)    { .kind = ACT_COMMAND, .up = (u), .down = (d), .alt_up = (au), .alt_down = (ad) }
#define CMD_TOGGLE_ALT(c)           { .kind = ACT_COMMAND, .up = (c), .toggles_alt = true }
#define CMD_TOGGLE_ALT_RLS(c, r)    { .kind = ACT_COMMAND, .up = (c), .down = (r), .toggles_alt = true, .release_counts = true }
#define DATAREF(r)                  { .kind = ACT_DATAREF, .rref = (r) }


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
    bool release_counts;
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



const Profile *Profiles_get(int index);

#endif