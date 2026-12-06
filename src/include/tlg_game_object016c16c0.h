/* src/include/tlg_game_object016c16c0.h: the class whose vtable is at
 * 0x016c16c0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C16C0_H
#define TLG_GAME_OBJECT016C16C0_H

#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */

/* derived names: the class whose vtable is at 0x016c16c0
 * (config/vtables.derived.base.txt, stored by FUN_01142c80), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_011436d0 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01142b20 takes the
 * first type of the pair at 0x5ad3be8. Traced only where
 * FUN_01149b30 reads it. */
class Object016c16c0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    virtual ~Object016c16c0();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0x48];

  public:
    Registry00f516f0 *registry; /* +0x208: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x210: the object whose slot 5 made it (FUN_01149790) */
    /* +0x218: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_01149790); not traced */
    void FUN_01143a30(Context016b4560 *context); /* derived name */
};

#endif
