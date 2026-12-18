/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fadeslot00ff5c30.h"

/* derived names: two slots of the class whose vtable is at 0x16c05d8
 * (Object00ff18f0, config/vtables.derived.base.txt), slots 64 (0xff5c30, its
 * pointer at 0x16c07e8) and 69 (0xff5d30, at 0x16c0810), the conditions of
 * leaf_00ff5e60.cpp's two over the object's fade at +0x10. Each takes the
 * rotation of the fade's first target entry (computed with its position on
 * first use, the entry's int at +0x90 set), looks the vector at +0x30 of its
 * second argument up through FUN_0134b990 in the field at +0x10 of its
 * fourth, and tests the found vector against the rotation: 0xff5c30 the x
 * FUN_0135b050 gives for the two, at most 0.5; 0xff5d30 its dot product with
 * the rotation's axis (FUN_01353470), not below -0.5. The third argument is
 * not read; the types are not traced. */
int FUN_00ff5c30(Object00ff5c30 *self, const Source00ff5c30 *source, void *,
                 Target00ff5c30 *target) /* derived name */
{
    const Rotation &rotation = rootRotation(self->fade);
    const Float4 &found = lookup(target, source->unknown30);
    Float4A point(found.x, found.y, found.z, found.w);
    return FUN_0135b050(&rotation, &point)->x <= 0.5f;
}

// NONMATCHING: one sum (69/75; the registers the base's since rootEntry names the skeleton
// first, round 555C): the dot product is
// (y + x) + z in the link's IR, kept so by the base and rewritten (x + z) + y here by the machine
// combiner (its root's only use the compare with the folded constant, cookbook 3265). The
// rotation read through the pose's second vector is the base's: an address formed apart from the
// slow path's `&entry.unknown60` (not merged by GVN's PRE into the cached arm). Round 558C: the
// link's IR with the three products before both sums, or the first sum after the third product,
// keeps the rewrite (the base also folds the compare's constant).
// Round 1715E (read, no compile): the rewrite here is exactly MC_REASSOC of (y + x) + z, the base's
// final form, into y + (x + z); the combiner takes it only when the new root is STRICTLY earlier
// (MachineCombiner.cpp improvesCriticalPathLen: `NewCycleCount < OldCycleCount` for equal instruction
// counts), so in this build y's product is deeper in the trace than x's and z's, and in the base it
// is not: the difference is made before the call, where the found vector's lanes are defined (their
// depth in the trace), not at the sum.
int FUN_00ff5d30(Object00ff5c30 *self, const Source00ff5c30 *source, void *,
                 Target00ff5c30 *target) /* derived name */
{
    const Float4A *pose = rootPose(self->fade);
    const Float4 found = lookup(target, source->unknown30);
    Float4A axis;
    FUN_01353470(&axis, pose[1]);
    return axis.x * found.x + axis.y * found.y + axis.z * found.z >= -0.5f;
}
