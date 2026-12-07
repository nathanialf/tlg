/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* LuaBindings::VectorIndexM (the name FUN_00e80560's registration gives the
 * VM for it): the index metamethod of a vector userdata with a string key:
 * a C function its metatable holds under the key is returned (the metatable
 * left under it), else the lane the key's first letter names (X, Y, Z or W)
 * among the lanes the vector's metatable gives it (vectorLaneCount) is
 * pushed as a number and 1 returned; else 0 (no results). The row keeps its
 * FUN_ name until a ruling, as leaf_00e7e520.cpp's. */
namespace LuaBindings
{

// NONMATCHING: 787 bytes for 794, 178/231 (round 1256B, 4 compiles; the key's letter read before
// the lane tests, as the base's `mov cl, [rax]` at 0xe7e1b7). Left, registers and schedule only:
// (1) lua_equal's two null-made operands: the base makes the top's (rsi) first, then the one below
// (0xe7e0b2), the build the other way round (evaluating the operands in the other order swaps the
// two `setb` tests as well: compiled in leaf_00e7e230.cpp); (2) toUserdataAt's null: the base gives
// it its own zero (`mov ecx, 0; cmovb rcx, rsi` at 0xe7e166), the build reuses the vector's zero
// (`cmovae rcx, rbx`), and with it holds the vector in rbx and saves four registers, not five.
int VectorIndexM(lua_State *state)
{
    if (argumentCount(state) >= 2 && isUserdata(state, 1) && typeOf(state, 2) == 4) {
        if (getMetatable(state, 1)) {
            pushString(state, toLString(state, 2, 0));
            getTableBelow(state);
            if (topIsCFunction(state))
                return 1;
            pop(state, 1);
        }
        const unsigned lanes = vectorLaneCount(state);
        const Float4 *vector = static_cast<const Float4 *>(toUserdataAt(state, 1));
        const char letter = stringOf(state, 2)[0];
        if (lanes >= 1 && letter == 'X') {
            pushNumber(state, vector->x);
            return 1;
        } else if (lanes >= 2 && letter == 'Y') {
            pushNumber(state, vector->y);
            return 1;
        } else if (lanes >= 3 && letter == 'Z') {
            pushNumber(state, vector->z);
            return 1;
        } else if (lanes >= 4 && letter == 'W') {
            pushNumber(state, vector->w);
            return 1;
        }
    }
    return 0;
}

} // namespace LuaBindings
