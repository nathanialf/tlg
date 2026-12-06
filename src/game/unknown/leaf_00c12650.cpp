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

/* derived names: the record at +0x108 of FUN_00586470's object: two
 * marks (+0x0, +0x4) and the share of the way from each to the next
 * (+0x10, +0x14) */
struct Blend00c12650 { /* derived name */
    int from0;         /* +0x0 */
    int from1;         /* +0x4 */
    u8 unknown8[8];
    float share0; /* +0x10 */
    float share1; /* +0x14 */
};

/* derived name: the times of a track's marks "tm_0" to "tm_7" (frames at
 * 30 a second; the largest float for a mark it lacks), read under its lock;
 * each result the time between a mark and the next one at its share.
 * Nothing when the first share is negative; returns 0. */
// NONMATCHING: the frame only: the base's times are 32-byte aligned (`and rsp, -0x20`, the
// constant and the copy by `vmovaps ymm`, the array at rsp+0); a float[8] is 16 here, so the
// rbp-relative slots and `vmovups` differ. Every instruction else is the base's (325 vs 327).
int FUN_00c12650(const Blend00c12650 *blend, Track00c12650 *track, float *time0,
                 float *time1) /* derived name */
{
    if (blend->share0 < 0.0f)
        return 0;
    float times[8] = {FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX};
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
