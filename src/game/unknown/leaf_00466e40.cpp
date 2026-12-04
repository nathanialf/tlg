/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: the script C function "Soldier_SetPlayerAi2Ext"
 * (FUN_002212a0 registers it through FUN_00c89b70, lea at 0x222f08): with
 * the record at +0x900 of the global's member at +0x38 (nothing done
 * without it), reads its first argument as an object through FUN_00c8c290
 * with a reader of the frame (as leaf_0046bc50.cpp's) and hands the record
 * to FUN_00481890 with the object when it is of the type D_57d35a8 points to
 * (or derives from it), else null; returns 0 (no results). The C function's
 * own name is unknown. */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index =
            -(int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

struct Record057c9390_38_900; /* derived name */

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Record057c9390_38_900 *unknown900;
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38;
};

extern Object057c9390 *D_57c9390;
extern Type00503fb0 *D_57d35a8; /* derived name: the object's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00481890(Record057c9390_38_900 *record, Object016b9108 *object);   /* derived name */

// NONMATCHING: equal under tools/patches/proposed/llvm-3.7.1-selnull-01 only (round 614E, scratch e614;
// not installed, so no row).
// the type test's truth: the base keeps it inverted (`mov sil, 1` on the walk's
// way on, `xor ecx, ecx; test sil, sil; cmovne rax, rcx`), the build keeps the found truth
// (`mov cl, 1`, `cmovne rsi, rax`); 0x466f20 (Soldier_SetCondorAi2Ext) is the same body.
// Decided before the code generator (round 607E): the link-stage IR's isKindOf phi inverted
// by hand (false on a match, true at the walk's end, the select's arms swapped) gives the
// base instruction for instruction under codegen alone (scratch e607/f466e40a.ll); a `!` at
// the call site cannot reach the link (InstCombineSelect.cpp:1169 swaps a `not` condition
// at the unit stage, where isKindOf is still a call). Round 610E: no form of isKindOf or of the
// call gives it under the installed compiler (cookbook 11750; 182 base functions hold this flag)
int FUN_00466e40(lua_State *state) /* derived name */
{
    Record057c9390_38_900 *record = D_57c9390->unknown38->unknown900;
    if (record) {
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &object);
        FUN_00481890(record, object && object->isKindOf(D_57d35a8) ? object : 0);
    }
    return 0;
}
