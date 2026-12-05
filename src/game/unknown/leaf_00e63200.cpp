/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bddf0.h"

/* derived name: the complete destructor: the array at +0x30 emptied by the
 * assignment of an empty one (the temporary's heap index read at entry, the
 * block reallocated to its capacity), the reference at +0x48 taken by
 * compare-and-swap and dropped, then the members released, last first, then
 * the root's (its two names). FUN_00e63690, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
// NONMATCHING: the base holds the array's clear(size) and the temporary's destructor in line (628 of
// 1156 bytes here, both calls); with an element class of the array's own, clear goes in line (941 bytes)
// but the temporary's destructor stays a call (round 670S)
Object016bddf0::~Object016bddf0()
{
    references30 = Array01343a80<Ref00503fb0<Object016b9108>>();
    reference48.clear();
}
