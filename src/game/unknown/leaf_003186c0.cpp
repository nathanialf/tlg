/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_hks_string.h"

/* derived names: reads the argument of a reader as a list of Names into the
 * array (leaf_00a9a4b0.cpp); its body is a draft (leaf_01348360.cpp) */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
                  int index, int unknown14, int unknown18);

/* derived name: called with the condor after its body bone names are read;
 * its body is not written */
void FUN_00317cb0(Object016a8430 *condor);

/* derived name: a script C function: for an Ai2Ext (first argument, used as
 * the condor's) its "bodyBoneNames" emptied and read again from the list the
 * second argument holds, then FUN_00317cb0; returns a table: with a detail
 * path, "hasWallHit" (1 when the path's front length is over its front rest
 * or its back rest under its back length, else 0), "frontRest" and
 * "backRest"; 0 results without the object. */
int FUN_003186c0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    ArgumentReader00c8c290 second(state, 1, 2, 0);
    condor->bodyBoneNames.removeAll();
    FUN_01348360(&second, state, &condor->bodyBoneNames, second.index, second.unknown14, 0);
    FUN_00317cb0(condor);
    FUN_00d91880(state, 0, 0);
    Object016ab1d8 *path = condor->held120.get();
    if (path) {
        pushString(state, "hasWallHit");
        pushNumber(state, path->FrontLen > path->FrontRest || path->BackLen > path->BackRest);
        setTable(state);
        pushString(state, "frontRest");
        pushNumber(state, path->FrontRest);
        setTable(state);
        pushString(state, "backRest");
        pushNumber(state, path->BackRest);
        setTable(state);
    }
    return 1;
}
