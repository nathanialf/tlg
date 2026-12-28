/* src/include/tlg_game_object016bdc60.h: the class whose vtable is at 0x16bdc60
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BDC60_H
#define TLG_GAME_OBJECT016BDC60_H

#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object01388080.h"
#include "tlg_libc.h"
#include "tlg_sce_fios.h"
#include "tlg_types.h"

/* derived names: one archive of the table at 0x179ed60 (seven of 0x50
 * bytes) the file system mounts once its content chunk is there: its slot
 * in the file system's buffers and handles, its chunk, its path and whether
 * it has been tried */
struct Archive0179ed60 { /* derived name */
    int slot;            /* +0x0 */
    bool enabled;        /* +0x4 */
    u8 unknown5[3];
    int chunk;       /* +0x8: the place of a chunk's locus in PlayGo00d006b0::loci */
    char path[0x40]; /* +0xc */
    bool mounted;    /* +0x4c: set once its mount is tried */
    bool mountable;  /* +0x4d */
    u8 unknown4e[2];
};

extern Archive0179ed60 D_179ed60[7];

/* derived names: a path's dates in seconds and two of its flags, as the
 * file system's slots 9 and 10 fill it (0x20 bytes, cleared as one block
 * when the status is not read). */
struct FileInfo016bdc60 { /* derived name */
    u64 created;          /* +0x0: the status's creationDate over 1e9 */
    u64 accessed;         /* +0x8: accessDate over 1e9 */
    u64 modified;         /* +0x10: modificationDate over 1e9 */
    u32 flags;            /* +0x18: bit 0 the status's bit 1, bit 1 its bit 2 */
    u32 unknown1c;
};

/* derived names: an entry of the file system's table of names, 24 bytes:
 * the name's hash and the name (released when the table is cleared), eight
 * bytes not traced, and the next entry of its bucket */
struct Entry016bdc60 { /* derived name */
    u32 hash;          /* +0x0 */
    Name name;         /* +0x4 */
    int value;         /* +0x8: negative, zero or positive (FUN_00e5e450 reads its sign) */
    u8 unknownc[0x4];
    Entry016bdc60 *next; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16bdc60
 * (config/vtables.derived.base.txt, stored by FUN_00e5c990 FUN_00e5d180): a
 * file system over Sony's Fios (every slot reaches a sceFios import; the
 * destructor 0xe5d180 ends with sceFiosTerminate). Its paths are its
 * directory at +0x1d0 followed by a name in lower case (makePath, inlined in
 * every slot that takes a name). FUN_00cfeed0 makes it as the game's file
 * system (0xcff040). Its constructor (0x78c bytes) is not
 * written; its destructor (leaf_00e5d180.cpp, the key function) shuts Fios
 * down, then releases the table of names at +0xb0 and the name at +0xa4. */
class Object016bdc60 : public FileSystem05938c40 /* derived name */
{
  public:
    Object016bdc60(); /* 0xe5c990, not written */
    virtual ~Object016bdc60();

    void *FUN_00e5d2e0(const char *name, u32 *size) const;
    s64 FUN_00e5d580(const char *name, unsigned mode) const;
    /* slot 4 (leaf_00e5d730.cpp): a file closed and its path taken out of
     * the table at +0xb0 */
    void FUN_00e5d730(s64 fh);
    void FUN_00e5d9a0(const char *name);
    int FUN_00e5dac0(const char *name) const;
    SceFiosSize FUN_00e5dbc0(const char *name) const;
    int FUN_00e5dcd0(SceFiosFH fh, FileInfo016bdc60 *info) const;
    int FUN_00e5ddc0(const char *name, FileInfo016bdc60 *info) const;
    int FUN_00e5df70(const char *name) const;
    int FUN_00e5f050(const char *name, int flags) const;
    int FUN_00e5f270(const char *name) const;
    void FUN_00e5f730(const Name &variant);
    /* the value the table holds for the path an open file was opened
     * with: -1 for a negative one, 1 for another nonzero one, 0 for zero or
     * none (leaf_00e5e450.cpp) */
    int FUN_00e5e450(SceFiosFH fh);
    /* slot 29 (leaf_00e5f590.cpp): each archive of D_179ed60 not tried yet
     * mounted at the mount point when its chunk is present */
    void FUN_00e5f590();

    /* the callback of an asynchronous read (FUN_00e5e0c0 puts it in the
     * operation's attributes, 0xe5e3af, with the file system as the context
     * and the file as the user tag; leaf_00e5fb00.cpp) */
    static int FUN_00e5fb00(void *context, SceFiosOp op, int event, int error);

  private:
    /* The directory, its first 62 characters, then the name lower-cased
     * from the directory's length on, in a buffer of size bytes cleared
     * first; the copy stops at the name's end or the buffer's. */
    void makePath(char *path, size_t size, const char *name) const
    {
        memset(path, 0, size);
        const unsigned length = strlen(directory);
        strncpy(path, directory, 0x3e);
        for (unsigned i = length; i < size; ++i, ++name) {
            const int c = tolower(*name);
            if (!c)
                break;
            path[i] = c;
        }
    }

    int unknown8; /* +0x8: set to 1 by slot 25 (FUN_00e5d2d0) for 99 */
    u8 unknownc[4];
    SceFiosBuffer buffers[7]; /* +0x10: the archives' mount buffers, by their slot */
    SceFiosFH archives[7];    /* +0x80: the mounted archives, by their slot */
    u8 unknown9c[0x4];
    int overlayA0; /* +0xa0: the overlay FUN_00e5f730 added, 0 for none */
    Name nameA4;   /* +0xa4: the variant that overlay is for */
    /* +0xa8: taken around the table's lookups (FUN_00e5e450: `lock
     * cmpxchg [r12+0xa8]` at 0xe5e4b4, given back at 0xe5e5c7) */
    Lock059458a4 lockA8;
    u8 unknownAc[0x4];
    NameTable<Entry016bdc60, 32> tableB0; /* +0xb0 */
    char directory[0x40];                 /* +0x1d0; its extent not traced */
    char mountPoint[0x40]; /* +0x210: where the archives are mounted; its extent not traced */
    u8 unknown250[0x40];
    char variantDirectory[0x50]; /* +0x290: the variant's game directory (FUN_00e5f730) */
    char gameDirectory[0x50];    /* +0x2e0: the game directory under it */
};

static_assert(sizeof(Object016bdc60) == 0x330, "Object016bdc60: the size FUN_00cfeed0 asks for");

#endif
