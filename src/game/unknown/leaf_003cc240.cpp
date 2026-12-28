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
// NONMATCHING: 207 of 234 instructions in order, 1077 bytes for 1079, with the push by the link
// (round 2818S; 202 and 1081 bytes with it in the unit; round 2170B, in a mini with func_00503fb0.cpp,
// func_00c14bc0.cpp, leaf_00c8d380.cpp, leaf_0139e0d0.cpp): the loop's body, its rotation, both clamps and the
// integer answer are the base's. Left: the base counts from 2 and compares before its increment (0x3cc61c), this
// from 1 and after it; the base extends the count before taking one off (`movsxd r13, [r12+0x590]; dec r13`: a
// signed count less one); registers.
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
