/* src/include/tlg_game_linkedext.h: the extensions a holder keeps in a list
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LINKEDEXT_H
#define TLG_GAME_LINKEDEXT_H

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_objectlist.h"

/* derived names: an EntityExt with the list's link at +0x38, the class over
 * EntityExt that RBRelocateExt and RBSnoopExt are built on: one function,
 * FUN_013b2e90, empties the lists of both (0xa07962, 0xcf1a82) and those of
 * the ModifierGroups (0xb225b7), so the three lists are of one element type.
 * It has no vtable of its own in the executable: its constructor is in line
 * in the creators, the link cleared before the vptr (0xb481d8, 0xceff68). */
class LinkedExt013b2e90 : public Object01343880, public Base016d2068 /* derived name */
{
  public:
    LinkedExt013b2e90(const Name &name) : Object01343880(name) {}
};

/* derived name: empties the list, each object's reference given up: the
 * second list's objects, those under the lock, then the third's; not
 * written */
void FUN_013b2e90(ObjectList00ce2900<LinkedExt013b2e90> *list);

#endif
