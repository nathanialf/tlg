/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a point steered on the ground plane (x and z; y from the
 * point, w from the start): the point `to` is projected onto the segment
 * from `from` along the direction (x, y, z) as far as that vector's length
 * and the point's distance; on the side `left` picks (the turn's sign,
 * negative for it) the projection is moved toward the point by 0.75, on the
 * other it is moved away by 0.75 unless the point is that far off already,
 * when the point is the answer. Its one caller FUN_004b2270 (four calls,
 * `mov ecx, 1` before the second) is not traced. */
// NONMATCHING: 496 bytes against 499 (2 compiles): the scalar math matches the base's order through both lengths, then the SLP vectoriser pairs the x and z lanes (`vinsertps; vmovsldup; vmulps` for the along vector, the projection and the offset) where the base keeps every lane scalar; the seed is likely a compare's operand pair (the clamp's `t > 0` or the turn's sign, SLPVectorizer's tryToVectorizePair from a CmpInst), the next lead the source form that leaves that pair unprofitable.
void FUN_004b4a60(Float4 *out, const Float4 &to, const Float4 &from, float x, float y, float z,
                  bool left) /* derived name */
{
    const float dx = to.x - from.x;
    const float dz = to.z - from.z;
    const float distanceSquared = dx * dx + dz * dz;
    const float distance = sqrtf(distanceSquared);
    const float inverse = 1.0f / sqrtf(distanceSquared);
    const float directionX = dx * inverse;
    const float directionZ = dz * inverse;
    const float lengthSquared = x * x + y * y + z * z;
    const float length = sqrtf(lengthSquared);
    const float scale = 1.0f / sqrtf(lengthSquared);
    const float alongX = x * scale;
    const float alongZ = z * scale;
    float t = alongX * directionX + alongZ * directionZ;
    t = t > 0.0f ? t : 0.0f;
    t = t < 1.0f ? t : 1.0f;
    t *= distance;
    t = t < length ? t : length;
    float px = t * alongX + from.x;
    float pz = t * alongZ + from.z;
    const float turn = alongX * directionZ - alongZ * directionX;
    const bool inside = left ? turn < 0.0f : turn > 0.0f;
    const float ex = to.x - px;
    const float ez = to.z - pz;
    if (inside) {
        const float step = 1.0f / sqrtf(ex * ex + ez * ez);
        px += ex * 0.75f * step;
        pz += ez * 0.75f * step;
    } else {
        const float offset = sqrtf(ez * ez + ex * ex);
        if (offset >= 0.75f) {
            *out = to;
            return;
        }
        const float step = 1.0f / offset;
        px -= ex * 0.75f * step;
        pz -= ez * 0.75f * step;
    }
    out->x = px;
    out->z = pz;
    out->w = from.w;
    out->y = to.y;
}
