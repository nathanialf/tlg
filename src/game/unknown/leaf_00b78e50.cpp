/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00b78e50: 111/113 at the base's 589 bytes in its mini (leaf_00b7cab0, leaf_00847290,
 * leaf_0139e0d0): the base joins +0x1b8..+0x1c4 in one 16-byte store (0xb7901e) and leaves +0x1c8 alone,
 * here +0x1b8 is alone and +0x1bc..+0x1c8 joined. The SLP vectoriser takes an object's stores sixteen at a
 * time: the vptr to +0x158 are the first sixteen, and +0x15c to +0x1a4 must be the second, where the zeros
 * at +0x174..+0x180 (a memset by then) leave fifteen. Lead: one more store there, or those four zeros not
 * yet a memset in the unit. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b6d10.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5835a20]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5835a20;

/* derived name: the creator of Object016b6d10 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place (the base WaterSampler's constructor out of line, the rest inline) */
// Round 3010F, in a mini, refuted: in Object016b6d10's constructor, the three thresholds set in
// its body (586 B, 80/113).
Object016b9108 *FUN_00b78e50(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b6d10));
    D_59458a4.lock();
    D_59458a8 = D_5835a20;
    return new (memory) Object016b6d10(name);
}

Float4A Object016b6d10::twistAxis() const /* derived name */
{
    if (stabilizeTwistAxis == 0)
        return FLOAT4_X;
    if (stabilizeTwistAxis == 1)
        return FLOAT4_Y;
    return FLOAT4_Z;
}
