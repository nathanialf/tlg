/* src/include/tlg_game_object016b2560.h: the class whose vtable is at 0x16b2560
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B2560_H
#define TLG_GAME_OBJECT016B2560_H

#include "tlg_game_name.h"
#include "tlg_game_object016aed28.h"

/* derived names: the class whose vtable is at 0x16b2560
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a83f20,
 * its row named after it, D15), over Object016aed28: its Name at +0x580
 * starts empty, and the constructor assigns the base's Names at +0x544 and
 * +0x548, then calls slot 48. The complete destructor FUN_0138e070 (leaf_0138e070.cpp) stores
 * the vtable, releases the Name at +0x580, then tail-calls its base's
 * destructor (0x83df00); FUN_0138e0d0, slot 1, is the deleting one. The
 * destructor is the class's key function. Object016a8260's destructor is
 * folded onto it. The other members are not traced. */
class Object016b2560 : public Object016aed28 /* derived name */
{
  public:
    Object016b2560(const Name &name); /* 0xa83f20 */
    virtual ~Object016b2560();

    /* slot 48, the class's own: an empty body (FUN_00a840a0); the
     * constructor calls it through the vtable, and Object016a8260 overrides
     * it */
    virtual void slot48(); /* derived name */

  protected:
    Name name580; /* +0x580: assigned by Object016a8260's constructor */
};

#endif
