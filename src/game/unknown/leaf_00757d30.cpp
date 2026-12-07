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

void FUN_00c59ef0(Object016b85e0 *node);                                   /* derived name */
void FUN_00757f20(Float4Data *place, Object016b85e0 *node, unsigned slot); /* derived name */

/* the node and its parents brought up to date under the world's reader
 * lock (leaf_0082abe0.cpp's) */
static inline void updateTransform(Object016b85e0 *node) /* derived name */
{
    D_5938c40->world->lockRead();
    FUN_00c59ef0(node);
    D_5938c40->world->unlockRead();
}

/* derived names: the node at `index` of chain `chain` and its neighbours
 * brought up to date; `point` takes the node's point (+0x120), `from` the
 * previous node's slot 1 (FUN_00757f20; the node's point when it is the
 * first), `to` the node's own slot 0. The slots are plain floats
 * (FUN_00757f20's place); the first node's point is copied into `start` as
 * plain floats too (Float4A's conversion): a 16-byte copy from a four-byte
 * aligned source, `vmovups` at 0x757ec7 and an aligned store to the frame */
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
    Float4Data start;
    if (previous)
        FUN_00757f20(&start, previous, 1);
    else
        start = *point;
    *from = start;
    Float4Data end;
    FUN_00757f20(&end, node, 0);
    *to = end;
}
