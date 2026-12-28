/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: the part at +0x390 of a soldier (leaf_00ad11a0.cpp's
 * Component057d4a68 holds it there as part390): a soldier whose byte at
 * +0x37 is set keeps FUN_0046a360 from naming the mode */
struct Part0046a360 { /* derived name */
    u8 unknown0[0x37];
    u8 unknown37; /* +0x37 */
};

struct Soldier0046a360 { /* derived name */
    u8 unknown0[0x390];
    Part0046a360 *part390; /* +0x390 */
};

/* derived names: the soldiers' record at +0x900 of the record at +0x38 of
 * the object at 0x57c9390 (leaf_004702d0.cpp walks the same list): the
 * soldiers at +0x18, a word at +0xe8 the name needs and the mode at +0x130
 * that picks it (the names FUN_00470450's initializer makes) */
struct Soldiers0046a360 { /* derived name */
    u8 unknown0[0x18];
    Array05943280<Soldier0046a360 *> soldiers; /* +0x18 */
    u8 unknown30[0xb8];
    int unknowne8; /* +0xe8 */
    u8 unknownec[0x44];
    int mode; /* +0x130 */

    /* whether a soldier's part has its byte at +0x37 set */
    bool anyBusy() /* derived name */
    {
        for (Soldier0046a360 **soldier = soldiers.begin(); soldier != soldiers.end(); ++soldier) {
            if ((*soldier)->part390->unknown37)
                return true;
        }
        return false;
    }
};

struct Member0046a360_38 { /* derived name */
    u8 unknown0[0x900];
    Soldiers0046a360 *unknown900; /* +0x900 */
};

struct Object0046a360 { /* derived name */
    u8 unknown0[0x38];
    Member0046a360_38 *unknown38; /* +0x38 */
};

extern Object0046a360 *D_57c9390;
extern Name D_57d57e4; /* func_00470450.cpp */
extern Name D_57d57e8; /* func_00470450.cpp */
extern Name D_57d57ec; /* func_00470450.cpp */

/* derived name: a count for the soldiers from the two flags, with two flags
 * written back (not written; 0x489d60) */
int FUN_00489d60(Soldiers0046a360 *soldiers, bool first, bool second, bool *found, bool *blocked);

/* derived names: a script C function of two booleans: FUN_00489d60 asked
 * for the soldiers' count and two flags; returns three values: the count
 * (false when it is zero or the second flag is set, which clears the
 * first), then, when the first flag or the first argument is set, the word
 * at +0xe8 is set and no soldier's part has its byte at +0x37 set, the name
 * the mode at +0x130 picks (1, 0, anything else), else nil; then the second
 * flag. */
// NONMATCHING: 628 bytes for 593, 140 of 163 instructions in order (round 2824S, in a mini): the
// arguments, the call, the pushes, the soldiers' walk (by pointer from begin() to end(): `shl rdx, 3;
// add rsi, 8; add rdx, -8`, 0x46a47c to 0x46a498) and the name's three assignments are the base's;
// left: (1) `found || first` is merged into an `or` of the two (`setne; or; cmp eax, 1`) where the base
// branches on each (`cmp byte [rbp-0x31], 0; jne; xor bl, 1; jne`, 0x46a44a); (2) the last push and
// the return stand twice, where the base's first way jumps to the one copy (0x46a4d9 to 0x46a57c).
// (Round 1462E: mode 0 written first gives the base's test of 1 first, 0x46a4a0.)
int FUN_0046a360(lua_State *state) /* derived name */
{
    const bool first = toBoolean(state, 1);
    const bool second = toBoolean(state, 2);
    bool found = false;
    bool blocked = false;
    const int count =
        FUN_00489d60(D_57c9390->unknown38->unknown900, first, second, &found, &blocked);
    const bool wasBlocked = blocked;
    if (wasBlocked)
        found = false;
    if (!wasBlocked && count != 0)
        pushInteger(state, count);
    else
        pushBoolean(state, false);
    Soldiers0046a360 *list = D_57c9390->unknown38->unknown900;
    if ((found || first) && list->unknowne8 && !list->anyBusy()) {
        Name name;
        if (list->mode == 0)
            name = D_57d57e4;
        else if (list->mode == 1)
            name = D_57d57e8;
        else
            name = D_57d57ec;
        FUN_013aacc0(state, name.string(), name.length());
    } else {
        pushNil(state);
    }
    pushBoolean(state, wasBlocked);
    return 3;
}
