/* src/include/tlg_game_rotationproduct.h: the product of two rotations (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ROTATIONPRODUCT_H
#define TLG_GAME_ROTATIONPRODUCT_H

#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: the product of two rotations (x, y, z, then w), first then
 * second, written to its first argument (1,442 calls). The four lanes are
 * built in one Float4 before the store, each read once; under fast-math
 * Reassociate orders each lane's sum by the rank of its first read
 * (first.x, second.w, first.w, second.x, first.z, second.y, first.y,
 * second.z: the order lane x reads them), so the four terms that take the
 * second's z come last and the vectorizer packs them into one vector
 * product, an add and a subtract blended. Its arguments are the vectors the
 * rotations hold, not the rotations: where a member is assigned in both arms
 * of a choice and then handed on, the base makes the argument's address again
 * after the arms (0x1354107), the address of the vector inside the member
 * and not the one the assignment copied to (round 2310C). The product is
 * written through the subscript, at a float's alignment (`vmovups [rdi]`,
 * 0x1343a71). */
/* Defined here, not only declared: the units see that the product's address
 * is not kept. FUN_0147b1d0 and FUN_013df3c0, the same bytes in two units
 * with their own VECTOR_W, take the lanes of the product before the
 * target's (0x147b21b, 0x147b21f), which the vectorizer does only where the
 * arc's second read of the product is known to be the first one (round
 * 2170D: 143 of 147 with a declaration, equal with the definition). Kept
 * out of line (NOINLINE): the base calls it at all 1,442 sites, and the
 * link would inline it into 13 callers that call it there (round 513D). */
NOINLINE inline void FUN_013439c0(Float4A *product, const Float4A *first,
                                  const Float4A *second) /* derived name */
{
    const Float4A &a = *first;
    const Float4A &b = *second;
    const float x = a.x * b.w + a.w * b.x - a.z * b.y + a.y * b.z;
    const float y = a.y * b.w + a.z * b.x + a.w * b.y - a.x * b.z;
    const float z = a.z * b.w - a.y * b.x + a.x * b.y + a.w * b.z;
    const float w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    (*product)[0] = x;
    (*product)[1] = y;
    (*product)[2] = z;
    (*product)[3] = w;
}

/* derived name: the same over two rotations, the product handed back as one
 * (FUN_004fe0b0's joints, FUN_013da3f0's frame) */
inline Quaternion product(const Quaternion &first, const Quaternion &second)
{
    Quaternion out;
    FUN_013439c0(&out.xyzw, &first.xyzw, &second.xyzw);
    return out;
}

#endif
