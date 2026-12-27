/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_command003e4440.h"
#include "tlg_game_direction.h"
#include "tlg_game_heading.h"
#include "tlg_game_object016b2430.h"
#include "tlg_game_object016b2930.h"
#include "tlg_game_request00912740.h"
#include "tlg_hks.h"
#include "tlg_math.h"

/* derived names throughout: a script C function: reads four places or
 * directions, nine floats and six ints; measures over the level (x and
 * z) how far the target and the caller stand from a centre and the angle
 * between the way to the target and a direction; pushes the difference of
 * the two distances, the angle, and for each of two ranges (an angle and two
 * distances) whether the difference lies in it. Returns 4 */
// NONMATCHING: 2217 bytes for 2227, 266 of 426 instructions in place, 419 of 425 in the base's order with registers and
// frame masked. One place is left: the base makes the target's use and its distance one value (sete, sete, or) behind
// the measured flag's own jump (0xa7ad27 to 0xa7ad37), where this has three jumps; every place behind it is moved by
// those ten bytes
int FUN_00a7a730(lua_State *state)
{
    Float4A position;
    ArgumentReader00c8c290 positionReader(state);
    FUN_00c8edb0(&positionReader, &position);
    Float4A centre;
    ArgumentReader00c8c290 centreReader(state, 1);
    FUN_00c8edb0(&centreReader, &centre);
    Float4A facing;
    ArgumentReader00c8c290 facingReader(state, 2);
    FUN_00c8edb0(&facingReader, &facing);
    float radius;
    ArgumentReader00c8c290 radiusReader(state, 3);
    FUN_00c8d380(&radiusReader, &radius);
    Float4A target;
    ArgumentReader00c8c290 targetReader(state, 4);
    FUN_00c8edb0(&targetReader, &target);
    int flag5;
    ArgumentReader00c8c290 flag5Reader(state, 5);
    FUN_00c8c570(&flag5Reader, &flag5, 0);
    int flag6;
    ArgumentReader00c8c290 flag6Reader(state, 6);
    FUN_00c8c570(&flag6Reader, &flag6, 0);
    float targetDistance;
    ArgumentReader00c8c290 targetDistanceReader(state, 7);
    FUN_00c8d380(&targetDistanceReader, &targetDistance);
    int flag8;
    ArgumentReader00c8c290 flag8Reader(state, 8);
    FUN_00c8c570(&flag8Reader, &flag8, 0);
    int kind;
    ArgumentReader00c8c290 kindReader(state, 9);
    FUN_00c8c570(&kindReader, &kind, 0);
    int flag10;
    ArgumentReader00c8c290 flag10Reader(state, 10);
    FUN_00c8c570(&flag10Reader, &flag10, 0);
    int flag11;
    ArgumentReader00c8c290 flag11Reader(state, 11);
    FUN_00c8c570(&flag11Reader, &flag11, 0);
    float ownDistance;
    ArgumentReader00c8c290 ownDistanceReader(state, 12);
    FUN_00c8d380(&ownDistanceReader, &ownDistance);
    float firstAngle;
    ArgumentReader00c8c290 firstAngleReader(state, 13);
    FUN_00c8d380(&firstAngleReader, &firstAngle);
    float firstLeast;
    ArgumentReader00c8c290 firstLeastReader(state, 14);
    FUN_00c8d380(&firstLeastReader, &firstLeast);
    float firstMost;
    ArgumentReader00c8c290 firstMostReader(state, 15);
    FUN_00c8d380(&firstMostReader, &firstMost);
    float secondAngle;
    ArgumentReader00c8c290 secondAngleReader(state, 16);
    FUN_00c8d380(&secondAngleReader, &secondAngle);
    float secondLeast;
    ArgumentReader00c8c290 secondLeastReader(state, 17);
    FUN_00c8d380(&secondLeastReader, &secondLeast);
    float secondMost;
    ArgumentReader00c8c290 secondMostReader(state, 18);
    FUN_00c8d380(&secondMostReader, &secondMost);

    centre.y = target.y; /* 0xa7acca */
    /* the five choices, taken together ahead of the first test (0xa7acaa to 0xa7acc3) */
    const bool isTargetUnused = flag5 == 0;
    const bool isTargetMeasured = flag6 != 0;
    const bool isTargetDistanceMissing = flag8 == 0;
    const bool isOwnDistanceMissing = flag10 == 0;
    const bool isOwnMeasured = flag11 != 0;
    const Float4A way = levelDirection(target - centre); /* 0xa7ace0 to 0xa7ad23, 0xa7ada0 */

    /* a distance is measured for a target not in use: asked behind the scale (0xa7ad29,
     * 0xa7ad2e, 0xa7ad35), and for the caller behind its kind (0xa7adf3, 0xa7ae04) */
    const bool isTargetAsked = isTargetUnused || isTargetDistanceMissing;
    float away; /* the distance given, or measured (0xa7ad27 to 0xa7ad84) */
    if (!(isTargetMeasured || isTargetAsked)) {
        away = targetDistance;
    } else {
        const float x = centre.x - target.x;
        const float z = centre.z - target.z;
        away = sqrtf(x * x + z * z);
    }
    const float ownX = centre.x - position.x;
    const float ownZ = centre.z - position.z;
    float own = sqrtf(ownX * ownX + ownZ * ownZ);
    if (kind >= 3) { /* 0xa7ada9, 0xa7aded */
        const bool isOwnAsked = isTargetUnused || isOwnDistanceMissing;
        if (!(isOwnMeasured || isOwnAsked)) /* 0xa7adf3 to 0xa7ae0f */
            own = ownDistance;
    }

    const float angle = degreesBetweenXYZ(facing, way); /* 0xa7ae15 to 0xa7ae93 */
    const float gap = away - own;

    bool isInFirst = false;
    if (angle <= firstAngle * 0.5f + 3.0f) {
        const float least = firstLeast - radius;
        /* out of the range below its least or above its most (0xa7aee0 to 0xa7aef3, 0xa7aefd,
         * 0xa7af14), else in it */
        if (own > 0.0f && least < 0.0f) {
            if (!(least > gap || gap > own))
                isInFirst = true;
        } else {
            if (!(least > gap || gap > firstMost - radius))
                isInFirst = true;
        }
    }
    bool isInSecond = false;
    if (angle <= secondAngle * 0.5f) {
        const float least = secondLeast - radius;
        /* the most is read ahead of both arms (0xa7af45), less the own distance for the one
         * (0xa7af5b) and less the radius for the other (0xa7af76) */
        const float mostPastOwn = secondMost - own;
        if (least < 0.0f && mostPastOwn > 0.0f) {
            if (!(least > gap || gap > mostPastOwn))
                isInSecond = true;
        } else {
            if (!(least > gap || gap > secondMost - radius))
                isInSecond = true;
        }
    }
    pushNumber(state, gap);
    pushNumber(state, angle);
    pushBoolean(state, isInFirst);
    pushBoolean(state, isInSecond);
    return 4;
}

extern const Float4Data FLOAT4_ZERO; /* derived name: float4_points.cpp */

/* derived name; its note stands at the declaration. Its unit is a derived placing: no
 * byte known names the file it was defined in */
void Object016b2430::weighRays(const Object016b2930 *holder, float *weights,
                               const Member013455b0 *members)
{
    if (!holder || !weights || !members || unknowne8 != 1)
        return;
    unknowne0 = 0;
    Mesh00912740 *mesh = holder->navmesh.get();
    if (mesh) {
        Object0134a810 &down = memberf0;
        _mm_store_ps(&down.unknown10.x, unknown50.vector());
        down.unknown20 = Float4A(0.0f, 10.0f, 0.0f, 1.0f);
        down.unknown30 = 0;
        down.unknown38 = 0;
        down.unknown3c = 0.0f;
        down.unknown40 = 1;
        down.unknown44 = 0;
        reinterpret_cast<Float4A &>(down.hit) = FLOAT4_ZERO; /* one aligned store (0xa7bf63) */
        down.areaId = 0;
        down.vectors.removeAll();
        down.unknown60 = 0;
        FUN_00912740(mesh, &down);
        if (down.unknown44 == 1 && down.hit.x == unknown50.x && down.hit.z == unknown50.z)
            unknowne0 = 1;
    }
    for (unsigned i = 0; i < unknown28; ++i) {
        weights[i] = unknown24;
        if (unknowne0 != 1)
            continue;
        Object016c7368 &segment = member180;
        segment.unknown10 = members[i].rotation0;
        segment.unknown20 = members[i].rotation10;
        segment.unknown30 = 0;
        segment.unknown38 = 0;
        segment.unknown50 = 0;
        segment.unknown54 = 0.0f;
        segment.found = 0;
        segment.hitTime = 0.0f;
        segment.hitNormal.set(0.0f, 0.0f, 0.0f, 0.0f);
        segment.unknown70 = 0;
        segment.unknown90 = 0;
        FUN_00912740(mesh, &segment);
        float found;
        if (segment.found)
            found = segment.hitTime;
        else if (segment.unknown70 && segment.unknown90)
            found = 1.0f;
        else
            found = 0.0f;
        weights[i] *= found;
    }
    unknowne8 = 1;
}
