/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object016ca608.h"
#include "tlg_game_object016ca768.h"
#include "tlg_game_object016d3ef8.h"
#include "tlg_game_fademodel00f9ab50.h"
#include "tlg_game_record013dfcb0.h"
#include "tlg_math.h"

/* derived name: the complete destructor (slot 0 of 0x16d3ef8): the body is
 * empty; the Name at +0x30 is released, then the block at +0x18.
 * FUN_013e3ca0, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016d3ef8::~Object016d3ef8() {}

/* derived names: the class whose vtable is at 0x16d3f40
 * (config/vtables.derived.base.txt, stored by FUN_00f9ab50 and its two
 * destructors), derived from Object016d3ef8: slot 2 is its own
 * (FUN_013e1aa0), slot 3 the base's. Its own fields from +0x70 are traced
 * only where slot 2 and the destructor use them (the array at +0x70). The
 * destructor is the implicit one (inline): slot 2 is the key function, so
 * this file emits the vtable and with it the two destructors, the
 * deleting one inlining the complete one (0x13e3d40 and 0x13e3e20 hold the
 * same body). The executable folds this destructor pair with those of four
 * more classes of the same shape (slots 0 and 1 of five vtables hold
 * 0x13e3d40 and 0x13e3e20): it is claimed from this class, the one with a
 * vtable row. */
class Object016d3f40 : public Object016d3ef8 /* derived name */
{
  public:
    virtual void slot2(); /* derived name */

  private:
    /* +0x70: an array emptied by slot 2 and released by the destructor;
     * its elements are not traced: 16-byte aligned (the reallocation's
     * alignment 0x10), nothing to destroy */
    Array05943280<Float4A> array70;
};

/* derived name: the base's slot 2, then the array emptied and its block given
 * back (`mov dword [rbx+0x78], 0; cmp dword [rbx+0x7c], 0; je`, the
 * reallocation to no bytes) */
void Object016d3f40::slot2()
{
    Object016d3ef8::slot2();
    array70.clear();
}

/* derived names: the data of the records Object016c00a0 makes, one object
 * at its +0x70 (its address is the record's second pointer, 0xfb940f): three
 * owned blocks, then the joint worked on and the model */
struct RecordData016c00a0 { /* derived name */
    u8 unknown0[0x8];
    OwnedBlock05943280 block8; /* +0x8 */
    u8 unknown10[0x10];
    OwnedBlock05943280 block20; /* +0x20 */
    u8 unknown28[0x10];
    OwnedBlock05943280 block38; /* +0x38 */
    u8 unknown40[0x18];
    u32 joint;                    /* +0x58 */
    FadeModelBase013d4610 *model; /* +0x60 */
};

/* derived names: the class whose vtable is at 0x16c00a0
 * (config/vtables.derived.base.txt; made by FUN_00f9ab50), derived from
 * Object016d3ef8 with three owned blocks 0x18 bytes apart (+0x78, +0x90,
 * +0xa8: the blocks of arrays whose elements need no destruction; the
 * elements and the counts are not traced). Its complete destructor
 * FUN_013e3f30 releases them last first, then runs the base's destructor,
 * inlined (this unit defines it); FUN_013e40a0, slot 1, is the deleting
 * one. The destructor is the class's key function, so this file emits the
 * vtable. Slot 4 (FUN_00fb9310) hands the records it makes the object at
 * +0xd8 (its vptr 0x16c0080 stored by FUN_00f9ab50, 0xfa0f98) and the data
 * from +0x70 on, the last of it the joint it works on and the model. The
 * other members are not traced. */
class Object016c00a0 : public Object016d3ef8 /* derived name */
{
  public:
    virtual ~Object016c00a0();
    virtual void slot4(); /* derived name */

  private:
    RecordData016c00a0 data70; /* +0x70 */
    u8 unknownd8[0x8];         /* +0xd8: an object of its own, its vptr first */
};

Object016c00a0::~Object016c00a0() {}

/* derived name: a record made of the target's first joint under the name
 * "Update" and appended to the model's solver while it holds no more than 32
 * (0xfb94bc) */
void Object016c00a0::slot4()
{
    Array01343a80<u32> joints;
    const u32 joint = owner->target->unknown28[0];
    joints.push(joint);
    data70.model = model;
    data70.joint = joint;
    Record013dfcb0 *record = Record013dfcb0::create(joints, unknownd8, &data70, Name("Update"));
    Solver00f9ab50 *solver = static_cast<FadeModel00f9ab50 *>(model)->solver;
    if (solver->records.size() <= 32)
        solver->records.push(record);
}

/* derived names: the class whose vtable is at 0x16ca5b8
 * (config/vtables.derived.base.txt; made by FUN_00fba720), derived from
 * Object016d3ef8 and abstract as it is (slot 4 is pure): slot 2 is its own
 * (the base's alone, folded with FUN_013e1b20), slot 7 its own (FUN_00fb1d70,
 * not traced). The classes of 0x16d48f0 and 0x16d4948 derive from it
 * (leaf_013e4a90.cpp, leaf_013e49b0.cpp). Its
 * destructor 0x13e1ea0 (the row named for it, D15) gives back the blocks
 * of four arrays last first (+0xd8, +0xa8, +0x90, +0x78; nothing at +0xc0
 * to give back), then runs the base's, inlined (this unit defines it); its
 * complete destructor is the call to it, folded with Object013e4a90's
 * (slot 0, 0x13e4a90). The destructor is the class's key function, so this
 * file emits the vtable. The other members are not traced. */
class Object016ca5b8 : public Object016d3ef8 /* derived name */
{
  public:
    virtual ~Object016ca5b8();
    virtual void slot2(); /* derived name */
    virtual void slot7(); /* derived name: FUN_00fb1d70, not traced */

  private:
    u8 unknown70[0x8];
    Array01343a80<u8> array78; /* +0x78: the elements not traced */
    Array01343a80<u8> array90; /* +0x90 */
    Array01343a80<u8> arraya8; /* +0xa8 */
    u8 unknownc0[0x18];
    Array01343a80<u8> arrayd8; /* +0xd8 */
};

Object016ca5b8::~Object016ca5b8() {}

/* the destructor of Object016ca768 (tlg_game_object016ca768.h), its key function: in
 * the unit of its base's, which it inlines as the base's other derived
 * classes do */
Object016ca768::~Object016ca768()
{
    pool.shutdown();
}

/* the destructors of Object016ca330 and Object016ca568
 * (tlg_game_object016ca768.h), their key functions: in the unit of their
 * base's, which they inline */
Object016ca330::~Object016ca330()
{
    pool.shutdown();
}

Object016ca568::~Object016ca568()
{
    pool.shutdown();
}

/* the destructor of Object016ca608 (tlg_game_object016ca608.h, FUN_013e4200),
 * its key function: the blocks of its eight arrays given back last first,
 * then its base's destructor, inlined (this unit defines it) */
Object016ca608::~Object016ca608() {}
