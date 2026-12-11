/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"

/* derived names: a quaternion's sign chosen against a reference (q and -q
 * are the same rotation): the summed magnitudes of q + reference and of
 * reference - q, lane by lane, decide whether q or its negation is the one
 * nearer the reference (callers FUN_00fea7e0 and FUN_01256eb0). Each
 * magnitude is a compare and a select, not an and with a mask. */
static inline float magnitude(float value) /* derived name */
{
    return value > 0.0f ? value : -value;
}

// NONMATCHING: 381 bytes against 423 (round 1218D): with the negation a temporary bound to a reference (no
// lifetime markers) and the copy out member by member (no memcpy), the stack protector is gone as in the base
// (the red-zone slot, the select of the two addresses as `cmovae rax, rdx`); left: the reference's lanes are
// broadcast (`vbroadcastss`) where the base inserts them one by one (`vinsertps`, the negation's `vxorps` after
// the third lane), and the copy out is four integer moves where the base has one 16-byte `vmovups` pair
void FUN_013e94f0(Float4Data *result, const Float4Data &reference,
                  const Float4Data &rotation) /* derived name */
{
    const Float4Data &negated = Float4Data{-rotation.x, -rotation.y, -rotation.z, -rotation.w};
    float same = magnitude(rotation.x + reference.x) + magnitude(rotation.y + reference.y) +
                 magnitude(rotation.z + reference.z) + magnitude(rotation.w + reference.w);
    float opposite = magnitude(reference.x - rotation.x) + magnitude(reference.y - rotation.y) +
                     magnitude(reference.z - rotation.z) + magnitude(reference.w - rotation.w);
    const Float4Data &chosen = same >= opposite ? rotation : negated;
    result->x = chosen.x;
    result->y = chosen.y;
    result->z = chosen.z;
    result->w = chosen.w;
}
