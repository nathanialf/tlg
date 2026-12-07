/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_readlock.h"

/* derived names: a key of the track below, 12 bytes: how it blends to the
 * next (FUN_013a0850 tests 2 and 1), the index of its value, the indices of
 * its two tangents (+0x68 rows) and its time */
struct Key013a0700 { /* derived name */
    u16 kind;
    u16 value;      /* +0x2 */
    u16 tangentIn;  /* +0x4 */
    u16 tangentOut; /* +0x6 */
    float time;     /* +0x8 */
};

/* derived names: a track of 16-byte values, sampled either through its keys
 * or, with none, by frame at a rate; read under the reader lock at +0x4c.
 * Its two callers are in FUN_00bffb10. */
struct Track013a0700 { /* derived name */
    u8 unknown0[0x28];
    const Key013a0700 *keys; /* +0x28 */
    unsigned keyCount;       /* +0x30 */
    u8 unknown34[0xc];
    float rate;               /* +0x40 */
    float length;             /* +0x44 */
    unsigned cursor;          /* +0x48: the key the last search ended on */
    ReadLock01331c10 readers; /* +0x4c */
    const Float4 *values;     /* +0x50 */
    unsigned valueCount;      /* +0x58 */
    u8 unknown5c[0xc];
    const Float4 *tangents; /* +0x68 */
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

/* derived names: the value between a key and the next at a time: a cubic
 * Hermite blend of the two values and the tangents between them (kind 2:
 * the key's outgoing tangent, the next one's incoming, whose w the result
 * keeps), a straight blend of the values (kind 1: the key's w kept), or the
 * key's value as it is */
// NONMATCHING: 433 bytes for 429 (round 1521E, 4 compiles): the arms' order (the straight blend written
// first, cookbook 15100), the value's index read before the test and every product and sum of the Hermite
// arm are the base's. Left: the schedule of the Hermite arm's loads (the base reads the values' and
// tangents' blocks and the next value's index before the next key's time, and each tangent's index at its
// first product; here the times first and the indices together) and with it the registers, and the z and w
// stores the base shares between the two blends (tail-merged).
void FUN_013a0850(Float4 *out, const Track013a0700 *track, const Key013a0700 *key,
                  const Key013a0700 *next, float t) /* derived name */
{
    const unsigned from = key->value;
    const unsigned kind = key->kind;
    if (kind == 1) {
        const float s = (t - key->time) / (next->time - key->time);
        const Float4 &p0 = track->values[from];
        const Float4 &p1 = track->values[next->value];
        out->x = (p1.x - p0.x) * s + p0.x;
        out->y = (p1.y - p0.y) * s + p0.y;
        out->z = (p1.z - p0.z) * s + p0.z;
        out->w = p0.w;
    } else if (kind == 2) {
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
    } else {
        *out = track->values[from];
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
void FUN_013a0700(Float4 *out, Track013a0700 *track, float t) /* derived name */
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
            const Key013a0700 *keys = track->keys;
            if (!(t > 0.0f) || count == 1) {
                index = keys[0].value;
            } else if (t >= track->length) {
                index = keys[count - 1].value;
            } else {
                unsigned cursor = track->cursor;
                const Key013a0700 *key = &keys[cursor % count];
                if (!(t >= key->time)) {
                    cursor = 0;
                    key = keys;
                    track->cursor = 0;
                }
                const Key013a0700 *next = key + 1;
                const Key013a0700 *end = keys + count;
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
