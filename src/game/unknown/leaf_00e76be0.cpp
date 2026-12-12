/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object05945a38.h"
#include "tlg_hks_gameapi.h"
#include "tlg_hks_string.h"

void FUN_00cbce00(Object05945a38 *table, Array05943280<Name> *names, const char *pattern,
                  unsigned options); /* derived name */

/* FUN_00e76be0: the script's "EnumerateObjectList" (the name FUN_00e77a00
 * registers it under): a new table of the names of the objects the registry
 * holds, sorted (FUN_00cbce00), those that hold the first argument's string
 * when one is given, only the flagged objects when the second argument is
 * true; the names are stored from the index 1. derived name */
// NONMATCHING: 66/242 (60/242 before the array's lock became a store of its own, round 1786B;
// the same 902 bytes) in a mini with leaf_00cbce00.cpp, leaf_0139e0d0.cpp, leaf_01344a20.cpp,
// leaf_01344d90.cpp and leaf_00cbd710.cpp (902 bytes, base 922); the entry, the two arguments,
// the array's construction, the guard on the count read before the table's creation (the link
// stage sees FUN_00cbce00 keep no pointer to the array), the loop's two copies and the release
// are the base's. Two residuals: (1) the loop's counters: the base keeps the table's index
// from 1 in r15 and makes the array's from it (`lea ecx, [r15-1]; movsxd rcx, ecx`), the next
// index made before the compare of the old one (`lea ecx, [r15+1]; cmp r15d, r12d; mov r15d,
// ecx; jb`), the table's offset on the stack ([rbp-0x58], frame 0x48); this build keeps the
// array's index from 0 (`movsxd rcx, r15d` ... `inc r15d`), the offset in r12 (frame 0x38);
// (2) the array's destructor loop: the base keeps the 32-bit index (`mov ebx, ebx` at
// 0xe76ee0, `inc ebx; cmp ebx, r12d; jb`) with the block and the count held in registers;
// here the link stage's GVN drops the count's reload and its IndVarSimplify then widens the
// index (a pointer and a countdown). Forms excluded by bytes: `rawSetIndex(state, table,
// i + 1)` with one counter (int: widened to 64 bits; unsigned: from 0), a counter from 1 with
// `i - 1`, an int index beside the counter (one 64-bit counter from 0), this form (from 0).
int FUN_00e76be0(lua_State *state) /* derived name */
{
    const char *pattern = 0;
    if (argumentCount(state) > 0)
        pattern = stringAtUnchecked(state, 1);
    const unsigned options = toBoolean(state, 2);
    Array002e2940<Name> names;
    FUN_00cbce00(D_5945a38, &names, pattern, options);
    FUN_00d91880(state, names.size(), 0);
    const int table = argumentCount(state);
    unsigned index = 1;
    for (unsigned i = 0; i < names.size(); ++i) {
        pushString(state, names.at(i).string());
        rawSetIndex(state, table, index);
        ++index;
    }
    return 1;
}
