/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lua_bindings.h"

/* LuaBindings::VectorDistance3 (the name FUN_00e80560's registration gives the VM
 * for it): with two userdata arguments, the distance
 * between their vectors' first three floats is pushed as a number and 1 is
 * returned; else 0 (no results). The row keeps its FUN_ name until a ruling, as
 * leaf_00e7e520.cpp's. */
namespace LuaBindings
{

int VectorDistance3(lua_State *state)
{
    int count = state->top - state->base;
    if (count >= 2 && typeOf(state, 1) == 7 && typeOf(state, 2) == 7) {
        const Float4A &a = userdataValue(state, 1);
        const Float4A &b = userdataValue(state, 2);
        float dx = b.x - a.x;
        float dy = b.y - a.y;
        float dz = b.z - a.z;
        pushNumber(state, sqrtf(dx * dx + dy * dy + dz * dz));
        return 1;
    }
    return 0;
}

} // namespace LuaBindings
