/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the object FUN_00378640 is given: at +0x138 a record whose
 * +0x28 is the object followed, a point at +0x50 of it. The other fields
 * are not traced. */
struct Target00378640 { /* derived name */
    u8 unknown0[0x50];
    Float4A position; /* +0x50 */
};

struct Record00378640 { /* derived name */
    u8 unknown0[0x28];
    Target00378640 *target; /* +0x28 */
};

struct Object00378640 { /* derived name */
    u8 unknown0[0x138];
    Record00378640 *record; /* +0x138 */
};

static const float EPSILON = 1e-5f; /* derived name */

/* FUN_00378640: whether the step from `from` to `to` leaves the followed
 * object: false without one; else true when the step's direction and the
 * direction to the object's point are more than a cosine of 0.8 apart, or
 * the step is shorter than the distance to the point. Called three times by
 * FUN_00373310. */
// NONMATCHING: 287 bytes against 365. The build pairs the two lengths (the last compare's
// operands) and SLP-vectorizes both chains (vsubps, vrsqrtps), so both reciprocals become
// divisions; the base is scalar: the step's sum is (x*x + z*z) + y*y against the target's
// (y*y + x*x) + z*z, its reciprocal an estimate inside the test (`vrsqrtss` at 0x3786ac) and
// its length a second estimate after the product (0x37875b). The two sums must differ in the
// order of their terms for the pair to be refused: z's difference written before y's still
// vectorizes (289 bytes). The return is an int (`xor eax, eax` before the test: equal here).
int FUN_00378640(const Object00378640 *self, const Float4A &from,
                 const Float4A &to) /* derived name */
{
    const Target00378640 *target = self->record->target;
    if (!target)
        return 0;
    float dx = to.x - from.x;
    float dy = to.y - from.y;
    float dz = to.z - from.z;
    float lengthSquared = dx * dx + dy * dy + dz * dz;
    float scale = 0.0f;
    if (lengthSquared - EPSILON * EPSILON > 0.0f)
        scale = 1.0f / sqrtf(lengthSquared);
    float tx = target->position.x - from.x;
    float ty = target->position.y - from.y;
    float tz = target->position.z - from.z;
    float targetSquared = tx * tx + ty * ty + tz * tz;
    float distance = sqrtf(targetSquared);
    float targetScale = 0.0f;
    if (targetSquared - EPSILON * EPSILON > 0.0f)
        targetScale = 1.0f / distance;
    float cosine = tx * targetScale * (dx * scale) + ty * targetScale * (dy * scale) +
                   tz * targetScale * (dz * scale);
    return cosine < 0.8f || sqrtf(lengthSquared) < distance;
}
