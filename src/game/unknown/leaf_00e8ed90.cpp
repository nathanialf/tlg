/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_rigidbodyext.h"

/* the record of the type "CharacterBodyExt" (regs.txt: 0x5a8d750), left for the root's
 * constructor (`mov rax, [0x5a8d750]; mov [0x59458a8], rax` at 0xe8ee80) */
extern Type059458a8 *D_5a8d750;

// NONMATCHING: 82/117 in a mini with leaf_0139e0d0, leaf_00cb65f0 and leaf_00c5a000 (565 bytes for 539), round
// 1882C: only VolumeExt's +0x80 to +0xab (tlg_game_rigidbodyext.h): the base stores +0x80, +0x84 and
// +0x88 as three dwords and (1, 0, 0, 0) built as an INTEGER vector (`mov eax, 0x3f800000; vmovd`)
// twice, at +0x8c and +0x9c; the build stores the literals as floats (+0x84 a qword, +0x8c a float
// vector, +0x9c a dword); maxSlope and maxForce (+0xe0, +0xe4) then stored in the other order. A probe with the two vectors copied from a header-visible constant gave
// the base's three dwords (the unit stage's memset of +0x64 to +0x77 placed before the first non-zero
// store) but one 8-lane integer vector from +0x8c: the base's lanes were integers at the unit stage
// (the FLOAT4 constants' visibility, round 1880C) and its SLP took 4 lanes there, not 8
/* derived name: the creator of CharacterBodyExt (the creator shape: the first argument
 * is not used): its bytes allocated, the creation lock taken, the type's
 * record left, and the object constructed in place, the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00e8ed90(void *, const Name &name)
{
    void *memory = operator new(sizeof(CharacterBodyExt));
    D_59458a4.lock();
    D_59458a8 = D_5a8d750;
    return new (memory) CharacterBodyExt(name);
}
