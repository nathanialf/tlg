/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

/* derived names: a run of nodes, the chains' element (FUN_00757930 and its
 * siblings index chains[i]->nodes[j]) */
struct Chain00757d30 {      /* derived name */
    Object016b85e0 **nodes; /* +0x0 */
    unsigned count;         /* +0x8 */
};

class Node00c59ef0; /* leaf_00c59ef0.cpp */

void FUN_00c59ef0(Node00c59ef0 *node);                                 /* derived name */
void FUN_00757f20(Float4 *place, Object016b85e0 *node, unsigned slot); /* derived name */

/* the node and its parents brought up to date under the world's reader
 * lock (leaf_0082abe0.cpp's) */
static inline void updateTransform(Object016b85e0 *node) /* derived name */
{
    D_5938c40->world->lockRead();
    FUN_00c59ef0(reinterpret_cast<Node00c59ef0 *>(node));
    D_5938c40->world->unlockRead();
}

/* derived names: the node at `index` of chain `chain` and its neighbours
 * brought up to date; `point` takes the node's point (+0x120), `from` the
 * previous node's slot 1 (FUN_00757f20; the node's point when it is the
 * first), `to` the node's own slot 0 */
// NONMATCHING: 120/121 single-unit, 493 bytes as the base (round 1337C, 2 compiles): the first node's
// point copied into `start` is loaded `vmovups` in the base (0x757ec7), `vmovaps` here: the base's copy has
// an alignment under 16 on its source (an aggregate copy takes the lower of its two lvalues'); Float4A's
// lane-by-lane copy constructor (a ternary over a value-returning helper) splits it into integer moves
void FUN_00757d30(Chain00757d30 **chains, int chain, int index, Float4A *point, Float4A *from,
                  Float4A *to) /* derived name */
{
    Chain00757d30 *nodes = chains[chain];
    Object016b85e0 *node = nodes->nodes[index];
    Object016b85e0 *previous = index != 0 ? nodes->nodes[index - 1] : 0;
    Object016b85e0 *next = nodes->count - 1 != unsigned(index) ? nodes->nodes[index + 1] : 0;
    updateTransform(node);
    if (previous)
        updateTransform(previous);
    if (next)
        updateTransform(next);
    *point = node->unknown120;
    Float4A start;
    if (previous)
        FUN_00757f20(reinterpret_cast<Float4 *>(&start), previous, 1);
    else
        start = *point;
    *from = start;
    Float4A end;
    FUN_00757f20(reinterpret_cast<Float4 *>(&end), node, 0);
    *to = end;
}
