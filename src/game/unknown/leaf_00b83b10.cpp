/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b6c20.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_58237e8; /* derived name: leaf_009f54b0.cpp's */

/* derived names: the node's component of the type the pointer at 0x58237e8
 * holds, as far as the body it gives: its node at +0x28, flag 0 of +0x34
 * and the body at +0x38 */
struct Physics00b83b10 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Object016b85e0 *node; /* +0x28 */
    u8 unknown30[0x4];
    unsigned flags34;       /* +0x34 */
    Object016b9108 *body38; /* +0x38 */
};

/* derived names: an element of the list FUN_013362e0 walks: its node at
 * +0x28, the component FUN_009f5540 gives at +0x50 and the physics
 * component of the node kept at +0x58 */
struct Element00b83b10 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *node; /* +0x28 */
    u8 unknown30[0x20];
    Ref00503fb0<Object016b9108> component50;      /* +0x50 */
    AtomicRef0045c470<Physics00b83b10> physics58; /* +0x58 */
};

/* derived names: the element's body: the physics component of its node,
 * looked up again when the node is not the one it was kept for (or emptied
 * with no node), gives its body at +0x38 when it has one and flag 0 of
 * +0x34 is clear; else the node's component of D_5946a58's type
 * (FUN_009f5540 into +0x50) */
// NONMATCHING: in a mini with func_00c14bc0.cpp 121/136 (the TLS forms are the link's), 503 bytes
// for 505: all but the flag's test, `mov ecx, [rcx+0x34]; and ecx, 1; je` in the base (the word
// read whole, not narrowed), `test byte [rcx+0x34], 1` here. Not a volatile or atomic word: the
// base's other readers of this +0x34 (Object016b1970's, the type D_58237e8 names) narrow it,
// `test byte [rax+0x34], 1` at 0xa11b32 and 0xb87941 (round 1316D, read, nothing compiled). The
// `and` form is EmitTest's X86ISD::AND, chosen only when the and's value has a use besides a
// branch, setcc or select condition (X86ISelLowering.cpp:12882, 13044): the masked bit is used
// a second time in the base's IR (exported to another block, or a value kept), the next lead.
Object016b9108 *FUN_00b83b10(Element00b83b10 *self) /* derived name */
{
    Object016b85e0 *node = self->node;
    if (node) {
        if (!self->physics58.get() || node != self->physics58.get()->node)
            self->physics58.set(static_cast<Physics00b83b10 *>(
                static_cast<Object016b9108 *>(node->component(D_58237e8))));
    } else {
        self->physics58.clear();
    }
    Physics00b83b10 *physics = self->physics58.get();
    if (physics && physics->body38 && !(physics->flags34 & 1))
        return physics->body38;
    FUN_009f5540(&self->component50, self->node);
    return self->component50.get();
}
