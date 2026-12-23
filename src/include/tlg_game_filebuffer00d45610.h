/* src/include/tlg_game_filebuffer00d45610.h: a file read whole through the
 * game's file system (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_FILEBUFFER00D45610_H
#define TLG_GAME_FILEBUFFER00D45610_H

#include "tlg_types.h"

#include "tlg_game_block.h"
#include "tlg_game_object016b9108.h"
#include "tlg_libc.h"

/* derived names: a file read whole through the game's file system: its
 * block, where its bytes start in it and how many, whether the block is
 * this object's to release, and its path (256 bytes) */
struct FileBuffer00d45610 { /* derived name */

    /* no file yet, a block to come this object's (a GUI's font, 0xc32d73:
     * the block, the offset and the size, 1, then the path's 256 bytes) */
    FileBuffer00d45610() : data(0), offset(0), size(0), owned(1), path() {}

    /* the file read (tlg_game_fileread00d45610.h) */
    explicit FileBuffer00d45610(const char *path);

    /* the block released when it is this object's, the bytes forgotten
     * (0xc672e4 to 0xc67332: the three fields cleared as one, also when
     * there was no block to release; on the stack those stores are dead) */
    ~FileBuffer00d45610()
    {
        if (owned && data)
            FUN_00ebf3f0(data);
        data = 0;
        offset = 0;
        size = 0;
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
