/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bda38.h"
#include "tlg_game_sound00e7d320.h"

/* derived name: the object a name names found, or made, in the record
 * (not traced; leaf_00503b30.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

/* FUN_00d62fe0: a sound started by its name (SoundPlay, leaf_00e7d320.cpp):
 * the object the name names when this thread may use it, else the one the
 * record at +0x38 of the global finds or makes for it; none gives -1. The
 * sound is appended to the object's sounds holding a reference to it, the
 * second name and the volume, and takes the next id, which is returned. */
// NONMATCHING: 915 bytes for 899 in a module with func_00cbb000.cpp (threadMayUse inlined; single
// unit gives the flag's other read shape, cookbook 2127): the operations are the base's but the
// fast way (the name's own object) is threaded past the found object's null test here, where the
// base joins the lookup's way at `mov ebx, -1; test r13, r13` (0xd6307f); the sound stays in rdi
// (saved around each thread-flag call) where the base moves it to r15 at entry, and the registers
// follow (round 1297D, 4 compiles)
int FUN_00d62fe0(Sound00e7d320 *sound, const Name *name, const Name *other, float volume)
{
    Member05938c40_38 *record = D_5938c40->unknown38;
    Object016b9108 *found;
    Object016b9108 *named = static_cast<Object016b9108 *>(D_17ac870[name->index].record18);
    if (named && ((named->flags16 & 4) || threadMayUse())) {
        found = named;
    } else {
        found = 0;
        if (!FUN_00d44120(record, &found, *name, 0))
            return -1;
    }
    int id = -1;
    if (found) {
        AtomicRef0045c470<Object016b9108> resource(found);
        SoundEntry00d62fe0 *entry = new (sound->sounds.append()) SoundEntry00d62fe0;
        entry->resource = resource;
        entry->other = *other;
        entry->volume = volume;
        entry->unknown10 = 0;
        id = sound->nextId++;
        entry->id = id;
    }
    return id;
}
