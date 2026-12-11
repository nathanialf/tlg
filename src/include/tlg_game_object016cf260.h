/* src/include/tlg_game_object016cf260.h: the class whose vtable is at
 * 0x16cf260 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CF260_H
#define TLG_GAME_OBJECT016CF260_H

#include "tlg_game_array.h"
#include "tlg_game_object016cc6c0.h"
#include "tlg_game_particleswing.h"

/* derived names: what slot 9 (FUN_01395e80) walks. The description held at
 * +0x20 of the class names, in each entry, a list of indices chosen by its
 * selector at +0x10 (`xor 1`), read from the entry's start at +0x38; the
 * source held at +0x30 gives the block of items at +0x10; the levels are
 * the one at +0x6c and the array at +0xd0 (0x58 bytes each:
 * tlg_game_particleswing.h's Level01395e80). The other classes are not traced. */
struct Item01395e80 { /* derived name */
    u8 unknown0[0x50];
};

struct Entry01395e80 {                /* derived name */
    Array05943280<unsigned> lists[2]; /* +0x0 */
    u8 unknown30[0x8];
    unsigned start38; /* +0x38 */
    u8 unknown3c[0x4];
};

struct Description01395e80 : Counted00c14bc0 { /* derived name */
    unsigned stride0c;                         /* +0xc: the items of one level */
    unsigned select10;                         /* +0x10 */
    u8 unknown14[0xc];
    Array05943280<Entry01395e80> entries; /* +0x20 */
};

struct Source01395e80 : Counted00c14bc0 { /* derived name */
    Item01395e80 *items10;                /* +0x10 */
};

/* derived name: the target slot 11 (FUN_01396630, leaf_01396a10.cpp) writes
 * poses to */
struct PoseTarget016cf260;

/* derived names: the bases at +0x38, +0x40 and +0x48 of the class at
 * 0x16cf260, one slot each (the thunks 0x1395c30, 0x1395c70 and 0x1395c80
 * in its vtable), and the one at +0x50, two slots (the thunk 0x1395c90, the
 * shared empty body 0x1af750); no destructors of their own, none of them
 * traced but the one at +0x40, whose slot the class's slot 9 overrides (the
 * thunk 0x1395c70: `add rdi, -0x40; jmp 0x1395e80`), and the one at +0x50,
 * whose first slot the class's slot 11 overrides (the thunk 0x1395c90). */
class Base016cf260_38 /* derived name */
{
  public:
    virtual void slot0() = 0; /* derived name; not traced */
};

class Base016cf260_40 /* derived name */
{
  public:
    virtual void visitLevels() = 0; /* derived name */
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
 * its own from slot 7 (below). Of its members only the array at +0xd0 is
 * destroyed (leaf_01396a10.cpp, the destructor, the key function). */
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
    /* slot 5, FUN_01395de0 (leaf_01395de0.cpp), the overrider of
     * RefHolder013974c0's first (its thunk 0x1395c20 in the vtable at
     * 0x16cf318): the pointer kept at +0x60, then Object016c7ae8's */
    void FUN_009531c0(Target01395de0 *value);
    /* slots 7 to 15 (0x1395df0, 0x1395e40, 0x1395e80, 0x1396060, 0x1396630,
     * 0x1af750, 0x1396750, 0x137c160, 0x137c170): its own, among them the
     * overriders the thunks of the bases' vtables reach; not traced but
     * slots 7, 9, 11 and 13 */
    virtual void slot7(); /* derived name */
    virtual void slot8(); /* derived name */
    /* slot 9, FUN_01395e80 (leaf_01395e80.cpp): the items every entry of
     * the description names handed to FUN_00b3e690, first with the level
     * at +0x6c, then for each level of the array at +0xd0 from the last
     * down to the first, the block moved on by the description's stride
     * each time; nothing when the source has no items */
    virtual void visitLevels();
    virtual void slot10(); /* derived name */
    /* slot 11, FUN_01396630 (leaf_01396a10.cpp), the overrider of the base
     * at +0x50's first (its thunk 0x1395c90 holds the body) */
    virtual void copyPoses(PoseTarget016cf260 *target, int unused, int group); /* derived name */
    virtual void slot12();                                                     /* derived name */
    /* slot 13, FUN_01396750 (leaf_01396750.cpp), the overrider of
     * Object016cc450's first (its thunk 0x1395bd0 in the vtable of the base
     * at +0x10) */
    int FUN_0137ba60();
    virtual void slot14(); /* derived name */
    virtual void slot15(); /* derived name */

    /* FUN_00b3e370 (leaf_00b3e370.cpp): the levels taken from a swing set */
    void FUN_00b3e370(TricoParticleSwingSetNormal *set);

  private:
    Description01395e80 *description() const /* derived name */
    {
        return static_cast<Description01395e80 *>(unknown20.get());
    }

    Source01395e80 *source() const /* derived name */
    {
        return static_cast<Source01395e80 *>(held.get());
    }

    void visitLevel(Item01395e80 *items, Level01395e80 *level); /* derived name */

    u8 unknown58[0x8];
    Target01395de0 *unknown60; /* +0x60: what slot 5 was last handed (FUN_01395de0) */
    int unknown68; /* +0x68: 1 when a swing set gave the array its levels, 0 when it had one swing (FUN_00b3e370) */
    Level01395e80 level6c; /* +0x6c */
    int unknownc4;         /* +0xc4: the int at +0x88 of the swing set's owner (FUN_00b3e370) */
    u8 unknownc8[0x8];
    /* +0xd0: an empty array after the constructor (FUN_00b3de50: +0xd0 to
     * +0xdf cleared in one store, the allocator's index at +0xe0, +0xe4
     * cleared); its elements 0x58 bytes (slot 9 steps through them from the
     * last, FUN_01395e80), its count tested by slot 11 (FUN_01396630) */
    Array002e2940<Level01395e80> levels;
};

/* derived name: hands one item to the level, the level by reference to a
 * pointer to a constant level (not written) */
void FUN_00b3e690(Object016cf260 *self, Item01395e80 *item, const Level01395e80 *const &level);

#endif
