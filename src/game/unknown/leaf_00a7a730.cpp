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
// NONMATCHING: 2215 bytes for 2227, 264 of 426 instructions in place: the nineteen reads and every place in the frame are
// the base's; the base loads the five flags together ahead of the tests (0xa7acaa to 0xa7acc3), scales each lane of the way
// to the target ahead of the product (0xa7ada0, 0xa7ada5), adds 0xaedbe6fe where this adds -1e-10f (0xa7acf5), and asks the
// ranges the other way about (0xa7aee4 to 0xa7aef3)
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
    const float dx = target.x - centre.x;
    const float dz = target.z - centre.z;
    const float lengthSquared = dx * dx + dz * dz;
    const float scale = lengthSquared + -1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;

    float away; /* the distance given, or measured (0xa7ad27 to 0xa7ad84) */
    if (flag5 && !flag6 && flag8) {
        away = targetDistance;
    } else {
        const float x = centre.x - target.x;
        const float z = centre.z - target.z;
        away = sqrtf(x * x + z * z);
    }
    const float ownX = centre.x - position.x;
    const float ownZ = centre.z - position.z;
    float own = sqrtf(ownX * ownX + ownZ * ownZ);
    if (kind >= 3 && !flag11 && flag5 && flag10) /* 0xa7ada9, 0xa7adf3 to 0xa7ae0f */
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
        if (own > 0.0f && least < 0.0f)
            isInFirst = gap >= least && gap <= own;
        else
            isInFirst = gap >= least && gap <= firstMost - radius;
    }
    bool isInSecond = false;
    if (angle <= secondAngle * 0.5f) {
        const float least = secondLeast - radius;
        if (least < 0.0f && secondMost - own > 0.0f)
            isInSecond = gap >= least && gap <= secondMost - own;
        else
            isInSecond = gap >= least && gap <= secondMost - radius;
    }
    pushNumber(state, gap);
    pushNumber(state, angle);
    pushBoolean(state, isInFirst);
    pushBoolean(state, isInSecond);
    return 4;
}
