#include <dirent.h>
#include <string.h>
#include <sys/stat.h>
#include <stdio.h>
#include "panel.h"

void panel_refresh(Panel *p) {
    DIR *dir = opendir(p->path);
    if (!dir) return;

    struct dirent *entry;
    p->file_count = 0;

    while ((entry = readdir(dir)) != NULL && p->file_count < MAX_FILES) {
        strcpy(p->files[p->file_count].name, entry->d_name);

        struct stat st;
        char full[1024];
        snprintf(full, sizeof(full), "%s/%s", p->path, entry->d_name);
        stat(full, &st);

        p->files[p->file_count].is_dir = S_ISDIR(st.st_mode);
        p->file_count++;
    }

    closedir(dir);
}