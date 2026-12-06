/* src/include/tlg_game_object016c1280.h: the class whose vtable is at
 * 0x016c1280 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1280_H
#define TLG_GAME_OBJECT016C1280_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */
#include "tlg_game_object016d4d28.h"

/* derived names: the member at +0x1140 and +0x12b0 of Object016c1280: a
 * class over Object016d5668 that adds no slot, only a pointer at +0x160 that
 * FUN_01078df0 clears after storing the vtable again (0x1079d2b, 0x1079d32;
 * the same constant, merged by the link stage). In the destructor its store
 * is dead before the part's. */
class Track016d5668 : public Object016d5668 /* derived name */
{
  private:
    void *unknown160; /* +0x160: null from the constructor */
};

/* derived names: the class whose vtable is at 0x016c1280
 * (config/vtables.derived.base.txt, stored by FUN_01078df0), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_0107a1c0 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01078c90 takes the
 * first type of the pair at 0x5ad0be8. The fields are traced where
 * FUN_01085350 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, then the
 * track members of tlg_game_object016d4d28.h from +0x8e0. */
class Object016c1280 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    virtual ~Object016c1280();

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

  public:
    Registry00f516f0 *registry; /* +0x1f8: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x200: the object whose slot 5 made it (FUN_01084fb0) */
    /* +0x208: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_01084fb0); not traced */
    void FUN_0107b510(Context016b4560 *context); /* derived name */

  private:
    u8 unknown210[0xb0];
    OwnedBlock05943280 block2c0; /* +0x2c0 */
    u8 unknown2c8[0x58];
    OwnedBlock05943280 block320; /* +0x320 */
    u8 unknown328[0xe0];
    OwnedBlock05943280 block408; /* +0x408 */
    u8 unknown410[0x10];
    OwnedBlock05943280 block420; /* +0x420 */
    u8 unknown428[0xa0];
    OwnedBlock05943280 block4c8; /* +0x4c8 */
    u8 unknown4d0[0x10];
    OwnedBlock05943280 block4e0; /* +0x4e0 */
    u8 unknown4e8[0xa0];
    OwnedBlock05943280 block588; /* +0x588 */
    u8 unknown590[0x10];
    OwnedBlock05943280 block5a0; /* +0x5a0 */
    u8 unknown5a8[0xa0];
    OwnedBlock05943280 block648; /* +0x648 */
    u8 unknown650[0x10];
    OwnedBlock05943280 block660; /* +0x660 */
    u8 unknown668[0xa0];
    OwnedBlock05943280 block708; /* +0x708 */
    u8 unknown710[0x10];
    OwnedBlock05943280 block720; /* +0x720 */
    u8 unknown728[0xa0];
    OwnedBlock05943280 block7c8; /* +0x7c8 */
    u8 unknown7d0[0x10];
    OwnedBlock05943280 block7e0; /* +0x7e0 */
    u8 unknown7e8[0xa0];
    OwnedBlock05943280 block888; /* +0x888 */
    u8 unknown890[0x10];
    OwnedBlock05943280 block8a0; /* +0x8a0 */
    u8 unknown8a8[0x38];
    Object016d56b0 track8e0; /* +0x8e0 */
    u8 unknown9c0[0x60];
    Part016d56e8 tracka20; /* +0xa20 */
    u8 unknownb30[0x90];
    Object016d5710 trackbc0; /* +0xbc0: destroyed by FUN_013fb820 */
    u8 unknownd10[0x10];
    Object016d5710 trackd20; /* +0xd20: destroyed by FUN_013fb820 */
    u8 unknowne70[0x10];
    Object016d5760 tracke80; /* +0xe80: destroyed by FUN_013fb5f0 */
    u8 unknownfd0[0x10];
    Object016d5760 trackfe0; /* +0xfe0: destroyed by FUN_013fb5f0 */
    u8 unknown1130[0x10];
    Track016d5668 tracks1140[2]; /* +0x1140 */
    Object016d57d0 track1420;    /* +0x1420 */
    u8 unknown1560[0x70];
    OwnedBlock05943280 block15d0; /* +0x15d0 */
    u8 unknown15d8[0x10];
    OwnedBlock05943280 block15e8; /* +0x15e8 */
};

#endif
