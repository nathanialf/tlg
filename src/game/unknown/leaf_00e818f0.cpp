/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

extern const char D_15c1076[8]; /* "Vector4" */
extern const char D_15c107e[2]; /* "X" */
extern const char D_15c1080[2]; /* "Y" */
extern const char D_15c1082[2]; /* "Z" */
extern const char D_15c1084[2]; /* "W" */

/* LuaBindings::VectorViz (the name FUN_00e80560's registration gives the VM
 * for it, under "__viz"): with a userdata argument, its vector shown to the
 * debugger as the type's name, a table of X, Y, Z and W, and the name again
 * (3 results); else 0 (no results). The row keeps its FUN_ name until a
 * ruling, as leaf_00e7e520.cpp's. */
namespace LuaBindings
{

int VectorViz(lua_State *state)
{
    int count = state->top - state->base;
    if (count > 0 && typeOf(state, 1) == 7) {
        const Float4A &v = userdataValue(state, 1);
        FUN_013aacc0(state, D_15c1076, sizeof(D_15c1076) - 1);
        FUN_00d91880(state, 0, 0);
        pushNumber(state, v.x);
        setKnownField(state, D_15c107e);
        pushNumber(state, v.y);
        setKnownField(state, D_15c1080);
        pushNumber(state, v.z);
        setKnownField(state, D_15c1082);
        pushNumber(state, v.w);
        setKnownField(state, D_15c1084);
        FUN_013aacc0(state, D_15c1076, sizeof(D_15c1076) - 1);
        return 3;
    }
    return 0;
}

} // namespace LuaBindings
