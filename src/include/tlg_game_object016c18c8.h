/* src/include/tlg_game_object016c18c8.h: the class whose vtable is at
 * 0x016c18c8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C18C8_H
#define TLG_GAME_OBJECT016C18C8_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object0143e060.h"

/* derived names: the class whose vtable is at 0x016c18c8
 * (config/vtables.derived.base.txt, stored by FUN_01175460), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_01177b40 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01175300 takes the
 * first type of the pair at 0x5ad4c68. The fields are traced where
 * FUN_01181010 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, a member at
 * +0x5b0 and five track members from +0x1430 (tlg_game_object0143e060.h). */
class Object016c18c8 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    virtual ~Object016c18c8();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0x18];
    Name name1d8; /* +0x1d8: released by the destructor */
    u8 unknown1dc[0xc];
    int active1e8; /* +0x1e8: cleared by the destructor where it is set */
    u8 unknown1ec[0x4];
    Registry00f516f0 *registry; /* +0x1f0: the array this object is entered in, or null */
    void *unknown1f8;           /* +0x1f8: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x200: a counted reference */
    u8 unknown208[0x178];
    OwnedBlock05943280 block380; /* +0x380 */
    u8 unknown388[0x18];
    OwnedBlock05943280 block3a0; /* +0x3a0 */
    u8 unknown3a8[0x58];
    OwnedBlock05943280 block400; /* +0x400 */
    u8 unknown408[0x58];
    OwnedBlock05943280 block460; /* +0x460 */
    u8 unknown468[0x58];
    OwnedBlock05943280 block4c0; /* +0x4c0 */
    u8 unknown4c8[0x60];
    OwnedBlock05943280 block528; /* +0x528 */
    u8 unknown530[0x10];
    OwnedBlock05943280 block540; /* +0x540 */
    u8 unknown548[0x38];
    OwnedBlock05943280 block580; /* +0x580 */
    u8 unknown588[0x10];
    OwnedBlock05943280 block598; /* +0x598 */
    u8 unknown5a0[0x10];
    Object016d6358 track5b0; /* +0x5b0 */
    u8 unknown690[0xda0];
    Object016d6298 track1430; /* +0x1430: destroyed by FUN_01449c70 */
    u8 unknown1580[0x60];
    Object016d6298 track15e0; /* +0x15e0: destroyed by FUN_01449c70 */
    u8 unknown1730[0x60];
    Object016d62e8 track1790; /* +0x1790: destroyed by FUN_01449a40 */
    u8 unknown18e0[0x80];
    Object016d62e8 track1960; /* +0x1960: destroyed by FUN_01449a40 */
    u8 unknown1ab0[0x80];
    Whole016d6270 track1b30; /* +0x1b30 */
};

#endif
