/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived name: Object016a7c38 started on the node with the two names and
 * the time (leaf_00314a60.cpp) */
void FUN_00314a60(float value, Object016b85e0 *node, const Name &first,
                  const Name &second); /* derived name */

/* the script C function "CondorPlayerCatchStartByTime" (FUN_002212a0
 * registers it): for a condor (first argument, the type D_57cc6c8 points
 * to), reads a time (FUN_00c8d380) and two names (FUN_00c91140) and hands
 * them to FUN_00314a60 with the condor's scene node (+0x28). Returns 0
 * without a condor, else 1. Equal in the module (a mini with
 * func_00503fb0.cpp, leaf_00c91140.cpp, leaf_00c8d380.cpp and
 * leaf_00314a60.cpp): the link sees that FUN_00314a60 only reads the names,
 * so each name's index stays in a register across the `lock xadd`; the time
 * comes first in FUN_00314a60's parameters, so it is read before the node
 * (`vmovss` at 0x315259 before `mov rdi, [r12+0x28]`). */
int FUN_003150d0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    float value = 0.0f;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d380(&second, &value);
    Name first;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c91140(&third, &first);
    Name last;
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c91140(&fourth, &last);
    FUN_00314a60(value, static_cast<Object016b85e0 *>(condor->unknown28), first, last);
    return 1;
}
