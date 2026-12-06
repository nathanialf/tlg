/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object016cc6c0.h"
#include "tlg_simd.h"

/* derived names: a pose of the object at +0x30 (0x50 bytes: FUN_01396630
 * steps by `lea rax, [rax+rax*4]; shl rax, 4`): four rows copied, the fifth
 * not read there */
struct Pose016cf260 {
    Vec4 rows[4];   /* +0x0 */
    Vec4 unknown40; /* +0x40 */
};

/* derived names: the object at +0x30 (RefHolder013974c0's reference) as
 * FUN_01396630 reads it: its poses at +0x18, two sets of the rig's count
 * (the second from rig->count on) */
struct Poses016cf260 : Counted00c14bc0 {
    u8 unknownc[0x18 - 0xc];
    Pose016cf260 *poses; /* +0x18 */
};

/* derived names: a group of the rig (0x40 bytes: `shl r8, 6`), two lists of
 * pose indices, the rig's current one picked; FUN_00b3d320 clears both
 * lists' counts and the three ints after them */
struct Group016cf260 {
    Array05943280<unsigned> lists[2]; /* +0x0, +0x18 */
    int unknown30;                    /* +0x30 */
    int unknown34;                    /* +0x34 */
    int unknown38;                    /* +0x38 */
};

/* derived names: the object at +0x20 (Object016cc6c0's reference) as
 * FUN_01396630 and FUN_00b3d320 read it */
struct Rig016cf260 : Counted00c14bc0 {
    const Array05943280<unsigned> &list(int group) const
    {
        return groups[group].lists[current];
    }

    unsigned count;   /* +0xc: the poses of a set */
    unsigned current; /* +0x10: the list of each group in use */
    u8 unknown14[0x20 - 0x14];
    Group016cf260 *groups; /* +0x20 */
};

/* derived names: an entry of the target FUN_01396630 writes, two poses' rows
 * interleaved (0x80 bytes: `sub rdx, -0x80`): the first set's rows at
 * [row][0], the second's at [row][1] */
struct PosePair016cf260 {
    Vec4 rows[4][2]; /* +0x0 */
};

/* derived names: the target FUN_01396630 writes to: its entries at +0x38 */
struct PoseTarget016cf260 {
    u8 unknown0[0x38];
    PosePair016cf260 *pairs; /* +0x38 */
};

/* derived names: the bases at +0x38, +0x40 and +0x48 of the class at
 * 0x16cf260, one slot each (the thunks 0x1395c30, 0x1395c70 and 0x1395c80
 * in its vtable), and the one at +0x50, two slots (the thunk 0x1395c90, the
 * shared empty body 0x1af750); no destructors of their own, none of them
 * traced. */
class Base016cf260_38 /* derived name */
{
  public:
    virtual void slot0() = 0; /* derived name; not traced */
};

class Base016cf260_40 /* derived name */
{
  public:
    virtual void slot0() = 0; /* derived name; not traced */
};

class Base016cf260_48 /* derived name */
{
  public:
    virtual void slot0() = 0; /* derived name; not traced */
};

class Base016cf260_50 /* derived name */
{
  public:
    virtual void copyPoses(PoseTarget016cf260 *target, int unused,
                           int group) = 0; /* derived name */
    virtual void slot1();                  /* derived name; 0x1af750 */
};

/* derived names: the class whose vtable is at 0x16cf260
 * (config/vtables.derived.base.txt; stored by FUN_00b3de50, its
 * constructor), over Object016c7ae8 with the four bases above at +0x38 to
 * +0x50: slots 3 and 4 (0x58a0, 0x1395db0) its own of Object016c7ae8's pure
 * pair, slot 5 (0x1395de0) its overrider of RefHolder013974c0's first, then
 * its own from slot 7 (below). Of its members
 * only the array at +0xd0 is destroyed. */
class Object016cf260 /* derived name */
    : public Object016c7ae8,
      public Base016cf260_38,
      public Base016cf260_40,
      public Base016cf260_48,
      public Base016cf260_50
{
  public:
    virtual ~Object016cf260();
    virtual void slot3(); /* derived name; 0x58a0, not traced */
    virtual void slot4(); /* derived name; 0x1395db0, not traced */
    /* slots 7 to 15 (0x1395df0, 0x1395e40, 0x1395e80, 0x1396060, 0x1396630,
     * 0x1af750, 0x1396750, 0x137c160, 0x137c170): its own, among them the
     * overriders the thunks of the bases' vtables reach; not traced */
    virtual void slot7();  /* derived name */
    virtual void slot8();  /* derived name */
    virtual void slot9();  /* derived name */
    virtual void slot10(); /* derived name */
    /* slot 11, FUN_01396630, the overrider of the base at +0x50's first
     * (its thunk 0x1395c90 holds the body) */
    virtual void copyPoses(PoseTarget016cf260 *target, int unused, int group); /* derived name */
    virtual void slot12();                                                     /* derived name */
    virtual void slot13();                                                     /* derived name */
    virtual void slot14();                                                     /* derived name */
    virtual void slot15();                                                     /* derived name */

  private:
    u8 unknown58[0xd0 - 0x58];
    /* +0xd0: an empty array after the constructor (FUN_00b3de50: +0xd0 to
     * +0xdf cleared in one store, the allocator's index at +0xe0, +0xe4
     * cleared); its count tested by FUN_01396630, its elements not traced */
    Array002e2940<u32> arrayd0;
};

/* FUN_01396a10 (slot 0): the seven vptrs stored (the four at +0x38 to
 * +0x50 in one 32-byte store), the block at +0xd0 released, then
 * Object016c7ae8's destructor in line (RefHolder013974c0's part) and
 * Object016cc6c0's 0x137be20 as a tail call; FUN_01396b60, slot 1, the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016cf260::~Object016cf260() {}

/* derived names: the poses the group's current list names copied to the
 * target's entries, the first set's rows to each entry's first column, then,
 * when the array at +0xd0 holds anything, the second set's to the second
 * (the list looked up again after the first copy) */
// NONMATCHING: FUN_01396630 (and its thunk FUN_01395c90), 278 bytes for 278:
// the first copy's entry pointer starts at +0x60 (`add rdx, 0x60`, stores at
// -0x60 to 0) where the base starts it at the entry (stores at 0 to 0x60), and
// the rig and its current index after the first copy are loaded behind the
// test of +0xd8 where the base loads them before it (without the early
// return on an empty list they stay before the test, but the second copy
// keeps its own test of the count); in a module with leaf_013974c0.cpp
// (c1029/p6a10.sh) the thunk is a 9-byte jump where the base's holds the body
// (round 1029C, 2 compiles)
void Object016cf260::copyPoses(PoseTarget016cf260 *target, int, int group)
{
    const Pose016cf260 *poses = static_cast<Poses016cf260 *>(held.get())->poses;
    if (!poses)
        return;
    unsigned count = static_cast<Rig016cf260 *>(unknown20.get())->list(group).size();
    if (count == 0)
        return;
    PosePair016cf260 *pairs = target->pairs;
    const unsigned *indices = static_cast<Rig016cf260 *>(unknown20.get())->list(group).begin();
    for (unsigned i = 0; i < count; ++i) {
        const Pose016cf260 &pose = poses[indices[i]];
        for (int row = 0; row < 4; ++row)
            pairs[i].rows[row][0] = pose.rows[row];
    }
    const Rig016cf260 *rig = static_cast<Rig016cf260 *>(unknown20.get());
    if (arrayd0.size() == 0)
        return;
    const Pose016cf260 *second = poses + rig->count;
    pairs = target->pairs;
    indices = rig->list(group).begin();
    for (unsigned i = 0; i < count; ++i) {
        const Pose016cf260 &pose = second[indices[i]];
        for (int row = 0; row < 4; ++row)
            pairs[i].rows[row][1] = pose.rows[row];
    }
}
