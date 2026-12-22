/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object05945a38.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: a script C function: the first argument read as an object
 * (FUN_00c8c290) is given the name the second argument holds, or the empty
 * name without one (the empty string with its hash, the seed, and the mark of
 * an argument that held no string: `mov word [rbp-0x5a], 1`), through the
 * object registry (FUN_00cbc2d0); pushes whether that succeeded, false
 * without an argument or an object. One result. */
// NONMATCHING: 52/99, 378 bytes against 383, in a mini with leaf_00cbc5a0.cpp (round 2166E): left the
// empty name's arm: the base stores the literal's length and mark as two words and its hash last
// (0xe7605c to 0xe76068), here the three are one 8-byte store.
// Round 2178E (2 compiles): a constructor that works the hash out in its body, after the length and the
// mark, gives the base's three stores (MergeConsecutiveStores starts at the last of a run and stops at
// the other width), but the name's reads then stay after the two arms meet (374 bytes), where the base
// has them in each arm (0xe7600a, 0xe7604f): GVN's load PRE of the hash, not explained
int FUN_00e75f80(lua_State *state) /* derived name */
{
    int count = argumentCount(state);
    if (count >= 1) {
        Object016b9108 *read = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &read);
        Object016b9108 *object = read;
        if (object) {
            Name name(Name::intern(count >= 2 ? HashedString(state, 2)
                                              : HashedString("", hashString("", 0), 0, true)));
            pushBoolean(state, FUN_00cbc2d0(D_5945a38, object, name) != 0);
            return 1;
        }
    }
    pushBoolean(state, false);
    return 1;
}
