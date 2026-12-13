/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b2060.h"

/* derived name: the creator of Object016b2060 ("SoundLocator"), of FUN_002188b0's
 * shape and signature (the first argument is not used): the object's 0x260
 * bytes are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * constructor of Object016b85e0, 0xc55320, is called out of line, the rest
 * inlined. */
// NONMATCHING: 81/87, only the order of the stores after the base's
// constructor: the base stores +0x238 (sixteen bytes), the vptr, the byte at
// +0x248, then the reference at +0x250 (0xa52c8f..0xa52ca3); here the
// reference's store comes before the sixteen bytes and the byte. +0x238 as
// two u64 gave the same (refuted, round 1826D); lead: what +0x238..+0x24f is
// (no reader traced)
Object016b85e0 *FUN_00a52b70(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b2060));
    D_59458a4.lock();
    D_59458a8 = D_5827d08;
    return new (memory) Object016b2060(name);
}
