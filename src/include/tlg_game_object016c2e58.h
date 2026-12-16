/* src/include/tlg_game_object016c2e58.h: the class whose vtable is at
 * 0x016c2e58 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C2E58_H
#define TLG_GAME_OBJECT016C2E58_H

#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

/* derived names: the class whose vtable is at 0x016c2e58
 * (config/vtables.derived.base.txt, stored by FUN_01280e30), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_01281820 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01280cd0 takes the
 * first type of the pair at 0x5ad8298. Traced only where
 * FUN_0128a210 reads it. */
class Object016c2e58 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    Object016c2e58(const Name &name); /* FUN_01280e30, not written */
    virtual ~Object016c2e58();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */
    u8 unknown1c0[0xe40]; /* to the registered 0x1000 bytes ("soldierA_slopeStand_Instance") */
};

#endif
