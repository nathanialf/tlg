/* src/include/tlg_game_object016ae1c0.h: the class whose vtable is at 0x16ae1c0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE1C0_H
#define TLG_GAME_OBJECT016AE1C0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ae088.h"
#include "tlg_game_list0138c3b0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_slots0136efa0.h"
#include "tlg_game_step00802be0.h"

/* FUN_00326670 (leaf_00326670.cpp): the bodies' clear(), out of line */
extern template void RefArray0134f620<RigidBodyExt>::clear();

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

    Name name24; /* +0x24: logged where its node is missing (0x7ffa59) */
    u8 unknown28[0x18];
    AtomicRef0045c470<Object016b9108> unknown40; /* +0x40 */
    AtomicRef0045c470<Object016b9108> unknown48; /* +0x48 */
    AtomicRef0045c470<Object016b9108> unknown50; /* +0x50 */
    AtomicRef0045c470<Object016b9108> unknown58; /* +0x58 */
    AtomicRef0045c470<Object016b9108> unknown60; /* +0x60 */
    AtomicRef0045c470<Object016b9108> unknown68; /* +0x68 */
    u8 unknown70[0x8];
    /* +0x78: derived name: references to rigid bodies, by the one copy of
     * clear() that empties them (FUN_00326670, 0x7f9ee5) */
    RefArray0134f620<RigidBodyExt> bodies78;
    Slots0136efa0 slots90; /* +0x90: cleared by the same (0x7f9ef4) */
};

/* derived names: what the references of the array at +0x348 point to
 * (leaf_008043f0.cpp) */
struct Reference008043f0; /* derived name */

/* what the references of the array at +0x330 point to; not traced */
class Value008056c0; /* derived name */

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
     * their names, unless the manager's list holds the first (the manager
     * may be null), then the reference is emptied; the slots at +0xa0 cleared
     * in any case (FUN_007f1290, FUN_007f9b40; leaf_008043f0.cpp) */
    void FUN_007f4cd0(Object016ae088 *manager); /* derived name */

    Name name24; /* +0x24: logged where its node is missing (0x7ff932) */
    u8 unknown28[0x4];
    Name name2c; /* +0x2c */
    Name name30; /* +0x30 */
    u8 unknown34[0x3c];
    Links00804df0 *links70; /* +0x70 */
    u8 unknown78[0x4];
    int flags;                                   /* +0x7c */
    AtomicRef0045c470<Object016b85e0> unknown80; /* +0x80: the slot's node */
    RefArray0134f620<Object016b85e0> entities88; /* +0x88: the equipment made for it (0x7f0e19) */
    Slots0136efa0 slotsa0;                       /* +0xa0 */
    int isWarp;                                  /* +0x130 */
};

extern Type00503fb0 *D_58199f8; /* the type "DemoRoot" registers */

/* derived name: what the pointer at +0x328 points to; not traced
 * (FUN_007fa080 reads it) */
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
/* Its base's second base, at +0x238, is its link in the list FUN_007f1100 puts it in
 * (tlg_game_objectlist.h): with no vptr, its 16 bytes are zero before the
 * class's vptr is stored and apart from the members' zeros after it (0x7f8f2d
 * `vmovups [rbx+0x238], xmm0`, 0x7f8f35 `mov [rbx], rax`, 0x7f8f38 `vmovups
 * [rbx+0x248], xmm0`: written as members the 32 bytes are one store after the
 * vptr). */
class Object016ae1c0 : public LinkedEntity0138c3b0 /* derived name */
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

    /* the name at +0x268, handed back with a reference of its own (0x885f60
     * to 0x885f77, dropped at 0x885fae and 0x886287) */
    Name stateName() const /* derived name */
    {
        return name268;
    }

    /* the demo's step (FUN_007fa080 calls it, 0x7fefc3; leaf_00802be0.cpp) */
    void FUN_007ff7e0(); /* derived name */

    /* puts the object back in its first state: as FUN_007ff680, with the
     * entries' values and slots and the slots' nodes let go too, the name
     * at +0x26c emptied and the one at +0x268 the unit's (the destructor
     * calls it first, 0x7f938b, and FUN_007f1290 on every object of its
     * list; leaf_007f9b40.cpp) */
    void FUN_007f9b40(); /* derived name */

  private:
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
    Object016ae088 *table260;                                 /* +0x260 */
    Name name268;                                             /* +0x268 */
    Name name26c;                                             /* +0x26c */
    Name name270;                                             /* +0x270 */
    int unknown274;                                           /* +0x274: 1 or 4 from FUN_008028b0 */
    int unknown278; /* +0x278: the last pass's +0x274 (0x7fedaa) */
    int funcs;      /* +0x27c: bit 1 set by "ResetUseInfo" (0x7ee21c) */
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
    Array01343a80<Name> names300; /* +0x300 */
    Name name318;                 /* +0x318 */
    int unknown31c;               /* +0x31c: 7 from the constructor */
    Step00802be0 *step320;        /* +0x320: the current step */
    Target016ae1c0 *unknown328;   /* +0x328 */
    /* +0x330 and +0x348: each its class's typed layer: the emptying of each
     * is a function of its own (0x8056c0, 0x805800), called by FUN_007ff680
     * and FUN_007f9b40, and the destructor the shared one (0x134f620) */
    RefArray0134f620<Value008056c0> references330;
    RefArray0134f620<Reference008043f0> references348;
    Array01343a80<Name> names360; /* +0x360 */
    Array01343a80<Name> names378; /* +0x378 */
    Array01343a80<Name> names390; /* +0x390 */
    Array01343a80<Name> names3a8; /* +0x3a8 */
    /* +0x3c0: 0 from the constructor; the time an opening credit's is
     * compared with (0x885f8e) */
    float time3c0; /* derived name */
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
    int loaded;                          /* +0x414: 1 from FUN_00804df0 */
    Name name418;                        /* +0x418 */
    int unknown41c;                      /* +0x41c: 0 from the constructor */
    int unknown420;                      /* +0x420: the same (nothing stored at +0x424) */
    Ref00503fb0<Object016b9108> held428; /* +0x428 */
    float unknown430;                    /* +0x430: -1 from the constructor */
    int unknown434;                      /* +0x434: 0 from the constructor */
    int unknown438;                      /* +0x438: the same */
};

/* derived name: the character of a name: the manager's, else the demo's own */
static inline Slot016ae1c0 *findChara(Object016ae1c0 *demo, const Name &name)
{
    const Object016ae088 *manager = demo->table260;
    for (unsigned i = 0; i < manager->DemoUseChara.size(); ++i)
        if (manager->DemoUseChara.at(i).get()->name == name)
            return Slot016ae1c0::of(manager->DemoUseChara.at(i).get());
    for (unsigned i = 0; i < demo->slots298.size(); ++i)
        if (demo->slots298.at(i).get()->name == name)
            return Slot016ae1c0::of(demo->slots298.at(i).get());
    return 0;
}

/* derived name: the length in frames of the demo's current state by its
 * transCond (leaf_00804640.cpp) */
int FUN_00804640(Object016ae1c0 *self);

#endif
