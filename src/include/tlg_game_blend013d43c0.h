/* Game-region types of FUN_013d43c0 and its copies FUN_013dee70 and
 * FUN_0147ac80 (all names derived). */
#ifndef TLG_GAME_BLEND013D43C0_H
#define TLG_GAME_BLEND013D43C0_H

#include "tlg_game_vector00fdab40.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived name: the rotation between two by a weight (591 bytes: by the
 * rotations' dot product and its arc cosine), written through its first
 * argument (an unaligned store, nothing returned). Its body is not written. */
void FUN_00f6ee70(Vector4Loop *out, const Vector4Loop *from, const Vector4Loop *to, float weight);

inline float clampUnit013d43c0(float value)
{
    return value < 0.0f ? 0.0f : (value < 1.0f ? value : 1.0f);
}

/* The eased weight of a time between 0 and 1: half of one minus the cosine
 * of the time's half turn, held between 0 and 1. */
inline float easedWeight013d43c0(float time)
{
    return clampUnit013d43c0((1.0f - cosf(3.1415927f * time)) * 0.5f);
}

/* A value kept with the one it leaves from. */
template <typename T> struct Blend013d43c0 {
    T start;   /* +0x0 */
    T current; /* +sizeof(T) */
};

/* A value moved from one toward another by a weight. */
inline float lerp013d43c0(float from, float to, float weight)
{
    return from + (to - from) * weight;
}

inline Vector4Loop lerp013d43c0(const Vector4Loop &from, const Vector4Loop &to, float weight)
{
    Vector4Loop r;
    for (int i = 0; i < 4; ++i)
        r.v[i] = from.v[i] + (to.v[i] - from.v[i]) * weight;
    return r;
}

/* The current value is the start moved toward a target by a weight. */
template <typename T>
inline const T &blendTo013d43c0(T &current, const T &start, const T &target, float weight)
{
    current = lerp013d43c0(start, target, weight);
    return current;
}

/* The current rotation is the one between the start and a target by a
 * weight. The target comes first: its address is formed before the record
 * is read (the callers keep the result's pointer in a register across the
 * first two calls and the target's rotation address in the frame). */
inline const Vector4Loop &rotateTo013d43c0(const Vector4Loop &target, Vector4Loop &current,
                                           const Vector4Loop &start, float weight)
{
    Vector4Loop rotation;
    FUN_00f6ee70(&rotation, &start, &target, weight);
    current = rotation;
    return current;
}

/* The record the blends are kept in. */
struct Record013d43c0 {
    u8 unknown0[0x60];
    Blend013d43c0<Vector4Loop> rotation; /* +0x60 */
    u8 unknown80[0x20];
    Blend013d43c0<Vector4Loop> first; /* +0xa0 */
    u8 unknownC0[0x20];
    Blend013d43c0<Vector4Loop> second; /* +0xe0 */
    u8 unknown100[0x8];
    Blend013d43c0<float> scalar; /* +0x108 */
};

struct Holder013d43c0 {
    u8 unknown0[0x8];
    Record013d43c0 **records; /* +0x8 */

    Record013d43c0 *record() const
    {
        return *records;
    }
};

/* The values the record's blends move toward. */
struct Target013d43c0 {
    u8 unknown0[0x30];
    Vector4Loop rotation; /* +0x30 */
    u8 unknown40[0x10];
    Vector4Loop first; /* +0x50 */
    u8 unknown60[0x10];
    Vector4Loop second; /* +0x70 */
    u8 unknown80[0x4];
    float scalar; /* +0x84 */
};

struct Result013d43c0 {
    Vector4Loop rotation; /* +0x0 */
    Vector4Loop first;    /* +0x10 */
    Vector4Loop second;   /* +0x20 */
    float scalar;         /* +0x30 */
};

/* Each of the holder's first record's four blends is moved toward the
 * target's value by the eased weight of the time, and the result takes the
 * four current values. */
template <typename Holder>
inline void blendRecord013d43c0(Result013d43c0 *result, const Target013d43c0 *target,
                                Holder *holder, const float &time)
{
    result->rotation =
        rotateTo013d43c0(target->rotation, holder->record()->rotation.current,
                         holder->record()->rotation.start, easedWeight013d43c0(time));
    result->first = blendTo013d43c0(holder->record()->first.current, holder->record()->first.start,
                                    target->first, easedWeight013d43c0(time));
    result->second =
        blendTo013d43c0(holder->record()->second.current, holder->record()->second.start,
                        target->second, easedWeight013d43c0(time));
    result->scalar =
        blendTo013d43c0(holder->record()->scalar.current, holder->record()->scalar.start,
                        target->scalar, easedWeight013d43c0(time));
}

#endif
