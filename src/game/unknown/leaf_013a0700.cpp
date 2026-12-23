/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_object016d0300.h"
#include "tlg_game_readlock.h"
#include "tlg_game_vector.h"
#include "tlg_game_vector00fdab40.h"

/* derived names: a track of 16-byte values, sampled either through its keys
 * or, with none, by frame at a rate; read under the reader lock at +0x4c.
 * Its two callers are in FUN_00bffb10. The curves the types register as
 * "CurveDataVec4" (four floats) and "CurveDataQuat" (a rotation) are two
 * classes with these fields at the same places ("points", "fps", "maxTime",
 * "values", "tangents"; tlg_game_object016d0300.h). */
template <class T> struct Track013a0700 { /* derived name */
    u8 unknown0[0x28];
    const CurveKey016d0300 *keys; /* +0x28 */
    unsigned keyCount;            /* +0x30 */
    u8 unknown34[0xc];
    float rate;               /* +0x40 */
    float length;             /* +0x44 */
    unsigned cursor;          /* +0x48: the key the last search ended on */
    ReadLock01331c10 readers; /* +0x4c */
    const T *values;          /* +0x50 */
    unsigned valueCount;      /* +0x58 */
    u8 unknown5c[0xc];
    const T *tangents; /* +0x68 */
};

/* derived name: the reader lock held for a scope: taken through the lock,
 * given back by an atomic decrement of its count */
class ReadScope01331c10 /* derived name */
{
  public:
    explicit ReadScope01331c10(ReadLock01331c10 *held) : lock(held)
    {
        FUN_01331c10(lock);
    }

    ~ReadScope01331c10()
    {
        __sync_fetch_and_sub(&lock->count, 1);
    }

  private:
    ReadLock01331c10 *lock;
};

/* derived name: the float curve's value between a key and the next at a
 * time: along a straight line (kind 1), along the cubic Hermite spline of
 * the two values and the tangents between them (kind 2: the key's outgoing
 * tangent, the next one's incoming), or the key's value as it is. In line in
 * FUN_01331a00, its one caller. */
float Object016d0338::blendKeys(const CurveKey016d0300 *key, const CurveKey016d0300 *next,
                                float time) const
{
    const unsigned from = key->value;
    switch (key->kind) {
    case 1: {
        const float s = (time - key->time) / (next->time - key->time);
        return (1.0f - s) * values.at(from) + s * values.at(next->value);
    }
    case 2: {
        const float s = (time - key->time) / (next->time - key->time);
        const float s2 = s * s;
        const float s3 = s2 * s;
        const float h11 = s3 - s2;
        const float h01 = s2 + s2 - s3 - h11;
        const float h00 = 1.0f - h01;
        const float h10 = h11 - s2 + s;
        return h00 * values.at(from) + h01 * values.at(next->value) +
               h10 * tangents.at(key->tangentOut) + h11 * tangents.at(next->tangentIn);
    }
    default:
        return values.at(from);
    }
}

/* derived names: the value between a key and the next at a time: a cubic
 * Hermite blend of the two values and the tangents between them (kind 2:
 * the key's outgoing tangent, the next one's incoming, whose w the result
 * keeps), a straight blend of the values (kind 1: the key's w kept), or the
 * key's value as it is */
// NONMATCHING: 430 bytes for 429 (round 2146S: a switch over the kind, as the base's second test shows, `cmp eax,
// 1` with no `movzx` before it at 0x13a095b; 433 with an if chain, round 1521E, 4 compiles): the arms' order (the
// straight blend written first), the value's index read before the test and every product and sum of the Hermite
// arm are the base's. Left: the schedule of the Hermite arm's loads (the base reads the values' and
// tangents' blocks and the next value's index before the next key's time, and each tangent's index at its
// first product; here the times first and the indices together) and with it the registers, and the z and w
// stores the base shares between the two blends (tail-merged).
void FUN_013a0850(Float4 *out, const Track013a0700<Float4> *track, const CurveKey016d0300 *key,
                  const CurveKey016d0300 *next, float t) /* derived name */
{
    const unsigned from = key->value;
    switch (key->kind) {
    case 1: {
        const float s = (t - key->time) / (next->time - key->time);
        const Float4 &p0 = track->values[from];
        const Float4 &p1 = track->values[next->value];
        out->x = (p1.x - p0.x) * s + p0.x;
        out->y = (p1.y - p0.y) * s + p0.y;
        out->z = (p1.z - p0.z) * s + p0.z;
        out->w = p0.w;
        break;
    }
    case 2: {
        const Float4 *values = track->values;
        const Float4 *tangents = track->tangents;
        const Float4 &p0 = values[from];
        const Float4 &p1 = values[next->value];
        const float dt = t - key->time;
        const float inverse = 1.0f / (next->time - key->time);
        const float s = dt * inverse;
        const float s2 = s * s;
        const float a = s2 - s;
        const float h01 = (dt * (2.0f * inverse) - s2 - a) * s;
        const float h10 = (a - s) * s + s;
        const float h11 = a * s;
        const float h00 = 1.0f - h01;
        const Float4 &t0 = tangents[key->tangentOut];
        const Float4 &t1 = tangents[next->tangentIn];
        out->x = (h10 * t0.x + h01 * p1.x) + (h00 * p0.x + h11 * t1.x);
        out->y = (h10 * t0.y + h01 * p1.y) + (h00 * p0.y + h11 * t1.y);
        out->z = (h10 * t0.z + h01 * p1.z) + (h00 * p0.z + h11 * t1.z);
        out->w = t1.w;
        break;
    }
    default:
        *out = track->values[from];
        break;
    }
}

/* derived names: the track's value at a time: the identity (w 1) when it
 * holds none; by frame when it has no keys (the length set from the frame
 * count and the rate); else the first or the last key's value outside the
 * keys' span, or the blend from the key found by a forward search from the
 * last one. */
// NONMATCHING: 342 bytes against 326 (round 1192S, four compiles): the index select, the search and the call arm are
// the base's; left: the identity's store stays in its arm (the base loads the constant and joins the values' one
// `vmovups [r14]`), the two key loads are tail-merged (`add rcx, 2; jmp; movzx [rcx]` against the base's own
// `movzx eax, [rdi + 2]` in each arm), keys and count swap rcx and rdi, and the frame arm's zero is made late.
void FUN_013a0700(Float4 *out, Track013a0700<Float4> *track, float t) /* derived name */
{
    ReadScope01331c10 scope(&track->readers);
    if (track->valueCount == 0) {
        *out = Float4(0.0f, 0.0f, 0.0f, 1.0f);
    } else {
        const unsigned count = track->keyCount;
        s64 index;
        if (count == 0) {
            const float rate = track->rate;
            const unsigned frames = track->valueCount;
            track->length = (float)frames / rate;
            const float frame = rate * t;
            const float last = (float)(frames - 1);
            const int nearest = (unsigned)((frame < last ? frame : last) + 0.5f);
            index = frame >= 0.0f ? nearest : 0;
        } else {
            const CurveKey016d0300 *keys = track->keys;
            if (!(t > 0.0f) || count == 1) {
                index = keys[0].value;
            } else if (t >= track->length) {
                index = keys[count - 1].value;
            } else {
                unsigned cursor = track->cursor;
                const CurveKey016d0300 *key = &keys[cursor % count];
                if (!(t >= key->time)) {
                    cursor = 0;
                    key = keys;
                    track->cursor = 0;
                }
                const CurveKey016d0300 *next = key + 1;
                const CurveKey016d0300 *end = keys + count;
                while (next < end && t > next->time) {
                    track->cursor = ++cursor;
                    ++next;
                }
                FUN_013a0850(out, track, next - 1, next, t);
                return;
            }
        }
        *out = track->values[index];
    }
}

/* derived names: `from` (held in the vector register) turned toward `to` by
 * the weight along the straight line, `to` negated first when the dot product
 * is negative, then made unit length: tlg_game_vector.h's nlerp but for the
 * rotation given when the blend is too short to scale, the identity's four
 * floats as one constant (`vmovaps xmm0, [0x1543200]` at 0x13a0cb0) where the
 * other files read their VECTOR_W */
static inline Vector4Loop nlerpOrIdentity(const Vector4 &from, const Vector4Loop &to,
                                          float weight) /* derived name */
{
    Vector4Loop target(to[0], to[1], to[2], to[3]);
    if (lane(from.v, 0) * target[0] + lane(from.v, 1) * target[1] + lane(from.v, 2) * target[2] +
            lane(from.v, 3) * target[3] <
        0.0f)
        target = Vector4Loop(-target[0], -target[1], -target[2], -target[3]);
    const Vector4Loop r(lane(from.v, 0) + (target[0] - lane(from.v, 0)) * weight,
                        lane(from.v, 1) + (target[1] - lane(from.v, 1)) * weight,
                        lane(from.v, 2) + (target[2] - lane(from.v, 2)) * weight,
                        lane(from.v, 3) + (target[3] - lane(from.v, 3)) * weight);
    const float length2 = dotLanes(r, r);
    if (length2 > VECTOR_EPSILON_SQ_VALUE) {
        const float scale = 1.0f / sqrtf(length2);
        return Vector4Loop(r[0] * scale, r[1] * scale, r[2] * scale, r[3] * scale);
    }
    return Vector4Loop(0.0f, 0.0f, 0.0f, 1.0f);
}

/* derived name: tlg_game_vector.h's slerp over that nlerp: along the arc when
 * the two are more than a little apart */
static inline Vector4Loop slerpOrIdentity(const Vector4Loop &from, const Vector4Loop &to,
                                          float weight) /* derived name */
{
    const Vector4 source(from);
    const Vector4 end(to);
    const Vec4 negated = -end.v;
    const float d = dot4(end.v, source.v);
    Vector4Loop target(lane(end.v, 0), lane(end.v, 1), lane(end.v, 2), lane(end.v, 3));
    if (d < 0.0f)
        target.set(lane(negated, 0), lane(negated, 1), lane(negated, 2), lane(negated, 3));
    const float cosine = fabsf(d);
    if (cosine >= 0.95f)
        return nlerpOrIdentity(source, target, weight);
    const float angle = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f));
    const float sine = sqrtf(1.0f - cosine * cosine);
    const float a = sinf((1.0f - weight) * angle) / sine;
    const float b = sinf(weight * angle) / sine;
    return Vector4Loop(from.vector()[0] * a + target[0] * b, from.vector()[1] * a + target[1] * b,
                       from.vector()[2] * a + target[2] * b, from.vector()[3] * a + target[3] * b);
}

/* derived name: the rotation between two by the weight along the cubic their
 * tangents give, each step a blend along the arc (0x13a0cd0; not written) */
void FUN_013a0cd0(Vector4Loop *out, const Vector4Loop *from, const Vector4Loop *fromTangent,
                  const Vector4Loop *toTangent, const Vector4Loop *to, float weight);

/* derived name: FUN_013a0850 over the rotations of a "CurveDataQuat": between
 * a key and the next at a time, along the cubic (kind 2: the key's outgoing
 * tangent, the next one's incoming), along the arc (kind 1), or the key's
 * rotation as it is. The weight is worked out first in both (0x13a0a1a: the two
 * times read before the indices). Its caller is FUN_00bffb10 (0xc01c51). */
void FUN_013a0a00(Vector4Loop *out, const Track013a0700<Vector4Loop> *track,
                  const CurveKey016d0300 *key, const CurveKey016d0300 *next,
                  float t) /* derived name */
{
    const unsigned from = key->value;
    switch (key->kind) {
    case 1: {
        const float weight = (t - key->time) / (next->time - key->time);
        const Vector4Loop r =
            slerpOrIdentity(track->values[from], track->values[next->value], weight);
        out->set(r[0], r[1], r[2], r[3]);
        break;
    }
    case 2: {
        const float weight = (t - key->time) / (next->time - key->time);
        FUN_013a0cd0(out, &track->values[from], &track->tangents[key->tangentOut],
                     &track->tangents[next->tangentIn], &track->values[next->value], weight);
        break;
    }
    default: {
        const Vector4Loop &value = track->values[from];
        out->set(value[0], value[1], value[2], value[3]);
        break;
    }
    }
}
