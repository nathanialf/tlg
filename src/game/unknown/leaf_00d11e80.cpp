/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9fe8.h"

/* the record of the type "RagdollDriver" (regs.txt: 0x5947a50), left
 * for the root's constructor (`mov rax, [0x5947a50]; mov [0x59458a8], rax`
 * before the constructor's call) */
extern Type059458a8 *D_5947a50;

/* derived name: the creator of RagdollDriver (the creator shape: the
 * first argument is not used): its bytes allocated, the creation lock taken,
 * the type's record left, and the object constructed in place, the root's
 * constructor (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 120/164 in the mini {this, leaf_0139e0d0, leaf_00cb65f0, leaf_00c5a000, leaf_00d1da80}
// (809 B against 793): every store the base's but minForce..angularLimitsTauFactor (+0x10c..+0x12b),
// which the base stores as one 32-byte vector from one constant (0xd120c7) and the build as two
// 16-byte ones; the i32 run before it (+0xec..+0x10b, the second Object016b7e70's tail with flags to
// debugPropsFlags) is one 32-byte store in both. Lead: the SLP store chain's slicing (a chain of
// 0xec..0x12b sliced from 0xec gives the base's two 8-wide groups); whether Object016b7e70's
// constructor is visible at the unit stage in the base (FUN_0059d7d0 inlines it twice) not measured.
Object016b9108 *FUN_00d11e80(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b9fe8));
    D_59458a4.lock();
    D_59458a8 = D_5947a50;
    return new (memory) Object016b9fe8(name);
}
