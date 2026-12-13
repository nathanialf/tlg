/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b6dc8.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5835c40]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5835c40;

/* derived name: the creator of Object016b6dc8 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 74/101 (re-measured under D113, stock 3.7.1 merging): mass
// alone and gravityFactor / damping one quadword now as the base (0xb7e037).
// Left: the base merges flag (+0x34, registered kind 1) with +0x38 into one
// quadword (0xb7dfe3), here two dwords; srcPinRotation (0, 0, 0, 1 at +0x60)
// is +0x60 quadword, +0x68 dword, +0x6c alone in the base (the LOW pair
// merged: what stock merging gives integer stores, as a copy of a constant
// does, cf. FLOAT4_X in tlg_math.h), here +0x60 alone and +0x64 quadword
// (three float stores). Lead: srcPinRotation copied from a constant identity
// rotation; dstAxisRotation (0, 0, 0, 1) is one constant vector in both.
// Tried (round 1846D, taken back): srcPinRotation(FLOAT4_POINT_ORIGIN) gives
// the +0x34 quadword as the base, but the copy folds to one 16-byte vector
// in the mini (75/100). The base's +0x60 (8) / +0x68 (4) is the lowering of
// a 12-byte memset (x, y, z zero; w stored later, after +0x50): a further
// lead is what makes the three zeros one memset there (MemCpyOpt). Round 1848D: a POD
// srcPinRotation value-initialised (16-byte memset) with w set in the body gives the +0x34
// quadword as the base but merges with srcPinOffset into one 32-byte store (69/100, taken
// back); on FUN_00cd3940 a rotation type whose constructor value-initialises a 12-byte
// vector part and sets w 1 gave the base's +0xa0..+0xbc exactly (registered kind 7, 20).
Object016b9108 *FUN_00b7dea0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b6dc8));
    D_59458a4.lock();
    D_59458a8 = D_5835c40;
    return new (memory) Object016b6dc8(name);
}
