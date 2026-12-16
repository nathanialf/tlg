/* src/include/tlg_game_object016c17c0.h: the class whose vtable is at
 * 0x016c17c0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C17C0_H
#define TLG_GAME_OBJECT016C17C0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016d4d28.h"

/* derived names: the 0x28-byte element of the array at +0x2d8 of
 * Object016c17c0 (sixteen, built in a loop by FUN_01166b80: the array at +0x8
 * made four long, the float at +0x20 one); the destructor releases each
 * array's block, unrolled (0x1167ffb up to 0x1167c82). The rest is not
 * traced. */
struct Element016c17c0 { /* derived name */
    u8 unknown0[0x8];
    Array01343a80<u32> values8; /* +0x8: four */
    float unknown20;            /* +0x20: one */
};

/* derived names: the 0x70-byte element of the array at +0xab0 of
 * Object016c17c0; its block at +0x50 is released (0x116787d). The rest is not
 * traced. */
struct Entry016c17c0 { /* derived name */
    u8 unknown0[0x50];
    OwnedBlock05943280 block50; /* +0x50 */
    u8 unknown58[0x18];
};

/* derived names: the 0x60-byte member, four of them from +0xb88 of
 * Object016c17c0, zero from FUN_01166b80; the destructor releases the name at
 * +0x4c of each (0x11675e4 down to 0x116769e). The rest is not traced. */
struct Slot016c17c0 { /* derived name */
    u8 unknown0[0x4c];
    Name name4c; /* +0x4c */
    u8 unknown50[0x10];
};

/* derived names: the class whose vtable is at 0x016c17c0
 * (config/vtables.derived.base.txt, stored by FUN_01166b80), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_01167470 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01166a20 takes the
 * first type of the pair at 0x5ad4780. The fields are traced where
 * FUN_01171d10 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, two
 * Object01446550 at +0x790 (tlg_game_object016d4d28.h) and a track member at
 * +0xad0. */
class Object016c17c0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    Object016c17c0(const Name &name); /* FUN_01166b80, not written */
    virtual ~Object016c17c0();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0x1c];
    Name name1dc; /* +0x1dc: released by the destructor */
    u8 unknown1e0[0xc];
    int active1ec; /* +0x1ec: cleared by the destructor where it is set */
    u8 unknown1f0[0x8];
    Registry00f516f0 *registry; /* +0x1f8: the array this object is entered in, or null */
    void *unknown200;           /* +0x200: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x208: a counted reference */
    u8 unknown210[0xc8];
    Element016c17c0 elements2d8[16]; /* +0x2d8 */
    u8 unknown558[0x238];
    Object01446550 posers790[2];             /* +0x790: each built by FUN_01446550 */
    Array01343a80<Entry016c17c0> entriesab0; /* +0xab0 */
    Object016d6178 trackad0;                 /* +0xad0: nine keys (FUN_01446a80) */
    u8 unknownb70[0x18];
    Slot016c17c0 slotsb88[4]; /* +0xb88 */
};

#endif
