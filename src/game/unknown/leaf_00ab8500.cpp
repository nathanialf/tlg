/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: a script C function beside "Ai2EvalPathCurv"
 * (leaf_00ab87b0.cpp; no caller, no registration traced): reads its first
 * argument as an object through FUN_00c8c290; when it is a path (the type
 * D_57dad78 points to), reads the second and third as numbers, a length and
 * a radius, and walks the path's points from the current one (+0x270) while
 * the steps walked (+0x14 of each) stay short of the length less six times
 * the path's +0x338: a point whose circle through its neighbours
 * (FUN_0051f6a0) is no wider than the radius counts as a bend, more than
 * two points after a bend that are not start the count again, and more than
 * five bends in a run are found. Pushes a table of "found" (1 or 0) and
 * returns 1; 0 without a path. */
// NONMATCHING: (mini with func_00503fb0.cpp, leaf_0051f6a0.cpp and leaf_00c8d380.cpp, where isKindOf is inlined and the radius is kept out of the loop as the base keeps it) the frame is 0x10 larger and the state is spilled to -0xb8 before the third reader; the loop's bend test is if-converted (`sete; setb; or; cmove` with the counters' update as selects) where the base branches to two copies of the `cmp r14d, 1; sbb r12d, -1` arm; the path is in r12 for the base's r14. The readers, the walk's limit, the table of "found" are the base's.
int FUN_00ab8500(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57dad78))
        return 0;
    Object016ab1d8 *path = static_cast<Object016ab1d8 *>(object);
    float length;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d380(&second, &length);
    float maxRadius;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8d380(&third, &maxRadius);
    int found = 0;
    if (PathPoint0051b980 *point = path->unknown270) {
        const float limit = path->Interval * -6.0f + length;
        float walked = 0.0f;
        unsigned bends = 0;
        unsigned straight = 0;
        for (; point; point = static_cast<PathPoint0051b980 *>(point->next0)) {
            float radius;
            if (FUN_0051f6a0(&radius, point, 0) && maxRadius >= radius) {
                ++bends;
                straight = 0;
            } else if (bends) {
                ++straight;
            }
            if (straight > 2) {
                bends = 0;
                straight = 0;
            }
            if (bends > 5) {
                found = 1;
                break;
            }
            if (walked >= limit)
                break;
            walked += point->step14;
        }
    }
    FUN_00d91880(state, 0, 0);
    pushString(state, "found");
    pushNumber(state, float(found));
    setTable(state);
    return 1;
}
