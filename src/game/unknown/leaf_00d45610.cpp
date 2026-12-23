/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_block.h"
#include "tlg_game_fileread00d45610.h"
#include "tlg_game_loaders00d44e50.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record00c71690.h"
#include "tlg_libc.h"

/* derived name: the record filled from a file's bytes (0xc74fd0, not
 * written), handed the caller's object by address */
void FUN_00c74fd0(Record00c71690 *record, const char *data, u32 size, Object016b9108 **object);

/* derived name: the record filled from the file's bytes, when there are
 * any; the file's block released after */
static inline void readRecord(Record00c71690 *record, const char *path, Object016b9108 **object)
{
    FileBuffer00d45610 file(path);
    if (file.data)
        FUN_00c74fd0(record, file.data + file.offset, file.size, object);
}

/* derived name: the loader of FUN_00c32940's table for "bod" (lea at
 * 0xc33b41): a file read into a record under the file system's lock
 * (bit 4 of the flags sets the record's word at +0x540) and handed with
 * the object to FUN_00c74fd0; the object, as that left it, is returned. */
Object016b9108 *FUN_00d45610(Object016b9108 *object, const Name & /* name */, const char *path,
                             u32 flags) /* derived name */
{
    FileSystem05938c40 *fileSystem = D_5938c40->fileSystem;
    fileSystem->lock();
    Record00c71690 record;
    if (flags & 0x10)
        record.unknown540 = 1;
    readRecord(&record, path, &object);
    fileSystem->unlock();
    return object;
}

extern Type00503fb0 *D_5989e80; /* derived name: the nodes' type (leaf_00969e90.cpp) */

extern const char D_15b6d5b[4]; /* "gnf" */

/* derived names: a texture loaded into the node from a ".gnf" file by its
 * path (0xd6f0f0, not written), or from the bytes of another file
 * (FUN_00d6ef10, leaf_00d6ef10.cpp, handed the file read whole) */
void FUN_00d6f0f0(Object016b9108 *node, const char *path);

/* derived names: the loader of FUN_00c32940's table for "gnf" (lea at
 * 0xc33b5c): a node of D_5989e80's type made under the name when none is
 * given; unless the game's word at +0xf38 is 1, the file loaded into it
 * with the thread's heap the table's fourth for the while: a path ending
 * in "gnf" handed on as a path, any other file read whole and its bytes
 * handed on when there are any. The node is returned. */
Object016b9108 *FUN_00d457d0(Object016b9108 *node, const Name &name, const char *path,
                             u32 /* flags */) /* derived name */
{
    if (!node)
        node = D_5945a38->object(name, D_5989e80);
    if (D_5938c40->unknownf38 != 1) {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[3].get();
        if (!strcmp(path + strlen(path) - 3, D_15b6d5b)) {
            FUN_00d6f0f0(node, path);
        } else {
            FileBuffer00d45610 file(path);
            if (file.data)
                FUN_00d6ef10(node, &file);
        }
        D_16dc090 = saved;
    }
    return node;
}
