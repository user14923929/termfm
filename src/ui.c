#include <ncurses.h>
#include "ui.h"
#include "panel.h"

void ui_init() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    start_color();
    init_pair(1, COLOR_BLACK, COLOR_CYAN);
}

void ui_shutdown() {
    endwin();
}

void draw_panel(Panel *p, int x, int width, int active) {
    for (int i = 0; i < p->file_count; i++) {
        if (i == p->selected && active)
            attron(COLOR_PAIR(1));

        mvprintw(i+1, x, "%s%s",
                 p->files[i].is_dir ? "[D] " : "    ",
                 p->files[i].name);

        if (i == p->selected && active)
            attroff(COLOR_PAIR(1));
    }
}

void ui_main_loop(Panel *left, Panel *right) {
    Panel *active = left;

    while (1) {
        clear();

        panel_refresh(left);
        panel_refresh(right);

        int mid = COLS / 2;

        draw_panel(left, 0, mid, active == left);
        draw_panel(right, mid, COLS-mid, active == right);

        mvprintw(LINES-1, 0,
                 "TAB switch | ENTER open | q quit");

        refresh();

        int ch = getch();

        if (ch == KEY_UP && active->selected > 0)
            active->selected--;
        else if (ch == KEY_DOWN &&
                 active->selected < active->file_count-1)
            active->selected++;
        else if (ch == '\t')
            active = (active == left) ? right : left;
        else if (ch == 'q')
            break;
    }
}