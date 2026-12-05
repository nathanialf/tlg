/* src/include/tlg_game_object016c1640.h: the class whose vtable is at
 * 0x016c1640 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1640_H
#define TLG_GAME_OBJECT016C1640_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object0140dc00.h"

/* derived names: the class whose vtable is at 0x16d5d08 (four slots: slots 0
 * and 1 those of Object016c0280, slots 2 and 3 FUN_0141ebc0 and FUN_0141e7f0;
 * stored by FUN_0110cc00), the member at +0x470 of Object016c1640:
 * FUN_0110f120 stores its vtable, releases its blocks from +0x1a8 down to
 * +0x140, then its names at +0xc0 and +0x78 (0x110f8b7). The slots and the
 * rest are not traced. */
class Object016d5d08 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */

  private:
    u8 unknown8[0x70];
    Name name78; /* +0x78 */
    u8 unknown7c[0x44];
    Name namec0; /* +0xc0 */
    u8 unknownc4[0x7c];
    OwnedBlock05943280 block140; /* +0x140 */
    u8 unknown148[0x18];
    OwnedBlock05943280 block160; /* +0x160 */
    u8 unknown168[0x10];
    OwnedBlock05943280 block178; /* +0x178 */
    u8 unknown180[0x10];
    OwnedBlock05943280 block190; /* +0x190 */
    u8 unknown198[0x10];
    OwnedBlock05943280 block1a8; /* +0x1a8 */
};

/* derived names: the member at +0x1ac0 of Object016c1640, whose destructor
 * FUN_0112a9b0 (not written) the class's calls: it passes the name
 * "BirdHead_Command" to FUN_00c89a10 and releases what it holds. */
class Command016c1640 /* derived name */
{
  public:
    ~Command016c1640();

  private:
    void *unknown0; /* +0x0: not traced */
};

/* derived names: the class whose vtable is at 0x016c1640
 * (config/vtables.derived.base.txt, stored by FUN_0110cc00), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_0110f120 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01100360 takes the
 * first type of the pair at 0x5ad2ae8. The fields are traced where
 * FUN_01128060 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, seven
 * counted references from +0x2c0 and the track members of
 * tlg_game_object0140dc00.h from +0xf40. */
class Object016c1640 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    virtual ~Object016c1640();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0x100];
    AtomicRef0045c470<Object016b9108> ref2c0; /* +0x2c0 */
    AtomicRef0045c470<Object016b9108> ref2c8; /* +0x2c8 */
    AtomicRef0045c470<Object016b9108> ref2d0; /* +0x2d0 */
    AtomicRef0045c470<Object016b9108> ref2d8; /* +0x2d8 */
    AtomicRef0045c470<Object016b9108> ref2e0; /* +0x2e0 */
    AtomicRef0045c470<Object016b9108> ref2e8; /* +0x2e8 */
    AtomicRef0045c470<Object016b9108> ref2f0; /* +0x2f0 */
    u8 unknown2f8[0x24];
    Name name31c; /* +0x31c */
    Name name320; /* +0x320 */
    u8 unknown324[0xf0];
    Name name414; /* +0x414: released by the destructor */
    u8 unknown418[0xc];
    int active424; /* +0x424: cleared by the destructor where it is set */
    u8 unknown428[0x8];
    Registry00f516f0 *registry; /* +0x430: the array this object is entered in, or null */
    void *unknown438;           /* +0x438: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x440: a counted reference */
    u8 unknown448[0x28];
    Object016d5d08 member470; /* +0x470 */
    u8 unknown620[0x8d0];
    OwnedBlock05943280 blockef0; /* +0xef0 */
    u8 unknownef8[0x10];
    OwnedBlock05943280 blockf08; /* +0xf08 */
    u8 unknownf10[0x30];
    Object016d5cb0 trackf40; /* +0xf40 */
    u8 unknown10f0[0x280];
    Object016d5d38 track1370; /* +0x1370 */
    u8 unknown1450[0xf0];
    Object016d5d70 track1540;     /* +0x1540: destroyed by FUN_0141d720 */
    Object016d5d70 track1670;     /* +0x1670: destroyed by FUN_0141d720 */
    Object016d5dc0 track17a0;     /* +0x17a0: destroyed by FUN_0141d4f0 */
    Object016d5dc0 track18d0;     /* +0x18d0: destroyed by FUN_0141d4f0 */
    OwnedBlock05943280 block1a00; /* +0x1a00 */
    u8 unknown1a08[0x58];
    OwnedBlock05943280 block1a60; /* +0x1a60 */
    u8 unknown1a68[0x58];
    Command016c1640 command1ac0; /* +0x1ac0: destroyed by FUN_0112a9b0 */
};

#endif
