/* src/include/tlg_game_scripteval00a2efa0.h: the script functions'
 * registry as the game's calls into scripts take it (FUN_00a2efa0,
 * FUN_00a2eaa0): the lock, the VM's thread, the call of the function on the
 * stack's top and the stack given back. derived names throughout. */
#ifndef TLG_GAME_SCRIPTEVAL00A2EFA0_H
#define TLG_GAME_SCRIPTEVAL00A2EFA0_H

#include "tlg_libc.h"
#include "tlg_game_mutex.h"
#include "tlg_game_object01388080.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* the script VM's thread the game's functions run on and the script
 * functions' registry (+0x40 of the game), as leaf_00c89a10.cpp has them */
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

class Object016b9108;

/* derived names: a script call's argument (leaf_00b10e30.cpp,
 * leaf_00a8e280.cpp set them): its type and its value, pushed by
 * FUN_00a2f370 (the jump table at 0x1558cdc) */
struct ScriptArgument00a2efa0 {
    int type; /* 1 an object, 2 a string, 3 an int, 4 a float, 5 a boolean; any other nil */
    u8 unknown4[4];

    union {
        Object016b9108 *object; /* type 1: pushed by FUN_00c89360 */
        const char *string;     /* type 2: nil when null */
        int integer;            /* type 3: pushed as a number */
        float number;           /* type 4 */
        int boolean;            /* type 5: true when not 0 */
    } value;                    /* +0x8 */
};

/* derived names: the function on the stack's top called with the
 * arguments, its int result through `result`; the lock taken by the caller
 * given back and the stack put back to `top` (leaf_00a2f370.cpp) */
int FUN_00a2f370(int count, const ScriptArgument00a2efa0 *arguments, int *result, int extra,
                 int top);

/* derived name: the value of a table under a string key pushed in the
 * key's place, the table read before the key is pushed */
static inline void getField(lua_State *state, HksObject table, const char *key) /* derived name */
{
    pushString(state, key);
    const HksObject field = FUN_00db8210(state, table, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = field;
    state->top = slot + 1;
}

/* derived name: Lua's type of each of the VM's tags 0 to 8 (nil 0, boolean
 * 1, light userdata 6, number 2, string 3, table 4, function 5, userdata 7,
 * thread 8; leaf_0047cbc0.cpp) */
extern const int D_151e510[9];

/* derived name: Lua's lua_type of a VM type, -1 for none */
static inline int luaType(int type) /* derived name */
{
    return (unsigned)type <= 8 ? D_151e510[type] : -1;
}

/* derived name: the stack put back to `top` and the script functions'
 * lock given back */
static inline void giveBack(int top) /* derived name */
{
    Object05938c40 *game = D_5938c40;
    lua_State *current = game->functions->thread->state;
    pop(current, argumentCount(current) - top);
    game->functions->mutex.unlock();
}

#endif
