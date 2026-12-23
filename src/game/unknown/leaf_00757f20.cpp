/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_constraint.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

extern Type00503fb0 *D_5945c18; /* the type of Constraint (tlg_game_constraint.h) */
extern Type00503fb0 *D_5945c88; /* the type of ConstraintPivot */

/* derived names: a point turned by a rotation (leaf_01343bb0.cpp) */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* the constraint's data when it is a ConstraintPivot (its type D_5945c88 or one derived from it),
 * else null: the answer is a choice of the pointer handed in, made before the function is held in
 * line (cookbook 16862) */
static inline ConstraintPivot *castPivot(ConstraintData *data) /* derived name */
{
    return data->isKindOf(D_5945c88) ? static_cast<ConstraintPivot *>(data) : 0;
}

/* derived names: the place of a node's slot: without a Constraint the node's
 * own point at +0x120; else the slot's pivot (the origin with w 1 when the
 * constraint's data is not a ConstraintPivot) turned by the rotation of the
 * slot target's node and moved to that node's point, its w kept */
// NONMATCHING: 55/110, 385 bytes against 363, in a mini with func_00503fb0.cpp (round 1590B: the pivot's cast
// its own inline function, cookbook 16862: the walk's "not found" byte, `mov dl, 1`, and the `cmovne` after it
// are the base's; 32/107 at 382 before; isKindOf and the component search are the link's inlines, so
// single-unit is no measure; round 1619D: the place is plain floats and the node's point (+0x120) is
// copied into it through Float4A's conversion, one `vmovups` load and store as at 0x757fd1, with no
// cast): the void and out pointer are the base's (no `mov rax, r15`); left: the component
// search's registers (ecx/esi for the base's edx/ecx), the data's load after the slot's target, the slot's point copied as four dword moves where the base loads it with one `vmovups` and stores the chosen vector
// once (`vmovaps` for the origin), and the final adds' operands the other way round
void FUN_00757f20(Float4Data *place, Object016b85e0 *node, unsigned slot) /* derived name */
{
    Constraint *constraint = static_cast<Constraint *>(node->component(D_5945c18));
    if (!constraint) {
        *place = node->unknown120;
        return;
    }
    ConstraintTargetExt *target = constraint->targets[slot].get();
    ConstraintPivot *pivot = castPivot(constraint->data.get());
    Object016b85e0 *holder = target ? target->node : 0;
    const Float4A point = pivot ? Float4A(reinterpret_cast<const Float4Data &>(pivot->pivots[slot]))
                                : Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    Float4A turned;
    FUN_01343bb0(&turned, point, holder->unknown140.xyzw);
    const Float4Data moved = {turned.x + holder->unknown120.x, turned.y + holder->unknown120.y,
                              turned.z + holder->unknown120.z, turned.w};
    *place = moved;
}
