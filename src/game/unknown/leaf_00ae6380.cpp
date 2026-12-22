/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00ae6380: 65/96 (mini, round 2152C; the lock's flag copies are in place). One
 * divergence: the base clears +0xc8, +0xcc, +0xd0 and +0xd4 with four 4-byte stores, this build with
 * one 16-byte store (MemCpyOpt at the unit stage merges four adjacent simple stores). A store among
 * the four that is not simple would keep them apart (a lock's word in an array's tail at +0xd4 does
 * in other classes); no function was found that takes one there. The registration names the class
 * "AnimationExtraTrack", 0xd8 bytes. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ce980.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x582e578]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_582e578;

/* derived name: the creator of Object016ce980, of FUN_002188b0's
 * signature (the first argument is not used): the object's 0xd8 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * root's constructor 0xcb6310 a call, the class's own inlined after it. */
Object016b9108 *FUN_00ae6380(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ce980));
    D_59458a4.lock();
    D_59458a8 = D_582e578;
    return new (memory) Object016ce980(name);
}
