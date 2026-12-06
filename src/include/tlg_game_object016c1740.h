/* src/include/tlg_game_object016c1740.h: the class whose vtable is at
 * 0x016c1740 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1740_H
#define TLG_GAME_OBJECT016C1740_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */
#include "tlg_game_object0143e060.h"

/* derived names: the class whose vtable is at 0x016c1740
 * (config/vtables.derived.base.txt, stored by FUN_0114db30), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_0114f080 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_0114d9d0 takes the
 * first type of the pair at 0x5ad40d8. The fields are traced where
 * FUN_01161b90 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, and six
 * track members from +0x520 (tlg_game_object0143e060.h). */
class Object016c1740 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    virtual ~Object016c1740();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0x24];
    Name name1e4; /* +0x1e4: released by the destructor */
    u8 unknown1e8[0xc];
    int active1f4; /* +0x1f4: cleared by the destructor where it is set */
    u8 unknown1f8[0x8];

  public:
    Registry00f516f0 *registry; /* +0x200: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x208: the object whose slot 5 made it (FUN_011617f0) */
    /* +0x210: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_011617f0); not traced */
    void FUN_0114f910(Context016b4560 *context); /* derived name */

  private:
    u8 unknown218[0x308];
    Object016d5fd8 track520; /* +0x520 */
    Whole016d5fb0 track690;  /* +0x690 */
    u8 unknownb30[0x40];
    Object016d6010 trackb70;      /* +0xb70: destroyed by FUN_0143e290 */
    Object016d6010 trackca0;      /* +0xca0: destroyed by FUN_0143e290 */
    Object016d6060 trackdd0;      /* +0xdd0: destroyed by FUN_0143e060 */
    Object016d6060 trackf00;      /* +0xf00: destroyed by FUN_0143e060 */
    OwnedBlock05943280 block1030; /* +0x1030 */
    u8 unknown1038[0x58];
    OwnedBlock05943280 block1090; /* +0x1090 */
};

#endif
