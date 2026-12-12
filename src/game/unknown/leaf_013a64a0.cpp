/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_log.h"
#include "tlg_game_mutex.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

class Object013a6a50; /* derived name: leaf_013a5560.cpp */

/* the script VM's thread the game's functions run on and the script
 * functions' registry (+0x40 of the game), as leaf_00ad11a0.cpp has them,
 * with the word at +0x7128 set while the "Tick" function runs */
struct ScriptThread00ad4580 { /* derived name */
    u8 unknown0[0x8];
    lua_State *state; /* +0x8 */
};

struct ScriptFunctions05938c40 { /* derived name */
    u8 unknown0[0x8];
    Mutex013847e0 mutex;          /* +0x8 */
    ScriptThread00ad4580 *thread; /* +0x20 */
    u8 unknown28[0x7100];
    int unknown7128; /* +0x7128 */

    lua_State *state() const /* derived name */
    {
        return thread ? thread->state : 0;
    }
};

/* derived names: the object at +0x50 of the game: bit 3 of its flags at
 * +0x100 marks the script's tick (FUN_013a64a0); not traced further */
struct Member05938c40_50 { /* derived name */
    u8 unknown0[0x100];
    u8 flags100; /* +0x100 */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x40];
    ScriptFunctions05938c40 *functions; /* +0x40 */
    u8 unknown48[0x8];
    Member05938c40_50 *unknown50; /* +0x50 */
    u8 unknown58[0x13c];
    float unknown194; /* +0x194: the tick's second argument */
    u8 unknown198[0x4];
    float unknown19c; /* +0x19c: the tick's first argument */
};

extern Object05938c40 *D_5938c40;

extern const char D_15b37e6[]; /* "\nLUAERR: %s\n" */
extern const char D_15b37d4[]; /* "Lua unknown error" */

/* derived name: Lua's lua_pcall (FUN_00d95600, its body not written) */
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* derived name: whether the stack's top value is a function (tags 9 and
 * 10; false for an empty frame), as leaf_00ad11a0.cpp's */
static inline bool topIsFunction(lua_State *state)
{
    const HksObject *value = state->top - 1;
    if (!(value >= state->base))
        return false;
    const int type = value->type & 0xf;
    return type == 9 || type == 10;
}

/* FUN_013a64a0: a slot of the vtables whose slot 0 is Object013a6a50's
 * destructor (its pointer at 0x16d1068): under the script functions' lock,
 * the script's global "Tick" called with the game's values at +0x19c and
 * +0x194 (a failed call's message logged, "Lua unknown error" when it reads
 * as no string), the word at +0x7128 set around it when bit 3 of the flags
 * at +0x100 of the game's +0x50 is; a global that is not a function is
 * popped. The state is read through the registry again at each step. */
// NONMATCHING: 504 bytes for 497 single-unit (round 1803E, 6 compiles): every instruction is the base's;
// the blocks are not. The game pointer read before the function test (`game` above the if) lets both
// arms' leading state() select hoist into the test and be cloned onto the empty-frame edge, so the pop
// is the base's `add qword [rax+0x48], -0x10` from a state selected on each edge, and the pointer is
// read once in the pushes' block (0x13a6583..). Left: the base lays the pop block after the type test
// (`jbe` to the pushes, 0x13a6581) and the pushes after it; this build keeps the pushes as fallthrough
// and the pop after the error call (its edges `ja`/`jmp` to it), 7 bytes of longer jumps. The branch
// written the other way round (pop first) gives 509 bytes; `hksi_lua_type(..., -1) == 6` tests tag 6
// too (bt 0x640), not the base's 9/10. Lead: the edge weights of the pop block (two predecessors).
// The log's unused first argument (`mov rdi, rbx`) is module-only (leaf_00c831d0.cpp).
void FUN_013a64a0(Object013a6a50 *) /* derived name */
{
    ScriptFunctions05938c40 *functions = D_5938c40->functions;
    MutexLock013847e0 lock(functions->mutex);
    if (D_5938c40->unknown50->flags100 & 8)
        functions->unknown7128 = 1;
    lua_State *state = functions->state();
    const HksObject globals = state->globalTable;
    pushString(state, "Tick");
    const HksObject tick = FUN_00db8210(state, globals, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = tick;
    state->top = slot + 1;
    const Object05938c40 *game = D_5938c40;
    if (topIsFunction(functions->state())) {
        pushNumber(functions->state(), game->unknown19c);
        pushNumber(functions->state(), game->unknown194);
        if (FUN_00d95600(functions->state(), 2, -1, 0)) {
            lua_State *s = functions->state();
            HksObject *value = s->top - 1;
            const char *error = value < s->base ? 0 : FUN_00db6b20(s, value, 0);
            pop(s, 1);
            FUN_00c831d0(s, D_15b37e6, error ? error : D_15b37d4);
        }
    } else {
        pop(functions->state(), 1);
    }
    functions->unknown7128 = 0;
}
