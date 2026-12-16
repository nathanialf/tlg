/* src/include/tlg_game_object016c3580.h: the class whose vtable is at
 * 0x016c3580 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C3580_H
#define TLG_GAME_OBJECT016C3580_H

#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */

/* derived names: the class whose vtable is at 0x016c3580
 * (config/vtables.derived.base.txt, stored by FUN_012e12b0), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_012e1d00 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_012e1150 takes the
 * first type of the pair at 0x5ad9ef8. Traced only where
 * FUN_012e8160 reads it. */
class Object016c3580 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    Object016c3580(const Name &name); /* FUN_012e12b0, not written */
    virtual ~Object016c3580();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0x48];

  public:
    Registry00f516f0 *registry; /* +0x208: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x210: the object whose slot 5 made it (FUN_012e7dc0) */
    /* +0x218: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;
    u8 unknown220
        [0x7c0]; /* to the registered 0x9e0 bytes ("condor_lw_A_homingForeFoot_Instance") */

    /* called by its maker's slot 5 with the context (FUN_012e7dc0); not traced */
    void FUN_012e2060(Context016b4560 *context); /* derived name */
};

#endif
