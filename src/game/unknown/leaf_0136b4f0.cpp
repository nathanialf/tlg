/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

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

/* derived names: the object at +0x68 of a side's target: a kind at +0x80
 * and a state at +0xb0 (6: no attribute read) */
struct Shape0136b4f0 { /* derived name */
    u8 unknown0[0x80];
    int kind; /* +0x80 */
    u8 unknown84[0x2c];
    int stateb0; /* +0xb0 */
};

/* derived names: what a side points at: its node at +0x28, an int at +0x30
 * tested non-zero, the shape at +0x68 */
struct Target0136b4f0 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *node; /* +0x28 */
    int unknown30;        /* +0x30 */
    u8 unknown34[0x34];
    Shape0136b4f0 *shape; /* +0x68 */
};

/* derived names: one of the two 0xb0-byte sides: a weight at +0x10 in
 * [0, 1], flags at +0x70 used when the int at +0x74 is not negative, the
 * target at +0x78 */
struct Side0136b4f0 { /* derived name */
    u8 unknown0[0x10];
    float weight; /* +0x10 */
    u8 unknown14[0x5c];
    int flags;              /* +0x70 */
    int unknown74;          /* +0x74 */
    Target0136b4f0 *target; /* +0x78 */
    u8 unknown80[0x30];

    /* the weight inside [0, 1] */
    bool weighted() const /* derived name */
    {
        return weight >= 0.0f && weight <= 1.0f;
    }

    bool active() const /* derived name */
    {
        return weighted() && target && target->unknown30 != 0;
    }
};

/* derived names: the object at +0x5c70 of the callers' (FUN_00773aa0 and
 * three others), its sides at +0x50 */
struct Object0136b4f0 { /* derived name */
    u8 unknown0[0x50];
    Side0136b4f0 sides[2]; /* +0x50 */
};

/* derived name: the flags of the first active side: its own, or packed
 * from its target's attribute component, or by the shape's kind */
// NONMATCHING: 499 bytes as the base in a probe with func_00503fb0.cpp (isKindOf in line):
// left: side 1's weight test, which the base branches on its failures (`vucomiss xmm0(0), x;
// ja; vucomiss x, [1.0]; ja`, the single-expression active()) while side 0's is the kept and of
// the two passes (setae/setbe/and, cmp 1: weighted() apart); here both take one form, and the
// registers after it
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
