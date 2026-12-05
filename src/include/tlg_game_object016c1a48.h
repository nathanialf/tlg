/* src/include/tlg_game_object016c1a48.h: the class whose vtable is at
 * 0x016c1a48 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1A48_H
#define TLG_GAME_OBJECT016C1A48_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object0143e060.h"

/* derived names: the 0x210-byte members at +0xc40 and +0xe50 of
 * Object016c1a48: a class over Object016d65a8 that adds no slot, its vtable
 * that class's constant (FUN_011bd1d0 calls FUN_01467d60 on each, then
 * stores 0x16d65b8 again and sets the ints from +0x160 to +0x20c: zero and
 * -1). Its own fields have no destructor. */
class Member016d65a8 : public Object016d65a8 /* derived name */
{
  private:
    u8 unknown160[0xb0];
};

/* derived names: the class whose vtable is at 0x016c1a48
 * (config/vtables.derived.base.txt, stored by FUN_011bd1d0), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_011be310 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_011b8bc0 takes the
 * first type of the pair at 0x5ad6398. The fields are traced where
 * FUN_011c9220 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, and seven
 * track members from +0x430 (tlg_game_object0143e060.h). */
class Object016c1a48 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    virtual ~Object016c1a48();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0xec];
    Name name2ac; /* +0x2ac: released by the destructor */
    u8 unknown2b0[0xc];
    int active2bc; /* +0x2bc: cleared by the destructor where it is set */
    u8 unknown2c0[0x8];
    Registry00f516f0 *registry; /* +0x2c8: the array this object is entered in, or null */
    void *unknown2d0;           /* +0x2d0: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x2d8: a counted reference */
    u8 unknown2e0[0x150];
    Whole016d65f0 track430; /* +0x430 */
    u8 unknown630[0x10];
    Object016d6618 track640; /* +0x640: destroyed by FUN_01468170 */
    u8 unknown790[0x30];
    Object016d6618 track7c0; /* +0x7c0: destroyed by FUN_01468170 */
    u8 unknown910[0x30];
    Object016d6668 track940; /* +0x940: destroyed by FUN_01467f40 */
    u8 unknowna90[0x30];
    Object016d6668 trackac0; /* +0xac0: destroyed by FUN_01467f40 */
    u8 unknownc10[0x30];
    Member016d65a8 tracksc40[2];  /* +0xc40 */
    OwnedBlock05943280 block1060; /* +0x1060 */
    u8 unknown1068[0x10];
    OwnedBlock05943280 block1078; /* +0x1078 */
    u8 unknown1080[0x10];
    OwnedBlock05943280 block1090; /* +0x1090 */
    u8 unknown1098[0x10];
    OwnedBlock05943280 block10a8; /* +0x10a8 */
};

#endif
