/* src/include/tlg_game_object01353b30.h: the class whose destructor is
 * 0x1353b30 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01353B30_H
#define TLG_GAME_OBJECT01353B30_H

#include "tlg_types.h"
#include "tlg_math.h"

/* derived name: the class whose complete destructor is 0x1353b30 (its row
 * named for it, D15): a base of Object01353b00 (leaf_01353b00.cpp) and a
 * member at +0x3a0 of Object016aa8e0 (leaf_004f3df0.cpp), destroyed there
 * by a call of that destructor. 0x140 bytes (the member at +0x3a0 is
 * followed by a field at +0x4e0); its constructor is FUN_013534f0 (the
 * member's, 0x4f3d7a; its row named for it, D15). Neither is written, so
 * nothing here emits the vtable; the class's slots and fields are not
 * traced. */
class Object01353b30 /* derived name */
{
  public:
    Object01353b30(); /* FUN_013534f0 */
    virtual ~Object01353b30();

  private:
    u8 unknown8[0x88];
    Float4A unknown90; /* +0x90: an aligned vector the constructor sets (0x135352f) */
    u8 unknowna0[0xa0];
};

#endif
