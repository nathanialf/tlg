/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1c18.h"
#include "tlg_game_record00c71690.h"

/* derived name: reads an object back from serialized bytes into `object`,
 * nonzero when it did (not written; FUN_00a26970 and FUN_00a267c0 call it
 * on a reader built on their stacks, the size the low 24 bits of the
 * block's header word) */
int FUN_00c74fd0(Record00c71690 *reader, const void *data, unsigned size,
                 Object016b9108 **object); /* derived name */

/* derived names: "LoadOldData"'s load (FUN_001b2fb0): under the record's
 * lock, the object saved at kind 1 in the block at +0x40 (the header word
 * at +0x42000, its top byte the kind and its low 24 bits the size, the
 * bytes after it), read back when the header names kind 1; null otherwise */
// NONMATCHING: 419 bytes against 417 (round 2022S, two compiles; the lock, the header's test, the size
// masked before the reader is built, the read and the result's select are the base's): the record's copy
// and the result share rbx here, r15 in the base, and the size r15d here, ebx in the base (register
// assignment only). The rowed caller leaf_001b2fb0.cpp declares it over Object016b1c18 (round 2024S)
Object016b9108 *FUN_00a267c0(Object016b1c18 *record)
{
    record->lock24.lock();
    Object016b9108 *result = 0;
    const u32 header =
        *reinterpret_cast<const u32 *>(static_cast<const u8 *>(record->block40.get()) + 0x42000);
    if ((header & 0xff000000) == 0x1000000) {
        const unsigned size = header & 0xffffff;
        Record00c71690 reader;
        Object016b9108 *object;
        if (FUN_00c74fd0(&reader, static_cast<const u8 *>(record->block40.get()) + 0x42004, size,
                         &object))
            result = object;
    }
    record->lock24.unlock();
    return result;
}
