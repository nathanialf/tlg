/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"

/* derived names: Lua's auxwrap, the C function of a wrapped coroutine
 * (FUN_00ded030 passes it, lea at 0xded03e): the thread its one upvalue
 * holds (the function being run is the value below the frame's base; the
 * upvalue's tag at its +0x30, 8 for a thread, its pointer at +0x38, else
 * none) resumed with the frame's arguments (FUN_00ded540); a negative result
 * goes to FUN_00db3c80 with -100 before it is returned. */
struct Function00ded4f0 { /* derived name */
    u8 unknown0[0x30];
    HksObject upvalue; /* +0x30 */
};

int FUN_00ded540(lua_State *state, lua_State *co, int narg); /* derived name */
void FUN_00db3c80(lua_State *state, int code);               /* derived name */

int FUN_00ded4f0(lua_State *state) /* derived name */
{
    const Function00ded4f0 *function =
        static_cast<Function00ded4f0 *>(state->base[-1].value.pointer);
    lua_State *co = 0;
    if ((function->upvalue.type & 0xf) == 8)
        co = static_cast<lua_State *>(function->upvalue.value.pointer);
    int result = FUN_00ded540(state, co, argumentCount(state));
    if (result < 0)
        FUN_00db3c80(state, -100);
    return result;
}
