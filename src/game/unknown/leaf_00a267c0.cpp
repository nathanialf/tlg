/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_savedobject.h"

/* derived names: "LoadOldData"'s load (FUN_001b2fb0): under the record's
 * lock, the object saved at kind 1 in the block at +0x40 (the header word
 * at +0x42000, its top byte the kind and its low 24 bits the size, the
 * bytes after it), read back when the header names kind 1; null otherwise */
// NONMATCHING: 419 bytes against 417, 89 of 101 instructions alike with the linker's fields masked
// (round 2774C, the read as readSavedObject(), as in the rowed FUN_00a26970; the same bytes as with the
// read written out, round 2022S): the record's copy and the result share rbx here, r15 in the base, and
// the size r15d here, ebx in the base (0xa268c4 to 0xa2691e; registers only). The rowed caller
// leaf_001b2fb0.cpp declares it over Object016b1c18 (round 2024S)
Object016b9108 *FUN_00a267c0(Object016b1c18 *record)
{
    record->lock24.lock();
    Object016b9108 *result = readSavedObject(record, 1, 0x42000);
    record->lock24.unlock();
    return result;
}
