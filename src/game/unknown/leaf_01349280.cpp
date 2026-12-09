/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a79b0.h"

/* FUN_01349280: a new entry of the lists' table, the place of its list
 * handed back */
// NONMATCHING: 11/90, 324 bytes against 341: the base keeps the new entry's link field's address from the allocation
// (`lea r13, [r15+0x10]` on the free list's arm, `add r13, 0x20` on the block's) and stores the bucket's head through
// it; here the store is at [rbx+0x10] after the merge; the block's count and entry size in the other registers
// (round 1680E, 1 compile, source unchanged). Reading of the base: both arms end in their own `freeList = entry->next`
// and the name's clear, addressed from the arm's own pointer (the block's: [rax+0x20], [rax+0x14]); the block arm's
// read is on the filled path only (`mov rcx, [rax+0x20]` at 0x134933a, nothing for a block of no entries: the fresh
// memory's undefined value), which is this form's load made partially redundant. What differs is one value: the
// address of the entry's `next` is a second phi beside the entry (r13: `lea r13, [r15+0x10]` / `mov r13, rax; add
// r13, 0x20`) and the bucket's head is stored through it. Excluded by bytes: allocate() with one shared tail
// (`E *entry = freeList; if (!entry) {...} freeList = entry->next; return new (entry) E;`): 308 bytes, 10/90, the
// tail's read not split (two of three edges unavailable). Not found: what hands the link's address out of each arm
// (GVN's scalar PRE of 3.7.1 does not translate through a phi: GVN.cpp 2469).
template Array01343a80<Name> **NameTable<Entry01347f20, 256>::insert(const Name &, unsigned);
