/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_log.h"
#include "tlg_game_mutex.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* the script VM's thread the game's functions run on and the script
 * functions' registry (+0x40 of the game), as leaf_00b75960.cpp has them */
struct ScriptThread00ad4580 { /* derived name */
    u8 unknown0[0x8];
    lua_State *state; /* +0x8 */
};

struct ScriptFunctions05938c40 { /* derived name */
    u8 unknown0[0x8];
    Mutex013847e0 mutex;          /* +0x8 */
    ScriptThread00ad4580 *thread; /* +0x20 */

    lua_State *state() const /* derived name */
    {
        return thread ? thread->state : 0;
    }
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x40];
    ScriptFunctions05938c40 *functions; /* +0x40 */
};

extern Object05938c40 *D_5938c40;

extern const char D_15b37e6[]; /* "\nLUAERR: %s\n" */
extern const char D_15b37d4[]; /* "Lua unknown error" */

/* derived name: Lua's lua_pcall (FUN_00d95600, its body not written) */
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* derived name: Lua's lua_settop, as leaf_00ad11a0.cpp has it: nil pushed
 * up to the frame's base plus the index, which becomes the top; a negative
 * index counts from the top */
static inline void setTopAt(lua_State *state, int index)
{
    HksObject *top = state->top;
    if (index >= 0) {
        HksObject *newTop = state->base + index;
        for (; top < newTop; ++top)
            top->type = 0;
        state->top = newTop;
    } else {
        state->top = top + (index + 1);
    }
}

/* derived name: whether the stack's top value is a function (tags 9 and
 * 10; false for an empty frame), as leaf_00ad11a0.cpp has it */
static inline bool topIsFunction(lua_State *state)
{
    const HksObject *value = state->top - 1;
    if (!(value >= state->base))
        return false;
    const int type = value->type & 0xf;
    return type == 9 || type == 10;
}

/* derived names: under the script functions' lock, the script's global
 * function "BreakableScript" called with the name's string and the given
 * string (nil for none) for one result, a failed call's message logged
 * ("Lua unknown error" when it reads as no string); returns the result as
 * a boolean, false when there is no such function or the call failed; the
 * stack's top is put back to where it was. Called from FUN_008e1680 and
 * FUN_008e18e0. */
// NONMATCHING: 21/171, 611 bytes as the base (in a mini with leaf_00c831d0.cpp): register allocation from
// the result's zero. The base zeroes the result in r14d before the state's read (`xor r14d, r14d` at
// 0x8e1455, live across the lookup, so the name is kept in the frame at -0x40), the two not-a-function
// exits jump straight to the settop with it, and the boolean is widened there (`movzx r14d, al`); here the
// zero is made on the exit's own block and the name kept in r15. An int result gives the base's `movzx
// r14d` but 627 bytes (the frame's top reloaded on each path); lead: what makes the zero a value defined
// before the lookup (round 1086D, 3 compiles). Round 1093D: `int result = 0;` declared after the lock,
// before the state's read, assigned later: 21/171, 611 bytes, the same output as this form (1 compile).
// Round 1249C: the name taken by value (FUN_008e1680 passes a copy's address, output unchanged) and
// the result an int: its caller tests all of eax (`mov r15d, eax; test r15d, r15d` at 0x8e176b).
int FUN_008e1410(Name name, const char *string) /* derived name */
{
    D_5938c40->functions->mutex.lock();
    lua_State *state = D_5938c40->functions->state();
    const int top = argumentCount(state);
    bool result = false;
    const HksObject globals = state->globalTable;
    pushString(state, "BreakableScript");
    const HksObject handler = FUN_00db8210(state, globals, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = handler;
    state->top = slot + 1;
    if (topIsFunction(state)) {
        pushString(state, name.string());
        pushString(state, string);
        if (FUN_00d95600(state, 2, 1, 0)) {
            HksObject *value = state->top - 1;
            const char *error = value < state->base ? 0 : FUN_00db6b20(state, value, 0);
            pop(state, 1);
            FUN_00c831d0(state, D_15b37e6, error ? error : D_15b37d4);
        } else {
            result = booleanAtUnchecked(state, -1);
        }
    }
    setTopAt(state, top);
    D_5938c40->functions->mutex.unlock();
    return result;
}
