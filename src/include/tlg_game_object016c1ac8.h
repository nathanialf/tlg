/* src/include/tlg_game_object016c1ac8.h: the class whose vtable is at
 * 0x016c1ac8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1AC8_H
#define TLG_GAME_OBJECT016C1AC8_H

#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

/* derived names: the class whose vtable is at 0x016c1ac8
 * (config/vtables.derived.base.txt, stored by FUN_011ce120), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_011cf340 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_011ca720 takes the
 * first type of the pair at 0x5ad6b08. Traced only where
 * FUN_011dca10 reads it. */
class Object016c1ac8 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    Object016c1ac8(const Name &name); /* FUN_011ce120, not written */
    virtual ~Object016c1ac8();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */
    u8 unknown1c0[0x28d0]; /* to the registered 0x2a90 bytes ("condorA_tailControl_Instance") */
};

#endif
