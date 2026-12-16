/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b54b8.h"

/* derived name: the type of Object016b54b8 (CustomWaterModifier) */
extern Type00503fb0 *D_5832e08;

/* derived name: the creator of Object016b54b8 (CustomWaterModifier), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x110 bytes are allocated, the
 * creation lock taken, the type left for Object016b8d40's constructor (`mov [0x59458a8], rax`
 * at 0xb20481) and the object constructed in place: Object016b8d40's constructor (0xca34c0)
 * out of line, the rest inlined */
// NONMATCHING: 69/123 in a mini with leaf_0139e0d0.cpp (round 1892S, 1 compile): the stores
// from +0x54 are grouped otherwise: the base writes {0, 0, 0, 64.0} at +0x54 as one 16-byte
// store, 64.0 alone at +0x64, {1, 1, 0, -1} at +0x68, 0.001 alone at +0x78, a quadword at
// +0x7c and at +0x98 (0xb2048d to 0xb204f1: no float run longer than four); the build stores
// the three ints alone and the eight floats from +0x60 as one 32-byte store. Lead: the types
// of the fields from +0x54 (the ints joined with the first float) and of the kind-5 pairs.
Object016b9108 *FUN_00b20380(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b54b8));
    D_59458a4.lock();
    D_59458a8 = D_5832e08;
    return new (memory) Object016b54b8(name);
}
