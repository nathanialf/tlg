/* src/include/tlg_game_fileread00d45610.h: a file buffer filled through the
 * game's file system (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_FILEREAD00D45610_H
#define TLG_GAME_FILEREAD00D45610_H

#include "tlg_game_filebuffer00d45610.h"
#include "tlg_game_object013b3a80.h"

inline FileBuffer00d45610::FileBuffer00d45610(const char *path) : owned(1), path()
{
    data = 0;
    offset = 0;
    size = 0;
    data = D_5938c40->fileSystem->readFile(path, &size);
    offset = 0;
    strlcpy(this->path, path, sizeof(this->path));
}

#endif
