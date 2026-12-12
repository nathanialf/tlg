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

/* derived name: the truth of the stack's top value as lua_toboolean(s, -1)
 * reads it: false for an empty frame, nil or a false boolean, as
 * leaf_013a66a0.cpp has it (`mov ecx, 0; cmovae rcx, rsi` at 0x8e15c5, the
 * truth an 8-bit join widened once at 0x8e15ec) */
static inline bool topToBoolean(lua_State *state)
{
    const HksObject *slot = state->top - 1;
    const HksObject *value = slot < state->base ? 0 : slot;
    const int type = slot >= state->base ? value->type & 0xf : 0;
    bool truth = false;
    if (type != 0) {
        truth = true;
        if (type == 1)
            truth = value->value.boolean != 0;
    }
    return truth;
}

/* derived names: under the script functions' lock, the script's global
 * function "BreakableScript" called with the name's string and the given
 * string (nil for none) for one result, a failed call's message logged
 * ("Lua unknown error" when it reads as no string); returns the result as
 * a boolean, false when there is no such function or the call failed; the
 * stack's top is put back to where it was. Called from FUN_008e1680 and
 * FUN_008e18e0. */
// NONMATCHING: 611 bytes as the base (in a mini with leaf_00c831d0.cpp, round 1807E). The result an
// int whose zero is the state's null's (one zero: `mov ebx, 0` at 0x8e1458 as the base) and the
// truth an 8-bit join widened once (topToBoolean: the success arm 0x8e15c3..0x8e15ec instruction
// for instruction bar registers). Left: (a) the base keeps that zero in r14 from 0x8e1455 to the
// two not-a-function exits and spills the name (-0x40); here the name has r14 and the zero is
// made again on the exits' shared block; (b) the stack's top for the settop: the base reads it in
// the join (0x8e15f0), here GVN's load PRE gives the join the success arm's top and reloads it on
// the error path (0x1ae), so the join is a phi (load PRE needs one predecessor without the value:
// the base had two or more). booleanAtUnchecked (int join) widens on each arm; toBoolean extended
// to index -1 moves its 24 positive callers (rule 4, taken back).
int FUN_008e1410(Name name, const char *string) /* derived name */
{
    D_5938c40->functions->mutex.lock();
    lua_State *state = D_5938c40->functions->state();
    const int top = argumentCount(state);
    int result = 0;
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
            result = topToBoolean(state);
        }
    }
    setTopAt(state, top);
    D_5938c40->functions->mutex.unlock();
    return result;
}
