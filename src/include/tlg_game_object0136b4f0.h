/* src/include/tlg_game_object0136b4f0.h: the object at +0x5c70 of the body
 * Object00774560 holds, and its two sides (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT0136B4F0_H
#define TLG_GAME_OBJECT0136B4F0_H

#include "tlg_types.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the object at +0x68 of a side's target: a kind at +0x80
 * and a state at +0xb0 (6: no attribute read) */
struct Shape0136b4f0 { /* derived name */
    u8 unknown0[0x80];
    int kind; /* +0x80 */
    u8 unknown84[0x2c];
    int stateb0; /* +0xb0 */
};

/* derived names: what a side points at: its node at +0x28, an int at +0x30
 * tested non-zero, the shape at +0x68 */
struct Target0136b4f0 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *node; /* +0x28 */
    int unknown30;        /* +0x30 */
    u8 unknown34[0x34];
    Shape0136b4f0 *shape; /* +0x68 */
};

/* derived names: one of the two 0xb0-byte sides: a weight at +0x40 in
 * [0, 1], flags at +0xa0 used when the int at +0xa4 is not negative, the
 * target at +0xa8. Where a side starts is inferred: the target is its last
 * field, since the second side of the object at +0x53f0 of the body ends
 * (0x5568, FUN_00790260) before the member at +0x5580 */
struct Side0136b4f0 { /* derived name */
    u8 unknown0[0x40];
    float weight; /* +0x40 */
    u8 unknown14[0x5c];
    int flags;              /* +0xa0 */
    int unknown74;          /* +0xa4 */
    Target0136b4f0 *target; /* +0xa8 */

    /* the weight inside [0, 1] */
    bool weighted() const /* derived name */
    {
        return weight >= 0.0f && weight <= 1.0f;
    }

    /* a weight outside [0, 1] rules the side out (0x773cf9: `vucomiss
     * xmm0(0), w; ja` and `vucomiss w, [1.0]; ja` to the failure) */
    bool active() const /* derived name */
    {
        if (weight < 0.0f || weight > 1.0f)
            return false;
        return target && target->unknown30 != 0;
    }
};

/* derived names: the object at +0x5c70 of the callers' (FUN_00773aa0 and
 * three others: Body0077bac0, tlg_game_object00774560.h) and at +0x53f0 of
 * FUN_00790260's (tlg_game_object01367690.h), its sides at +0x20 */
struct Object0136b4f0 { /* derived name */
    u8 unknown0[0x20];
    Side0136b4f0 sides[2]; /* +0x20 */
};

/* derived name: the flags of the first active side (leaf_0136b4f0.cpp) */
int FUN_0136b4f0(const Object0136b4f0 *self);

#endif
