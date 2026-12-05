/* src/include/tlg_game_object016c1520.h: the class whose vtable is at
 * 0x016c1520 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1520_H
#define TLG_GAME_OBJECT016C1520_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object013f7ea0.h"
#include "tlg_game_object0140dc00.h"

/* derived names: the class whose vtable is at 0x16d59e0 (four slots; stored
 * by FUN_010d9730 and FUN_010db160), the member at +0x260 of
 * Object016c1520, which holds its destructor inlined (the vtable stored, the
 * blocks at +0x1e8 and +0x110 released, then `lea rdi, [r14+0x330]; call
 * 0x134f620` and `lea rdi, [r14+0x318]; call 0x1347230`: the arrays at
 * +0xd0 and +0xb8). No destructor of its own in the executable. The slots
 * are not traced. */
class Object016d59e0 /* derived name */
{
  public:
    virtual void FUN_013e8390(); /* slot 0, not written */
    virtual void FUN_0140ef50(); /* slot 1, not written */
    virtual void FUN_001af750(); /* slot 2, not written */
    virtual void FUN_0140ecd0(); /* slot 3, not written */

  private:
    u8 unknown8[0xb0];
    Object01347230 arrayb8; /* +0xb8 */
    Object0134f620 arrayd0; /* +0xd0 */
    u8 unknowne8[0x28];
    OwnedBlock05943280 block110; /* +0x110 */
    u8 unknown118[0xd0];
    OwnedBlock05943280 block1e8; /* +0x1e8 */
};

/* derived names: the class whose vtable is at 0x016c1520
 * (config/vtables.derived.base.txt, stored by FUN_010d9730), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_010db160 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_010d55c0 takes the
 * first type of the pair at 0x5ad1ef8. The fields are traced where
 * FUN_010ea4b0 reads them and where the destructor releases them: the shape
 * of FUN_010c7430 (leaf_010c7430.cpp) with this class's offsets, a member at
 * +0x260 and six track members from +0x5730 (tlg_game_object0140dc00.h). */
class Object016c1520 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    virtual ~Object016c1520();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0x50];
    Name name210; /* +0x210: released by the destructor */
    u8 unknown214[0xc];
    int active220; /* +0x220: cleared by the destructor where it is set */
    u8 unknown224[0x4];
    Registry00f516f0 *registry; /* +0x228: the array this object is entered in, or null */
    void *unknown230;           /* +0x230: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x238: a counted reference */
    u8 unknown240[0x20];
    Object016d59e0 part260; /* +0x260 */
    u8 unknown450[0x40];
    OwnedBlock05943280 block490; /* +0x490 */
    u8 unknown498[0x150];
    OwnedBlock05943280 block5e8; /* +0x5e8 */
    u8 unknown5f0[0x14f8];
    OwnedBlock05943280 block1ae8; /* +0x1ae8 */
    u8 unknown1af0[0x3a10];
    OwnedBlock05943280 block5500; /* +0x5500 */
    u8 unknown5508[0x10];
    OwnedBlock05943280 block5518; /* +0x5518 */
    u8 unknown5520[0x70];
    Object013f7ea0 record5590; /* +0x5590 */
    u8 unknown5660[0x10];
    OwnedBlock05943280 block5670; /* +0x5670 */
    u8 unknown5678[0x58];
    OwnedBlock05943280 block56d0; /* +0x56d0 */
    u8 unknown56d8[0x58];
    Object016d5a10 track5730; /* +0x5730 */
    Part016d5a48 track59a0;   /* +0x59a0 */
    Object016d5a70 track5b70; /* +0x5b70: destroyed by FUN_0140dc00 */
    Object016d5a70 track5ca0; /* +0x5ca0: destroyed by FUN_0140dc00 */
    Object016d5ac0 track5dd0; /* +0x5dd0: destroyed by FUN_0140d9d0 */
    Object016d5ac0 track5f00; /* +0x5f00: destroyed by FUN_0140d9d0 */
};

#endif
