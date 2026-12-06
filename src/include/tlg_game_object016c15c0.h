/* src/include/tlg_game_object016c15c0.h: the class whose vtable is at
 * 0x016c15c0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C15C0_H
#define TLG_GAME_OBJECT016C15C0_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */
#include "tlg_game_object0140dc00.h"

/* derived names: the class whose vtable is at 0x016c15c0
 * (config/vtables.derived.base.txt, stored by FUN_010f2e40), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_010f3d10 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_010f2ce0 takes the
 * first type of the pair at 0x5ad2858. The fields are traced where
 * FUN_010feab0 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, and six
 * track members from +0x2a0 (tlg_game_object0140dc00.h). */
class Object016c15c0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    virtual ~Object016c15c0();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0x4];
    Name name1c4; /* +0x1c4: released by the destructor */
    u8 unknown1c8[0xc];
    int active1d4; /* +0x1d4: cleared by the destructor where it is set */
    u8 unknown1d8[0x8];

  public:
    Registry00f516f0 *registry; /* +0x1e0: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x1e8: the object whose slot 5 made it (FUN_010fe710) */
    /* +0x1f0: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_010fe710); not traced */
    void FUN_010f45a0(Context016b4560 *context); /* derived name */

  private:
    u8 unknown1f8[0xa8];
    Object016d5b90 track2a0;     /* +0x2a0 */
    Part016d5bc8 track3e0;       /* +0x3e0 */
    Object016d5bf0 track5d0;     /* +0x5d0: destroyed by FUN_01416600 */
    Object016d5bf0 track710;     /* +0x710: destroyed by FUN_01416600 */
    Object016d5c40 track850;     /* +0x850: destroyed by FUN_014163d0 */
    Object016d5c40 track990;     /* +0x990: destroyed by FUN_014163d0 */
    OwnedBlock05943280 blockad0; /* +0xad0 */
    u8 unknownad8[0x18];
    OwnedBlock05943280 blockaf0; /* +0xaf0 */
    u8 unknownaf8[0x58];
    OwnedBlock05943280 blockb50; /* +0xb50 */
};

#endif
