/* src/include/tlg_game_object016ce308.h: the class whose vtable is at
 * 0x16ce308 (game region; docs/TARGETS.md), registered as "PerpetualData".
 * The registered field names are facts; every other name is derived. */
#ifndef TLG_GAME_OBJECT016CE308_H
#define TLG_GAME_OBJECT016CE308_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_entry00a18f00.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16ce308
 * (config/vtables.derived.base.txt, stored by its creator FUN_00a19550,
 * leaf_00a19550.cpp, and its destructor FUN_0138ba60), derived from
 * Object016b9108: its five slots are the two destructors and the base's
 * three. 0x368 bytes: from the constructor: locked arrays of Names at
 * +0x38, +0x50, +0x68 and +0x80, locked arrays at +0x98, +0xd0, +0xe8 and
 * +0x100 (their elements have no destructor; not traced), a table of 64
 * buckets of 0x18-byte entries at +0x118 (NameTable), -1 at +0x33c, 1 at
 * +0x340, the free lock at +0x348 and a locked array of Names at +0x350; then
 * FUN_00a1bdd0 runs over the object and 1 is stored at +0x338. The
 * destructor is implicit: the complete one, FUN_0138ba30, is a jump to
 * the base-object one, FUN_0138ba60 (the arrays and the table last to
 * first, the table emptied and its blocks freed, then the root's
 * destructor in line), and the deleting one, FUN_0138ba40, calls it: its
 * cost is over the inline limit of 325 (the inline hint). The class has
 * no key function, so the creator's unit emits the vtable with them. */
class Object016ce308 : public Object016b9108 /* derived name */
{
  public:
    Object016ce308(const Name &name) : Object016b9108(name), sprayColor(-1), unknown340(1.0f)
    {
        FUN_00a1bdd0();
        CameraRestart = 1;
    }

    void FUN_00a1bdd0(); /* derived name; not traced */

    /* derived names: each makes one of the arrays of ints `count` zeros when
     * its count differs (the script functions "Trophy_Setup*": FUN_001b30d0,
     * FUN_001b3180, FUN_001b3360 and FUN_001b34b0) */
    void FUN_00a1c810(unsigned count); /* shownHints */
    void FUN_00a1c8e0(unsigned count); /* condorEatenBarrels */
    void FUN_00a1c9b0(unsigned count); /* condorUsedPeepHole */
    void FUN_00a1ca80(unsigned count); /* condorTouched */

    /* a key given its value in the table at +0x118 where the table does not
     * hold the key yet, under the lock at +0x348 (leaf_00a1c420.cpp) */
    void FUN_00a1c420(const Name &key, const Name &value); /* derived name */

    /* the value a key has in the table (the empty name for none), read
     * under the lock: GameProgress's FUN_00a18810 on this class's table, in
     * the class and never in line for the same reasons (no result pointer
     * handed back; both its calls are calls, 0x1b3d22 and 0x8eeda8, and the
     * lock at +0x348 is taken nowhere else but in FUN_00a1c420 and
     * 0x138b18c) */
    NOINLINE Name FUN_00a1c590(const Name &key) /* derived name */
    {
        lock348.lock();
        Entry00a18f00 *entry = table118.find(key.index);
        Name value = entry ? entry->value : Name();
        lock348.unlock();
        return value;
    }

    /* the fields below carry their registered names (the type at 0x58270c8,
     * "PerpetualData"), each with the type its readers read it with; a field
     * still called unknown<offset> has no reader in the tree yet */
    int lap;           /* +0x24 */
    int numGameover;   /* +0x28 */
    int numCaptured;   /* +0x2c */
    int treasurePoint; /* +0x30 */
    u8 unknown34[0x4];
    Array01343a80<Name> treasures;          /* +0x38 */
    Array01343a80<Name> equipTreasures;     /* +0x50 */
    Array01343a80<Name> useTreasures;       /* +0x68 */
    Array01343a80<Name> onceEquipTreasures; /* +0x80 */
    Array01343a80<int> shownHints;          /* +0x98 */
    int soldierItemHit;                     /* +0xb0 */
    int soldierKillByBoy;                   /* +0xb4 */
    int soldierPulseKill;                   /* +0xb8 */
    int soldierRescueKill;                  /* +0xbc */
    int condorTailRescueSuccess;            /* +0xc0 */
    int condorCacheEatSuccess;              /* +0xc4 */
    unsigned condorStrokeStages;            /* +0xc8: a bit per stage, set by FUN_001b3410 */
    u8 unknowncc[0x4];
    Array01343a80<int> condorUsedPeepHole; /* +0xd0 */
    Array01343a80<int> condorEatenBarrels; /* +0xe8 */
    Array01343a80<int> condorTouched;      /* +0x100 */
    NameTable<Entry00a18f00, 64> table118; /* +0x118 */
    int CameraRestart;                     /* +0x338: 1 after FUN_00a1bdd0 in the constructor */
    int sprayColor;                        /* +0x33c: -1 from the constructor */
    float unknown340;                      /* +0x340: 1 from the constructor */
    u8 unknown344[0x4];
    /* +0x348: the spin lock the table at +0x118 is used under (`lock cmpxchg
     * [r12+0x348]` at 0x138b18c, FUN_00a1c420's and FUN_00a1c590's); 0 from
     * the constructor */
    Lock059458a4 lock348; /* derived name */
    u8 unknown34c[0x4];
    Array01343a80<Name> objectStatesSerialize; /* +0x350 */
};

#endif
