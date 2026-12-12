/* src/include/tlg_game_object016ce240.h: the class whose vtable is at
 * 0x16ce240 (game region; docs/TARGETS.md), registered as "GameProgress".
 * The registered field names are facts; every other name is derived. */
#ifndef TLG_GAME_OBJECT016CE240_H
#define TLG_GAME_OBJECT016CE240_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_entry01388db0.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: an entry of the table of Object016ce240, 0x18 bytes: Names
 * at +0x4 and +0x8 (released last first when it is emptied), the next entry
 * at +0x10 */
struct Entry016ce240 {
    u32 hash;   /* +0x0 */
    Name name4; /* +0x4 */
    Name name8; /* +0x8 */
    u8 unknownc[0x4];
    Entry016ce240 *next; /* +0x10 */
};

/* derived names: the objects Object016ce240 holds by counted reference,
 * as FUN_00a17930 resets them: at +0x60 an array of ints at +0x28 (its
 * block refitted to its count, tlg_game_array.h's resize); at +0x68 a table
 * of 32 buckets at +0x28 (FUN_01388db0 empties it) and the ints at +0x148
 * and +0x158 and the seven words at +0x168 cleared; at +0xa0 the
 * breakable's records (tlg_game_object016ce208.h: the array at +0x28
 * emptied by FUN_00a18dc0, then FUN_00a174c0 with two names). */
class Object016ce208; /* tlg_game_object016ce208.h */

class Ints016ce240 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Array05943280<int> values; /* +0x28 */
};

class Table016ce240 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    NameTable<Entry01388db0, 32> table; /* +0x28 */
    int unknown148;                     /* +0x148 */
    u8 unknown14c[0xc];
    int unknown158; /* +0x158 */
    u8 unknown15c[0xc];
    int unknown168[7]; /* +0x168 */
};

static_assert(__builtin_offsetof(Table016ce240, unknown148) == 0x148 &&
                  __builtin_offsetof(Table016ce240, unknown168) == 0x168,
              "Table016ce240's words");

/* derived names: the class whose vtable is at 0x16ce240
 * (config/vtables.derived.base.txt, stored by its creator FUN_00a17690,
 * leaf_00a17690.cpp, and its destructor FUN_0138a8c0), derived from
 * Object016b9108: its five slots are the two destructors and the base's
 * three. 0x328 bytes: from the constructor: empty Names at +0x24 and
 * +0x28, locked arrays at +0x38, +0x70 and +0x88 (their elements have no
 * destructor; not traced), empty counted references at +0x60, +0x68 and
 * +0xa0, a table of 64 buckets of 0x18-byte entries at +0xa8 (NameTable;
 * one memset from +0xa0), empty Names at +0x2c8 and +0x2cc, 0 at +0x30c
 * and a locked array of Names at +0x310; then FUN_00a17930 runs over the
 * object. The destructor is implicit: the complete one, FUN_0138a890, is
 * a jump to the base-object one, FUN_0138a8c0 (the array of Names, the
 * Names, the table emptied and its blocks freed, the references and
 * arrays last to first, then the root's destructor in line), and the
 * deleting one, FUN_0138a8a0, calls it: its cost is over the inline limit
 * of 325 (the inline hint). The class has no key function, so the
 * creator's unit emits the vtable with them. */
class Object016ce240 : public Object016b9108 /* derived name */
{
  public:
    Object016ce240(const Name &name) : Object016b9108(name)
    {
        FUN_00a17930();
    }

    /* the object back to its first state: the two names emptied (each
     * assigned the empty name), FUN_00a17bb0, then the three objects it
     * holds reset (leaf_00a17930.cpp) */
    void FUN_00a17930(); /* derived name */
    void FUN_00a17bb0(); /* derived name: leaf_00a17bb0.cpp */

    /* derived names: each makes one of the arrays of ints `count` zeros when
     * its count differs (the script functions "Trophy_SetupHungryEvent",
     * FUN_001b37c0, and "Trophy_SetupCondorEatenBarrels", FUN_001b3180) */
    void FUN_00a189b0(unsigned count); /* hungryEvent */
    void FUN_00a18a70(unsigned count); /* condorEatenBarrels */

    /* derived names: the breakable records at +0xa0 read and written under
     * the lock at +0x30c (leaf_00a18070.cpp), for the script functions
     * "SetBreakableState" (FUN_001b3e80), "GetBreakableState" (FUN_001b3fd0),
     * "SetBreakableStatus" (FUN_001b41c0) and FUN_001b4310: a state or a
     * status added to the record of the Name, the states of the record
     * of the Name (null without one; the Name by reference, 0x1b404b), and whether the record
     * of the Name has the status (1 or 0) */
    void FUN_00a17f20(const Name &value, const Name &id);
    const Array05943280<Name> *FUN_00a18070(const Name &id);
    void FUN_00a181f0(const Name &value, const Name &status);
    int FUN_00a184a0(const Name &value, const Name &status);

    /* derived names: the value a key has in the table at +0xa8 (the empty
     * name for none), and a key's value set, each under the same lock
     * (0xa1884c, 0xa18678); not written yet (func_004bc940.cpp calls them) */
    Name FUN_00a18810(const Name &key);
    void FUN_00a18640(const Name &key, const Name &value);

    /* the scene's name, by value (FUN_006459b0: the copy's `lock inc` at
     * 0x6459e4 before the name it is compared with is made) */
    Name scene() const /* derived name */
    {
        return Scene;
    }

    /* the fields below carry their registered names (the type at 0x5826eb0,
     * "GameProgress"), each with the type its readers read it with; a field
     * still called unknown<offset> has no reader in the tree yet */
    Name Stage; /* +0x24 */
    Name Scene; /* +0x28 */
    unsigned
        playableSec; /* +0x2c: read as unsigned (0xa26cc2: `mov eax, [rbx+0x2c]; vcvtsi2ss xmm0, xmm0, rax`) */
    float playableSubSec; /* +0x30: kind 4 (a float) in the registration */
    u8 unknown34[0x4];
    /* +0x38: floats: FUN_00a17bb0 fills its 32 with a twentieth of the
     * index (`vcvtsi2ss xmm1, xmm0, rcx; vmulss xmm1, xmm1, xmm0; vmovss
     * [rdx+rax*4], xmm1` at 0xa17c77) */
    Array01343a80<float> tatooLevelStock;
    float tatooLevel;        /* +0x50: read by FUN_008d8ea0 (`vmovss xmm0, [rax+0x50]`) */
    int soldierKillByCondor; /* +0x54: counted by FUN_0046ffe0 (`inc dword [rax+0x54]`) */
    float
        condorPainCounter; /* +0x58: compared with the trophy setting's "minimumPainCounter" (0xa26d72) */
    u8 unknown5c[0x4];
    Ref00503fb0<Ints016ce240> unknown60;                /* +0x60: registered as "GuideProgress" */
    Ref00503fb0<Table016ce240> CondorState;             /* +0x68 */
    Array01343a80<int> hungryEvent;                     /* +0x70 */
    Array01343a80<int> condorEatenBarrels;              /* +0x88 */
    Ref00503fb0<Object016ce208> GameProgress_Breakable; /* +0xa0 */
    NameTable<Entry016ce240, 64> tablea8;               /* +0xa8 */
    Name SkipNextStage;                                 /* +0x2c8 */
    Name SkipNextScene;                                 /* +0x2cc */
    /* +0x2d0 to +0x30c: the fifteen registered ints FUN_00a17bb0 clears
     * as one block of 60 bytes (`vmovups [r12+0x2ec], ymm0; vmovups
     * [r12+0x2d0], ymm0` at 0xa17c92) */
    int HaveTrigger;
    int HaveColorSpray; /* +0x2d4: tested by FUN_00b10d50 and FUN_00aba730 */
    int CondorNear;
    int BoyInCage; /* +0x2dc: the condition "IsBoy_InCage" (FUN_00644e90) compares it with 1 */
    int BoyInCage_Force;
    int BoyCannotDeath;
    int CondorEatBarrelNum;
    int CondorEatPotNum;
    int CondorEatNum;
    int CondorEatTotalNum;
    int CondorToiletCount;
    int TestParticle;
    int AutoTrico;
    int EnableGI;
    int NightTime; /* +0x308 */
    /* +0x30c: the spin lock the breakable records and the table at +0xa8 are
     * used under (`lock cmpxchg [rdi+0x30c]` at 0xa17f5c, 0xa180a5, 0xa18228,
     * 0xa184de, 0xa18678 and 0xa1884c); 0 from the constructor (0xa178ac) */
    Lock059458a4 lock30c;                      /* derived name */
    Array01343a80<Name> objectStatesSerialize; /* +0x310 */
};

static_assert(__builtin_offsetof(Object016ce240, NightTime) == 0x308 &&
                  __builtin_offsetof(Object016ce240, tatooLevel) == 0x50,
              "Object016ce240's registered fields");

#endif
