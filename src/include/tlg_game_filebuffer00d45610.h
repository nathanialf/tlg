/* src/include/tlg_game_filebuffer00d45610.h: a file read whole through the
 * game's file system (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_FILEBUFFER00D45610_H
#define TLG_GAME_FILEBUFFER00D45610_H

#include "tlg_types.h"

#include "tlg_game_block.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b9108.h"
#include "tlg_libc.h"

/* derived names: a file read whole through the game's file system: its
 * block, where its bytes start in it and how many, whether the block is
 * this object's to release, and its path (256 bytes) */
struct FileBuffer00d45610 { /* derived name */

    explicit FileBuffer00d45610(const char *path) : owned(1), path()
    {
        data = 0;
        offset = 0;
        size = 0;
        data = D_5938c40->fileSystem->readFile(path, &size);
        offset = 0;
        strlcpy(this->path, path, sizeof(this->path));
    }

    ~FileBuffer00d45610()
    {
        if (owned && data)
            FUN_00ebf3f0(data);
    }

    char *data;     /* +0x0 */
    u32 offset;     /* +0x8 */
    u32 size;       /* +0xc */
    int owned;      /* +0x10 */
    char path[256]; /* +0x14 */
};

/* derived name: a texture (the node, an Object00d6eeb0) loaded from the
 * bytes of a GNF file read whole; the file's block becomes the texture's.
 * 1 when the texture was made (leaf_00d6ef10.cpp) */
int FUN_00d6ef10(Object016b9108 *node, FileBuffer00d45610 *file);

#endif
