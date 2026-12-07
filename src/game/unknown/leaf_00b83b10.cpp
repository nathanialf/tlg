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
// NONMATCHING: the flag's test is the base's (`mov ecx, [rcx+0x34]; and ecx, 1; je`, the bit held in
// a local, round 1593B); in a mini with func_00c14bc0.cpp 543 bytes for 505 (541 before that change):
// the component lookup's loop is a call in that mini (`call; test al, al`) where the base inlines it.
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
    if (physics) {
        Object016b9108 *body = physics->body38;
        const unsigned held = physics->flags34 & 1; /* derived name */
        if (body && !held)
            return body;
    }
    FUN_009f5540(&self->component50, self->node);
    return self->component50.get();
}
