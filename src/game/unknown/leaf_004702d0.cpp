/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

/* derived names: the script C function "Soldier_Debug_JetHelmet"
 * (FUN_002212a0 registers it through FUN_00c89b70, lea at 0x223640): for
 * each soldier of the list at +0x18 of the record at +0x900 of the record at
 * +0x38 of the object the pointer at 0x57c9390 holds (FUN_0045c090 walks the
 * same list), null ones passed: the object FUN_0045bad0 finds for it is
 * held and let go, then the soldier is handed to FUN_0045c090 and to
 * FUN_0043c0c0 with the code 0x12, and its node to FUN_00455310; returns 0
 * (no results). The arguments are not read. The C function's own name is
 * unknown. */
struct Soldiers057c9390 { /* derived name */
    u8 unknown0[0x18];
    Array05943280<SimpleSoldierAi2Ext *> soldiers; /* +0x18 */
};

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Soldiers057c9390 *unknown900; /* +0x900 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
};

extern Object057c9390 *D_57c9390;

Object016b85e0 *FUN_0045bad0(SimpleSoldierAi2Ext *soldier); /* derived name */
void FUN_0045c090(SimpleSoldierAi2Ext *soldier);            /* derived name */
void FUN_00455310(Object016b85e0 *root);                    /* derived name */

// NONMATCHING: 299 bytes as the base, 11/83: the held object's two tests are threaded through
// (a null or released object jumps past the release) where the base keeps the release's own
// null and released tests as blocks (`je` to a lone `je`, and the released path back to the
// release's `cmp [r14+8], 0xdeadc0de`), the raise's and the release's addresses formed apart;
// so the base holds 0xdeadc0de in r15 for the loop and the count on the stack, the build the
// count in r12 and the constant rematerialised. FUN_00acbb20 is the one other place of the base with
// the null path's lone `je` (0xacbc1a to 0xacbda2): it holds what FUN_0045bad0 gives too. Excluded
// (round 2414S): the reference handed to a function of another unit that is empty (the released path
// then compares the count again as the base does, the null path still jumps past the release)
int FUN_004702d0(lua_State *) /* derived name */
{
    Soldiers057c9390 *list = D_57c9390->unknown38->unknown900;
    int count = list->soldiers.size();
    for (int i = 0; i < count; ++i) {
        SimpleSoldierAi2Ext *soldier = list->soldiers[i];
        if (!soldier)
            continue;
        Ref00503fb0<Object016b9108>(FUN_0045bad0(soldier));
        FUN_0045c090(soldier);
        FUN_0043c0c0(soldier, 0x12);
        FUN_00455310(soldier->node);
    }
    return 0;
}
