/* src/include/tlg_game_object016c02b0.h: the class whose vtable is at
 * 0x016c02b0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C02B0_H
#define TLG_GAME_OBJECT016C02B0_H

#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

/* derived names: the class whose vtable is at 0x016c02b0
 * (config/vtables.derived.base.txt, stored by FUN_00fdb6d0), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_00fdbd90 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_00fdb570 takes the
 * first type of the pair at 0x5acf5c8. Traced only where
 * FUN_00fe0f90 reads it. */
class Object016c02b0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    Object016c02b0(const Name &name); /* FUN_00fdb6d0, not written */
    virtual ~Object016c02b0();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */
    u8 unknown1c0[0x760]; /* to the registered 0x920 bytes ("boyA_jointMiddle_Instance") */
};

#endif
