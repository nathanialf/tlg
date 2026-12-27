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
    const unsigned count = numbers.size();
    const float *values = numbers.begin();
    for (int i = 0; i < count; i++) {
        pushInteger(state, i + 1);
        pushNumber(state, values[i]);
        setTable(state);
    }
    FUN_00c89db0(state, name);
}

/* derived names: a script C function: for a condor (an Ai2Ext, first
 * argument) whose area information is enabled, its areas searched from the
 * position of the joint D_57ce080 names; pushes a table of four tables of
 * numbers ("UpperRight" and "UpperLeft" from the second area, "CenterRight"
 * and "CenterLeft" from the first) and returns 1, else 0 */
// NONMATCHING: 1580 bytes for 1653, 26/396 (round 1868E, 4 compiles, in a mini with func_00503fb0.cpp,
// src/game/joints.cpp, leaf_0139e0d0.cpp and leaf_00ebf3f0.cpp): every block and call is the base's in
// its order (the four arrays' count cleared alone: removeAll, as the base's `mov dword [rbp-0x68], 0`
// with no capacity test). Left: the base's loops keep i 32-bit (`lea r14d, [rbx+1]; movsxd rax, ebx`,
// the count tested `test r12d; je`) and the block hoisted and spilled to [rbp-0xd8] (frame 0xb8 for
// this build's 0xa8, the canary in r15 for r12); here i is widened to 64 bits. Lead: the base reads
// the block and the count once because FUN_00a7cc90 (func_00a83430.cpp) is in its module and leaves the
// arrays uncaptured; with its body the plain loop (`for (unsigned i = 0; i < numbers.size(); ++i)`,
// numbers.at(i), the key i + 1: unsigned i stays 32-bit, at(int) gives the movsxd) is the form to
// measure against this text's local count and block.
int FUN_00336820(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    if (condor->isAreaInfoEnable != 1 || !condor->Ai2AreaInformation.get())
        return 0;
    const Skeleton0148a5e0 skeleton = {condor->model()};
    if (!skeleton.model)
        return 0;
    const s16 index = skeleton.jointIndex(D_57ce080);
    if (index >= skeleton.model->joints.size())
        return 0;
    Joint0148a5e0 *joint = skeleton.model->joints.at(index);
    Array01343a80<float> upperRight;
    Array01343a80<float> upperLeft;
    Array01343a80<float> centerRight;
    Array01343a80<float> centerLeft;
    bool failed = true;
    if (joint) {
        Object016b2468 *information = condor->Ai2AreaInformation.get();
        upperRight.removeAll();
        upperLeft.removeAll();
        centerRight.removeAll();
        centerLeft.removeAll();
        if (information->areas().size() != 0 &&
            information->areas().at(1)->FUN_00a7cc90(&joint->position(), &upperRight, &upperLeft) &&
            information->areas().at(0)->FUN_00a7cc90(&joint->position(), &centerRight,
                                                     &centerLeft)) {
            FUN_00d91880(state, 0, 0);
            setNumbers(state, "UpperRight", upperRight);
            setNumbers(state, "UpperLeft", upperLeft);
            setNumbers(state, "CenterRight", centerRight);
            setNumbers(state, "CenterLeft", centerLeft);
            failed = false;
        }
    }
    return failed ? 0 : 1;
}
