/* src/include/tlg_game_listslot.h: an object's place in a locked list of
 * its owner (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LISTSLOT_H
#define TLG_GAME_LISTSLOT_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"

/* derived names: where an object stands in its owner's list: its index
 * there. -1 when built (the constructors inlined in FUN_00ea83b0,
 * FUN_00ea6700, FUN_00ea7260, FUN_00ea8520 and FUN_00eb1170). Its
 * destructor is defined, empty, in leaf_00ce53a0.cpp, once for every list:
 * the destructor of a class holding one does not see its body elsewhere, so
 * it keeps its own vtable store (0xcef1f0, 0xcef210, 0xcef230, 0xcef2a0,
 * 0xcef280), the empty call gone after the link. */
struct ListSlot /* derived name */
{
    ListSlot() : index(-1) {}

    ~ListSlot();

    int index; /* +0x0 */
};

/* derived names: the slot with the list it is in: a locked array of
 * objects of the class T (the objects at +0x0, their count at +0x8, the
 * capacity at +0xc, the allocator's index at +0x10 and the spin lock at
 * +0x14), held by the owner the Object016be610 factory's objects are
 * listed in (+0x300, +0x318 and +0x360 of that owner, FUN_00cdd100,
 * FUN_00ce50e0, FUN_00ce4190); null when built. The owner sets both under
 * the list's lock when it appends the object (0xce529a: the list, then the
 * count as the index), and the removers FUN_013b0460, FUN_013b05f0,
 * FUN_013b0780, FUN_013b0910 and FUN_013b0ab0 (leaf_013b0460.cpp) move the
 * last object into the place and give it the index (`mov [rcx+8], eax`:
 * the index of an object of the list's own class, one class to each
 * remover). Held at +0x8 by those bases of the factory's objects, as a
 * member, or as a base by Object00cef280 (tlg_game_object00cef280.h). */
template <class T>
struct ListLink : public ListSlot /* derived name */
{
    ListLink() : list(0) {}

    Array01343a80<T *> *list; /* +0x8 */
};

#endif
