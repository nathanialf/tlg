/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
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

// NONMATCHING: 84 instructions, 367 bytes against 105, 423 (round 1778F, 2 compiles): the result and the rotation
// are the four-float class (Vector4Loop; the caller's slots are 16-byte aligned and copied whole, 0xfea9ec,
// 0xfea9fb): the rotation's lanes are one unaligned read (`vmovups [rdx]`, 0x13e94f0), the negation is the
// class's own, stored whole into its aligned slot (`vmovaps [rsp-0x18]`, 0x13e9586; a temporary bound to a
// reference: a named local brings the stack guard, which the base does not have), and the copy out is four
// lanes made and then stored (`vmovups` pair, 0x13e968e). Left: the base pairs each lane's sum and difference as
// (rotation, reference) + (reference, rotation) (`vinsertps` / `vblendps`, 0x13e9513, 0x13e951f) and forms the
// four pairs before the first magnitude; here the reference's lane is broadcast (`vbroadcastss`) and each
// magnitude follows its pair.
void FUN_013e94f0(Vector4Loop *result, const Float4Data &reference,
                  const Vector4Loop &rotation) /* derived name */
{
    const Vector4Loop &negated = -rotation;
    float same = magnitude(rotation.v[0] + reference.x) + magnitude(rotation.v[1] + reference.y) +
                 magnitude(rotation.v[2] + reference.z) + magnitude(rotation.v[3] + reference.w);
    float opposite =
        magnitude(reference.x - rotation.v[0]) + magnitude(reference.y - rotation.v[1]) +
        magnitude(reference.z - rotation.v[2]) + magnitude(reference.w - rotation.v[3]);
    const Vector4Loop &chosen = same >= opposite ? rotation : negated;
    result->set(chosen.v[0], chosen.v[1], chosen.v[2], chosen.v[3]);
}
