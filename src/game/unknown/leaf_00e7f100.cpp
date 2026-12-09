/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lua_bindings.h"

/* LuaBindings::VectorMax3 (the name FUN_00e80560's registration gives the VM
 * for it): with two userdata arguments, the larger of each of their vectors'
 * first three floats, with the first's fourth, is pushed (FUN_00c8aa70) and
 * 1 is returned; else 0 (no results). The row keeps its FUN_ name until a
 * ruling, as leaf_00e7e520.cpp's. */
namespace LuaBindings
{

// NONMATCHING: register assignment only: the base loads the fourth float into edx
// (`mov edx, [rax + 0x2c]`), the build into eax; 58/60.
// Round 507D: the fourth float's load (a local range) is defined at the first vector's last use
// and so reuses rax; the base's edx means the first vector's pointer is still live there: in the
// base's order the w load comes before a.z's (the DAG puts it after the third max here, as the
// source's order has it).
// Round 552C, module dump: as VectorMin3's (leaf_00e7f030.cpp): w is a's last use before
// allocation and takes rax; the base's edx needs a live past it.
// Round 1664E, 3 compiles, excluded by bytes: the first vector copied by value (`const Float4 a =`:
// the same 58/60, the copy leaves the same loads); `a.x < b.x ? b.x : a.x` (the second vector's floats
// in the registers and the first's folded: 52/60); `b.x < a.x ? a.x : b.x` (58/60, the same one
// register). The spelling of the comparison does not move the fourth float's load.
// Round 1664E, DIAGNOSTIC (not kept: a local made only to order two loads): with `const float w = a.w;`
// before the constructor's arguments the function is EQUAL (60 instructions, 195 bytes). The base's IR
// loads the fourth float before the three compared ones (leaf_013e3840.cpp's note: the same line in
// four functions there). Open: the source that reads w first by itself.
int VectorMax3(lua_State *state)
{
    int count = state->top - state->base;
    if (count > 0 && typeOf(state, 1) == 7 && typeOf(state, 2) == 7) {
        const Float4 &a = userdataValue(state, 1);
        const Float4 &b = userdataValue(state, 2);
        Float4A r(a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z, a.w);
        FUN_00c8aa70(state, &r);
        return 1;
    }
    return 0;
}

} // namespace LuaBindings
