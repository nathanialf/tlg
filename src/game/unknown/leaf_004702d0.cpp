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

/* the reference's destructor is called here and comes in line at the link
 * (leaf_01346b00.cpp), as FUN_00618dc0's does (0x61a004 to 0x61a06b): the
 * released path then tests the mark again as the base does (0x470352).
 * Inferred from that one test: the null path is not the base's yet */
extern template AtomicRef0045c470<Object016b9108>::~AtomicRef0045c470();

// NONMATCHING: 299 bytes as the base, 11/83 (round 2428S). The released path compares the count again
// as the base does (0x470352); left: a null object still jumps past the release where the base keeps
// a lone `je` for it (0x470333 to 0x470350), and the count's address is formed once, ahead of the
// raise, where the base forms it at the raise (0x47033f) and again at the release (0x47035c); so the
// base holds 0xdeadc0de in r15 for the loop and the count on the frame. FUN_00acbb20 has the null
// path's lone `je` too (0xacbc1a to 0xacbda2) and holds what FUN_0045bad0 gives as well. Excluded
// (round 2414S): the reference handed to a function of another unit that is empty
int FUN_004702d0(lua_State *) /* derived name */
{
    Soldiers057c9390 *list = D_57c9390->unknown38->unknown900;
    int count = list->soldiers.size();
    for (int i = 0; i < count; ++i) {
        SimpleSoldierAi2Ext *soldier = list->soldiers[i];
        if (!soldier)
            continue;
        AtomicRef0045c470<Object016b9108>(FUN_0045bad0(soldier));
        FUN_0045c090(soldier);
        FUN_0043c0c0(soldier, 0x12);
        FUN_00455310(soldier->node);
    }
    return 0;
}
