/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_lua_bindings.h"

/* LuaBindings::VectorLookatQuat (the name FUN_00e80560's registration gives
 * the VM for it): with exactly two userdata arguments, the rotation
 * 0x208b90 makes from their vectors' first three floats is pushed
 * (FUN_00c8ab10) and 1 is returned; else 0 (no results). The row keeps its
 * FUN_ name until a ruling, as leaf_00e7e520.cpp's. */
namespace LuaBindings
{

int VectorLookatQuat(lua_State *state)
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count == 2 && typeOf(state, 1) == 7 && typeOf(state, 2) == 7) {
        const Float4A &a = userdataValue(state, 1);
        const Float4A &b = userdataValue(state, 2);
        Object0020d4b0 turn(a, b);
        FUN_00c8ab10(state, &turn.rotation.xyzw);
        return 1;
    }
    return 0;
}

} // namespace LuaBindings
