/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_command003e4440.h"
#include "tlg_hks.h"
#include "tlg_math.h"

/* derived names throughout: a script C function: reads four places or
 * directions, nine floats and six ints; measures over the level (x and
 * z) how far the target and the caller stand from a centre and the angle
 * between the way to the target and a direction; pushes the difference of
 * the two distances, the angle, and for each of two ranges (an angle and two
 * distances) whether the difference lies in it. Returns 4 */
// NONMATCHING: 2224 bytes for 2227, 344 of 426 instructions in place, 412 of 425 in the base's order with registers and
// frame masked: the nineteen reads and all from 0xa7aebc on are the base's. The base makes two of the three choices'
// answers ahead of the first jump (0xa7ad29, 0xa7ad2e), scales each lane of the way to the target ahead of the product
// (0xa7ada0, 0xa7ada5) and keeps the own distance's three choices behind the kind's jump (0xa7aded to 0xa7ae11)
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
    const bool isTargetUsed = flag5 != 0;
    const bool isTargetMeasured = flag6 != 0;
    const bool isTargetDistanceGiven = flag8 != 0;
    const bool isOwnDistanceGiven = flag10 != 0;
    const bool isOwnMeasured = flag11 != 0;
    const float dx = target.x - centre.x;
    const float dz = target.z - centre.z;
    const float lengthSquared = dx * dx + dz * dz;
    const float scale = lengthSquared + -1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;

    float away; /* the distance given, or measured (0xa7ad27 to 0xa7ad84) */
    if (isTargetUsed && !isTargetMeasured && isTargetDistanceGiven) {
        away = targetDistance;
    } else {
        const float x = centre.x - target.x;
        const float z = centre.z - target.z;
        away = sqrtf(x * x + z * z);
    }
    const float ownX = centre.x - position.x;
    const float ownZ = centre.z - position.z;
    float own = sqrtf(ownX * ownX + ownZ * ownZ);
    if (kind >= 3 && !isOwnMeasured && isTargetUsed &&
        isOwnDistanceGiven) /* 0xa7ada9, 0xa7adf3 to 0xa7ae0f */
        own = ownDistance;

    const float cosine = dx * scale * facing.x + dz * scale * facing.z;
    /* kept to [-1, 1] where it stands (0xa7ae39 to 0xa7ae4d), then by the
     * arc cosine's own bounds (0xa7ae55 to 0xa7ae72), as in FUN_00333940 */
    float clamped = cosine;
    if (clamped > 1.0f)
        clamped = 1.0f;
    else if (clamped < -1.0f)
        clamped = -1.0f;
    const float angle =
        acosf(clamped < -1.0f ? -1.0f : (clamped < 1.0f ? clamped : 1.0f)) * 57.295776f;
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
