/* src/include/tlg_game_object016ce150.h: the class whose vtable is at
 * 0x16ce150 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered members', which are the type registration's strings. */
#ifndef TLG_GAME_OBJECT016CE150_H
#define TLG_GAME_OBJECT016CE150_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_entry01388db0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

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
 * vtable with them.
 * NONMATCHING FUN_01389ca0 (the D2): the base calls the table's clear
 * (FUN_01388db0) out of line when the table holds entries; here the unit's
 * inliner takes clear's body into the destructor (992 bytes against 585),
 * the class of round 664E's draft 0x293bf0. */
class Object016ce150 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the root built from the name, the vptr, the
     * table and the values cleared, the arrays empty with their owner's index */
    Object016ce150(const Name &name)
        : Object016b9108(name), satiety(0), condorEatBarrelNum(0), condorEatPotNum(0),
          condorEatNum(0), condorEatTotalNum(0), condorEatBarrelTotalNum(0), condorEatNum_careCH(0),
          unknown180(0), unknown1b8(0)
    {
    }

  private:
    u8 unknown24[0x4];
    /* +0x28: a table of 32 buckets whose entries hold a table of their own
     * (FUN_01388db0, its clear, called by the destructor while it holds
     * entries) */
    NameTable<Entry01388db0, 32> table28;
    int satiety; /* +0x148: kind 0 */
    /* +0x150: elements with nothing to destroy (the destructor frees the
     * block alone); their type not traced */
    Array01343a80<u32> values150;
    int condorEatBarrelNum;                     /* +0x168: kind 0 */
    int condorEatPotNum;                        /* +0x16c: kind 0 */
    int condorEatNum;                           /* +0x170: kind 0 */
    int condorEatTotalNum;                      /* +0x174: kind 0 */
    int condorEatBarrelTotalNum;                /* +0x178: kind 0 */
    int condorEatNum_careCH;                    /* +0x17c: kind 0 */
    int unknown180;                             /* +0x180: 0 from the constructor; not registered */
    Array01343a80<Name> spearInfoListSerialize; /* +0x188: kind 0x0a, a list */
    Array01343a80<Name> actionMemorySerialize;  /* +0x1a0: kind 0x0a, a list */
    int unknown1b8;                             /* +0x1b8: 0 from the constructor; not registered */
};

#endif
