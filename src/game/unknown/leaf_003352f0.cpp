/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016a8bc8.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

int FUN_002d9720(const Name &name, Object01343880 *object,
                 Float4A *position); /* derived name; leaf_002d9720.cpp */

/* the script C function "CondorReceiveSpaceCheck" (FUN_002212a0 registers it,
 * lea at 0x2237f8): for a condor (first argument) and the key
 * "CondorRequestSpaceCheckByVectors" gave (second), a table: whether the
 * check is finished, whether it hit something, the checked path's position
 * (FUN_002d9720, asked once the check is finished; not written before) and
 * whether the controller has no such check. Returns 1, or 0 without a
 * condor. The controller is read through a copy of the condor's reference to
 * it (0x3353d0 to 0x335575). */
int FUN_003352f0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    Name key;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &key);
    int isHit = 0;
    int isFinish = 0;
    int isError = 1;
    Float4A checkPosition;
    if (Ref00503fb0<Object016a8bc8>(condor->CondorAi2Controller)
            .get()
            ->spaceCheckResult(key, &isFinish, &isHit)) {
        isError = 0;
        if (isFinish)
            FUN_002d9720(key, condor, &checkPosition);
    }
    FUN_00d91880(state, 0, 0);
    pushString(state, "isFinish");
    pushNumber(state, isFinish);
    setTable(state);
    pushString(state, "isHit");
    pushNumber(state, isHit);
    setTable(state);
    pushString(state, "checkPosition");
    FUN_00c8aa70(state, &checkPosition);
    setTable(state);
    pushString(state, "isError");
    pushNumber(state, isError);
    setTable(state);
    return 1;
}
