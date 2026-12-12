/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b1c18.h"

/* derived names: the object the pointer at 0x57c9390 holds, as
 * leaf_001b3e80.cpp reaches the save record's game progress through it; the
 * states an id has are an array of Names (`mov rcx, [r15]; mov ecx,
 * [rcx+rdx*4]`, the count at +0x8) */
struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

/* derived names: the script C function "GetBreakableState" (registered
 * through FUN_00c87e30, lea at 0x1db776; its C name is unknown): with
 * exactly one argument, the states the game progress of the save record
 * (+0x108 of the object the pointer at 0x57c9390 holds) has for the Name of
 * its string, pushed as an array of their strings (a table from 1, empty
 * for an id with none); an empty table without the one argument; one
 * result. The reader of SetBreakableState (FUN_001b3e80). */
/* The Name is handed on by reference (its address the call's argument, `lea
 * rsi, [rbp-0x48]`; the index it is released by kept in its own slot across
 * the calls, [rbp-0x4c], where FUN_00a18070's unit is in the module: the
 * parameter is only read there), and the states are counted unsigned and
 * indexed through at(int) (`movsxd rdx, ecx` under a 32-bit counter). */
int FUN_001b3fd0(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 1) {
        Name id = nameArgument(state, 1);
        const Array05943280<Name> *states =
            D_57c9390->unknown108->GameProgress.get()->FUN_00a18070(id);
        if (!states) {
            FUN_00d91880(state, 0, 0);
            return 1;
        }
        FUN_00d91880(state, states->size(), 0);
        for (unsigned i = 0; i < states->size(); ++i) {
            pushInteger(state, i + 1);
            pushString(state, states->at(i).string());
            setTable(state);
        }
        return 1;
    }
    FUN_00d91880(state, 0, 0);
    return 1;
}
