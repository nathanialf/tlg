/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_path01405660.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: two vectors' difference, their sum and a vector scaled, w the left operand's, for
 * both four-float types (the path's own vectors are four-byte aligned, `vmovdqu` at 0x1405725); the
 * left operand is read in place and the right one taken by value: in `start + (end - start) * t` the
 * start's lanes are read before the end's (0x140569b, 0x14056ab, 0x14056bb; 0x1405732 to 0x140575a in
 * front of 0x140576e) and once more for the sum, which leaves the start on the left (0x14056e9).
 * Measured on FUN_01405660: both operands in place (tlg_game_direction.h) leave the base at
 * 0x14056a3, both by value (leaf_01210b70.cpp) at 0x14056e9, each with the product on the left. */
template <typename T> static inline T operator-(const T &a, T b)
{
    return T(a.x - b.x, a.y - b.y, a.z - b.z, a.w);
}

template <typename T> static inline T operator+(const T &a, T b)
{
    return T(a.x + b.x, a.y + b.y, a.z + b.z, a.w);
}

template <typename T> static inline T operator*(const T &a, float scale)
{
    return T(a.x * scale, a.y * scale, a.z * scale, a.w);
}

/* derived names: the point at `t` of the cubic Bezier curve from `from` to `to` whose inner control
 * points are a third of each end's tangent away (the first tangent added at `from`, the second taken
 * off at `to`), and the curve's derivative there; each sum's w is `from`'s (0x517a60, 0x517bac).
 * `static`: the base's callers hand on the three lanes read of each tangent in registers (0x517a6d to
 * 0x517a8f; 0x1330cac to 0x1330cdf, 0x14057de to 0x1405816) from vectors they hold whole, which this
 * compiler does for a function local at the link alone. FUN_0112bcd0 calls it too (not written). */
// NONMATCHING: 461 bytes for 489, 2/104 (rounds 2316F to 2322F): every value, the operand sides and the order of the sums are
// the base's; the allocation is not: the base copies t to xmm9 (0x517a58) and spills five values (toTangent's x and y
// scaled at 0x517a85 and 0x517a98, two sums' terms, the second control point's x), this build two. The allocator takes
// a range longer than 32 instructions first (RegAllocGreedy.cpp:544); fromTangent's scaled lanes are 31 long here. With
// the control points stated ahead of t2 (33 by count, not dumped) the five spills and t's copy come (484 bytes, 6/104), but
// t2 and t3 stand behind them; with all seven weights ahead of both sums t2 and t3 stand first and the spills are others (479, 7/104).
static void FUN_00517a50(Float4 *point, Float4 *tangent, const Float4A &from, const Float4A &to,
                         const Float4A &fromTangent, const Float4A &toTangent,
                         float t) /* derived name */
{
    const float t2 = t * t;
    const float t3 = t2 * t;
    const Float4A first = from + fromTangent * 0.3333f;
    const Float4A second = to - toTangent * 0.3333f;

    const float b0 = -t3 + 3.0f * t2 - 3.0f * t + 1.0f;
    const float b1 = 3.0f * t3 - 6.0f * t2 + 3.0f * t;
    const float b2 = -3.0f * t3 + 3.0f * t2;
    *point = from * b0 + first * b1 + second * b2 + to * t3;

    const float d0 = -3.0f * t2 + 6.0f * t - 3.0f;
    const float d1 = 9.0f * t2 - 12.0f * t + 3.0f;
    const float d2 = -9.0f * t2 + 6.0f * t;
    const float d3 = 3.0f * t2;
    *tangent = from * d0 + first * d1 + second * d2 + to * d3;
}

/* derived name: what makes a vector of this squared length a unit one, 0 when it is within 1e-5 */
static inline float unitScale(float lengthSquared)
{
    return lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
}

/* derived name: the squared length of the first three lanes */
static inline float lengthSquared(const Float4A &v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

/* derived name: from one point to another, with the second one's w */
static inline Float4A difference(const Float4A &to, const Float4A &from)
{
    return Float4A(to.x - from.x, to.y - from.y, to.z - from.z, to.w);
}

/* derived name: the direction half way between two, as long as `length` (0x13307c3 to 0x13308b6
 * at the stretch's first key, 0x13308db to 0x1330a0f at its second) */
static inline Float4A tangentBetween(const Float4A &neighbour, const Float4A &direction,
                                     float length, float w)
{
    const float scale = unitScale(lengthSquared(neighbour));
    const Float4A sum(scale * neighbour.x + direction.x, scale * neighbour.y + direction.y,
                      scale * neighbour.z + direction.z, w);
    const float unit = unitScale(lengthSquared(sum));
    return Float4A(sum.x * length * unit, sum.y * length * unit, sum.z * length * unit, w);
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
// NONMATCHING: 2250 bytes for 2375, 45/514 in place (rounds 2314F and 2316F): the entry, the key copies, the search, the
// straight point, the call and the form of each normalisation are the base's; the base builds `along` whole and keeps the
// first tangent in its slot to the end (0x1330723, 0x1330cac, 0x1330c91), where this is all scalars.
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
            key->position = Float4A(a.x * (1.0f - t) + b.x * t, a.y * (1.0f - t) + b.y * t,
                                    a.z * (1.0f - t) + b.z * t, a.w);
            if (smooth) {
                const Key013304f0 *keys = path->keys;
                const int lastKey = path->keyCount - 1;
                const float limit = path->tangentLimit;
                const float tangentScale = path->tangentScale;
                const Float4A &from = keys[i].position;
                const Float4A &to = keys[i + 1].position;
                const Float4A along = difference(to, from);
                Float4A fromTangent = along;
                Float4A toTangent = along;
                Float4A direction = along;
                float length = 0.0f;
                if (i > 0 || i + 1 < lastKey) {
                    const float squared = lengthSquared(along);
                    length = sqrtf(squared);
                    const float scale = squared - 1e-5f * 1e-5f > 0.0f ? 1.0f / length : 0.0f;
                    direction.x = scale * along.x;
                    direction.y = scale * along.y;
                    direction.z = scale * along.z;
                }
                if (i > 0)
                    fromTangent = tangentBetween(difference(from, keys[i - 1].position), direction,
                                                 length, along.w);
                if (i + 1 < lastKey) {
                    toTangent = tangentBetween(difference(keys[i + 2].position, to), direction,
                                               length, along.w);
                    if (i <= 0)
                        fromTangent = Float4A(to.x - toTangent.x - from.x + (to.x - from.x),
                                              to.y - toTangent.y - from.y + (to.y - from.y),
                                              to.z - toTangent.z - from.z + (to.z - from.z), to.w);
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
                FUN_00517a50(&point, &tangent, from, to, fromTangent, toTangent, t);
                const Float4A offset(point.x - key->position.x, point.y - key->position.y,
                                     point.z - key->position.z, point.w);
                const float squared = lengthSquared(offset);
                if (squared >= 1.0f) {
                    const float scale = unitScale(squared);
                    key->position = Float4A(key->position.x + scale * offset.x,
                                            key->position.y + scale * offset.y,
                                            key->position.z + scale * offset.z, offset.w);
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
    key->up = Float4A(firstUp.x * (1.0f - time) + lastUp.x * time,
                      firstUp.y * (1.0f - time) + lastUp.y * time,
                      firstUp.z * (1.0f - time) + lastUp.z * time, firstUp.w);
}

/* derived name: a direction made of unit length in place, its w kept */
static inline void normalize(Float4 &v)
{
    v = v * unitScale(v.x * v.x + v.y * v.y + v.z * v.z);
}

/* derived names: the path at `t`: the point between its start and end, the
 * track's value there, the offset of the curve's point from the point
 * between its two ends, and the curve's direction made unit length (scale 0
 * for a length within 1e-5). That it stands in this file is not shown by the
 * base: its constants (0x14dd09c) lie among those of FUN_010a9970 and
 * FUN_010abee0, FUN_00517a50's (0x14d60b8) among the path's. */
void FUN_01405660(Path01405660 *path, Float4A *value, Float4 *point, Float4 *offset,
                  Float4 *direction, float t) /* derived name */
{
    *point = path->start + (path->end - path->start) * t;
    Key013304f0 key;
    FUN_013304f0(path, &key, t, 1);
    *value = key.position;

    const Float4A from(path->from);
    const Float4A to(path->end);
    const Float4A middle = from + (to - from) * t;
    Float4 curve;
    FUN_00517a50(&curve, direction, from, to, path->fromTangent, path->toTangent, t);
    *offset = Float4(curve.x - middle.x, curve.y - middle.y, curve.z - middle.z, curve.w);
    normalize(*direction);
}
