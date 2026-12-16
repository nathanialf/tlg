/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016bae38.h"

/* derived name: the creator of Object016bae38 ("SwingExt"; the creator
 * shape: the first argument is not used): its bytes allocated, the creation
 * lock taken, the type's record left, and the object constructed in place,
 * its constructor in line (the root's 0xcb6310 called) */
// NONMATCHING: 115/126 in the creator mini (+ leaf_00d885a0, leaf_0139d760), 639 bytes for 639 (round 1874E,
// 2 compiles). Left: simRot and simPos (+0x180, +0x190, both (0, 0, 0, 1)) are one 32-byte constant store in the
// base (`vmovaps ymm2, [0x14e8c00]; vmovups [rbx+0x180], ymm2` at 0xd884f6 / 0xd8853f), two 16-byte stores here (the
// compile stage's SLP makes two <4 x float>; the link's SLP joins eight only while they are scalar). Copies of the
// constant-initialised FLOAT4_POINT_ORIGIN gave the same (its loads are from constant memory, so the compile stage
// vectorises them too). Lead: copies of a const (0, 0, 0, 1) with a dynamic initialiser (FLOAT4A_ZERO's form in
// float4_points.cpp), whose loads stay scalar until the link folds them.
Object016b9108 *FUN_00d88310(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016bae38));
    D_59458a4.lock();
    D_59458a8 = D_598a630;
    return new (memory) Object016bae38(name);
}
