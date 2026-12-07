/* src/include/tlg_game_node013aa2e0.h: a node of a tree that owns its
 * children (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_NODE013AA2E0_H
#define TLG_GAME_NODE013AA2E0_H

#include "tlg_types.h"
#include "tlg_game_array.h"

/* derived names: FUN_013aa2e0 is its destructor (leaf_013aa2e0.cpp), each
 * child deleted first (the destructor itself, then operator delete), the
 * children indexed signed and the count read again after each deletion
 * (`movsxd rcx, ebx` from an unsigned counter: at(int); `mov eax,
 * [r14+0x40]`), then the blocks of the two arrays released, the children's
 * at +0x38 first. FUN_00c6a6f0 deletes the root at +0x0 of its holder.
 * What the array at +0x20 holds and what the node keeps before it are not
 * traced. */
struct Node013aa2e0 { /* derived name */
    ~Node013aa2e0();

    u8 unknown0[0x20];                      /* not traced */
    Array05943280<u32> unknown20;           /* +0x20: the elements are not traced */
    Array05943280<Node013aa2e0 *> children; /* +0x38 */
};

#endif
