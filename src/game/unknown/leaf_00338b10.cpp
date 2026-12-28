/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>
#include "tlg_game_command003e4440.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_segment002a4840.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"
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
                skeleton.model->joints.at(skeleton.jointIndex(condor->bodyBoneNames.at(i))).get();
            ++i;
            Joint0148a5e0 *to =
                skeleton.model->joints.at(skeleton.jointIndex(condor->bodyBoneNames.at(i))).get();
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

/* derived name (as tlg_game_mover0059d4e0.h declares it): a point turned by
 * a rotation */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q);

/* derived names: a script C function beside FUN_00338b10: of the condor
 * its first argument holds (of the type D_57cc6c8 points to) with a model,
 * the bone (of "bodyBoneNames", each found in the model by
 * name) nearest the point its second argument gives: pushes the bone's name
 * and the point's offset from the bone turned by the bone's inverse
 * rotation (+0x140 with x, y and z negated, 0x339171), returns 2; else
 * returns 0 */
// NONMATCHING: 61/197 in a mini with src/game/joints.cpp and func_00503fb0.cpp, 884 bytes for 872
// (rounds 1852C and 1854C, 4 compiles): every block and the loop's body are the base's (the lookup in
// line, the distance as sqrtf's rsqrt form, `cmovb` for the found bone). The counter compared for
// inequality (`i != size()`, round 1854C) gives the base's `cmp eax, r10d; jne` at the latch
// (0x3390dc). Left: the nearest distance's `vminss` stays in a block of its own at the loop's head,
// entered by a `jmp` from the preheader, where the base has it in the latch right after the `vucomiss`;
// the preheader's FLT_MAX load is before the point's z here. Tried: an int counter (no `movsxd` per
// pass), no explicit test of the empty list (no change). Lead: what keeps the min's select in the
// latch (the distance not live across the back edge).
int FUN_00338eb0(lua_State *state) /* derived name */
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
    const Skeleton0148a5e0 skeleton = {condor->model()};
    if (!skeleton.model)
        return 0;
    float nearest = FLT_MAX;
    Joint0148a5e0 *found = 0;
    for (unsigned i = 0; i != condor->bodyBoneNames.size(); ++i) {
        Joint0148a5e0 *joint =
            skeleton.model->joints.at(skeleton.jointIndex(condor->bodyBoneNames.at(i))).get();
        const float dx = joint->unknown120.x - point.x;
        const float dy = joint->unknown120.y - point.y;
        const float dz = joint->unknown120.z - point.z;
        const float distance = sqrtf(dx * dx + dy * dy + dz * dz);
        if (distance < nearest) {
            nearest = distance;
            found = joint;
        }
    }
    if (!found)
        return 0;
    const Float4A offset(point.x - found->unknown120.x, point.y - found->unknown120.y,
                         point.z - found->unknown120.z, point.w);
    const Float4A inverse(-found->unknown140.xyzw.x, -found->unknown140.xyzw.y,
                          -found->unknown140.xyzw.z, found->unknown140.xyzw.w);
    Float4A turned;
    FUN_01343bb0(&turned, offset, inverse);
    pushString(state, found->name.string());
    FUN_00c8aa70(state, &turned);
    return 2;
}
