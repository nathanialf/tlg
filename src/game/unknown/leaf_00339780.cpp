/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* the script C function "CondorGetTrunkPoints" (FUN_002212a0 registers it):
 * for a condor (first argument), pushes a table of the positions of the
 * joints its "bodyBoneNames" name, by their number from 1, each at the height of the condor's
 * scene node; returns 1, or 0 without a condor */
int FUN_00339780(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    Object016b85e0 *node = static_cast<Object016b85e0 *>(condor->unknown28);
    const Skeleton0148a5e0 skeleton = {condor->referencec0.get()};
    FUN_00d91880(state, 0, 0);
    const unsigned count = condor->bodyBoneNames.size();
    for (unsigned i = 0; i < count;) {
        Joint0148a5e0 *joint =
            skeleton.model->joints.at(skeleton.jointIndex(condor->bodyBoneNames.at(i)));
        Float4A point = joint->position();
        point.y = node->unknown120.y;
        i++;
        pushInteger(state, i);
        FUN_00c8aa70(state, &point);
        setTable(state);
    }
    return 1;
}
