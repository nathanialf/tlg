/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2468.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"
#include "tlg_hks.h"
#include "tlg_lua_bindings.h"

/* derived name: the joint whose position the areas are searched from
 * (func_003399a0.cpp) */
extern Name D_57ce080;

void FUN_00c89db0(lua_State *s, const char *k); /* derived name: lua_setfield(s, -2, k) */

/* derived name: a table of the numbers by their number from 1, stored in the
 * table below it under the name */
static void setNumbers(lua_State *state, const char *name, const Array01343a80<float> &numbers)
{
    FUN_00d91880(state, 0, 0);
    const float *values = numbers.begin();
    for (unsigned i = 0; i < numbers.size(); ++i) {
        pushInteger(state, i + 1);
        pushNumber(state, values[(int)i]);
        setTable(state);
    }
    FUN_00c89db0(state, name);
}

/* derived names: a script C function: for a condor (an Ai2Ext, first
 * argument) whose area information is enabled, its areas searched from the
 * position of the joint D_57ce080 names; pushes a table of four tables of
 * numbers ("UpperRight" and "UpperLeft" from the second area, "CenterRight"
 * and "CenterLeft" from the first) and returns 1, else 0 */
int FUN_00336820(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    Skeleton0148a5e0 skeleton;
    s16 index;
    if (condor->isAreaInfoEnable == 1 && condor->Ai2AreaInformation.get() &&
        (skeleton.model = condor->model()) != 0 &&
        (index = skeleton.jointIndex(D_57ce080)) < skeleton.model->joints.size()) {
        Joint0148a5e0 *joint = skeleton.model->joints.at(index).get();
        Array01343a80<float> upperRight;
        Array01343a80<float> upperLeft;
        Array01343a80<float> centerRight;
        Array01343a80<float> centerLeft;
        if (joint) {
            Object016b2468 *information = condor->Ai2AreaInformation.get();
            upperRight.removeAll();
            upperLeft.removeAll();
            centerRight.removeAll();
            centerLeft.removeAll();
            if (information->areas().size() != 0 &&
                information->areas().at(1)->FUN_00a7cc90(&joint->position(), &upperRight,
                                                         &upperLeft) &&
                information->areas().at(0)->FUN_00a7cc90(&joint->position(), &centerRight,
                                                         &centerLeft)) {
                FUN_00d91880(state, 0, 0);
                setNumbers(state, "UpperRight", upperRight);
                setNumbers(state, "UpperLeft", upperLeft);
                setNumbers(state, "CenterRight", centerRight);
                setNumbers(state, "CenterLeft", centerLeft);
                return 1;
            }
        }
    }
    return 0;
}
