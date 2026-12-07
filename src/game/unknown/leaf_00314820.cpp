/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived name: 1633 bytes, not traced (leaf_003150d0.cpp) */
void FUN_00314a60(Object016b85e0 *node, const Name &first, const Name &second,
                  float value); /* derived name */

/* the script C function "CondorPlayerCatchStart" (FUN_002212a0 registers
 * it): for a condor (first argument, the type D_57cc6c8 points to), reads a
 * count of frames (FUN_00c8d380) and two names (FUN_00c91140) and hands them
 * to FUN_00314a60 with the condor's scene node (+0x28), the frames made
 * seconds at 30 a second. Returns 0 without a condor, else 1. */
// NONMATCHING: mini with func_00503fb0.cpp, leaf_00c91140.cpp and leaf_00c8d380.cpp 104/122
// (579 bytes against 573, one compile): FUN_003150d0's residual only: each name's release reads
// the index again after the `lock xadd` where the base keeps it in edi (FUN_00314a60, unwritten,
// takes the names nocapture in the base's link).
int FUN_00314820(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    float frames = 0.0f; /* derived name */
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d380(&second, &frames);
    Name first;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c91140(&third, &first);
    Name last;
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c91140(&fourth, &last);
    FUN_00314a60(static_cast<Object016b85e0 *>(condor->unknown28), first, last, frames / 30.0f);
    return 1;
}
