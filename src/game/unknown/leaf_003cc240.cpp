/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a8430.h"
#include "tlg_hks.h"

void lua_pushinteger(lua_State *L, int n); /* hks_lua_pushinteger.cpp */

/* the script C function "CondorCanAlongLinePath" (FUN_002212a0 registers
 * it, 0x222d50): for a condor (first argument) and a distance (second),
 * pushes whether the path generator's line can be walked for the distance
 * (Holder00301740::canAlongLine; 1 for a line of under three points, the
 * distance not read); returns 1, or 0 without a condor. The generator is
 * read through a copy of the condor's reference to it, dropped at once
 * (FUN_0031de50's form). */
// NONMATCHING: 1077 bytes for 1079, 224 of 234 instructions in order (round 2934D, linked in a mini with its callees'
// units; the push by the link). Left: the base tests the last index itself (`cmp r13d, 2`, 0x3cc42a) and compares it with
// the loop's index ahead of the step (0x3cc61c, from 2 at 0x3cc44d); here the test is the count's (`cmp r13, 3`) and the index
// is stepped first; registers of the first corner follow
int FUN_003cc240(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    Holder00301740 *holder = Ref00503fb0<Holder00301740>(condor->CondorPathGen).get();
    int can = 1;
    if (holder->line588.size() >= 3) {
        float distance = 0.0f;
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c8d380(&second, &distance);
        can = holder->canAlongLine(distance);
    }
    lua_pushinteger(state, can);
    return 1;
}
