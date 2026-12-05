/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_navvector.h"

/* derived names: a point added to a path of at most 32 points (three
 * floats each, a byte of flags and a face reference beside each, the last
 * two arrays optional); a point at the last one's place only replaces that
 * one's flags and reference. 0x20000000 while the path may go on,
 * 0x40000000 when the point ended it (flags 2) or filled it, with 0x10 when
 * full. The module dropped an unused first argument and the capacity (32 at
 * every call, from FUN_009174c0). */
static const int kPathCapacity = 32;       /* derived name */
static const u32 kPathGoesOn = 0x20000000; /* derived name */
static const u32 kPathDone = 0x40000000;   /* derived name */
static const u32 kPathFull = 0x10;         /* derived name */
static const u8 kEndPoint = 2;             /* derived name */

// NONMATCHING: 66/103 in the whole module (351 against 356 bytes): the build returns through
// one select chain (`cmp eax, 0x1e; cmovg; cmp ecx, 2; cmove`) where the base branches (`je`
// on flags 2, then `cmp edx, 0x20; jl` on the new count, the select only for the full bit on
// the old count, `cmp ecx, 0x1e; cmovg`), and the squared distance sums dx + dz first (the
// base dy + dx, then dz; stage 1's IR has the base's order, so the late reassociation is
// codegen's). Lead: the base's two compares on different counts say the capacity was not
// yet the constant 32 when the unit was optimised (the module dropped it at the link).
u32 FUN_00907f70(const float *point, const u8 flags, const u32 ref, float *points, u8 *pointFlags,
                 u32 *pointRefs, int *pointCount) /* derived name */
{
    if (*pointCount > 0 && navSamePoint(&points[(*pointCount - 1) * 3], point)) {
        if (pointFlags)
            pointFlags[*pointCount - 1] = flags;
        if (pointRefs)
            pointRefs[*pointCount - 1] = ref;
    } else {
        navCopyPoint(&points[*pointCount * 3], point);
        if (pointFlags)
            pointFlags[*pointCount] = flags;
        if (pointRefs)
            pointRefs[*pointCount] = ref;
        (*pointCount)++;
        if (flags == kEndPoint || *pointCount >= kPathCapacity)
            return kPathDone | (*pointCount >= kPathCapacity ? kPathFull : 0);
    }
    return kPathGoesOn;
}
