/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_axisangle.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_vector.h"

extern Float4A D_5822000; /* derived name: the first axis (leaf_009873b0.cpp) */

/* derived name: a vector turned by a unit rotation: the rotation times the vector, then times the
 * conjugate, the last lane worked out too (0x97a33a to 0x97a465 and 0x97a46a to 0x97a52b), as
 * func_00a104a0.cpp has it at 0xa0e2bd with another order of terms */
static inline Float4A rotatedAxis(const Float4A &rotation, const Float4A &v)
{
    const Float4A r(rotation);
    const Float4A b(-r.x, -r.y, -r.z, r.w);
    const Float4A a(r.w * v.x - r.z * v.y + r.y * v.z, r.z * v.x - r.x * v.z + r.w * v.y,
                    r.x * v.y - r.y * v.x + r.w * v.z, -(r.x * v.x) - r.y * v.y - r.z * v.z);
    return Float4A(a.x * b.w + a.w * b.x - a.z * b.y + a.y * b.z,
                   a.y * b.w + a.z * b.x + a.w * b.y - a.x * b.z,
                   a.z * b.w - a.y * b.x + a.x * b.y + a.w * b.z,
                   a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z);
}

/* derived names: a rotation's front turned towards another's by at most 90 degrees a second (0x97a576):
 * within that step the wanted rotation is handed back whole (0x97a59b), else the front is turned about
 * the two fronts' cross product by the step, and the result is the arc from the axis to it.
 * NONMATCHING: 821 bytes for 832, 87 of 190 instructions aligned in the mini (round 2840S). */
void FUN_0097a310(Object0020d4b0 *out, const Float4A &from, const Float4A &to)
{
    Float4A &result = out->rotation.xyzw;
    result[0] = 0.0f;
    result[1] = 0.0f;
    result[2] = 0.0f;
    result[3] = 0.0f;
    const Float4A front = rotatedAxis(from, D_5822000);
    const Float4A wanted = rotatedAxis(to, D_5822000);
    const float cosine = front.x * wanted.x + front.y * wanted.y + front.z * wanted.z;
    const float step = D_5938c40->unknown19c * 90.0f;
    if (step > acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.29578f) {
        result = to;
        return;
    }
    const Object00206a90 turn(front.y * wanted.z - front.z * wanted.y,
                              front.z * wanted.x - front.x * wanted.z,
                              front.x * wanted.y - front.y * wanted.x, step);
    new (out) Object0020d4b0(D_5822000, turnedPoint(front, turn.rotation));
}
