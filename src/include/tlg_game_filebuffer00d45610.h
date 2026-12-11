/* src/include/tlg_game_filebuffer00d45610.h: a file read whole through the
 * game's file system (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_FILEBUFFER00D45610_H
#define TLG_GAME_FILEBUFFER00D45610_H

#include "tlg_types.h"

#include "tlg_game_block.h"
#include "tlg_game_object016b9108.h"
#include "tlg_libc.h"

/* derived names: the file system the game reads through (+0x28 of the
 * game; leaf_00c89850.cpp's FileSystem00c89850): a whole file read into a
 * block (slot 2), and the lock taken around a load (slots 23 and 24) */
class FileSystem00d45610 /* derived name */
{
  public:
    virtual void slot0();                                /* not traced */
    virtual void slot1();                                /* not traced */
    virtual char *readFile(const char *path, u32 *size); /* slot 2, derived name */
    virtual void slot3();                                /* not traced */
    virtual void slot4();                                /* not traced */
    virtual void slot5();                                /* not traced */
    virtual void slot6();                                /* not traced */
    virtual void slot7();                                /* not traced */
    virtual void slot8();                                /* not traced */
    virtual void slot9();                                /* not traced */
    virtual void slot10();                               /* not traced */
    virtual void slot11();                               /* not traced */
    virtual void slot12();                               /* not traced */
    virtual void slot13();                               /* not traced */
    virtual void slot14();                               /* not traced */
    virtual void slot15();                               /* not traced */
    virtual void slot16();                               /* not traced */
    virtual void slot17();                               /* not traced */
    virtual void slot18();                               /* not traced */
    virtual void slot19();                               /* not traced */
    virtual void slot20();                               /* not traced */
    virtual void slot21();                               /* not traced */
    virtual void slot22();                               /* not traced */
    virtual void lock();                                 /* slot 23, derived name */
    virtual void unlock();                               /* slot 24, derived name */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x28];
    FileSystem00d45610 *fileSystem; /* +0x28 */
    u8 unknown30[0xf38 - 0x30];
    int unknownf38; /* +0xf38: 1, nothing is loaded (FUN_00d457d0) */
};

extern Object05938c40 *D_5938c40;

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
