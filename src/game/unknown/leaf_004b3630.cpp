/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debug_draw.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_object016aa1b0.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_segment002a4840.h"
#include "tlg_game_soldiers00481ec0.h"
#include "tlg_math.h"

/* derived name: the point nearest `point` on a chain of three segments; the
 * distance returned is the nearer of the first two segments' (the third
 * replaces the point, not the distance). In line twice in FUN_004b3630, its
 * three points in the same three slots of the frame both times. */
static inline float nearestOnChain(const Float4A &point, const Float4A &from, const Float4A &joint,
                                   const Float4A &middle, const Float4A &to, Float4A *nearest)
{
    Float4A nearest0;
    Float4A nearest1;
    Float4A nearest2;
    const float first = FUN_002a4840(point, from, joint, &nearest0);
    const float second = FUN_002a4840(point, joint, middle, &nearest1);
    const float third = FUN_002a4840(point, middle, to, &nearest2);
    float distance;
    if (first < second) {
        *nearest = nearest0;
        distance = first;
    } else {
        *nearest = nearest1;
        distance = second;
    }
    if (distance > third)
        *nearest = nearest2;
    return distance;
}

/* derived name: with the soldiers' length at +0x4c above 0 and the byte at
 * +0x68 set: the point nearest `point` on each of the two chains (the
 * entries 2, 14, 15, 16 of each run); false when both chains are farther
 * than `reach`, else whether the two nearest points are at least half the
 * length apart. One caller, FUN_00463a90 (0x463ec2), which passes a second
 * float that only the debug draw takes. */
// NONMATCHING: FUN_004b3630 (round 1699E, 4 compiles + 2 diagnostics): 571 bytes for 571, 106/140,
// every block and every instruction's operation the base's. Left, one thing: the reload of `length`.
// The base reloads it at its one use in the last block (`vmovss xmm1, [rbp - 0x74]; vmulss xmm1,
// xmm1, [0.5]`, 0x4b3834) and reloads only `reach` at the head of the block that joins the second
// chain's first choice (0x4b37d8, xmm4); the build reloads both there (length in xmm4, reach in
// xmm5, the chain's distance pushed to xmm6) and so ranks length's slot above reach's (-0x68 and
// -0x6c for the base's -0x74 and -0x68; the slots are ordered by weight). That is the region split
// of length's range reaching back three blocks in the build. Found on the way (each one compile):
// the helper in line (the chain's three points end their lifetime before the test of the reach, so
// the result's `mov al, 1` sits in the compare's block: without the helper the true edge is a block
// of its own, 573 bytes); `return false` once at the end with `return true` inside (else `setae`);
// the sum of squares named before the half (else the half is multiplied before the sums). Not
// tried: the reach's test as two nested ifs (two IR branches for the merged `or`: other block
// frequencies for the split).
bool SoldierTargetCondor::chainsApart(const Float4A &point, float reach, float radius) const
{
    /* the radius is taken by the debug build alone: the caller computes it (0x463eb3), this body
     * overwrites its register before any read (0x4b366b) */
    debugDrawValue(radius);
    const float length = D_57c9390->world38->soldiers900->unknown4c;
    if (length > 0.0f && unknown68) {
        Float4A a;
        const float aDistance = nearestOnChain(point, entries[2].point, entries[14].point,
                                               entries[15].point, entries[16].point, &a);
        Float4A b;
        const float bDistance = nearestOnChain(point, entries70[2].point, entries70[14].point,
                                               entries70[15].point, entries70[16].point, &b);
        if (aDistance <= reach || bDistance <= reach) {
            const float x = a.x - b.x;
            const float y = a.y - b.y;
            const float z = a.z - b.z;
            const float apart = x * x + y * y + z * z;
            const float half = length * 0.5f;
            if (apart >= half * half)
                return true;
        }
    }
    return false;
}
