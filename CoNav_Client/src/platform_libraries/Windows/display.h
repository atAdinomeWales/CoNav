#ifndef DISPLAY_H
#define DISPLAY_H

#include "InputParser.h"

void Display_set_profile(int index);
void Display_note_event(InputEvent event);
void Display_update(void);

#endif