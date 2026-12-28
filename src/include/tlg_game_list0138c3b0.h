/* src/include/tlg_game_list0138c3b0.h: the entities kept in a list through a
 * link at +0x238 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LIST0138C3B0_H
#define TLG_GAME_LIST0138C3B0_H

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_objectlist.h"

/* derived names: an Entity with the list's link at +0x238, the class over
 * Entity that FogVolume (tlg_game_object016bd420.h) and the demos
 * (tlg_game_object016ae1c0.h) are built on: one function, FUN_0138c3b0,
 * empties the lists of both and those of
 * Object016aeed0 and Object016b1e98, the link at +0x238 read in it (0x138c76e),
 * so the lists are of one element type, as LinkedExt013b2e90's are
 * (tlg_game_linkedext.h). No vtable of its own is known. */
class LinkedEntity0138c3b0 : public Object016b85e0, public Base016d2068 /* derived name */
{
  public:
    LinkedEntity0138c3b0(const Name &name) : Object016b85e0(name) {}
};

#endif
