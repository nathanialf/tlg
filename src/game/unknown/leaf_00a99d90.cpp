/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b2c50.h"

/* derived name: the creator of Object016b2c50 ("Ai2InterestLocator"), of FUN_002188b0's
 * shape and signature (the first argument is not used): the object's 0x290
 * bytes are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * constructor of Object016b85e0, 0xc55320, is called out of line, the rest
 * inlined. */
// NONMATCHING: 64/107: every store the base's, but the copy of the default
// vector D_5829df0 to +0x260: the base reads it as two eight-byte loads
// (`mov rax, [0x5829df0]`, `mov rcx, [0x5829df8]`) and stores four dwords
// (shr 32 between, 0xa99f13..0xa99f2d); here one sixteen-byte load and
// store, and the object in r15 for the base's rbx. The vector as Float4Data
// (a trivial copy) gave the same with vmovups (refuted, round 1826D).
Object016b85e0 *FUN_00a99d90(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b2c50));
    D_59458a4.lock();
    D_59458a8 = D_5829dd0;
    return new (memory) Object016b2c50(name);
}
