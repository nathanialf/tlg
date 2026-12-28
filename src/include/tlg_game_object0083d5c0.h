/* src/include/tlg_game_object0083d5c0.h: the collector of the nodes of one
 * class under a node (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT0083D5C0_H
#define TLG_GAME_OBJECT0083D5C0_H

#include "tlg_game_array.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the object whose slot 7 of the vtable at 0x16aecc8 (its
 * pointer at 0x16aed10; the vtable stored by FUN_0083cf60 and FUN_01370850)
 * is FUN_0083d5c0: the node at +0x28 it starts from and the nodes found
 * under it at +0x50, each once (FUN_0083d2d0). Its other fields are not
 * traced. */
struct Object0083d5c0 { /* derived name */

    /* a reference to the node, unless the array holds it already: the
     * elements compared first with the count read once, then the append
     * (FUN_0083d2d0: `mov r13d, [r15+0x58]` before the search, `lea ecx,
     * [r13+1]; mov [r15+0x58], ecx` after it); the caller's reference is
     * given up at the end of the call (0x83d472 to 0x83d517) */
    void add(AtomicRef0045c470<Object016b85e0> node) /* derived name */
    {
        if (!nodes.contains(node))
            nodes.push(node);
    }

    u8 unknown0[0x28];
    Object016b85e0 *root28; /* +0x28: the node the search starts from */
    u8 unknown30[0x18];
    int kind48;     /* +0x48: what FUN_0083d5d0 does with the nodes (derived name) */
    float weight4c; /* +0x4c: the factor of their strengths (0x83d715; derived name) */
    Array05943280<AtomicRef0045c470<Object016b85e0>> nodes; /* +0x50: the nodes found */
};

void FUN_0083d2d0(Object0083d5c0 *self, Object016b85e0 *node); /* derived name */

#endif
