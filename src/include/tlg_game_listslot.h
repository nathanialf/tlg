/* src/include/tlg_game_listslot.h: an object's place in a locked list of
 * its owner (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LISTSLOT_H
#define TLG_GAME_LISTSLOT_H

#include "tlg_types.h"

/* derived names: a locked array of objects, held by the owner the
 * Object016be610 factory's objects are listed in (+0x300, +0x318 and +0x360
 * of that owner, FUN_00cdd100, FUN_00ce50e0, FUN_00ce4190): the objects at
 * +0x0, their count at +0x8, the capacity at +0xc, the allocator's index at
 * +0x10 and the spin lock at +0x14 */
struct LockedList; /* derived name */

/* derived names: where an object stands in its owner's list: its index
 * there and the list. -1 and null when built (the constructors inlined in
 * FUN_00ea83b0, FUN_00ea6700, FUN_00ea7260, FUN_00ea8520 and FUN_00eb1170);
 * the owner sets both under the list's lock when it appends the object
 * (0xce529a: the list, then the count as the index), and the remover
 * FUN_013b0460 moves the last object into the place and gives it the index.
 * Its destructor is defined, empty, in leaf_00ce53a0.cpp: the destructor of
 * a class holding one does not see its body elsewhere, so it keeps its own
 * vtable store (0xcef1f0, 0xcef210, 0xcef230, 0xcef2a0), the empty call
 * gone after the link. Held at +0x8 by those bases of the factory's
 * objects; Object00cef280 has the same two fields as a base
 * (Handle00cef280, tlg_game_object00cef280.h: stored before its vptr in
 * 0xeb1170). */
struct ListSlot /* derived name */
{
    ListSlot() : index(-1), list(0) {}

    ~ListSlot();

    int index;        /* +0x0 */
    LockedList *list; /* +0x8 */
};

#endif
