/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_transform0136b1f0.h"

/* derived names: FUN_0136b1d0's sibling (the pointer after it, at 0x57adf78):
 * when the object at +0x38 is set, its int at +0x30 is not zero and its node
 * at +0x28 is set, the vector is carried through the node's transform at
 * +0xb0 (four rows, the last the translation) and FUN_008f05f0 called with the
 * object, its first float, the result's x and z, and its second and third
 * floats. The types beyond the widths are not traced. */
struct Node0136b1f0 { /* derived name */
    u8 unknown0[0xb0];
    Matrix01343890 transform; /* +0xb0 */
};

struct Holder0136b1f0 { /* derived name */
    u8 unknown0[0x28];
    Node0136b1f0 *node; /* +0x28 */
    int enabled;        /* +0x30 */
};

struct Object0136b1d0 { /* derived name */
    u8 unknown0[0x38];
    Holder0136b1f0 *holder; /* +0x38 */
};

void FUN_008f05f0(Object0136b1d0 *self, float a, float x, float z, float b,
                  float c); /* derived name */

// NONMATCHING: equal in a module with transform0136b1f0.cpp (the helper out of line in its unit and inlined by the
// link: the frame and the call that is not a tail call, the escaping local of stage 1, cookbook 6339) but for the
// schedule of the z products: the base multiplies z by +0xd0, adds +0xe0 and sums the z lane's x and y products
// before z's product with +0xd8; the build forms both z products first and xmm8 takes x's (138 bytes, base 137).
// The helper's lane order (x and y sums of all three lanes first) moves it further (13/30).
void FUN_0136b1f0(Object0136b1d0 *self, const Vector0136b1d0 *v, float a, float b,
                  float c) /* derived name */
{
    Holder0136b1f0 *holder = self->holder;
    if (!holder || !holder->enabled)
        return;
    Node0136b1f0 *node = holder->node;
    if (!node)
        return;
    Vector0136b1d0 p;
    transformVector(&p, node->transform, *v);
    FUN_008f05f0(self, a, p.x, p.z, b, c);
}
