#include <string.h>
#include "panel.h"

void panel_init(Panel *p, const char *path) {
    strncpy(p->path, path, sizeof(p->path));
    p->selected = 0;
    p->file_count = 0;
    p->is_ext2 = 0;
}