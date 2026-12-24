/* src/include/tlg_game_object016cf260.h: the class whose vtable is at
 * 0x16cf260 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CF260_H
#define TLG_GAME_OBJECT016CF260_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016cc6c0.h"
#include "tlg_game_object016cf9f8.h"
#include "tlg_game_particleswing.h"
#include "tlg_game_particleswingset.h"
#include "tlg_simd.h"

/* derived names: what slot 9 (FUN_01395e80) walks. The description held at
 * +0x20 of the class names, in each entry, a list of indices chosen by its
 * selector at +0x10 (`xor 1`), read from the entry's start at +0x38; the
 * source held at +0x30 gives the block of items at +0x10; the levels are
 * the one at +0x6c and the array at +0xd0 (0x58 bytes each:
 * tlg_game_particleswing.h's Level01395e80). The other classes are not traced. */
struct Item01395e80 { /* derived name */
    /* +0x0: zero from FUN_00b3e690; the swing as slot 10 (FUN_01396060)
     * last moved the records by it: the sine of each lane's phase times its
     * amplitude, the fourth lane the sine of 0, the four stored after all
     * are computed */
    Float4A unknown0;
    Float3 amplitude;   /* +0x10: the level's, drawn and scaled (FUN_00b3e690) */
    float bootTime;     /* +0x1c: the level's, drawn, at least 1e-5 */
    Float3 rate;        /* +0x20: two pi over each cycle, 0 for a cycle within 1e-5 of 0 */
    float unknown2c;    /* +0x2c: 0 */
    Float3 cycle;       /* +0x30: the level's, drawn; then the offsets below times it */
    float unknown3c;    /* +0x3c: 0 */
    Float3 cycleOffset; /* +0x40: the level's, drawn */
    float unknown4c;    /* +0x4c: 0 */
};

static_assert(sizeof(Item01395e80) == 0x50, "Item01395e80");

/* derived name: what the pointer at +0xc8 of the class holds, as
 * FUN_00b3e690 reads it: three floats at +0x100 whose mean's magnitude
 * scales the amplitudes; the rest is not traced */
struct Scaled00b3e690 { /* derived name */
    u8 unknown0[0x100];
    float scale[3]; /* +0x100 */
};

/* derived names: a pose of the object at +0x30 (0x50 bytes: FUN_01396630
 * steps by `lea rax, [rax+rax*4]; shl rax, 4`): four rows copied, the fifth
 * not read there */
struct Pose016cf260 {
    Vec4 rows[4];   /* +0x0 */
    Vec4 unknown40; /* +0x40 */
};

/* derived names: an entry of the target FUN_01396630 writes, two poses' rows
 * interleaved (0x80 bytes: `sub rdx, -0x80`): the first set's rows at
 * [row][0], the second's at [row][1] */
struct PosePair016cf260 {
    Vec4 rows[4][2]; /* +0x0 */
};

/* derived names: the target slot 11 (FUN_01396630, below the class) writes
 * poses to: its entries at +0x38 */
struct PoseTarget016cf260 {
    u8 unknown0[0x38];
    PosePair016cf260 *pairs; /* +0x38 */
};

/* derived name: what slot 8 (FUN_01395e40, leaf_01395e40.cpp) is given */
struct Argument01395e40;

/* derived names: the bases at +0x38, +0x40 and +0x48 of the class at
 * 0x16cf260, one slot each (the thunks 0x1395c30, 0x1395c70 and 0x1395c80
 * in its vtable), and the one at +0x50, two slots (the thunk 0x1395c90, the
 * shared empty body 0x1af750); no destructors of their own, none of them
 * traced but the one at +0x40, whose slot the class's slot 9 overrides (the
 * thunk 0x1395c70: `add rdi, -0x40; jmp 0x1395e80`), the one at +0x48,
 * whose slot the class's slot 10 overrides (the thunk 0x1395c80, `add rdi,
 * -0x48`), and the one at +0x50, whose first slot the class's slot 11
 * overrides (the thunk 0x1395c90). */
class Base016cf260_38 /* derived name */
{
  public:
    /* the class's slot 8 overrides it (0x1395c30 is FUN_01395e40's body, its
     * fields 0x38 nearer: +0xa0 for +0xd8) */
    virtual int FUN_01395e40(Argument01395e40 *argument) = 0;
};

class Base016cf260_40 /* derived name */
{
  public:
    virtual void visitLevels() = 0; /* derived name */
};

class Base016cf260_48 /* derived name */
{
  public:
    virtual void FUN_01396060() = 0;
};

class Base016cf260_50 /* derived name */
{
  public:
    virtual void copyPoses(PoseTarget016cf260 *target, int unused,
                           int group) = 0; /* derived name */
    virtual void slot1();                  /* derived name; 0x1af750 */
};

/* derived names: what slot 9 of a swing set is given (FUN_00b3de50): the
 * request of Object016cc6c0 (the description at +0x0, the target at +0x8)
 * and at +0x18 the object whose scale the amplitudes take (0xb3e058) */
struct Request016cf260 : Request016cc6c0 { /* derived name */
    void *unknown10;                       /* +0x10: not read there */
    Scaled00b3e690 *scaled;                /* +0x18 */
};

/* derived names: how the class below swings, a base of it without virtuals at
 * +0x58: its fields are stored before the class's vptrs (0xb3e018 to
 * 0xb3e05c, the vptrs from 0xb3e06a), the array at +0xd0 after them, and only
 * a base is made before the vptrs */
struct Swing016cf260 { /* derived name */

    /* the request's object read last, when its field is made (0xb3e058, after
     * the clears), as Object016cc6c0 reads its own */
    explicit Swing016cf260(const Request016cf260 &request)
        : unknown68(0), unknownc4(1.0f), unknownc8(request.scaled)
    {
    }

    int unknown58; /* +0x58: nothing is swung when 0 (FUN_01396060) */
    u8 unknown5c[0x4];
    Target01395de0 *unknown60; /* +0x60: what slot 5 was last handed (FUN_01395de0) */
    /* +0x68: 1 when a swing set gave the array its levels, 0 when it had one
     * swing (FUN_00b3e370) */
    int unknown68;
    Level01395e80 level6c; /* +0x6c */
    float unknownc4; /* +0xc4: the wholeScale of the swing set's linked object (FUN_00b3e370) */
    Scaled00b3e690 *unknownc8; /* +0xc8: read by FUN_00b3e690 */
};

/* derived names: the class whose vtable is at 0x16cf260
 * (config/vtables.derived.base.txt; stored by FUN_00b3de50, its
 * constructor), over Object016c7ae8 with the four bases above at +0x38 to
 * +0x50: slots 3 and 4 (0x58a0, 0x1395db0) its own of Object016c7ae8's pure
 * pair, slot 5 (0x1395de0) its overrider of RefHolder013974c0's first, then
 * its own from slot 7 (below). Of its members only the array at +0xd0 is
 * destroyed (leaf_01396a10.cpp, the destructor, the key function). */
class Object016cf260 /* derived name */
    : public Object016c7ae8,
      public Base016cf260_38,
      public Base016cf260_40,
      public Base016cf260_48,
      public Base016cf260_50,
      public Swing016cf260
{
  public:
    /* inlined in FUN_00b3de50 (0xb3dfaf to 0xb3e0f7) */
    Object016cf260(TricoParticleSwingSetNormal *owner, const Request016cf260 &request)
        : Object016c7ae8(owner, request), Swing016cf260(request)
    {
    }

    virtual ~Object016cf260();
    virtual unsigned slot3(); /* derived name; 0x58a0 (1), not traced */
    virtual unsigned slot4(); /* derived name; 0x1395db0, not traced */
    /* slot 5, FUN_01395de0 (leaf_01395de0.cpp), the overrider of
     * RefHolder013974c0's first (its thunk 0x1395c20 in the vtable at
     * 0x16cf318): the pointer kept at +0x60, then Object016c7ae8's */
    int FUN_009531c0(Target01395de0 *value);
    /* slots 7 to 15 (0x1395df0, 0x1395e40, 0x1395e80, 0x1396060, 0x1396630,
     * 0x1af750, 0x1396750, 0x137c160, 0x137c170): its own, among them the
     * overriders the thunks of the bases' vtables reach; not traced but
     * slots 7, 9, 10, 11 and 13 */
    virtual void slot7(); /* derived name */
    /* slot 8, the overrider of the base at +0x38's (0x1395c30) */
    int FUN_01395e40(Argument01395e40 *argument);
    /* slot 9, FUN_01395e80 (leaf_01395e80.cpp): the items every entry of
     * the description names handed to FUN_00b3e690, first with the level
     * at +0x6c, then for each level of the array at +0xd0 from the last
     * down to the first, the block moved on by the description's stride
     * each time; nothing when the source has no items */
    virtual void visitLevels();
    /* slot 10, FUN_01396060 (leaf_01396060.cpp), the overrider of the base
     * at +0x48's slot (its thunk 0x1395c80): the swings of every level
     * moved onto the records, the first level's over a copy of the records
     * read */
    virtual void FUN_01396060();
    /* slot 11, FUN_01396630, the overrider of the base at +0x50's first.
     * Declared inline and defined below the class: its thunk 0x1395c90 holds
     * the body, which costs more than an unhinted call site admits (cookbook
     * 17100); both go with the vtable (leaf_01396a10.cpp). */
    inline virtual void copyPoses(PoseTarget016cf260 *target, int unused,
                                  int group); /* derived name */
    virtual void slot12();                    /* derived name */
    /* slot 13, FUN_01396750 (leaf_01396750.cpp), the overrider of
     * Object016cc450's first (its thunk 0x1395bd0 in the vtable of the base
     * at +0x10) */
    int FUN_0137ba60();
    /* slots 14 and 15 (0x137c160, 0x137c170): the overriders of
     * Object016cc450's other two, as in Object016cefb0 */
    void FUN_0137ba50();
    void FUN_0137ba70(int bits);

    /* FUN_00b3e370 (leaf_00b3e370.cpp): the levels taken from a swing set */
    void FUN_00b3e370(TricoParticleSwingSetNormal *set);

  private:
    /* the description: tlg_game_object016cf9f8.h's records (the stride at
     * +0xc, the variant at +0x10, the table slot 10 reads and writes at
     * +0x18, the 0x40-byte records at +0x20) */
    Records016cf9f8 *description() const /* derived name */
    {
        return static_cast<Records016cf9f8 *>(unknown20.get());
    }

    /* the items: the block of the session held (its +0x10) */
    Item01395e80 *items() const /* derived name */
    {
        return reinterpret_cast<Item01395e80 *>(held.get()->block);
    }

    void visitLevel(Item01395e80 *items, Level01395e80 *level); /* derived name */

    /* hands one item to the level, the level by reference to a pointer to a
     * constant level (leaf_00b3e690.cpp) */
    void FUN_00b3e690(Item01395e80 *item, const Level01395e80 *const &level);

    /* +0xd0: an empty array after the constructor (FUN_00b3de50: +0xd0 to
     * +0xdf cleared in one store, the allocator's index at +0xe0, +0xe4
     * cleared); its elements 0x58 bytes (slot 9 steps through them from the
     * last, FUN_01395e80), its count tested by slot 11 (FUN_01396630) */
    Array002e2940<Level01395e80> levels;
};

/* slot 11 (FUN_01396630): the poses the group's current list names copied to the
 * target's entries, the first set's rows to each entry's first column, then,
 * when the array at +0xd0 holds anything, the second set's to the second
 * (the list looked up again after the first copy) */
inline void Object016cf260::copyPoses(PoseTarget016cf260 *target, int, int group)
{
    /* the poses: the back half of the session held (its +0x18), two sets
     * of the description's stride (the second from the stride on) */
    const Pose016cf260 *poses = reinterpret_cast<const Pose016cf260 *>(held.get()->back);
    if (!poses)
        return;
    unsigned count = description()->list(group).size();
    if (count == 0)
        return;
    const unsigned *index = description()->list(group).begin();
    PosePair016cf260 *pair = target->pairs;
    for (unsigned i = 0; i < count; ++i, ++index, ++pair) {
        const Pose016cf260 &pose = poses[*index];
        for (int row = 0; row < 4; ++row)
            pair->rows[row][0] = pose.rows[row];
    }
    const Records016cf9f8 *records = description();
    const unsigned *indices = records->list(group).begin();
    if (levels.size() == 0)
        return;
    const Pose016cf260 *second = poses + records->stride;
    PosePair016cf260 *pairs = target->pairs;
    for (unsigned i = 0; i < count; ++i) {
        const Pose016cf260 &pose = second[indices[i]];
        for (int row = 0; row < 4; ++row)
            pairs[i].rows[row][1] = pose.rows[row];
    }
}

#endif
