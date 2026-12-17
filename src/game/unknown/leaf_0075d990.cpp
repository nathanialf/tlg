/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00760920.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_within0075d990.h"

extern Type00503fb0 *D_5948180; /* derived name: the components' type */

/* derived names: gathers into `out` references to the components of the
 * node of the type D_5948180 points to that are of kind 1, not marked (0x101
 * of their flags), and whose node is set and has its int at +0x21c set
 * (addWithin), then the same for each of the node's children under the
 * world's reader lock (0x75dd5a to 0x75ddd9). The appends are FUN_00760920
 * in sight (the release reads the count through the raise's address, `lea
 * rbx, [r13+8]` at 0x75da89 and 0x75dc54) */
// NONMATCHING: 134/277, 1125 bytes for 1141, in a mini with leaf_00760920.cpp, leaf_00d500c0.cpp,
// func_00503fb0.cpp, leaf_01331c10.cpp, func_007606f0.cpp, joints.cpp, leaf_00ca2f80.cpp and
// func_00c14bc0.cpp (round 1968S): every class but one is the base's. The address the distance
// is measured from (the node's slot or the joint's) is kept in rbx here and copied to r8 around
// the joints' linear search; the base spills it to [rbp-0x60] at both of its definitions
// (0x75db1b, 0x75dbcb) and reloads it once (0x75dbcf), the alignment of the rest following
void FUN_0075d990(Array00760920 *out, Object016b85e0 *node, const Float4A &position, float radius)
{
    unsigned next = 0;
    for (Counted00760920 *object =
             static_cast<Counted00760920 *>(node->nextComponent(D_5948180, next));
         object; object = static_cast<Counted00760920 *>(node->nextComponent(D_5948180, next))) {
        if (object->flags38 & 0x101)
            continue;
        if (!object->node || !object->node->unknown21c)
            continue;
        if (object->kind34 != 1)
            continue;
        addWithin(out, object, position, radius);
    }
    D_5938c40->world->lockRead();
    for (const Ref00503fb0<Object016b9108> *child = node->children.begin(),
                                           *last = node->children.end();
         child != last; ++child)
        FUN_0075d990(out, static_cast<Object016b85e0 *>(child->get()), position, radius);
    D_5938c40->world->unlockRead();
}
