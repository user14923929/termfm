#include "ui.h"
#include "panel.h"

int main() {
    ui_init();

    Panel left, right;
    panel_init(&left, ".");
    panel_init(&right, ".");

    ui_main_loop(&left, &right);

    ui_shutdown();
    return 0;
}