/* src/include/tlg_game_object01353b30.h: the class whose destructor is
 * 0x1353b30 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01353B30_H
#define TLG_GAME_OBJECT01353B30_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016c70d0.h"

/* derived name: the class whose vtable is at 0x16cae48
 * (config/vtables.derived.base.txt, stored by FUN_013534f0 and
 * FUN_01353b30): three slots, the destructors and hkReferencedObject's
 * 0x69a0. A member at +0x3a0 of Object016aa8e0 (leaf_004f3df0.cpp),
 * destroyed there by a call of the destructor. 0x140 bytes (the member at
 * +0x3a0 is followed by a field at +0x4e0); its constructor is FUN_013534f0
 * (the member's, 0x4f3d7a; its row named for it, D15), not written. The
 * fields are traced only where the destructor tears them down, the last
 * first: two counted references at +0x130 and +0x128, the second set by an
 * atomic exchange in the constructor (0x1353686) to a new Object016c70d0. */
class Object016cae48 /* derived name */
{
  public:
    Object016cae48(); /* FUN_013534f0 */
    virtual ~Object016cae48();
    virtual void slot2() const; /* derived name: 0x69a0; not traced */

  private:
    u8 unknown8[0x88];
    Float4A unknown90; /* +0x90: an aligned vector the constructor sets (0x135352f) */
    u8 unknowna0[0x88];
    AtomicRef0045c470<Object016c70d0> held128; /* +0x128 */
    Ref00503fb0<Object016b9108> held130;       /* +0x130 */
};

#endif
