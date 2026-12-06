/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016ab1d8.h"

void FUN_005154c0(Object016ab1d8 *part); /* derived name */

/* derived name: the part reset: its values cleared, FUN_005154c0 run over
 * it and its child taken out under the world's write lock, held by a
 * WorldWriteLock05938c40 (the unlock at the end is a call the function
 * returns from, 0x516427) */
void FUN_00516350(Object016ab1d8 *part) /* derived name */
{
    part->unknown270 = 0;
    part->unknown278 = 0;
    part->length348 = 0.0f;
    part->length34c = 0.0f;
    part->unknown2a0 = 0;
    FUN_005154c0(part);
    Object016b9108 *child = part->child290.get();
    WorldWriteLock05938c40 lock;
    part->removeChild(child);
}

/* FUN_00515fc0, the complete destructor (tlg_game_object016ab1d8.h): the
 * reset, then the members, last first, and the base */
// NONMATCHING: 211/218 in a mini module (this unit, leaf_00ebf3f0.cpp, func_00d8f040.cpp): only the
// base's destructor is a call where the base jumps to it (`jmp 0xc55550`). Here the reset is inlined
// at the unit stage, its lock's address escapes and TailCallElim marks no later call; with the
// destructor in a unit of its own (round 844C) the tail call is marked but the link does not inline
// the reset (the base does). Next: what lets the link inline the reset into a destructor of another unit.
Object016ab1d8::~Object016ab1d8()
{
    FUN_00516350(this);
}
