/* src/include/tlg_game_object016c1300.h: the class whose vtable is at
 * 0x016c1300 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1300_H
#define TLG_GAME_OBJECT016C1300_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016ab1d8.h"

/* derived names: the class whose vtable is at 0x016c1300
 * (config/vtables.derived.base.txt, stored by FUN_0108d910), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_0108dd90 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_0108d7b0 takes the
 * first type of the pair at 0x5ad10c8. The fields are traced where
 * FUN_01090d70 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, ten scene
 * nodes from +0x218 each stopped (FUN_00516350), handed to FUN_00c57220 and
 * emptied while the object is active, and the two of them the object at
 * +0x208 holds likewise. */
class Object016c1300 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    virtual ~Object016c1300();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0x8];
    Name name1c8; /* +0x1c8: released by the destructor */
    u8 unknown1cc[0xc];
    int active1d8; /* +0x1d8: cleared by the destructor where it is set */
    u8 unknown1dc[0x4];
    Registry00f516f0 *registry; /* +0x1e0: the array this object is entered in, or null */
    void *unknown1e8;           /* +0x1e8: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x1f0: a counted reference */
    u8 unknown1f8[0x10];
    /* +0x208: an object of this class whose nodes at +0x250 and +0x258 the
     * destructor stops with its own (it reads them at the same offsets) */
    Object016c1300 *linked208; /* derived name */
    u8 unknown210[0x8];
    AtomicRef0045c470<Object016ab1d8> node218; /* +0x218 */
    AtomicRef0045c470<Object016ab1d8> node220; /* +0x220 */
    AtomicRef0045c470<Object016ab1d8> node228; /* +0x228 */
    AtomicRef0045c470<Object016ab1d8> node230; /* +0x230 */
    AtomicRef0045c470<Object016ab1d8> node238; /* +0x238 */
    AtomicRef0045c470<Object016ab1d8> node240; /* +0x240 */
    AtomicRef0045c470<Object016ab1d8> node248; /* +0x248 */
    AtomicRef0045c470<Object016ab1d8> node250; /* +0x250 */
    AtomicRef0045c470<Object016ab1d8> node258; /* +0x258 */
    AtomicRef0045c470<Object016ab1d8> node260; /* +0x260 */
    u8 unknown268[0x150];
    OwnedBlock05943280 block3b8; /* +0x3b8 */
    u8 unknown3c0[0x10];
    OwnedBlock05943280 block3d0; /* +0x3d0 */
    u8 unknown3d8[0x10];
    OwnedBlock05943280 block3e8; /* +0x3e8 */
    u8 unknown3f0[0x10];
    OwnedBlock05943280 block400; /* +0x400 */
};

#endif
