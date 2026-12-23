/* src/include/tlg_game_object016aa1b0.h: the class whose vtable is at 0x16aa1b0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA1B0_H
#define TLG_GAME_OBJECT016AA1B0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016aa0d0.h"
#include "tlg_game_object016b85e0.h"

/* registered as "SoldierTargetCondor" (0x4970e5): the class whose vtable is at 0x16aa1b0
 * (config/vtables.derived.base.txt, stored by FUN_004b16e0 FUN_004b1df0), 0x700 bytes
 * (`mov edi, 0x700` before operator new in its creator FUN_004b1580),
 * derived from SoldierTarget (its constructor stores that class's vtable
 * first); slots 9 and 11 are its own too (0x4b2270, 0x4b32c0), not declared here.
 * Its constructor
 * FUN_004b16e0 is in func_004b3c80.cpp, whose lists it reads; its fields
 * are traced there and where its destructor (FUN_004b1df0, the key
 * function; FUN_004b2170 the deleting one) tears them down. */
class SoldierTargetCondor : public SoldierTarget
{
  public:
    SoldierTargetCondor(const Name &name); /* FUN_004b16e0 */
    virtual ~SoldierTargetCondor();
    int slot7() const;             /* FUN_004b3bd0: four points */
    Float4 slot8(int index) const; /* FUN_004b3be0 */
    void slot10();                 /* FUN_004b32b0, empty */
    /* FUN_004b3630 (leaf_004b3630.cpp); the second float is read by its debug draw alone */
    bool chainsApart(const Float4A &point, float reach, float radius) const; /* derived name */

    /* derived names: what FUN_004b3310 answers: the nearest point of the
     * first two segments of the run at +0x2d0 (its entries 0, 1 and 2), the
     * distance over the ground, the side the asked place lies on (a cross
     * product) and the place along the segment, 0 to 1, less 1 on the second */
    struct Nearest004b3310 { /* derived name */
        Float4A point;       /* +0x0 */
        float distance;      /* +0x10 */
        float side;          /* +0x14 */
        float along;         /* +0x18 */
    };

    /* the place asked for by its x and z (leaf_004b3310.cpp) */
    void FUN_004b3310(float x, float z, Nearest004b3310 *nearest) const;
    /* slot 11, FUN_004b32c0 (leaf_004b32c0.cpp): the two vectors of the
     * object held at +0x60 */
    void slot11(Float4A *first, Float4A *second);
    /* FUN_004b2190 (leaf_004b2190.cpp): the condor held at +0x60 and its
     * node handed to setNode() */
    void setCondor(Object016a8430 *condor); /* derived name */
    /* FUN_004b3870 and FUN_004b3990 (leaf_004b3870.cpp) */
    const Float4A *pickPoint(); /* derived name */
    /* the answer's address comes first and nothing is returned (no `mov
     * rax` of it at 0x4b3bb6): not a member's hidden result */
    static void pickPointOnSegment(Float4 *out, SoldierTargetCondor *self); /* derived name */

    /* the points slot 8 hands back: 32-byte entries from +0x2d0, the first
     * 16 bytes the point (`vmovups` into slot 8's unaligned answer; handed
     * to FUN_002a4840 as they lie, which copies them with aligned moves);
     * the rest is not traced */
    struct Entry004b3be0 { /* derived name */
        Float4A point;
        u8 unknown10[0x10];
    };

    /* derived name: an entry of the table at +0x650: the hash, a Name, a
     * value (the int beside the name in the constructor's list), the next
     * entry (0x18 bytes) */
    struct Entry004b1df0 {
        u32 hash;            /* +0x0 */
        Name name;           /* +0x4 */
        int value;           /* +0x8 */
        Entry004b1df0 *next; /* +0x10 */
    };

    /* derived name: the condor held at +0x60 */
    const Object016a8430 *condor() const
    {
        return static_cast<const Object016a8430 *>(held60.get());
    }

    /* +0x60: the condor ("CondorAi2Ext"), set by setCondor(): of the root
     * class (the value compared first, 0x4b21c4) */
    AtomicRef0045c470<Object016b9108> held60;
    bool
        unknown68; /* +0x68: FUN_004b3630 answers false without it; slot 11 and the picks read the entries with it */
    u8 unknown69[0x7];
    /* +0x70 and +0x2d0: two runs of nineteen entries (the second ends where
     * +0x530 begins; FUN_004b3630 reads the entries 2, 14, 15 and 16 of each) */
    Entry004b3be0 entries70[19];
    Entry004b3be0 entries[19]; /* +0x2d0 */
    /* +0x530: one for each of the nineteen entries; the lock word in its
     * tail cleared by the constructor (0x4b17ab) */
    Array01343a80<Ref00503fb0<Object016b9108>> objects530;
    u8 unknown548[0xc8];
    /* +0x610: six nodes, each handed to FUN_00c57220 and emptied by the
     * destructor's body */
    AtomicRef0045c470<Object016b85e0> nodes610[6];
    unsigned used640; /* +0x640: a bit for each of the five picks made (FUN_004b3870) */
    u8 unknown644[0x4];
    /* +0x648: the condor's interest ("Ai2InterestObject", tlg_game_object016b2d48.h):
     * taken by slot 9 from +0x28 of the condor's object at +0x138 (0x4b2f2d) */
    Ref00503fb0<Object016b9108> held648;
    NameTable<Entry004b1df0, 16> table650; /* +0x650 */
    int unknown6f0;                        /* +0x6f0: set with +0x6f8 by slot 9 (0x4b312d) */
    float unknown6f4;                      /* +0x6f4: added to by slot 9 (0x4b313e) */
    bool unknown6f8;                       /* +0x6f8 */
};

#endif
