/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lua_bindings.h"

/* LuaBindings::VectorNewIndexM (the name FUN_00e80560's registration gives
 * the VM for it): the new-index metamethod of a vector userdata with a
 * string key and a number: the lane the key's first letter names (X, Y, Z
 * or W) among the lanes the vector's metatable gives it (vectorLaneCount)
 * is set to the number; 0 is returned (no results). The row keeps its FUN_
 * name until a ruling, as leaf_00e7e520.cpp's. */
namespace LuaBindings
{

// NONMATCHING: 742 bytes for 744, 190/212 (round 1256B, 3 compiles): every block is the base's;
// left are leaf_00e7df10.cpp's two classes: lua_equal's null-made operands made below-first
// (base: top first, 0xe7e347; the order of the operands' evaluation swaps the tests with them), and
// toUserdataAt's null taken from the vector's zero (base: its own `mov ecx, 0`, 0xe7e3fb).
int VectorNewIndexM(lua_State *state)
{
    if (argumentCount(state) >= 2 && isUserdata(state, 1) && typeOf(state, 2) == 4 &&
        typeOf(state, 3) == 3) {
        const unsigned lanes = vectorLaneCount(state);
        Float4 *vector = static_cast<Float4 *>(toUserdataAt(state, 1));
        const char letter = stringOf(state, 2)[0];
        if (lanes >= 1 && letter == 'X')
            vector->x = toNumber(state, 3);
        else if (lanes >= 2 && letter == 'Y')
            vector->y = toNumber(state, 3);
        else if (lanes >= 3 && letter == 'Z')
            vector->z = toNumber(state, 3);
        else if (lanes >= 4 && letter == 'W')
            vector->w = toNumber(state, 3);
    }
    return 0;
}

} // namespace LuaBindings
