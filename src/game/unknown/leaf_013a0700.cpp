/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_clamp.h"
#include "tlg_game_object016d0300.h"
#include "tlg_game_readlock.h"
#include "tlg_game_vector.h"
#include "tlg_game_vector00fdab40.h"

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

/* derived name: a vector's x, y and z scaled, its w kept */
static inline Float4 operator*(float scale, const Float4 &v)
{
    return Float4(scale * v.x, scale * v.y, scale * v.z, v.w);
}

/* derived name: a sum with a vector scaled added to it, each of x, y and z
 * multiplied and added in turn; its w is the vector's (FUN_013a0850: a
 * tangent's product added before the next lane's is made, 0x13a08f4 to
 * 0x13a08fe and 0x13a0918 to 0x13a092a) */
static inline Float4 plusScaled(const Float4 &sum, float scale, const Float4 &v)
{
    return Float4(sum.x + scale * v.x, sum.y + scale * v.y, sum.z + scale * v.z, v.w);
}

/* derived name: the four floats' value between a key and the next at a time,
 * as Object016d0338::blendKeys gives the float's: along the cubic Hermite
 * spline of the two values and the tangents between them (kind 2; w is the
 * incoming tangent's, 0x13a0938), along a straight line (kind 1; w is the
 * key's, 0x13a09c3), or the key's value as it is */
void Object016d0488::FUN_013a0850(Float4 *out, const Object016d0488 *curve,
                                  const CurveKey016d0300 *key, const CurveKey016d0300 *next,
                                  float time)
{
    const unsigned from = key->value;
    switch (key->kind) {
    case 1: {
        const float s = (time - key->time) / (next->time - key->time);
        const Float4 &p0 = curve->values.at(from).unaligned();
        /* the next key's value, read whole, moved back toward this one's
         * lane by lane (its x, y and z in registers of their own before the
         * first of p0's is read: 0x13a0993, 0x13a0999, 0x13a09a3) */
        Float4 value = curve->values.at(next->value).unaligned();
        value.x = (value.x - p0.x) * s + p0.x;
        value.y = (value.y - p0.y) * s + p0.y;
        value.z = (value.z - p0.z) * s + p0.z;
        value.w = p0.w;
        *out = value;
        break;
    }
    case 2: {
        const float s = (time - key->time) / (next->time - key->time);
        const float s2 = s * s;
        const float s3 = s2 * s;
        const float h11 = s3 - s2;
        const float h01 = s2 + s2 - s3 - h11;
        const float h00 = 1.0f - h01;
        const float h10 = h11 - s2 + s;
        Float4 sum = h00 * curve->values.at(from).unaligned();
        sum = plusScaled(sum, h01, curve->values.at(next->value).unaligned());
        sum = plusScaled(sum, h10, curve->tangents.at(key->tangentOut).unaligned());
        *out = plusScaled(sum, h11, curve->tangents.at(next->tangentIn).unaligned());
        break;
    }
    default:
        *out = curve->values.at(from).unaligned();
        break;
    }
}

/* derived name: the curve's value at a time, read under its reader count, as
 * Object016d0338::FUN_01331a00 gives the float's: 0, 0, 0, 1 when it holds
 * none; a curve with no keys holds a value per step of its fps, the nearest
 * one given, and its last time is worked out here; one with keys gives the
 * first or the last key's value outside their span, else the blend from the
 * key found by a walk from the one the last reading ended at, which the blend
 * writes to the result itself (0x13a0839; the other values share the one
 * store at 0x13a07f2) */
void Object016d0488::FUN_013a0700(Float4 *out, Object016d0488 *curve, float time)
{
    ReadScope01331c10 scope(&curve->readers);
    Float4 value(0.0f, 0.0f, 0.0f, 1.0f);
    if (curve->values.size() != 0) {
        if (curve->points.size() != 0) {
            const CurveKey016d0300 *keys = curve->points.begin();
            if (time <= 0.0f || curve->points.size() == 1) {
                value = curve->values.at(keys[0].value).unaligned();
            } else if (time >= curve->maxTime) {
                value = curve->values.at(keys[curve->points.size() - 1].value).unaligned();
            } else {
                const CurveKey016d0300 *key = &keys[curve->cursor % curve->points.size()];
                if (time < key->time) {
                    curve->cursor = 0;
                    key = keys;
                }
                const CurveKey016d0300 *end = keys + curve->points.size();
                const CurveKey016d0300 *next = key + 1;
                while (next < end && time > next->time) {
                    ++curve->cursor;
                    ++next;
                }
                FUN_013a0850(out, curve, next - 1, next, time);
                return;
            }
        } else {
            curve->maxTime = curve->values.size() / curve->fps;
            const float position = curve->fps * time;
            const float last = curve->values.size() - 1;
            const int index = unsigned(clampTo(position, 0.0f, last) + 0.5f);
            value = curve->values.at(index).unaligned();
        }
    }
    *out = value;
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
void Object016d04f8::FUN_013a0a00(Vector4Loop *out, const Object016d04f8 *curve,
                                  const CurveKey016d0300 *key, const CurveKey016d0300 *next,
                                  float time)
{
    const unsigned from = key->value;
    switch (key->kind) {
    case 1: {
        const float weight = (time - key->time) / (next->time - key->time);
        const Vector4Loop r =
            slerpOrIdentity(curve->values.at(from), curve->values.at(next->value), weight);
        out->set(r[0], r[1], r[2], r[3]);
        break;
    }
    case 2: {
        const float weight = (time - key->time) / (next->time - key->time);
        FUN_013a0cd0(out, &curve->values.at(from), &curve->tangents.at(key->tangentOut),
                     &curve->tangents.at(next->tangentIn), &curve->values.at(next->value), weight);
        break;
    }
    default: {
        const Vector4Loop &value = curve->values.at(from);
        out->set(value[0], value[1], value[2], value[3]);
        break;
    }
    }
}
