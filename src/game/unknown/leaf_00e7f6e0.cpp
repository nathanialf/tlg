/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lua_bindings.h"

/* LuaBindings::VectorDiv4 (the name FUN_00e80560's registration gives the VM
 * for it): with a userdata argument and a second that
 * is a userdata or a number, the quotient of the first's vector by the
 * second's (four floats by component) or by the number is pushed
 * (FUN_00c8aa70) and 1 is returned; else 0 (no results). The row keeps its FUN_ name until a ruling, as
 * leaf_00e7e520.cpp's. */
namespace LuaBindings
{

int VectorDiv4(lua_State *state)
{
    int count = state->top - state->base;
    if (count >= 2 && typeOf(state, 1) == 7) {
        if (typeOf(state, 2) == 7) {
            const Float4A &a = userdataValue(state, 1);
            const Float4A &b = userdataValue(state, 2);
            Float4A r(a[0] / b[0], a[1] / b[1], a[2] / b[2], a[3] / b[3]);
            FUN_00c8aa70(state, &r);
            return 1;
        } else if (typeOf(state, 2) == 3) {
            const Float4A &a = userdataValue(state, 1);
            float s = toNumber(state, 2);
            const float inverse = 1.0f / s;
            Float4A r(a[0] * inverse, a[1] * inverse, a[2] * inverse, a[3] * inverse);
            FUN_00c8aa70(state, &r);
            return 1;
        }
    }
    return 0;
}

} // namespace LuaBindings
