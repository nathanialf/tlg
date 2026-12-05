/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a79b0.h"

/* FUN_01349280: a new entry of the lists' table, the place of its list
 * handed back */
// NONMATCHING: 11/90, 324 bytes against 341: the base keeps the new entry's link field's address from the allocation
// (`lea r13, [r15+0x10]` on the free list's arm, `add r13, 0x20` on the block's) and stores the bucket's head through
// it; here the store is at [rbx+0x10] after the merge; the block's count and entry size in the other registers
template Array01343a80<Name> **NameTable<Entry01347f20, 256>::insert(const Name &, unsigned);
