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

void lua_settop(lua_State *L, int index); /* hks_lua_settop.cpp */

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
 * function "MissionScript_BreakableCallback" ("..._Sys" for the system's
 * call) called with the breakable's name (nil for none), then the system's
 * boolean or a string (nil for none), then the flag as a boolean, for no
 * result; a failed call's message logged ("Lua unknown error" when it reads
 * as no string); the stack's top is put back to where it was. The thread is
 * read without a test for none. Called from FUN_008bfc30 and FUN_008b7080. */
// NONMATCHING: 638 bytes as the base, registers and spill slots only (round 2156B, 2 compiles; the value pushed
// as true or false in two arms, `mov [rax+8], 1` and `0` at 0x8bffde and 0x8c0108). Left: the not-a-function
// test's slot in rax (0x8c007a) where the build has rsi, the globals' tag and value in r15 and r12, and the two
// strings read into rdi and copied to r15 only where they are not null (0x8c0099, 0x8c00ec): FUN_008ee400
// (leaf_008e0cb0.cpp) has the same three
void FUN_008bffb0(const char *name, bool value, bool system, const char *string,
                  int flag) /* derived name */
{
    D_5938c40->functions->mutex.lock();
    lua_State *state = D_5938c40->functions->thread->state;
    const int top = argumentCount(state);
    const HksObject globals = state->globalTable;
    if (system)
        pushString(state, "MissionScript_BreakableCallback_Sys");
    else
        pushString(state, "MissionScript_BreakableCallback");
    const HksObject handler = FUN_00db8210(state, globals, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = handler;
    state->top = slot + 1;
    if (topIsFunction(state)) {
        pushString(state, name);
        if (system) {
            if (value)
                pushBoolean(state, true);
            else
                pushBoolean(state, false);
        } else {
            pushString(state, string);
        }
        pushBoolean(state, flag != 0);
        if (FUN_00d95600(state, 3, 0, 0)) {
            HksObject *value = state->top - 1;
            const char *error = value < state->base ? 0 : FUN_00db6b20(state, value, 0);
            pop(state, 1);
            FUN_00c831d0(state, D_15b37e6, error ? error : D_15b37d4);
        }
    }
    lua_settop(state, top);
    D_5938c40->functions->mutex.unlock();
}
