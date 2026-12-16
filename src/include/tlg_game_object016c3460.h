/* src/include/tlg_game_object016c3460.h: the class whose vtable is at
 * 0x016c3460 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C3460_H
#define TLG_GAME_OBJECT016C3460_H

#include "tlg_game_name.h"
#include "tlg_game_namelist.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object014068b0.h"
#include "tlg_game_record0140b510.h"

/* derived names: the class whose vtable is at 0x016d7c80
 * (config/vtables.derived.base.txt; slots FUN_013e8390, FUN_013e84b0, FUN_001af750, FUN_014902d0), stored by FUN_012bc3a0 at +0x240 before the
 * class over it: plain fields, so no destructor of its own is seen. The
 * slots are not written; the fields are not traced. */
class Object016d7c80 /* derived name */
{
  public:
    virtual void FUN_013e8390(); /* slot 0; not traced */
    virtual void FUN_013e84b0(); /* slot 1; not traced */
    virtual void FUN_001af750(); /* slot 2; not traced */
    virtual void slot3();        /* derived name: slot 3; not traced */

  private:
    u8 unknown8[0x68];
};

/* derived names: the class over it whose vtable is at 0x016d7c00
 * (config/vtables.derived.base.txt; slots FUN_0148c5d0, FUN_014076a0, FUN_001af750, FUN_0148c610): its destructor,
 * inlined in FUN_012bd670 (the member at +0x240), stores the vtable, gives back the
 * seven records' arrays, last first, then releases the list's names and the
 * name before it. The slots are not written here. */
class Object016d7c00 : public Object016d7c80 /* derived name */
{
  public:
    virtual void FUN_013e8390(); /* derived name: slot 0; not written here */
    virtual void FUN_013e84b0(); /* derived name: slot 1; not traced */
    virtual void slot3();        /* derived name: slot 3; not written here */

  private:
    u8 unknown70[0xc];
    Name name7c;                     /* +0x7c */
    NamedValueList013883d0<10> list; /* +0x80 */
    u8 unknownd4[0x19c];
    Record0140b510 record270; /* +0x270: 6 values (FUN_0140b510) */
    u8 unknown298[0x18];
    Record0140b510 record2b0; /* +0x2b0: 6 values */
    u8 unknown2d8[0x18];
    Record0140b510 record2f0; /* +0x2f0: 1 value */
    u8 unknown318[0x28];
    Record0140b510 record340; /* +0x340: 1 value */
    u8 unknown368[0x28];
    Record0140b510 record390; /* +0x390: 2 values */
    u8 unknown3b8[0x28];
    Record0140b510 record3e0; /* +0x3e0: 2 values */
    Record0140b510 record408; /* +0x408: 2 values */
    u8 unknown430[0x250];
};

/* derived names: the class whose vtable is at 0x016c3460
 * (config/vtables.derived.base.txt, stored by FUN_012bc3a0), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_012bd670 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_012b97f0 takes the
 * first type of the pair at 0x5ad93c8. The fields are traced where
 * FUN_012cd800 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, then the
 * members from +0x240 (the twin of Object016c1400). */
class Object016c3460 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    Object016c3460(const Name &name); /* FUN_012bc3a0, not written */
    virtual ~Object016c3460();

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
    Registry00f516f0 *registry; /* +0x200: the array this object is entered in, or null */
    void *unknown208;           /* +0x208: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x210: a counted reference */
    u8 unknown218[0x28];
    Object016d7c00 part240;        /* +0x240 */
    Member0148c070x1d0 member8c0;  /* +0x8c0 */
    Member0148c070x1d0 membera90;  /* +0xa90 */
    Member0148c070x170 memberc60;  /* +0xc60 */
    Member0148c070x170 memberdd0;  /* +0xdd0 */
    Member0148c070x260 memberf40;  /* +0xf40 */
    Object016d7c30 member11a0;     /* +0x11a0: eleven indices */
    Member0148c070x390 member1b80; /* +0x1b80 */
    Member0148c070x390 member1f10; /* +0x1f10 */
    Object0148c2f0 member22a0;     /* +0x22a0 */
    Object0148c2f0 member27c0;     /* +0x27c0 */
};

#endif
