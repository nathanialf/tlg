/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object0581f4b8.h"
#include "tlg_hks.h"

/* derived name: the Name its argument's string makes (interned), the
 * string read through FUN_00e81bd0 (as leaf_008d6160.cpp's) */
static inline Name argumentName(lua_State *state, int argument)
{
    HashedString string;
    FUN_00e81bd0(&string, state, argument);
    return Name(string);
}

/* derived names: the script C function FUN_001db8b0 registers (lea at
 * 0x1ddfee) under the script name "MSDebugPrintDeletedObjectList" (its
 * description "MSDebugPrintDeletedObjectList()"): with an argument, the
 * Name of its string is made (and dropped: the list's print is not in the
 * retail executable); returns 0. The C function's own name is unknown. */
int FUN_008d6720(lua_State *state) /* derived name */
{
    if (argumentCount(state) != 0) {
        Name name = argumentName(state, 1);
    }
    return 0;
}

/* derived name: the number of the value on the stack's top (Lua's
 * lua_tonumber(state, -1)), 0 for an empty frame */
static inline float topNumber(lua_State *state)
{
    const HksObject *value = state->top - 1;
    return value >= state->base ? FUN_00db6f40(state, value) : 0;
}

/* derived names: the script C function FUN_001db8b0 registers (lea at
 * 0x1de013) under the script name "MC_GetChainHangerGate_Ratio_Override"
 * (its description "MC_GetChainHangerGate_Ratio_Override()"): each gate
 * updated over the time the number on the stack's top gives, then the
 * three ratios pushed; returns 3. The C function's own name is unknown. */
int FUN_008d67c0(lua_State *state) /* derived name */
{
    const float time = topNumber(state);
    Object0581f4b8 *object = D_581f4b8;
    float ratios[3];
    for (int i = 0; i < 3; ++i)
        ratios[i] = object->gates[i].update(time);
    for (int i = 0; i < 3; ++i)
        pushNumber(state, ratios[i]);
    return 3;
}

/* derived names: the script C function FUN_001db8b0 registers (lea at
 * 0x1de038) under the script name "MC_SetChainHangerGate_Ratio_Factor" (its
 * description "MC_SetChainHangerGate_Ratio_Factor(name, value)"): the gate
 * the first argument's name names takes the second argument's number as its
 * factor; returns 0. The C function's own name is unknown. */
int FUN_008d69a0(lua_State *state) /* derived name */
{
    Name name = argumentName(state, 1);
    const float value = toNumber(state, 2);
    D_581f4b8->setRatioFactor(name, value);
    return 0;
}

/* derived names: "MC_SetChainHangerGate_Ratio_Target" (lea at 0x1de05d, its
 * description "MC_SetChainHangerGate_Ratio_Target(name, value)"): the same
 * for the gate's target */
int FUN_008d6ac0(lua_State *state) /* derived name */
{
    Name name = argumentName(state, 1);
    const float value = toNumber(state, 2);
    D_581f4b8->setRatioTarget(name, value);
    return 0;
}
