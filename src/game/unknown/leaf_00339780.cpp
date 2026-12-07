/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_condor0031e070.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* derived names: the condor as this function reads it: its scene node at
 * +0x28 (Object01343880's), the member that holds its model at +0xc0 and
 * the names of its trunk's joints at +0x6a0 */
class Condor00339780 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Object016b85e0 *node28; /* +0x28 */
    u8 unknown30[0x90];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
    u8 unknownc8[0x5d8];
    Array05943280<Name> trunk; /* +0x6a0 */
};

/* the script C function "CondorGetTrunkPoints" (FUN_002212a0 registers it):
 * for a condor (first argument), pushes a table of the positions of its
 * trunk's joints by their number from 1, each at the height of the condor's
 * scene node; returns 1, or 0 without a condor */
// NONMATCHING: 135/139 at the base's 539 bytes in a mini with func_00503fb0.cpp, joints.cpp and
// leaf_00c8a940.cpp (FUN_00c8aa70's body: the point's address does not escape, so the joint's y is
// a dead store; single-unit it stays): the base copies the joint's x, z and w a load and a store
// each (a lane-by-lane copy, Float4A's copy constructor's order), the build loads the three then
// stores them (the four-float constructor's arguments). Round 1257E, 3 compiles.
int FUN_00339780(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Condor00339780 *condor = static_cast<Condor00339780 *>(object);
    Object016b85e0 *node = condor->node28;
    const Skeleton0148a5e0 skeleton = condor->skeleton;
    FUN_00d91880(state, 0, 0);
    const unsigned count = condor->trunk.size();
    for (unsigned i = 0; i < count;) {
        Joint0148a5e0 *joint = skeleton.model->joints.at(skeleton.jointIndex(condor->trunk.at(i)));
        const Float4 &position = joint->position();
        Float4A point(position.x, position.y, position.z, position.w);
        point.y = node->unknown120.y;
        i++;
        pushInteger(state, i);
        FUN_00c8aa70(state, &point);
        setTable(state);
    }
    return 1;
}
