#ifndef PANEL_H
#define PANEL_H

#define MAX_FILES 1024
#define MAX_NAME 256

typedef struct {
    char name[MAX_NAME];
    int is_dir;
} FileEntry;

typedef struct {
    char path[512];
    FileEntry files[MAX_FILES];
    int file_count;
    int selected;
    int is_ext2;
} Panel;

void panel_init(Panel *p, const char *path);
void panel_refresh(Panel *p);

#endif