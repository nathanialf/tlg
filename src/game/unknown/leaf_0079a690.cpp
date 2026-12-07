/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_object016ad868.h"
#include "tlg_simd.h"

static const float EPSILON = 1e-5f; /* derived name */

extern const Type00503fb0 *D_5946a58; /* derived name: the part's type */

/* derived names: the component of the context's node of the type
 * D_5946a58 points to, as far as slot 17 reads it: a rate at +0x134 */
struct Part0079a690 : Component00503fb0 /* derived name */
{
    u8 unknown34[0x100];
    float rate134; /* +0x134 */
};

static_assert(__builtin_offsetof(Part0079a690, rate134) == 0x134, "Part0079a690");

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

/* derived name: slot 17 (FUN_0079a690): when the body's int at +0x20e8 is
 * set, the body's offset is this object's point at +0x110 less the
 * context's position, and +0x100 is marked; when the body's int at +0x20e0
 * is set, the direction at +0x140 is moved toward the body's at +0x2100 by
 * the rate at +0x134, made unit (zero when shorter than 1e-5) and copied to
 * the body's +0x2110; else the part of the context's node adds its rate
 * times the context's float at +0x4 to the body's total, which starts from
 * zero again when the two differ in sign */
// NONMATCHING: 33/156 in a mini with func_00503fb0.cpp (721 bytes for 705): equal through the
// offset; in the turn the base loads the body's x, the object's x and the rate first and the w as
// an int after the products (here w first, the body's three, then the object's), and its pointer
// select reuses the first compare's flags (here `vucomiss` twice, as leaf_0051e500.cpp's); the
// part's rate is loaded before the context's float in the base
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
        const Float4A from = body->unknown2100;
        const float t = unknown134;
        unknown140.w = from.w;
        const float x = (unknown140.x - from.x) * t + from.x;
        const float y = (unknown140.y - from.y) * t + from.y;
        const float z = (unknown140.z - from.z) * t + from.z;
        const float length = sqrtf(x * x + y * y + z * z);
        const bool tiny = length < EPSILON;
        const Vec4 divisor = tiny ? _mm_set1_ps(1.0f) : _mm_set1_ps(length);
        const Vec4 direction = _mm_setr_ps(x, y, z, unknown140.w) / divisor;
        const Vec4 zero = _mm_setzero_ps();
        const Vec4 &axis = tiny ? zero : direction;
        unknown140.x = lane(axis, 0);
        unknown140.y = lane(axis, 1);
        unknown140.z = lane(axis, 2);
        body->unknown2110 = unknown140;
    } else if (Object016b85e0 *node = context->node30) {
        if (Part0079a690 *part = static_cast<Part0079a690 *>(node->component(D_5946a58))) {
            const float step = part->rate134 * context->unknown4;
            if (signOf(body->total22c8) != signOf(step))
                body->total22c8 = 0.0f;
            body->total22c8 += step;
        }
    }
}
