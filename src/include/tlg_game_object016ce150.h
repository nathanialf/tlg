/* src/include/tlg_game_object016ce150.h: the class whose vtable is at
 * 0x16ce150 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered members', which are the type registration's strings. */
#ifndef TLG_GAME_OBJECT016CE150_H
#define TLG_GAME_OBJECT016CE150_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_entry01388db0.h"
#include "tlg_game_float2.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: a spear info, an element of the array at +0x150, 16
 * bytes: found by its word at +0xc from the last one down (FUN_00a16960,
 * FUN_00a167f0); its first twelve bytes are the triangle and the point of it
 * that FUN_00a15c80 puts in the record of the attached projectile */
struct SpearInfo016ce150 { /* derived name */
    int triangle;          /* +0x0 */
    Float2Data point;      /* +0x4 */
    int id;                /* +0xc */
};

/* derived names: the class whose vtable is at 0x16ce150
 * (config/vtables.derived.base.txt, stored by FUN_00a16020 FUN_01389ca0),
 * 0x1c0 bytes (`mov edi, 0x1c0` before operator new in its creator
 * FUN_00a16020, where its constructor is inlined), derived from
 * Object016b9108. The members named here are the type registration's (its
 * field records, FUN_002033c0, built before the FUN_00cbb0e0 call that
 * stores the record D_5826e98: kind 0 an int, kind 0x0a a list of names).
 * The destructor is implicit: FUN_01389ca0 (D2) and the deleting
 * FUN_01389c80 sit in the stretch of inline functions (from 0x1340000) and
 * the complete one, FUN_01389c70, is a jump to the D2; the class has no key
 * function and the unit that constructs it (leaf_00a16020.cpp) emits the
 * vtable with them. The D2, FUN_01389ca0, calls the table's clear
 * (FUN_01388db0) out of line when the table holds entries: the clear is
 * compiled once (tlg_game_entry01388db0.h's explicit instantiation
 * declaration). */
class Object016ce150 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the root built from the name, the vptr, the
     * table and the values cleared, the arrays empty with their owner's index */
    Object016ce150(const Name &name)
        : Object016b9108(name), satiety(0), condorEatBarrelNum(0), condorEatPotNum(0),
          condorEatNum(0), condorEatTotalNum(0), condorEatBarrelTotalNum(0), condorEatNum_careCH(0),
          killingScoldedCount(0)
    {
    }

    /* derived names (leaf_00a16960.cpp): the value of a name under a key
     * with a float added (FUN_00a162b0; FUN_00a16ad0 the same under the
     * lock), and the spear info of an id given a new id (FUN_00a16960) or
     * removed (FUN_00a167f0), each under the lock */
    float FUN_00a162b0(const Name *key, const Name *name, float value);
    float FUN_00a16ad0(const Name *key, const Name *name, float value);
    void FUN_00a16960(int id, int newId);
    void FUN_00a167f0(int id);

    u8 unknown24[0x4];
    /* +0x28: a table of 32 buckets whose entries hold a table of their own
     * (FUN_01388db0, its clear, called by the destructor while it holds
     * entries): the float values by name of each key (FUN_00a162b0) */
    NameTable<Entry01388db0, 32> table28;
    int satiety; /* +0x148: kind 0 */
    /* +0x150: the spear infos (the script function
     * "PhysicsCondorStateGetNumSpearInfo", FUN_00a15c40, pushes their
     * count); elements with nothing to destroy (the destructor frees the
     * block alone) */
    Array01343a80<SpearInfo016ce150> spearInfo; /* derived name */
    int condorEatBarrelNum;                     /* +0x168: kind 0 */
    int condorEatPotNum;                        /* +0x16c: kind 0 */
    int condorEatNum;                           /* +0x170: kind 0 */
    int condorEatTotalNum;                      /* +0x174: kind 0 */
    int condorEatBarrelTotalNum;                /* +0x178: kind 0 */
    int condorEatNum_careCH;                    /* +0x17c: kind 0 */
    int killingScoldedCount;                    /* +0x180: 0 from the constructor */
    Array01343a80<Name> spearInfoListSerialize; /* +0x188: kind 0x0a, a list */
    Array01343a80<Name> actionMemorySerialize;  /* +0x1a0: kind 0x0a, a list */
    /* +0x1b8: the spin lock the table and the spear infos are used under
     * (`lock cmpxchg [rbx+0x1b8], ecx` at 0xa16992); 0 from the constructor */
    Lock059458a4 lock1b8; /* derived name */
};

#endif
