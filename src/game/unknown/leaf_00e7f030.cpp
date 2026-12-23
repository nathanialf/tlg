/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lua_bindings.h"

/* LuaBindings::VectorMin3 (the name FUN_00e80560's registration gives the VM
 * for it): with two userdata arguments, the smaller of each of their
 * vectors' first three floats, with the first's fourth, is pushed
 * (FUN_00c8aa70) and 1 is returned; else 0 (no results). The row keeps its
 * FUN_ name until a ruling, as leaf_00e7e520.cpp's. */
namespace LuaBindings
{

// The first vector's fourth float passes through unchanged and is read first (`const float w`): the
// base loads it into edx while the first vector's pointer is still live (leaf_013e3840.cpp's four
// functions have the same line).
int VectorMin3(lua_State *state)
{
    int count = state->top - state->base;
    if (count > 0 && typeOf(state, 1) == 7 && typeOf(state, 2) == 7) {
        const Float4A &a = userdataValue(state, 1);
        const Float4A &b = userdataValue(state, 2);
        const float w = a.w;
        Float4A r(a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z, w);
        FUN_00c8aa70(state, &r);
        return 1;
    }
    return 0;
}

} // namespace LuaBindings
