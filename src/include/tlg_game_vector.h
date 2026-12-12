/* src/include/tlg_game_vector.h: the game's four-lane vector and the
 * constants its header gives every file that includes it (game region;
 * docs/TARGETS.md). Every name here is derived: the executable is stripped
 * and no string names them.
 *
 * Each of the 325 game files whose static initializer begins with the same
 * nineteen 16-byte stores (0x2030d0 to 0x1323040 in the constructor table
 * at 0x57adf80) holds its own copy of these objects, in its own .bss: they
 * are namespace-scope `static const` objects of a class whose constructor is
 * not constexpr, so every unit runs the constructors into its copies before
 * its own globals. Where a unit's copy lies is a fact about that unit, not
 * about the header: config/header_statics.base.txt gives it per unit, and
 * the gate checks it against the unit's own code (tools/match_check.py,
 * "header statics"). */
#ifndef TLG_GAME_VECTOR_H
#define TLG_GAME_VECTOR_H

#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived name: four floats in one 16-byte register, set lane by lane from
 * floats, or from four integers for a lane mask (the x mask is built as an
 * integer, `mov eax, -1; vmovd`, where the x axis is a float, `vmovss` of
 * 1.0f from the pool) */
class Vector4 /* derived name */
{
  public:
    /* zero (the elements of the vector sets, FUN_013fcc20: `vxorps xmm0,
     * xmm0, xmm0` stored into each) */
    Vector4() : v(_mm_setzero_ps()) {}

    Vector4(float x, float y, float z, float w) : v(_mm_setr_ps(x, y, z, w)) {}

    Vector4(unsigned x, unsigned y, unsigned z, unsigned w)
        : v(_mm_castsi128_ps(_mm_setr_epi32(x, y, z, w)))
    {
    }

    Vec4 v;
};

/* derived names: Float4's and Float4A's constructors from the vector,
 * declared in tlg_math.h, which cannot see the class */
inline Float4::Float4(const Vector4 &o)
    : x(lane(o.v, 0)), y(lane(o.v, 1)), z(lane(o.v, 2)), w(lane(o.v, 3))
{
}

inline Float4A::Float4A(const Vector4 &o)
    : x(lane(o.v, 0)), y(lane(o.v, 1)), z(lane(o.v, 2)), w(lane(o.v, 3))
{
}

/* derived names: the constants in the order every initializer builds them.
 * The squared epsilon is the product of the epsilon with itself (0x2edbe6fe,
 * one ulp under the float nearest 1e-10). */
static const float VECTOR_EPSILON_VALUE = 1e-5f; /* derived name */
static const float VECTOR_EPSILON_SQ_VALUE =
    VECTOR_EPSILON_VALUE * VECTOR_EPSILON_VALUE; /* derived name */

static const Vector4 VECTOR_ZERO(0.0f, 0.0f, 0.0f, 0.0f);                       /* derived name */
static const Vector4 VECTOR_ONE(1.0f, 1.0f, 1.0f, 1.0f);                        /* derived name */
static const Vector4 VECTOR_MINUS_ONE(-1.0f, -1.0f, -1.0f, -1.0f);              /* derived name */
static const Vector4 VECTOR_HALF(0.5f, 0.5f, 0.5f, 0.5f);                       /* derived name */
static const Vector4 VECTOR_EPSILON(VECTOR_EPSILON_VALUE, VECTOR_EPSILON_VALUE, /* derived name */
                                    VECTOR_EPSILON_VALUE, VECTOR_EPSILON_VALUE);
static const Vector4 VECTOR_EPSILON_SQ(VECTOR_EPSILON_SQ_VALUE,
                                       VECTOR_EPSILON_SQ_VALUE, /* derived name */
                                       VECTOR_EPSILON_SQ_VALUE, VECTOR_EPSILON_SQ_VALUE);
static const Vector4 VECTOR_TINY(1e-9f, 1e-9f, 1e-9f, 1e-9f); /* derived name */
static const Vector4 VECTOR_PI(3.14159265f, 3.14159265f, 3.14159265f,
                               3.14159265f);           /* derived name */
static const Vector4 VECTOR_X(1.0f, 0.0f, 0.0f, 0.0f); /* derived name */
static const Vector4 VECTOR_Y(0.0f, 1.0f, 0.0f, 0.0f); /* derived name */
static const Vector4 VECTOR_Z(0.0f, 0.0f, 1.0f, 0.0f); /* derived name */
static const Vector4 VECTOR_W(0.0f, 0.0f, 0.0f, 1.0f); /* derived name */
static const Vector4 VECTOR_MASK_W(0u, 0u, 0u, ~0u);   /* derived name */
static const Vector4 VECTOR_MASK_Z(0u, 0u, ~0u, 0u);   /* derived name */
static const Vector4 VECTOR_MASK_Y(0u, ~0u, 0u, 0u);   /* derived name */
static const Vector4 VECTOR_MASK_X(~0u, 0u, 0u, 0u);   /* derived name */
static const Vector4 VECTOR_MASK_XY(~0u, ~0u, 0u, 0u); /* derived name */
static const Vector4 VECTOR_MASK_XZ(~0u, 0u, ~0u, 0u); /* derived name */
static const Vector4 VECTOR_MASK_XW(~0u, 0u, 0u, ~0u); /* derived name */

/* derived name: lane by lane, a's lane where x's is under limit's, else
 * b's; each lane an lvalue of one vector or the other, read through the
 * address chosen (`cmovb` of the two addresses, then the load) */
static inline Vec4 selectLess(const Vec4 &x, const Vec4 &limit, const Vec4 &a, const Vec4 &b)
{
    Vec4 result;
    for (int i = 0; i < 4; ++i)
        lane(result, i) = lane(x, i) < lane(limit, i) ? lane(a, i) : lane(b, i);
    return result;
}

/* derived name: v (lanes 0 to 3, read by index) made of unit length over
 * the including file's constants, lane by lane: the length of its first
 * three lanes held in every lane of a vector, each lane divided by that
 * vector's lane, or by VECTOR_ONE's where the length is under
 * VECTOR_EPSILON's lane; then zero where the length is under it. The shape
 * of the base's normalize family (FUN_002a4ed0): `vrsqrtss`, `vpermilps 0`
 * stored to the stack, then per lane a `cmovb` of two addresses (the
 * constant's lane or the stack vector's) and the load through it, lane 0 a
 * `vblendvps` (its address is the vector's own, so the load of the select
 * folds into a select of values); the zero vector stored after the
 * quotient's lanes. */
template <class V> static inline Vec4 normalized(const V &v) /* derived name */
{
    const float length = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    const Vector4 lengths(length, length, length, length);
    const Vec4 divisor = selectLess(lengths.v, VECTOR_EPSILON.v, VECTOR_ONE.v, lengths.v);
    const float x = v[0] / lane(divisor, 0);
    const float y = v[1] / lane(divisor, 1);
    const float z = v[2] / lane(divisor, 2);
    const float w = v[3] / lane(divisor, 3);
    Vec4 quotient;
    lane(quotient, 0) = x;
    lane(quotient, 1) = y;
    lane(quotient, 2) = z;
    lane(quotient, 3) = w;
    return selectLess(lengths.v, VECTOR_EPSILON.v, Vector4().v, quotient);
}

#endif
