/* src/include/tlg_game_pair00777d30.h: a 64-bit value and a counted
 * reference another thread may replace, kept as a pair (game region;
 * docs/TARGETS.md). Every name here is derived. FUN_00777d30
 * (leaf_00777d30.cpp) copies one; FUN_00776990 and its three copies set one
 * from a handle. The first field's meaning is not traced. */
#ifndef TLG_GAME_PAIR00777D30_H
#define TLG_GAME_PAIR00777D30_H

#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: what a link holds: an object of the root class with an
 * int at +0x58 that slot 17 of the holders tests for zero (`cmp dword
 * [rcx+0x58], 0` at 0x777ccc and 0x79c739); the rest is not traced */
struct Target00777cb0 : public Object016b9108 /* derived name */
{
    Object016b85e0 *node; /* +0x28: searched for a component (0x790385) */
    u8 unknown30[0x28];
    int unknown58; /* +0x58 */
};

struct Pair00777d30 /* derived name */
{
    Pair00777d30() : unknown0(0) {}

    u64 unknown0;                            /* +0x0: the value of a point's support */
    AtomicRef0045c470<Target00777cb0> held8; /* +0x8 */
};

void FUN_00777d30(Pair00777d30 *self, const Pair00777d30 *other); /* derived name */

#endif
