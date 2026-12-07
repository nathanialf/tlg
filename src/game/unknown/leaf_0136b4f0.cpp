/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object0136b4f0.h"

/* derived names: the fields of the component of the type D_5826b50 holds,
 * "RBAttributeExt" (func_00a06650.cpp registers them at these offsets:
 * material, action, beam, bgParts, grip, stair) */
struct RBAttributeExt0136b4f0 { /* derived name */
    u8 unknown0[0x34];
    int material; /* +0x34 */
    int action;   /* +0x38 */
    int beam;     /* +0x3c */
    int bgParts;  /* +0x40 */
    int grip;     /* +0x44 */
    int stair;    /* +0x48 */

    /* the six packed into one word */
    int packed() const /* derived name */
    {
        return (material & 0x3f) | (action & 7) << 6 | (grip & 1) << 9 | (stair & 1) << 11 |
               (beam & 1) << 12 | (bgParts & 0x1f) << 16;
    }
};

extern Type00503fb0 *D_5826b50; /* derived name */

/* derived name: the flags of the first active side: its own, or packed
 * from its target's attribute component, or by the shape's kind */
// NONMATCHING: 499 bytes as the base in a probe with func_00503fb0.cpp (isKindOf in line):
// left: side 1's weight test, which the base branches on its failures (`vucomiss xmm0(0), x;
// ja; vucomiss x, [1.0]; ja`, the single-expression active()) while side 0's is the kept and of
// the two passes (setae/setbe/and, cmp 1: weighted() apart); here both take one form, and the
// registers after it. Round 1357C: active() is now the branching form FUN_00773aa0 proves for both
// sides (tlg_game_object0136b4f0.h), so side 0 is the one left (still 499 bytes in the probe)
int FUN_0136b4f0(const Object0136b4f0 *self) /* derived name */
{
    if (!self->sides[0].active() && !self->sides[1].active())
        return 0;
    int index;
    if (self->sides[0].active())
        index = 0;
    else if (self->sides[1].active())
        index = 1;
    else
        return 0;
    const Side0136b4f0 &side = self->sides[index];
    if (side.unknown74 >= 0)
        return side.flags;
    Target0136b4f0 *target = side.target;
    Shape0136b4f0 *shape = target->shape;
    if (shape->stateb0 != 6) {
        const RBAttributeExt0136b4f0 *attribute =
            reinterpret_cast<const RBAttributeExt0136b4f0 *>(target->node->component(D_5826b50));
        if (attribute)
            return attribute->packed();
    }
    switch (shape->kind) {
    case 5:
        return 0x40;
    case 6:
        return 0x800;
    case 7:
        return 0x200;
    case 8:
        return 0x1000;
    case 500:
        return 0xc0;
    }
    return 0;
}
