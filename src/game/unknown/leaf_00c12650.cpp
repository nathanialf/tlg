/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>
#include "tlg_game_name.h"
#include "tlg_game_readlock.h"

/* derived names: a key of a track: its frame at +0x2c, its name at +0x34
 * ("tm_0" to "tm_7" mark the eight times) */
struct Key00c12650 { /* derived name */
    u8 unknown0[0x2c];
    unsigned frame; /* +0x2c */
    u8 unknown30[4];
    Name name; /* +0x34 */
};

/* derived names: FUN_00586470's track: its lock at +0x50 and its keys at
 * +0x70 (the count at +0x78) */
struct Track00c12650 { /* derived name */
    u8 unknown0[0x50];
    ReadLock01331c10 lock; /* +0x50 */
    u8 unknown54[0x1c];
    Key00c12650 **keys; /* +0x70 */
    unsigned keyCount;  /* +0x78 */
};

/* derived names: the object at +0x108 of FUN_00586470's object: three
 * marks (+0x0, +0x4, +0x8) and the share of the way from each to the next
 * (+0x10, +0x14, +0x18); FUN_00c127a0 finds the third from a time, or
 * copies the second, and tests the int at +0x33c and the track at +0x3a0 */
struct Blend00c12650 { /* derived name */
    int from0;         /* +0x0 */
    int from1;         /* +0x4 */
    int from2;         /* +0x8 */
    u8 unknownc[4];
    float share0; /* +0x10 */
    float share1; /* +0x14 */
    float share2; /* +0x18 */
    u8 unknown1c[0x33c - 0x1c];
    int unknown33c; /* +0x33c */
    u8 unknown340[0x3a0 - 0x340];
    Track00c12650 *track; /* +0x3a0 */
};

/* derived name: the times of a track's marks "tm_0" to "tm_7" (frames at
 * 30 a second; the largest float for a mark it lacks), read under its lock;
 * each result the time between a mark and the next one at its share.
 * Nothing when the first share is negative; returns 0. */
int FUN_00c12650(const Blend00c12650 *blend, Track00c12650 *track, float *time0,
                 float *time1) /* derived name */
{
    if (blend->share0 < 0.0f)
        return 0;
    /* 32-byte aligned in the base's frame (0xc1265d: `and rsp, -0x20`, the times at rsp+0) */
    alignas(32) float times[8] = {FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX,
                                  FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX};
    ReadLock01331c10 *lock = &track->lock;
    FUN_01331c10(lock);
    Key00c12650 **const end = track->keys + track->keyCount;
    for (Key00c12650 **k = track->keys; k != end; ++k) {
        Key00c12650 *key = *k;
        const unsigned tag = *reinterpret_cast<const unsigned *>(key->name.string());
        const int mark = (tag & 0xffffff) == 0x5f6d74 ? int(tag >> 24) - '0' : -1;
        if (unsigned(mark) < 8)
            times[mark] = key->frame * (1.0f / 30.0f);
    }
    __sync_fetch_and_sub(&lock->count, 1);
    if (time0)
        *time0 =
            times[blend->from0] + (times[blend->from0 + 1] - times[blend->from0]) * blend->share0;
    if (time1)
        *time1 =
            (times[blend->from1 + 1] - times[blend->from1]) * blend->share1 + times[blend->from1];
    return 0;
}

/* derived name: the times of the track's marks read as FUN_00c12650 reads
 * them, counting the marks found; with `find` 0 the second mark and share
 * are copied to the third, else the time is placed between the last mark
 * at or below it and the next one (searched down from the next to last
 * found): the third mark is that mark and the third share the way to the
 * next one when it is further on; with the int at +0x33c set and the track
 * the one at +0x3a0, the mark is taken even when the next one is not
 * further on. Nothing when the first share is negative; returns 0. */
// NONMATCHING: 125/146, 557 bytes as the base (round 1187D, three compiles): the loops' two 64-bit
// steps (1 << 32 and -1 << 32) in rdi and rcx here rsi and rcx, the next to last's `lea` placed
// before them in the base, and the counter's `dec` after the step's `add` (scheduling)
int FUN_00c127a0(Blend00c12650 *blend, Track00c12650 *track, const float *time,
                 int find) /* derived name */
{
    if (blend->share0 < 0.0f)
        return 0;
    /* 32-byte aligned in the base's frame (0xc127ad: `and rsp, -0x20`) */
    alignas(32) float times[8] = {FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX,
                                  FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX};
    ReadLock01331c10 *lock = &track->lock;
    FUN_01331c10(lock);
    int count = 0;
    Key00c12650 **const end = track->keys + track->keyCount;
    for (Key00c12650 **k = track->keys; k != end; ++k) {
        Key00c12650 *key = *k;
        const unsigned tag = *reinterpret_cast<const unsigned *>(key->name.string());
        const int mark = (tag & 0xffffff) == 0x5f6d74 ? int(tag >> 24) - '0' : -1;
        if (unsigned(mark) < 8) {
            times[mark] = key->frame * (1.0f / 30.0f);
            ++count;
        }
    }
    __sync_fetch_and_sub(&lock->count, 1);
    if (!find) {
        blend->share2 = blend->share1;
        blend->from2 = blend->from1;
        return 0;
    }
    const int last = count - 2; /* the next to last mark found */
    if (blend->unknown33c != 0 && blend->track == track) {
        for (int i = last; i >= 0; --i) {
            if (*time >= times[i]) {
                const float span = times[i + 1] - times[i];
                if (span > 0.0f)
                    blend->share2 = (*time - times[i]) / span;
                blend->from2 = i;
                break;
            }
        }
    } else {
        for (int i = last; i >= 0; --i) {
            if (*time >= times[i]) {
                const float span = times[i + 1] - times[i];
                if (span > 0.0f) {
                    blend->share2 = (*time - times[i]) / span;
                    blend->from2 = i;
                }
                break;
            }
        }
    }
    return 0;
}
