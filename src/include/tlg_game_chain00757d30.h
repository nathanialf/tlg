/* src/include/tlg_game_chain00757d30.h: the chains of nodes FUN_00757d30 and FUN_00757930 index
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_CHAIN00757D30_H
#define TLG_GAME_CHAIN00757D30_H

#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

/* derived names: a run of nodes, the chains' element (FUN_00757930 and its
 * siblings index chains[i]->nodes[j]) */
struct Chain00757d30 {      /* derived name */
    Object016b85e0 **nodes; /* +0x0 */
    unsigned count;         /* +0x8 */
};

/* derived name: a node's point and the points its two halves run to (leaf_00757d30.cpp) */
void FUN_00757d30(Chain00757d30 **chains, int chain, int index, Float4A *point, Float4A *from,
                  Float4A *to);

/* derived name: the place a node hangs at for a point (leaf_00757930.cpp) */
void FUN_00757930(Float4A *out, Chain00757d30 **chains, int chain, int index,
                  const Float4A &origin);

#endif
