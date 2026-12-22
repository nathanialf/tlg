/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_vector00fdab40.h"

/* derived names: a quaternion's sign chosen against a reference (q and -q
 * are the same rotation): the summed magnitudes of q + reference and of
 * reference - q, lane by lane, decide whether q or its negation is the one
 * nearer the reference (callers FUN_00fea7e0 and FUN_01256eb0). Each
 * magnitude is a compare and a select, not an and with a mask. */
static inline float magnitude(float value) /* derived name */
{
    return value > 0.0f ? value : -value;
}

/* The rotation's lanes are one unaligned read (`vmovups [rdx]`, 0x13e94f0); the sums and the
 * differences are whole before the first magnitude; the negation is the class's own, stored whole
 * into its aligned slot (`vmovaps [rsp-0x18]`, 0x13e9586; a temporary bound to a reference: a named
 * local brings the stack guard, which the base does not have), and the copy out is four lanes made
 * and then stored (`vmovups` pair, 0x13e968e). */
// NONMATCHING: 31/84 by position, the base's 423 bytes and 84 instructions (round 2170D, one compile): the
// reference's lane is read before the rotation's, which gives the pairs' operands. Left: the second pair's
// negation is made before the third pair here, after its compare in the base (0x13e95f9), and the
// registers that follow. The negation of the rotation before the magnitudes is refuted (reading build,
// 417 bytes).
/* Never inlined (D106): the base's two sites are calls (0xfea9f6, 0x12570c6), with no other copy of
 * its body, and the link took it in line at both. */
NOINLINE void FUN_013e94f0(Vector4Loop *result, const Float4Data &reference,
                           const Vector4Loop &rotation) /* derived name */
{
    const Float4Data sum = {reference.x + rotation.v[0], reference.y + rotation.v[1],
                            reference.z + rotation.v[2], reference.w + rotation.v[3]};
    const Float4Data difference = {reference.x - rotation.v[0], reference.y - rotation.v[1],
                                   reference.z - rotation.v[2], reference.w - rotation.v[3]};
    const float same = magnitude(sum.x) + magnitude(sum.y) + magnitude(sum.z) + magnitude(sum.w);
    const float opposite = magnitude(difference.x) + magnitude(difference.y) +
                           magnitude(difference.z) + magnitude(difference.w);
    const Vector4Loop &negated = -rotation;
    const Vector4Loop &chosen = same >= opposite ? rotation : negated;
    result->set(chosen.v[0], chosen.v[1], chosen.v[2], chosen.v[3]);
}
