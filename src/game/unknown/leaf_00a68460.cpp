/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clamp.h"
#include "tlg_game_contactnearest0020c570.h"
#include "tlg_math.h"

/* derived name: where two segments cross seen from above (x and z): the
 * place on each and its ratio along it, -0.5 at the one end and 0.5 at the
 * other. An end the two share is the place itself. Nothing when the two lie
 * in one line, when both ends of one are on the same side of the other, or
 * when one is wholly before or behind the other along it. */
// NONMATCHING: 2128 bytes for 2199; the base's blocks in the base's order, but the registers and the frame are not its: the base reads
// each z ahead of its x at the start (0xa68482 to 0xa68490) and has the second pair's upper bound at rbp-0x14 (0xa68bdf), ours at rbp-0x18
int FUN_00a68460(Float4A *places, float *ratios, const Float4A &first, const Float4A &second,
                 const Vector013685a0 &start, const Vector013685a0 &end)
{
    const float middleX = (first.x + second.x) * 0.5f;
    const float middleZ = (first.z + second.z) * 0.5f;
    const float normalX = second.z - first.z;
    const float normalZ = first.x - second.x;
    const float offset = middleX * normalX + middleZ * normalZ;
    const float startSide = start.x * normalX + start.z * normalZ - offset;
    const float endSide = end.x * normalX + end.z * normalZ - offset;
    if (startSide == 0.0f && endSide == 0.0f)
        return 0;

    const float otherMiddleX = (start.x + end.x) * 0.5f;
    const float otherMiddleZ = (start.z + end.z) * 0.5f;
    const float otherNormalX = end.z - start.z;
    const float otherNormalZ = start.x - end.x;
    const float otherOffset = otherMiddleX * otherNormalX + otherMiddleZ * otherNormalZ;
    const float firstSide = first.x * otherNormalX + first.z * otherNormalZ - otherOffset;
    const float secondSide = second.x * otherNormalX + second.z * otherNormalZ - otherOffset;
    if (firstSide == 0.0f && secondSide == 0.0f)
        return 0;

    Float4A along; /* from the first to the second, the second's w with it (0xa68632) */
    along.set(second.x - first.x, second.y - first.y, second.z - first.z, second.w);
    Float4A other; /* from the start to the end, the end's w with it (0xa68641) */
    other.set(end.x - start.x, end.y - start.y, end.z - start.z, end.w);
    if (first.x == start.x && first.y == start.y && first.z == start.z) {
        ratios[0] = -0.5f;
        ratios[1] = -0.5f;
        places[0] = first;
        places[1] = start;
        return 1;
    }
    if (first.x == end.x && first.y == end.y && first.z == end.z) {
        ratios[0] = -0.5f;
        ratios[1] = 0.5f;
        places[0] = first;
        places[1] = end;
        return 1;
    }
    if (second.x == start.x && second.y == start.y && second.z == start.z) {
        ratios[0] = 0.5f;
        ratios[1] = -0.5f;
        places[0] = second;
        places[1] = start;
        return 1;
    }
    if (second.x == end.x && second.y == end.y && second.z == end.z) {
        ratios[0] = 0.5f;
        ratios[1] = 0.5f;
        places[0] = second;
        places[1] = end;
        return 1;
    }

    if (startSide * endSide > 0.0f)
        return 0;
    if (firstSide * secondSide > 0.0f)
        return 0;

    const float firstStartX = start.x - first.x;
    const float firstStartY = start.y - first.y;
    const float firstStartZ = start.z - first.z;
    const float firstEndX = end.x - first.x;
    const float firstEndY = end.y - first.y;
    const float firstEndZ = end.z - first.z;
    if (firstStartX * along.x + firstStartY * along.y + firstStartZ * along.z < 0.0f &&
        firstEndX * along.x + firstEndY * along.y + firstEndZ * along.z < 0.0f)
        return 0;
    const float secondStartX = start.x - second.x;
    const float secondStartY = start.y - second.y;
    const float secondStartZ = start.z - second.z;
    const float secondEndX = end.x - second.x;
    const float secondEndY = end.y - second.y;
    const float secondEndZ = end.z - second.z;
    if (secondStartX * along.x + secondStartY * along.y + secondStartZ * along.z > 0.0f &&
        secondEndX * along.x + secondEndY * along.y + secondEndZ * along.z > 0.0f)
        return 0;

    if (-firstStartX * other.x - firstStartY * other.y - firstStartZ * other.z < 0.0f &&
        -secondStartX * other.x - secondStartY * other.y - secondStartZ * other.z < 0.0f)
        return 0;
    if (-firstEndX * other.x - firstEndY * other.y - firstEndZ * other.z > 0.0f &&
        -secondEndX * other.x - secondEndY * other.y - secondEndZ * other.z > 0.0f)
        return 0;

    const float middleY = (first.y + second.y) * 0.5f;
    const float inverse = 1.0f / (along.x * along.x + along.y * along.y + along.z * along.z);
    const float startRatio =
        clampTo(((start.x - middleX) * along.x + (start.y - middleY) * along.y +
                 (start.z - middleZ) * along.z) *
                    inverse,
                -0.5f, 0.5f);
    const float endRatio = clampTo(
        ((end.x - middleX) * along.x + (end.y - middleY) * along.y + (end.z - middleZ) * along.z) *
            inverse,
        -0.5f, 0.5f);
    const float otherMiddleY = (start.y + end.y) * 0.5f;
    const float otherInverse = 1.0f / (other.x * other.x + other.y * other.y + other.z * other.z);
    const float firstRatio =
        clampTo(((first.x - otherMiddleX) * other.x + (first.y - otherMiddleY) * other.y +
                 (first.z - otherMiddleZ) * other.z) *
                    otherInverse,
                -0.5f, 0.5f);
    const float secondRatio =
        clampTo(((second.x - otherMiddleX) * other.x + (second.y - otherMiddleY) * other.y +
                 (second.z - otherMiddleZ) * other.z) *
                    otherInverse,
                -0.5f, 0.5f);

    float low = startRatio;
    float high = startRatio;
    if (endRatio > startRatio)
        high = endRatio;
    else
        low = endRatio;
    float otherLow = firstRatio;
    float otherHigh = firstRatio;
    if (secondRatio > firstRatio)
        otherHigh = secondRatio;
    else
        otherLow = secondRatio;
    const float ratio =
        clampTo((firstSide + secondSide) / (firstSide - secondSide) * 0.5f, low, high);
    ratios[0] = ratio;
    ratios[1] = clampTo((startSide + endSide) / (startSide - endSide) * 0.5f, otherLow, otherHigh);
    places[0].set(along.x * ratio + middleX, along.y * ratio + middleY, along.z * ratio + middleZ,
                  along.w);
    places[1].set(other.x * ratios[1] + otherMiddleX, other.y * ratios[1] + otherMiddleY,
                  other.z * ratios[1] + otherMiddleZ, other.w);
    return 1;
}
