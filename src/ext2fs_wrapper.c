#include <ext2fs/ext2fs.h>
#include <string.h>
#include "panel.h"

static int dir_callback(struct ext2_dir_entry *dirent,
                        int offset,
                        int blocksize,
                        char *buf,
                        void *priv)
{
    Panel *panel = (Panel*)priv;

    if (panel->file_count >= MAX_FILES)
        return DIRENT_ABORT;

    /* имя */
    int name_len = dirent->name_len & 0xFF;

    if (name_len == 0)
        return 0;

    strncpy(panel->files[panel->file_count].name,
            dirent->name,
            name_len);

    panel->files[panel->file_count].name[name_len] = '\0';

    /* тип определяем через inode позже, пока грубо */
    panel->files[panel->file_count].is_dir = 0;

    panel->file_count++;

    return 0;
}

void ext2_list_dir(Panel *p)
{
    ext2_filsys fs;
    errcode_t err;

    err = ext2fs_open(p->path,
                      EXT2_FLAG_SOFTSUPP_FEATURES,
                      0, 0,
                      unix_io_manager,
                      &fs);

    if (err)
        return;

    p->file_count = 0;

    err = ext2fs_dir_iterate(fs,
                             EXT2_ROOT_INO,
                             0,
                             NULL,
                             dir_callback,
                             p);

    ext2fs_close(fs);
}