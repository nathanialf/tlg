/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

void FUN_01166900(Float4A *point, const Float4A *a, const Float4A *b); /* derived name */

/* derived names: a joint between two ends held at their reaches. The ends a
 * and b are reachA and reachB apart at most (less 1e-5): further apart than
 * that the joint is the point itself; otherwise the point is moved off the
 * line a-b, at its projection on that line, along the point's offset from it,
 * by half the two reaches' sines against the line (the cosines from the
 * line's direction against a-to-point and point-to-b). Called three times by
 * FUN_01152ef0. The point and the result are unaligned (`vmovups` for the
 * copy), a and b aligned (FUN_01166900 copies them with `vmovaps`). */
// NONMATCHING: 91/197, same size (872) (round 2094C). a's lanes now read before b's (the copy of a
// first: 0x1445b51..0x1445b68 equal). Next: after the early return the base reads the point's
// lanes x, y, z (0x1445be1..) and interleaves b - point with point - a; the build reads z first
// and pairs the squares of point - a before b - point; then the spill choices follow
void FUN_01445b30(Float4 *out, const Float4A *a, const Float4 *point, const Float4A *b,
                  float reachA, float reachB) /* derived name */
{
    const Float4A start(*a); /* derived name */
    const float lineX = b->x - start.x;
    const float lineY = b->y - start.y;
    const float lineZ = b->z - start.z;
    const float length = sqrtf(lineX * lineX + lineY * lineY + lineZ * lineZ);
    if (length > reachA - 1e-5f + reachB) {
        *out = *point;
        return;
    }
    const float toX = point->x - start.x;
    const float toY = point->y - start.y;
    const float toZ = point->z - start.z;
    const float toInverse = 1.0f / sqrtf(toX * toX + toY * toY + toZ * toZ);
    const float fromX = b->x - point->x;
    const float fromY = b->y - point->y;
    const float fromZ = b->z - point->z;
    const float fromInverse = 1.0f / sqrtf(fromX * fromX + fromY * fromY + fromZ * fromZ);
    const float inverse = 1.0f / length;
    const float directionX = inverse * lineX;
    const float directionY = inverse * lineY;
    const float directionZ = inverse * lineZ;
    const float cosA = (directionX * toX + directionY * toY + directionZ * toZ) * toInverse;
    const float cosB = (directionX * fromX + directionY * fromY + directionZ * fromZ) * fromInverse;
    float sinSquaredA = 1.0f - cosA * cosA;
    if (sinSquaredA < 0.0f) {
        sinSquaredA = 0.0f;
    }
    float sinSquaredB = 1.0f - cosB * cosB;
    if (sinSquaredB < 0.0f) {
        sinSquaredB = 0.0f;
    }
    const float height = (reachA * sqrtf(sinSquaredA) + reachB * sqrtf(sinSquaredB)) * 0.5f;

    Float4A foot(point->x, point->y, point->z, point->w);
    FUN_01166900(&foot, a, b);
    const float offsetX = point->x - foot.x;
    const float offsetY = point->y - foot.y;
    const float offsetZ = point->z - foot.z;
    const float offset = sqrtf(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ);
    float normalX = 0.0f;
    float normalY = 0.0f;
    float normalZ = 0.0f;
    if (offset >= 1e-10f) {
        const float offsetInverse = 1.0f / offset;
        normalX = offsetInverse * offsetX;
        normalY = offsetInverse * offsetY;
        normalZ = offsetInverse * offsetZ;
    }
    *out = Float4(foot.x + normalX * height, foot.y + normalY * height, foot.z + normalZ * height,
                  foot.w);
}
