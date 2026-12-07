/* src/include/tlg_game_object016ae1c0.h: the class whose vtable is at 0x16ae1c0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE1C0_H
#define TLG_GAME_OBJECT016AE1C0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_slots0136efa0.h"

/* derived name: the counted object the arrays of references at
 * +0x2b0 of the class below refer to; nothing of it is traced but
 * its base (the arrays' destructor is held in line, one of its own) */
class Item016ae1c0 : public Object016b9108 /* derived name */
{
};

/* derived names: the objects the array at +0x280 of the class below
 * holds: six counted references another thread may replace from +0x40,
 * emptied in turn by FUN_00804850; the rest is not traced. The array holds
 * them as the root class's references. */
class Entry016ae1c0 : public Object016b9108 /* derived name */
{
  public:
    static Entry016ae1c0 *of(Object016b9108 *object)
    {
        return static_cast<Entry016ae1c0 *>(object);
    }

    u8 unknown24[0x1c];
    AtomicRef0045c470<Object016b9108> unknown40; /* +0x40 */
    AtomicRef0045c470<Object016b9108> unknown48; /* +0x48 */
    AtomicRef0045c470<Object016b9108> unknown50; /* +0x50 */
    AtomicRef0045c470<Object016b9108> unknown58; /* +0x58 */
    AtomicRef0045c470<Object016b9108> unknown60; /* +0x60 */
    AtomicRef0045c470<Object016b9108> unknown68; /* +0x68 */
};

/* derived name: what the pointer at +0x260 points to (FUN_007fa080 stores
 * it; leaf_008043f0.cpp traces what FUN_008043f0 reads of it) */
struct Table016ae1c0; /* derived name */

/* derived names: the objects the array at +0x298 holds: the counted
 * reference at +0x80, emptied by FUN_00804c70; the rest is not traced (held
 * as the root class's references too) */
class Slot016ae1c0 : public Object016b9108 /* derived name */
{
  public:
    static Slot016ae1c0 *of(Object016b9108 *object)
    {
        return static_cast<Slot016ae1c0 *>(object);
    }

    /* the node at +0x80 let go: its components of two types first lose
     * their names, unless the table's list holds the first (the table may
     * be null), then the reference is emptied; the slots at +0xa0 cleared
     * in any case (FUN_007f1290, FUN_007f9b40; leaf_008043f0.cpp) */
    void FUN_007f4cd0(Table016ae1c0 *table); /* derived name */

    u8 unknown24[0x5c];
    AtomicRef0045c470<Object016b9108> unknown80; /* +0x80 */
    u8 unknown88[0x18];
    Slots0136efa0 slotsa0; /* +0xa0 */
};

/* derived names: what the pointers at +0x320 and +0x328 point to; not
 * traced (FUN_007fa080 reads them) */
struct Target016ae1c0; /* derived name */

/* derived names: the class whose vtable is at 0x16ae1c0
 * (config/vtables.derived.base.txt, stored by FUN_007f8f10 FUN_007f9370), 0x440 bytes
 * (`mov edi, 0x440` before operator new in its creator FUN_007f4f70),
 * derived from Object016b85e0 (its constructor 0x7f8f10 first calls 0xc55320, that
 * class's constructor). Its constructor is not written; its fields are
 * traced where the destructor (leaf_007f9370.cpp, the class's key function,
 * so that unit emits the vtable) tears them down: arrays of counted
 * references, arrays of names, arrays of values with no destructor (their elements not
 * traced), names and a counted reference. */
class Object016ae1c0 : public Object016b85e0 /* derived name */
{
  public:
    Object016ae1c0(const Name &name); /* 0x7f8f10, its row named after it (D15) */
    virtual ~Object016ae1c0();

    /* puts the object back in its first state: the arrays of references
     * and of names emptied, the entries' references dropped, the pointers
     * and the flags cleared and the name at +0x26c set (FUN_007fa080
     * calls it) */
    void FUN_007ff680(); /* derived name */

  private:
    /* called first by the destructor with the object (0x7f938b); not
     * traced */
    void FUN_007f9b40(); /* derived name */

    /* every entry's six references emptied in turn (FUN_007f9b40,
     * FUN_007fa080 and FUN_007ff680 call it) */
    void FUN_00804850(); /* derived name */

    /* the reference at +0x80 of every object of the array at +0x298
     * emptied (the same three callers) */
    void FUN_00804c70(); /* derived name */

    /* the reference at `index` of the array at +0x348 taken out; first its
     * slot's node's component loses its entry in the table at +0x260
     * (FUN_007fa080 calls it) */
    void FUN_008043f0(int index); /* derived name */

    u8 unknown238[0x10];
    Array01343a80<Ref00503fb0<Object016b9108>> references248; /* +0x248 */
    Table016ae1c0 *table260;                                  /* +0x260 */
    Name name268;                                             /* +0x268 */
    Name name26c;                                             /* +0x26c */
    Name name270;                                             /* +0x270 */
    u8 unknown274[0xc];
    /* +0x280 and +0x298: references to the root class whose objects are
     * Entry016ae1c0 and Slot016ae1c0 (the arrays' destructor is the one
     * over the root's references, 0x134f620, called for both) */
    Array01343a80<Ref00503fb0<Object016b9108>> entries280;  /* +0x280 */
    Array01343a80<Ref00503fb0<Object016b9108>> slots298;    /* +0x298 */
    Array01343a80<Ref00503fb0<Item016ae1c0>> references2b0; /* +0x2b0 */
    u8 unknown2c8[0x38];
    Array01343a80<Name> names300; /* +0x300 */
    Name name318;                 /* +0x318 */
    u8 unknown31c[0x4];
    Target016ae1c0 *unknown320;                               /* +0x320 */
    Target016ae1c0 *unknown328;                               /* +0x328 */
    Array01343a80<Ref00503fb0<Object016b9108>> references330; /* +0x330 */
    Array01343a80<Ref00503fb0<Object016b9108>> references348; /* +0x348 */
    Array01343a80<Name> names360;                             /* +0x360 */
    Array01343a80<Name> names378;                             /* +0x378 */
    Array01343a80<Name> names390;                             /* +0x390 */
    Array01343a80<Name> names3a8;                             /* +0x3a8 */
    u8 unknown3c0[0x4];
    /* +0x3c4: the flags set this pass (bits 0 to 3, FUN_007fa080), +0x3c8
     * the last pass's (FUN_007fa080 copies one into the other) */
    u32 flags3c4;
    u32 flags3c8;
    Name name3cc; /* +0x3cc */
    u8 unknown3d0[0x8];
    Array01343a80<Name> names3d8; /* +0x3d8 */
    Array01343a80<Name> names3f0; /* +0x3f0 */
    int unknown408;               /* +0x408: 1 after FUN_007ff680 */
    u8 unknown40c[0xc];
    Name name418; /* +0x418 */
    u8 unknown41c[0xc];
    Ref00503fb0<Object016b9108> held428; /* +0x428 */
    u8 unknown430[0x10];
};

#endif
