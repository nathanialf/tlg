/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_stacks00c09610.h"
#include "tlg_libc.h"

/* derived names: the node FUN_005995c0 queues this call with: bit 1 of the
 * byte at +0x2c turns the vector into the node's heading */
struct Node005997c0 { /* derived name */
    u8 unknown0[0x2c];
    u8 flags; /* +0x2c */
};

/* derived names: a call run on the machine (tlg_game_stacks00c09610.h),
 * queued by FUN_005995c0 with a node and its value: the top rotation and the
 * top vector taken off and put back, the vector, when bit 1 of the node's
 * flags is set, first turned into one of its length in the xz plane at the
 * value's angle in degrees from z (sine on x, cosine on z). Returns 0. */
// NONMATCHING: 7/99, 372 bytes for 438 (two compiles): SROA promotes the popped vector to a
// <4 x float> (one vmovaps, lanes extracted, the result rebuilt and stored whole); the base keeps
// it as four scalars, x y z as floats and w as an integer (r14d, zeroed on the heading path).
// The source form that splits it is not found (popVector's copy, the lane form of the result).
int FUN_005997c0(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    const Node005997c0 *node = static_cast<const Node005997c0 *>(arguments->node);
    const float *value = static_cast<const float *>(arguments->value);
    const Float4A rotation = self->popRotation();
    Float4A vector = self->popVector();
    if (node->flags & 2) {
        const float length = sqrtf(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
        const float angle = *value * 0.017453292f;
        const float c = cosf(angle);
        const float s = sinf(angle);
        vector.set(s * length, 0.0f, c * length, 0.0f);
    }
    self->pushRotation(rotation);
    self->pushVector(vector);
    return 0;
}
