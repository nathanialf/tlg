/* src/include/tlg_game_object016ae5d0.h: the class whose vtable is at
 * 0x16ae5d0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE5D0_H
#define TLG_GAME_OBJECT016AE5D0_H

#include "tlg_types.h"
#include "tlg_game_linkedext.h"
#include "tlg_game_object016b9108.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16ae5d0 (config/vtables.derived.base.txt, stored by its constructor
 * FUN_001bd010): it stores the vtable, runs
 * FUN_013b2e90 on its list at +0x10, whose array's block (+0x28) is then
 * released. It has no base. FUN_00812400, slot 1, is the deleting
 * one. The destructor is the class's key function (leaf_00812390.cpp emits the
 * vtable). The other members are not traced. */
class Object016ae5d0 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object016ae5d0();

  private:
    u8 unknownc[0x4];
    ObjectList00ce2900<LinkedExt013b2e90> objects10; /* +0x10 */
};

#endif
