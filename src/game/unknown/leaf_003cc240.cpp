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
// NONMATCHING: mini (run r1112, with its callees' units) 1079 bytes for 1079, 205 of 238 in place,
// 125 bytes apart. The loop's count and end are the base's (0x3cc41f to 0x3cc44d, 0x3cc618 to
// 0x3cc624). Left: the first corner's registers (0x3cc3c5: xmm8 in the base, xmm2 here), the order
// of its two products (0x3cc43c, z first in the base) and the cosine's sum (0x3cc52e).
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
