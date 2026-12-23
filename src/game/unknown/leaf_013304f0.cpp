/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_curve00517a50.h"
#include "tlg_game_path01405660.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived name: the squared length of the first three lanes */
static inline float lengthSquared(const Float4A &v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

/* derived name: the direction half way between two, as long as `length`, w the direction's (0x13307c3 to
 * 0x13308ce at the stretch's first key, 0x13308db to 0x1330a09 at its second) */
static inline Float4A tangentBetween(const Float4A &neighbour, const Float4A &direction,
                                     float length)
{
    const Float4A sum = direction + neighbour * unitScale(lengthSquared(neighbour));
    return sum * length * unitScale(lengthSquared(sum));
}

/* derived name: a tangent made no longer than the limit (0x1330bab, 0x1330c15) */
static inline void limitLength(Float4A &tangent, float limit)
{
    const float squared = lengthSquared(tangent);
    if (squared > limit * limit) {
        const float scale = 1.0f / sqrtf(squared);
        tangent.x = tangent.x * limit * scale;
        tangent.y = tangent.y * limit * scale;
        tangent.z = tangent.z * limit * scale;
    }
}

/* derived names: the path's key at a time from 0 to 1. Between two keys the point lies on the line
 * from one to the other; `smooth` puts it on the cubic curve through the keys, whose tangent at a
 * key halves the angle between the two stretches that meet there (at an end of the path it
 * mirrors the other one's), or, where the curve is 1 or more away, 1 from the line towards it.
 * The up vector goes from the first key's to the last one's over the whole path. */
// NONMATCHING: 2301 bytes for 2375, 42/514 in place (rounds 2314F to 2324F; 306 of 512 with registers and frame offsets
// masked). Left: the base builds `along` whole and stores it so (0x1330717, 0x1330723), here its lanes stay scalars; and it
// keeps the first tangent in its slot to the end, y and z through addresses joined at 0x1330b32 (0x1330abc, 0x1330b2a),
// where here both tangents are chosen lane by lane (this build's unit stage has no such join). The last key's tangent is
// ((to - (tangent + from)) - from) + to there (0x1330ac4 to 0x1330af8), here folded to 2 * to - 2 * from - tangent.
void FUN_013304f0(const Path01405660 *path, Key013304f0 *key, float time,
                  int smooth) /* derived name */
{
    if (!key)
        return;
    const int last = path->keyCount - 1;
    if (last <= 0) {
        key->position = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        key->up = Float4A(0.0f, 1.0f, 0.0f, 1.0f);
        return;
    }
    if (time <= 0.0f) {
        const Key013304f0 &first = path->keys[0];
        key->unknown0 = first.unknown0;
        key->position = first.position;
        key->up = first.up;
        key->endTime = first.endTime;
        return;
    }
    if (time >= 1.0f) {
        const Key013304f0 &end = path->keys[last];
        key->unknown0 = end.unknown0;
        key->position = end.position;
        key->up = end.up;
        key->endTime = end.endTime;
        return;
    }

    float startTime = 0.0f;
    int i;
    for (i = 0; i < last; ++i) {
        const float endTime = path->keys[i].endTime;
        if (time < endTime) {
            const float t = (time - startTime) / (endTime - startTime);
            const Float4A &a = path->keys[i].position;
            const Float4A &b = path->keys[i + 1].position;
            key->position = a * (1.0f - t) + b * t;
            if (smooth) {
                const Key013304f0 *keys = path->keys;
                const int lastKey = path->keyCount - 1;
                const float limit = path->tangentLimit;
                const float tangentScale = path->tangentScale;
                const Float4A &from = keys[i].position;
                const Float4A &to = keys[i + 1].position;
                const Float4A along = to - from;
                Float4A fromTangent = along;
                Float4A toTangent = along;
                Float4A direction = along;
                float length = 0.0f;
                if (i > 0 || i + 1 < lastKey) {
                    const float squared = lengthSquared(along);
                    length = sqrtf(squared);
                    const float scale = squared - 1e-5f * 1e-5f > 0.0f ? 1.0f / length : 0.0f;
                    direction = along * scale;
                }
                if (i > 0)
                    fromTangent = tangentBetween(from - keys[i - 1].position, direction, length);
                if (i + 1 < lastKey) {
                    toTangent = tangentBetween(keys[i + 2].position - to, direction, length);
                    if (i <= 0)
                        fromTangent = to - toTangent - from + (to - from);
                } else if (i > 0) {
                    toTangent = Float4A(to.x - (from.x + fromTangent.x) + (to.x - from.x),
                                        to.y - (from.y + fromTangent.y) + (to.y - from.y),
                                        to.z - (from.z + fromTangent.z) + (to.z - from.z), from.w);
                }

                const Float4A wholeFrom = fromTangent;
                const Float4A wholeTo = toTangent;
                fromTangent.x *= tangentScale;
                fromTangent.y *= tangentScale;
                fromTangent.z *= tangentScale;
                toTangent.x *= tangentScale;
                toTangent.y *= tangentScale;
                toTangent.z *= tangentScale;
                if (limit > 0.0f) {
                    limitLength(fromTangent, limit);
                    limitLength(toTangent, limit);
                }
                if (i <= 0)
                    fromTangent = wholeFrom;
                if (i + 1 >= lastKey)
                    toTangent = wholeTo;

                Float4 point;
                Float4 tangent;
                Curve00517a50::FUN_00517a50(&point, &tangent, from, to, fromTangent, toTangent, t);
                const Float4A offset(point.x - key->position.x, point.y - key->position.y,
                                     point.z - key->position.z, point.w);
                const float squared = lengthSquared(offset);
                if (squared >= 1.0f) {
                    const float scale = unitScale(squared);
                    key->position = offset * scale + key->position;
                } else {
                    key->position = point;
                }
            }
            break;
        }
        startTime = endTime;
    }
    if (i >= last)
        key->position = path->keys[last].position;

    const Float4A &firstUp = path->keys[0].up;
    const Float4A &lastUp = path->keys[path->keyCount - 1].up;
    key->up = firstUp * (1.0f - time) + lastUp * time;
}
