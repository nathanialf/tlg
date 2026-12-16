/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
// NONMATCHING: FUN_0057cf50: 894 bytes for 900 in a mini with leaf_0139e0d0.cpp and leaf_00cb65f0.cpp
// (round 1886F, 2 compiles): every store and heap read the base's but two: (1) the base keeps the six registered
// fields from +0x38 (startFrame, endFrame, duration, durFrames, speed, rootIndex) as six dword stores where the
// build merges duration's 0.0 and durFrames' 0 into one qword (DAGCombiner's store merge, D113's pristine order;
// not reproduced by hand: a store of another memory type between, or the float stored as a value, would keep
// them apart); (2) the base stores +0x24's 0 before the vptr (0x57d068), the build after it (the 20-byte zero run
// from +0x24 lowered as a dword and a 16-byte store).
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ab758.h"

/* derived name: the record of the class's type (CustomAnimationClip's,
 * registered by FUN_005ccd60 at 0x5cd99a), left for Object016b9108's
 * constructor (`mov rax, [0x57fbe40]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_57fbe40;

/* derived name: the creator of Object016ab758, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x138 bytes
 * are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * root's constructor 0xcb6310 a call, the rest inlined after it. */
Object016b9108 *FUN_0057cf50(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ab758));
    D_59458a4.lock();
    D_59458a8 = D_57fbe40;
    return new (memory) Object016ab758(name);
}
