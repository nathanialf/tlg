/* src/include/tlg_game_object016ae1c0.h: the class whose vtable is at 0x16ae1c0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE1C0_H
#define TLG_GAME_OBJECT016AE1C0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_slots0136efa0.h"
#include "tlg_game_step00802be0.h"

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

/* derived names: the component of the type D_57db090 points to, as far
 * as FUN_008043f0 writes it (leaf_008043f0.cpp) */
struct Component008043f0; /* derived name */

class Object016ae1c0;

/* derived names: what the references of the array at +0x348 point to
 * (leaf_008043f0.cpp) */
struct Reference008043f0; /* derived name */

/* derived names: an entry of 24 bytes of the table's list at +0x550,
 * found by its component */
struct Entry008043f0 { /* derived name */

    bool operator==(const Component008043f0 *other) const
    {
        return component == other;
    }

    Component008043f0 *component; /* +0x0 */
    Object016ae1c0 *sequence;     /* +0x8: the sequence that put it there (FUN_00803ed0) */
    Object016b9108 *reference;    /* +0x10: the reference it was put there for */
};

/* derived names: what the pointer at +0x260 points to (FUN_007fa080 stores
 * it): the slots at +0xd8 and the list at +0x550 FUN_008043f0 reads, and
 * the flags of the 32-bit word at +0x2e94 (bit 0 and bit 1 read by
 * FUN_008028b0, bit 2 at 0x7fd345, bit 3 turns on FUN_007f3190's log,
 * bit 4 at 0x7ef13e) */
struct Table016ae1c0 { /* derived name */
    u8 unknown0[0xd8];
    Array05943280<Ref00503fb0<Object016b9108>> slotsd8; /* +0xd8 */
    u8 unknownf0[0x460];
    Array05943280<Entry008043f0> entries550; /* +0x550 */
    u8 unknown568[0x292c];
    u32 flags2e94; /* +0x2e94 */
};

/* derived names: the objects the array at +0x298 holds: the two names at
 * +0x2c and +0x30 (FUN_00804df0 gathers both), the links at +0x70
 * (tlg_game_step00802be0.h), the counted reference at +0x80, emptied by
 * FUN_00804c70; the rest is not traced (held as the root class's references
 * too) */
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

    u8 unknown24[0x8];
    Name name2c; /* +0x2c */
    Name name30; /* +0x30 */
    u8 unknown34[0x3c];
    Links00804df0 *links70; /* +0x70 */
    u8 unknown78[0x8];
    AtomicRef0045c470<Object016b9108> unknown80; /* +0x80 */
    u8 unknown88[0x18];
    Slots0136efa0 slotsa0; /* +0xa0 */
};

/* derived name: what the pointer at +0x328 points to; not traced
 * (FUN_007fa080 reads it) */
struct Target016ae1c0; /* derived name */

/* derived names: the second base of the class below, at +0x238, with no
 * vptr: its 16 bytes are zero before the class's vptr is stored and apart
 * from the members' zeros after it (0x7f8f2d `vmovups [rbx+0x238], xmm0`,
 * 0x7f8f35 `mov [rbx], rax`, 0x7f8f38 `vmovups [rbx+0x248], xmm0`: written
 * as members the 32 bytes are one store after the vptr). Not traced: two
 * 8-byte fields here. */
struct Base016ae1c0_238 { /* derived name */

    Base016ae1c0_238() : unknown0(0), unknown8(0) {}

    void *unknown0;
    void *unknown8;
};

/* derived names: the class whose vtable is at 0x16ae1c0
 * (config/vtables.derived.base.txt, stored by FUN_007f8f10 FUN_007f9370), 0x440 bytes
 * (`mov edi, 0x440` before operator new in its creator FUN_007f4f70),
 * derived from Object016b85e0 (its constructor 0x7f8f10 first calls 0xc55320, that
 * class's constructor). Its constructor is not written; its fields are
 * traced where the destructor (leaf_007f9370.cpp, the class's key function,
 * so that unit emits the vtable) tears them down: arrays of counted
 * references, arrays of names, arrays of values with no destructor (their elements not
 * traced), names and a counted reference. */
class Object016ae1c0 : public Object016b85e0, public Base016ae1c0_238 /* derived name */
{
  public:
    Object016ae1c0(const Name &name); /* 0x7f8f10, its row named after it (D15) */
    virtual ~Object016ae1c0();
    /* FUN_00805330: the object handed to FUN_007f1100 with the member at
     * +0x70 of the object at 0x57c9390 when that is set and the int at
     * +0xf38 of the object at 0x5938c40 is not 1 (leaf_00805330.cpp); the
     * constructor ends with it, in line (0x7f9331) */
    virtual void slot8();

    /* puts the object back in its first state: the arrays of references
     * and of names emptied, the entries' references dropped, the pointers
     * and the flags cleared and the name at +0x26c set (FUN_007fa080
     * calls it) */
    void FUN_007ff680(); /* derived name */

    /* the name at +0x268 set from a string, or, for none, from the current
     * step's (FUN_008028b0; leaf_008028b0.cpp) */
    void FUN_008028b0(const char *text); /* derived name */

    /* the name after a step (the current one for null): the step's own,
     * else the next step's +0x24, else the empty name (leaf_00802be0.cpp) */
    Name FUN_00802be0(Step00802be0 *step) const; /* derived name */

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

    /* the reference put at the end of the array at +0x348 in place of one
     * with its slot's name, unless its bit 0 at +0x3c is set; first its
     * slot's node's component gets the table's entry for it (FUN_007ff7e0
     * calls it; leaf_008043f0.cpp) */
    void FUN_00803ed0(Reference008043f0 *reference); /* derived name */

    /* the fields are read and written by the handlers of the vtable at
     * 0x16ae178 too (FUN_00804df0, FUN_00805320), which are handed the
     * object */
  public:
    Array01343a80<Ref00503fb0<Object016b9108>> references248; /* +0x248 */
    Table016ae1c0 *table260;                                  /* +0x260 */
    Name name268;                                             /* +0x268 */
    Name name26c;                                             /* +0x26c */
    Name name270;                                             /* +0x270 */
    int unknown274;                                           /* +0x274: 1 or 4 from FUN_008028b0 */
    void *unknown278; /* +0x278: null from the constructor; not traced */
    /* +0x280 and +0x298: references to the root class whose objects are
     * Entry016ae1c0 and Slot016ae1c0 (the arrays' destructor is the one
     * over the root's references, 0x134f620, called for both) */
    Array01343a80<Ref00503fb0<Object016b9108>> entries280; /* +0x280 */
    Array01343a80<Ref00503fb0<Object016b9108>> slots298;   /* +0x298 */
    Array01343a80<Ref00503fb0<Step00802be0>> steps2b0;     /* +0x2b0 */
    /* +0x2d0: three vectors aligned to 16 (nothing stored at +0x2c8): two
     * zero and the unit's VECTOR_W from the constructor; not traced */
    Float4A unknown2d0;
    Float4A unknown2e0;
    Float4A unknown2f0;
    Array01343a80<Name> names300;                             /* +0x300 */
    Name name318;                                             /* +0x318 */
    int unknown31c;                                           /* +0x31c: 7 from the constructor */
    Step00802be0 *step320;                                    /* +0x320: the current step */
    Target016ae1c0 *unknown328;                               /* +0x328 */
    Array01343a80<Ref00503fb0<Object016b9108>> references330; /* +0x330 */
    Array01343a80<Ref00503fb0<Object016b9108>> references348; /* +0x348 */
    Array01343a80<Name> names360;                             /* +0x360 */
    Array01343a80<Name> names378;                             /* +0x378 */
    Array01343a80<Name> names390;                             /* +0x390 */
    Array01343a80<Name> names3a8;                             /* +0x3a8 */
    int unknown3c0;                                           /* +0x3c0: 0 from the constructor */
    /* +0x3c4: the flags set this pass (bits 0 to 3, FUN_007fa080), +0x3c8
     * the last pass's (FUN_007fa080 copies one into the other) */
    u32 flags3c4;
    u32 flags3c8;
    Name name3cc;                 /* +0x3cc */
    int unknown3d0;               /* +0x3d0: 0 from the constructor (nothing stored at +0x3d4) */
    Array01343a80<Name> names3d8; /* +0x3d8 */
    Array01343a80<Name> names3f0; /* +0x3f0 */
    int unknown408;               /* +0x408: 1 after FUN_007ff680 */
    /* +0x40c: 1 when FUN_00804df0 empties a slot's or a cue's links, 0
     * from FUN_00805320 */
    int unknown40c;
    int unknown410;                      /* +0x410: 0 from the constructor */
    int unknown414;                      /* +0x414: 1 from FUN_00804df0 */
    Name name418;                        /* +0x418 */
    int unknown41c;                      /* +0x41c: 0 from the constructor */
    int unknown420;                      /* +0x420: the same (nothing stored at +0x424) */
    Ref00503fb0<Object016b9108> held428; /* +0x428 */
    float unknown430;                    /* +0x430: -1 from the constructor */
    int unknown434;                      /* +0x434: 0 from the constructor */
    int unknown438;                      /* +0x438: the same */
};

#endif
