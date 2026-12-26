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
    const Float4A point = pivot ? Float4A(pivot->pivots[slot]) : Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    Float4A turned;
    FUN_01343bb0(&turned, point, holder->unknown140.xyzw);
    const Float4Data moved = {holder->unknown120.x + turned.x, holder->unknown120.y + turned.y,
                              holder->unknown120.z + turned.z, turned.w};
    *place = moved;
}
