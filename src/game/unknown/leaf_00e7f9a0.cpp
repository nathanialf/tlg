/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lua_bindings.h"

/* LuaBindings::VectorLerp4 (the name FUN_00e80560's registration gives the VM
 * for it): with two userdata arguments and a number t,
 * the first's vector moved toward the second's by t in all four floats is
 * pushed (FUN_00c8aa70) and 1 is returned; else 0 (no results). The row keeps its FUN_ name until a ruling, as
 * leaf_00e7e520.cpp's. */
namespace LuaBindings
{

int VectorLerp4(lua_State *state)
{
    int count = state->top - state->base;
    if (count > 0 && typeOf(state, 1) == 7 && typeOf(state, 2) == 7 && typeOf(state, 3) == 3) {
        const Float4A &a = userdataValue(state, 1);
        const Float4A &b = userdataValue(state, 2);
        float t = toNumber(state, 3);
        Float4A r(a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t,
                  a[3] + (b[3] - a[3]) * t);
        FUN_00c8aa70(state, &r);
        return 1;
    }
    return 0;
}

} // namespace LuaBindings
