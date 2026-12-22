/* src/include/tlg_game_rotationproduct.h: the product of two rotations (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ROTATIONPRODUCT_H
#define TLG_GAME_ROTATIONPRODUCT_H

#include "tlg_types.h"

/* derived names: the product of two rotations (x, y, z, then w), first then
 * second, written to its first argument (1,442 calls). The four lanes are
 * built in one Float4 before the store, each read once; under fast-math
 * Reassociate orders each lane's sum by the rank of its first read
 * (first.x, second.w, first.w, second.x, first.z, second.y, first.y,
 * second.z: the order lane x reads them), so the four terms that take the
 * second's z come last and the vectorizer packs them into one vector
 * product, an add and a subtract blended. Its arguments are the lanes of
 * four floats (round 1926C, from the base's bytes): its own store is
 * unaligned (`vmovups [rdi]`, 0x1343a71), while its callers pass both
 * 16-byte aligned vectors (FUN_007786b0 passes +0xb90 of its +0x68 object,
 * which it stores with `vmovaps` at 0x7786e5, as the second at 0x778821) and
 * four-byte aligned ones (FUN_01114f30 passes a record's rotation at
 * 0x112265c, the record read by `vmovups` at 0x11226ef): neither a Float4
 * nor a Float4A: the four floats of either, taken untyped, as its callers
 * pass both (a `float *` through `&v.x` changes their code: FUN_00764ff0's
 * two `lea` swap, round 1926C). */
/* Defined here, not only declared: the units see that the product's address
 * is not kept. FUN_0147b1d0 and FUN_013df3c0, the same bytes in two units
 * with their own VECTOR_W, take the lanes of the product before the
 * target's (0x147b21b, 0x147b21f), which the vectorizer does only where the
 * arc's second read of the product is known to be the first one (round
 * 2170D: 143 of 147 with a declaration, equal with the definition). Kept
 * out of line (NOINLINE): the base calls it at all 1,442 sites, and the
 * link would inline it into 13 callers that call it there (round 513D). */
NOINLINE inline void FUN_013439c0(void *product, const void *first,
                                  const void *second) /* derived name */
{
    const float *a = static_cast<const float *>(first);
    const float *b = static_cast<const float *>(second);
    const float x = a[0] * b[3] + a[3] * b[0] - a[2] * b[1] + a[1] * b[2];
    const float y = a[1] * b[3] + a[2] * b[0] + a[3] * b[1] - a[0] * b[2];
    const float z = a[2] * b[3] - a[1] * b[0] + a[0] * b[1] + a[3] * b[2];
    const float w = a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2];
    float *out = static_cast<float *>(product);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}

#endif
