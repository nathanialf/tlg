/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_direction.h"
#include "tlg_game_object016ad868.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_simd.h"

extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */

/* derived name: -1 for a float whose sign bit is set, else 1 */
static inline int signOf(float value)
{
    union {
        float f;
        int i;
    } bits;

    bits.f = value;
    return (bits.i >> 31) | 1;
}

/* derived name: a direction made of unit length in place, its w kept; zero
 * where it is shorter than 0.00001. A function of its own: the two vectors it
 * chooses between are an inlined callee's locals (0x79a83a, 0x79a843: they
 * alone ask for the caller's stack guard, 0x79a6a1) */
static inline void makeUnitOrZero(Float4A &direction)
{
    const float length = lengthOf(direction);
    const bool tiny = length < 0.00001f;
    const Vec4 lengths = _mm_set1_ps(length);
    const Vec4 divisor = tiny ? _mm_set1_ps(1.0f) : lengths;
    setXYZ(direction.unaligned(),
           _mm_div_ps(_mm_setr_ps(direction.x, direction.y, direction.z, direction.w), divisor),
           Vector4().v, tiny);
}

/* derived name: slot 17 (FUN_0079a690): when the body's int at +0x20e8 is
 * set, the body's offset is this object's point at +0x110 less the
 * context's position, and +0x100 is marked; when the body's int at +0x20e0
 * is set, the direction at +0x140 is moved toward the body's at +0x2100 by
 * the rate at +0x134, made unit (zero when shorter than 1e-5) and copied to
 * the body's +0x2110; else the RigidBodyExt of the context's node adds its
 * upward velocity times the context's float at +0x4 to the body's total,
 * which starts from zero again when the two differ in sign */
void Object016ad868::slot17(Context0079c700 *context)
{
    Body0077bac0 *body = unknown68;
    if (body->unknown20e8) {
        Float4A offset = unknown110;
        offset.x -= context->position180.x;
        offset.y -= context->position180.y;
        offset.z -= context->position180.z;
        body->offset2130 = offset;
        unknown100 = 1;
    }
    if (body->unknown20e0) {
        const Float4A target = body->unknown2100;
        const float rate = unknown134;
        const Float4A direction = unknown140;
        unknown140 = lerpPoint(target, direction, rate);
        makeUnitOrZero(unknown140);
        body->unknown2110 = unknown140;
    } else if (Object016b85e0 *node = context->node30) {
        if (RigidBodyExt *rigidBody = static_cast<RigidBodyExt *>(node->component(D_5946a58))) {
            const float step = context->unknown4 * rigidBody->velocity.y;
            if (signOf(body->total22c8) != signOf(step))
                body->total22c8 = 0.0f;
            body->total22c8 += step;
        }
    }
}
