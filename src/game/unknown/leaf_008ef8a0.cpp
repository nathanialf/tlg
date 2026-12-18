/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b06b0.h"

/* FUN_008ef8a0: "CustomWaterTarget"'s constructor: ModifierTarget's
 * (0xca3e70, out of line), the vptr, the held references null, areaSize,
 * areaOffset, applyForce and the empty height range from one constant
 * (0x14e4e40), the depth 1, the heights 0, the base heights' array empty
 * on the calling thread's heap; then the render target's box widened
 * (fitHeights, which the link inlines) and the offsets and scales set (a
 * tail call of FUN_008efa50). */
// NONMATCHING: 35/80 in a mini with leaf_008efa50.cpp and leaf_0139e0d0.cpp, 425 bytes for 429 (rounds
// 2054S, 2056S: eight compiles): every store of the constructor and the tail are the base's. In
// fitHeights the box's two heights are now read once before the range's test (as the base: one value
// each, 0x8ef994, compared low first, 0x8ef9ea), but as float loads (`vmovss xmm0, [rax+0xc4]`) and
// stored into the range as floats in the arm; the base loads them as 32-bit integers first of the
// eight lanes (0x8ef950, 0x8ef956), stores the integers in the arm (0x8ef9aa) and makes the floats with
// `vmovd` before the test. With low.y read twice (round 2054S) the lanes were integers (InstCombine
// types a load whose users are all stores as an integer) and GVN's PRE put the bitcasts in both arms.
// Lead: the IR before InstCombine (-print-before=instcombine) of this form and of 2054S's: which use of
// the y lane keeps it an integer load while its float is made in the entry block.
Object016b06b0::Object016b06b0(const Name &name)
    : Object016b8db8(name), areaSize{1.0f, 1.0f}, areaOffset{0.0f, 0.0f}, applyForce{1.0f, 1.0f},
      heightRange{1.0f, -1.0f}, depth(1.0f), maxSimHeight(0.0f), maxBaseHeight(0.0f),
      baseHeightsWidth(0), baseHeightsHeight(0)
{
    fitHeights(unknown38);
    FUN_008efa50(unknown38);
}
