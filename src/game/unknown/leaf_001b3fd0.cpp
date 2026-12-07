/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_game_name.h"

/* derived names: the object at +0x38 of the record at +0x108 of the object
 * the pointer at 0x57c9390 holds: its table of values by id
 * (leaf_00a18070.cpp), as leaf_001b3e80.cpp reaches it */
struct Object00a18070;

struct Member057c9390_108 { /* derived name */
    u8 unknown0[0x38];
    Object00a18070 *unknown38; /* +0x38 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Member057c9390_108 *unknown108;
};

extern Object057c9390 *D_57c9390;

/* derived names: the value an id has in the table: its states, Names, and
 * their count (`mov rcx, [r15]; mov ecx, [rcx+rdx*4]`, the count at +0x8) */
struct Value00a18070 { /* derived name */
    Name *states;      /* +0x0 */
    unsigned count;    /* +0x8 */
};

Value00a18070 *FUN_00a18070(Object00a18070 *self, const int &id); /* derived name */

/* derived names: the script C function "GetBreakableState" (registered
 * through FUN_00c87e30, lea at 0x1db776; its C name is unknown): with
 * exactly one argument, the states the table at +0x38 of the record at
 * +0x108 of the object the pointer at 0x57c9390 holds has for the Name of
 * its string, pushed as an array of their strings (a table from 1, empty
 * for an id with none); an empty table without the one argument; one
 * result. The reader of SetBreakableState (FUN_001b3e80). */
// NONMATCHING: 23 bytes short (459 against 482): the base stores the Name's index twice ([rbp-0x4c] kept, [rbp-0x48] passed and zeroed after the release), indexes the states with a 32-bit counter (`movsxd rdx, ecx`, r13d) and has the stack check's failure call; the build widens the counter to 64 bits. Round 1264D: FUN_00a18070 taking the Name by value gives 501 bytes (frame 0x38 against 0x28): the base's two stores are the Name and the int temporary `const int &` binds.
int FUN_001b3fd0(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 1) {
        Name id = nameArgument(state, 1);
        const Value00a18070 *value = FUN_00a18070(D_57c9390->unknown108->unknown38, id.index);
        if (!value) {
            FUN_00d91880(state, 0, 0);
            return 1;
        }
        FUN_00d91880(state, value->count, 0);
        for (int i = 0; i < value->count; ++i) {
            pushInteger(state, i + 1);
            pushString(state, value->states[i].string());
            setTable(state);
        }
        return 1;
    }
    FUN_00d91880(state, 0, 0);
    return 1;
}
