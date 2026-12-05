/* src/include/tlg_game_object0135e680.h: the class whose destructor is
 * 0x135e680 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0135E680_H
#define TLG_GAME_OBJECT0135E680_H

#include "tlg_types.h"

/* derived name: the class whose complete destructor is 0x135e680 (its row
 * named for it, D15): a base of Object0135f4d0 (leaf_0135f4d0.cpp) and a
 * member at +0x120 of Object016adec8 (leaf_007af0d0.cpp), destroyed there by
 * a call of that destructor, and an element of the array of three at +0x530
 * of PointingCamera (leaf_006910d0.cpp, destroyed last first, the array's
 * start kept for the last call). 0x1f0 bytes: the array's stride, the
 * destructor's last field read at +0x1e0. The destructor is not written, so
 * nothing here emits the vtable; the class's slots and fields are not
 * traced. */
class Object0135e680 /* derived name */
{
  public:
    virtual ~Object0135e680();

  private:
    u8 unknown8[0x1e8];
};

#endif
