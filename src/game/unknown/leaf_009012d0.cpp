/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b0b08.h"

/* derived name: the type of Object016b0b08 (WetModifier) */
extern Type00503fb0 *D_581fc60;

/* derived name: the creator of Object016b0b08 (WetModifier), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x260 bytes are allocated, the
 * creation lock taken, the type left for Object016b8d40's constructor (`mov [0x59458a8], rax`
 * at 0x9013d1) and the object constructed in place: Object016b8d40's constructor (0xca34c0)
 * out of line, the rest inlined */
// NONMATCHING: 101/123 in a mini with leaf_0139e0d0.cpp, 615 bytes as the base (round 1892S,
// 2 compiles; the first, with the defaults in the initialiser list, 72/123: the base stores
// +0x250 and the boxes before +0x1b8, so the defaults are the body's). Left: the base clears
// +0x190 (a quadword) and +0x1a0 (16 bytes) after the second run and before the heap index's
// read (0x90143f, 0x90144a); the build stores +0x1a0 first, right after the vptr, and +0x190
// after the read; and the 16-byte store at +0x1c8 comes before fadeLerp's (the base's after
// +0x1c4, 0x9014e7).
Object016b9108 *FUN_009012d0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b0b08));
    D_59458a4.lock();
    D_59458a8 = D_581fc60;
    return new (memory) Object016b0b08(name);
}
