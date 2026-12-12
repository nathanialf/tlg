/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>
#include "tlg_game_command003e4440.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_segment002a4840.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_math.h"

/* derived names: a script function of a condor (the first argument) and a
 * point (the second): of the segments between the joints its
 * "bodyBoneNames" name, each to the next, the one nearest to the point;
 * pushes "LEFT" when the point lies to the left of it on the ground (the
 * cross product of x and z above 0), else "RIGHT" (also with no model or
 * fewer than two joints); returns 1, or 0 without a condor. The C
 * function's own name is unknown. */
// NONMATCHING: 35/241 for the base's 209 in a mini with src/game/joints.cpp and func_00503fb0.cpp, 1103 bytes
// against 926 (round 1773E: one single-unit compile, one mini). The reads, the lookups and the calls are the base's.
// Left: the base keeps the nearest segment as two 16-byte vectors across the loop, (from.x, from.z) and (to.z, to.x)
// (`vinsertps` at 0x338dd1 / 0x338dec, `vmovaps [rbp-0xc0]` / `[rbp-0xd0]`), and works the cross product on them
// (`vpermilps 0xe1; vsubps; vsubps; vmulps; vmovshdup; vsubss`, 0x338e26 to 0x338e58): the SLP vectoriser's tree
// rooted at the two products. This build's IR holds the same scalars (four float phis, two products of
// differences) and the tree is not taken: by SLPVectorizer's costs the three vector operations save 3 and the
// four gathers and the root's extract cost 5. What made the base's tree cheaper is open (no compile was spent on a
// guess); the four scalars on the frame and the block order after them follow from it.
int FUN_00338b10(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    Float4A point;
    ArgumentReader00c8c290 pointReader(state, 1);
    FUN_00c8edb0(&pointReader, &point);
    Float4A start(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A end(0.0f, 0.0f, 0.0f, 0.0f);
    const Skeleton0148a5e0 skeleton = {condor->model()};
    if (skeleton.model && condor->bodyBoneNames.size() >= 2) {
        float nearest = FLT_MAX;
        for (int i = 0; i < condor->bodyBoneNames.size() - 1;) {
            Joint0148a5e0 *from =
                skeleton.model->joints.at(skeleton.jointIndex(condor->bodyBoneNames.at(i)));
            ++i;
            Joint0148a5e0 *to =
                skeleton.model->joints.at(skeleton.jointIndex(condor->bodyBoneNames.at(i)));
            Float4A hit;
            const float distance = FUN_002a4840(point, from->unknown120, to->unknown120, &hit);
            if (distance < nearest) {
                nearest = distance;
                start = from->unknown120;
                end = to->unknown120;
            }
        }
    }
    if ((point.x - start.x) * (end.z - start.z) - (point.z - start.z) * (end.x - start.x) > 0.0f)
        pushString(state, "LEFT");
    else
        pushString(state, "RIGHT");
    return 1;
}
