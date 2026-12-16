/* src/include/tlg_game_object016c0200.h: the class whose vtable is at
 * 0x016c0200 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C0200_H
#define TLG_GAME_OBJECT016C0200_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016d4d28.h"

/* derived names: the class whose vtable is at 0x016c0280 (four slots; the
 * row of config/vtables.derived.base.txt names it, stored by FUN_00fcc550),
 * the member at +0x2e0 of Object016c0200: FUN_00fcd3c0 stores its vtable and
 * releases its block at +0x248 (0xfcdef7). The slots and the rest are not
 * traced. */
class Object016c0280 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */

  private:
    u8 unknown8[0x240];
    OwnedBlock05943280 block248; /* +0x248 */
    u8 unknown250[0x150];
};

/* derived names: the class whose vtable is at 0x016c0200
 * (config/vtables.derived.base.txt, stored by FUN_00fcc550), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_00fcd3c0 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_00fc71f0 takes the
 * first type of the pair at 0x5acf298. The fields are traced where
 * FUN_00fd8930 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, a member
 * over a track part at +0x6d0 and five track parts from +0x7e0
 * (tlg_game_object016d4d28.h). */
class Object016c0200 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    Object016c0200(const Name &name); /* FUN_00fcc550, not written */
    virtual ~Object016c0200();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    OwnedBlock05943280 block1c0; /* +0x1c0 */
    u8 unknown1c8[0x10];
    OwnedBlock05943280 block1d8; /* +0x1d8 */
    u8 unknown1e0[0xb0];
    Name name290; /* +0x290: released by the destructor */
    u8 unknown294[0xc];
    int active2a0; /* +0x2a0: cleared by the destructor where it is set */
    u8 unknown2a4[0x4];
    Registry00f516f0 *registry; /* +0x2a8: the array this object is entered in, or null */
    void *unknown2b0;           /* +0x2b0: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x2b8: a counted reference */
    u8 unknown2c0[0x20];
    Object016c0280 member2e0;    /* +0x2e0 */
    OwnedBlock05943280 block680; /* +0x680 */
    u8 unknown688[0x10];
    OwnedBlock05943280 block698; /* +0x698 */
    u8 unknown6a0[0x30];
    Object016d4d50 track6d0; /* +0x6d0 */
    u8 unknown780[0x60];
    Object016d4d28 track7e0; /* +0x7e0 */
    u8 unknown880[0x130];
    Object016d4d28 track9b0; /* +0x9b0 */
    u8 unknowna50[0x130];
    Object016d4d28 trackb80; /* +0xb80 */
    u8 unknownc20[0xa0];
    Object016d4d28 trackcc0; /* +0xcc0 */
    u8 unknownd60[0xa0];
    Object016d4d28 tracke00; /* +0xe00 */
    u8 unknownea0[0x10];     /* to the registered 0xeb0 bytes ("boyA_jiggle_Instance") */
};

#endif
