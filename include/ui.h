#ifndef UI_H
#define UI_H

#include "panel.h"

void ui_init();
void ui_shutdown();
void ui_main_loop(Panel *left, Panel *right);

#endif