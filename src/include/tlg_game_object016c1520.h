/* src/include/tlg_game_object016c1520.h: the class whose vtable is at
 * 0x016c1520 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1520_H
#define TLG_GAME_OBJECT016C1520_H

#include "tlg_game_base016b4560.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object013f7ea0.h"
#include "tlg_game_object0140dc00.h"
#include "tlg_game_owner00f707b0.h"

class Object016c1558;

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

/* derived names: the members at +0x5b70 and +0x5ca0 of Object016c1520: a
 * class over Object016d5a70 that adds no slot (its vtable 0x16d5a70's
 * constant, merged): every frame set three frames long (FUN_010ef6e0), three
 * records, a pointer cleared (Track016d6010's form,
 * tlg_game_object016c1740.h) */
class Track016d5a70 : public Object016d5a70 /* derived name */
{
  public:
    Track016d5a70() : unknown128(0)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_010ef6e0(reinterpret_cast<FramePoser013fccf0 *>(this));
        unknowne8 = 2;
        unknowne0 = 3;
        recordsc8.resize(3);
    }

  private:
    u8 unknown120[0x8];
    void *unknown128; /* +0x128 */
};

/* derived names: the members at +0x5dd0 and +0x5f00 of Object016c1520: the
 * same over Object016d5ac0 (its vtable 0x16d5ac0's constant, merged), three
 * frame entries */
class Track016d5ac0 : public Object016d5ac0 /* derived name */
{
  public:
    Track016d5ac0() : unknown128(0)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_010ef6e0(reinterpret_cast<FramePoser013fccf0 *>(this));
        unknowne8 = 2;
        unknowne0 = 3;
        entries.resize(3);
    }

  private:
    u8 unknown11c[0xc];
    void *unknown128; /* +0x128 */
};

/* derived names: a frame set of func_010ef520.cpp made four frames long
 * (FUN_0140d2b0) and two frames after it, at +0x5670 and +0x56d0 of
 * Object016c1520 (Rig01078df0's first half, tlg_game_object016c1280.h) */
struct Rig010ef520 {           /* derived name */
    FrameSet010ef520 set;      /* +0x0 */
    Frame016c1128 frames20[2]; /* +0x20 */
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
    /* FUN_010d9730 (func_010ef520.cpp): the two bases, the tuning values,
     * the members built in member order, then the flags, the Name from a
     * string and the pointers after it */
    Object016c1520(const Name &name);
    virtual ~Object016c1520();

    /* the owner's rate under the object's name read (0x10e9f9b) */
    void readRate() /* derived name */
    {
        rate1b0 = owner28->rateOf(name210)->values.unknown4;
        rate1b4 = owner28->rateOf(name210)->values.unknown0;
    }

    void FUN_010dbbd0(); /* derived name: called once the slots are made; not traced */
    void FUN_010ddf10(); /* derived name: called first in pass 1; not traced */

    /* the fields from +0x194 to +0x260 as the run of the maker's slot 5
     * (func_010ef520.cpp, inlined in FUN_010e9860) reads and sets them */
    u8 unknown194[0x18]; /* +0x194: in the tail padding of Object013cd320; not traced */
    int unknown1ac;      /* +0x1ac: set, the run waits on the owner's signal instead */
    int rate1b0;         /* +0x1b0 */
    int rate1b4;         /* +0x1b4 */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

    u8 unknown1c0[0x50];
    Name name210; /* +0x210: released by the destructor */
    bool done214; /* +0x214: set, the run stops after the slots */
    u8 unknown215[0x3];
    int unknown218; /* +0x218: -1 from the constructor */
    int unknown21c; /* +0x21c: -1 from the constructor */
    int active220; /* +0x220: cleared by the destructor where it is set; set once the slots are made */
    int bound224; /* +0x224: set after the first pass 2 */

    Registry00f516f0 *registry; /* +0x228: the array this object is entered in, or null */
    Object016c1558 *maker;      /* +0x230: the object that made it */
    AtomicRef0045c470<Object016b9108> held; /* +0x238: a counted reference */

    Object016b85e0 *node240;   /* +0x240: the context's node */
    void *unknown248;          /* +0x248: the owner's pointer at +0xb8 */
    Owner00f707b0 *owner250;   /* +0x250 */
    Waiter010e9860 *waiter258; /* +0x258: the owner's at +0x188 */

  private:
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
    Rig010ef520 rig5670;      /* +0x5670 */
    Rig010ef520 rig56d0;      /* +0x56d0 */
    Object016d5a10 track5730; /* +0x5730 */
    Part016d5a48 track59a0;   /* +0x59a0 */
    Track016d5a70 track5b70;  /* +0x5b70: destroyed by FUN_0140dc00 */
    Track016d5a70 track5ca0;  /* +0x5ca0: destroyed by FUN_0140dc00 */
    Track016d5ac0 track5dd0;  /* +0x5dd0: destroyed by FUN_0140d9d0 */
    Track016d5ac0 track5f00;  /* +0x5f00: destroyed by FUN_0140d9d0 */
};

/* derived name: the pair of tables of Object016c1520 (the first, the type its
 * creator FUN_010d55c0 takes) and of the class below (the second, FUN_010e9700's) */
extern Tables00c1ac70 D_5ad1ef8;

/* derived names: the class whose vtable is at 0x16c1558
 * (config/vtables.derived.base.txt, stored by FUN_010e9700 FUN_010ea4b0), over
 * Base016b4560 (its creator FUN_010e9700 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_010ea7e0, slot 1, is the deleting destructor; its destructor
 * is in leaf_010ea4b0.cpp, its slot 5 in func_010ef520.cpp, the unit whose
 * VECTOR_W the run's slots read. */
class Object016c1558 : public Base016b4560 /* derived name */
{
  public:
    Object016c1558(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c1558();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_010e9860 */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

#endif
