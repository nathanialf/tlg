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
#include "tlg_types.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_game_matrix01343890.h"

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

    /* a four-float value read whole into the register: the aligned one with
     * an aligned load, the walk's vector with an unaligned one (its reads
     * carry a float's alignment: `vmovups xmm7, [rdx]` at 0xf6ee7e) */
    explicit Vector4(const Float4A &o) : v(o.vector()) {}

    explicit Vector4(const Vector4Loop &o) : v(o.vector()) {}

    explicit Vector4(const Float4 &o) : v(_mm_loadu_ps(&o.x)) {}

    explicit Vector4(const Float4Data &o) : v(o.vector()) {}

    /* the four lanes as plain data, the layout Float4A's conversion gives
     * (tlg_math.h): a unit's VECTOR_X and VECTOR_Z are passed as
     * FUN_00f541c0's axis by address, `lea rsi` of the copy at 0x140c03e and
     * 0x143604e. A named member, not a conversion: a conversion to
     * Float4Data makes every `Float4 = Vector4` ambiguous against
     * Float4::operator=(const Float4Data &) (round 1870S). */
    const Float4Data &data() const /* derived name */
    {
        return *reinterpret_cast<const Float4Data *>(this);
    }

    /* the four lanes as four aligned floats: a Float4A assigned from a unit
     * constant whole, one 16-byte copy (FUN_01406b70: VECTOR_W read again
     * for the second of two locals, 0x1406bb1 and 0x1406bd6) */
    const Float4A &floats() const /* derived name */
    {
        return *reinterpret_cast<const Float4A *>(this);
    }

    /* the same to write: a pose's scale copied whole into a vector set
     * (FUN_013fd770: the poses of a layer or none, the count still tested,
     * `cmp dword [rsi+0x100], 5; jb`, before the one 16-byte copy) */
    Float4A &floats() /* derived name */
    {
        return *reinterpret_cast<Float4A *>(this);
    }

    /* the four lanes as a rotation: one set to a unit constant whole, one
     * 16-byte copy to the rotation's own address, the address a later copy
     * of the rotation writes through again (the frames of an empty joint:
     * FUN_01353d70 at 0x1353dc2, the addresses of +0x30 and +0x60 at 0x1353e3a
     * and 0x1353e50; FUN_004ff3a0 at 0x4ff41d) */
    const Quaternion &rotation() const /* derived name */
    {
        return *reinterpret_cast<const Quaternion *>(this);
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

/* derived name: the vectors' 4x4 matrix, four rows; the record of a mesh's section holds two
 * (tlg_game_record0020c3c0.h). Copied row by row, each row by its lanes (FUN_0020c3c0; 0x208e7e
 * to 0x208fca), where Matrix01343890's own copy is two 32-byte moves. INFERRED to be a class of
 * its own from its inverse's second arm (below) */
struct Matrix01343ce0 { /* derived name */

    Matrix01343ce0() {}

    /* a copy of the 64 bytes, as the one below: a record's two matrices are each moved on their own
     * and its last sixteen bytes behind them (0x207ec8 to 0x207f24 in FUN_00207e70) */
    Matrix01343ce0 &operator=(const Matrix01343ce0 &o)
    {
        memcpy(rows, o.rows, sizeof(rows));
        return *this;
    }

    /* the matrix FUN_01343890 writes, taken whole: ONE copy of its 64 bytes (0x1343d3e to
     * 0x1343d55, the one site read: two 32-byte loads, then the two stores). INFERRED a copy
     * of the bytes: the rows' own assignment moves lane by lane */
    Matrix01343ce0 &operator=(const Matrix01343890 &o)
    {
        memcpy(rows, o.rows, sizeof(rows));
        return *this;
    }

    Float4A rows[4];
};

/* derived name: the vectors' matrix's inverse: invertRows()'s cofactors and test, and for a
 * matrix with no inverse the identity made from the unit's VECTOR_X, VECTOR_Y, VECTOR_Z and
 * VECTOR_W (FUN_01343ce0: the test at 0x1343f0c, the arm at 0x134420e to 0x1344262, the rows
 * stored at 0x134426c to 0x13442a0; FUN_00208ba0: 0x209399, the arm at 0x2096c7 to 0x20971b).
 * Each row is assigned from the constant WHOLE, sixteen bytes in one copy: the arm reads the
 * constants as floats (VECTOR_W's and VECTOR_X's one load a lane, 0x134420e to 0x134423c and
 * 0x1344246 to 0x1344262; VECTOR_Y's and VECTOR_Z's as one aligned vector each, 0x1344216 and
 * 0x1344232), never as two 64-bit words, which a lane read and stored on its own gives */
/* D180: the force-inline mark: the base holds this body in line at two sites (0x1343d60 in
 * FUN_01343ce0, 0x2091ab in FUN_00208ba0) at a price the inliner refuses with and without the
 * keyword. The site in FUN_013398d0 is the node matrix's inverse(), by its default (D182). */
static FORCEINLINE Matrix01343ce0 inverse(const Matrix01343ce0 &matrix) /* derived name */
{
    Matrix01343ce0 result;
    if (!invertRows(matrix.rows, result.rows)) {
        result.rows[0] = VECTOR_X.floats();
        result.rows[1] = VECTOR_Y.floats();
        result.rows[2] = VECTOR_Z.floats();
        result.rows[3] = VECTOR_W.floats();
    }
    return result;
}

/* derived name: the unit's z axis turned around, x, y and z negated and w
 * kept, built in the value returned: the copy's lanes move as integers (two
 * 64-bit loads) and are flipped by `xor 0x80000000`, then stored x, y, z and
 * w in turn (FUN_01410130 at 0x14102c0, FUN_013fdde0 at 0x13fed43,
 * FUN_01143a30 at 0x1147765, FUN_01469880 at 0x146ab61 and 0x146b43c) */
static inline Float4 oppositeZ() /* derived name */
{
    Float4 axis(VECTOR_Z);
    axis = Float4(-axis.x, -axis.y, -axis.z, axis.w);
    return axis;
}

/* derived name: the rotation that turns nothing, the unit's VECTOR_W, handed
 * back by value: its lanes are copied on their own before a user reads them,
 * so two 64-bit words are read and the vector is made of their halves
 * (0xfa64e7 to 0xfa652c in FUN_00fa5620, 0x136b28b to 0x136b2cd in
 * FUN_0136b280; nlerp's short arm has the same copy) */
static inline Float4A unitRotation() /* derived name */
{
    const Float4 w(VECTOR_W);
    return Float4A(w.x, w.y, w.z, w.w);
}

/* derived names: the rotation blends every four-float type shares (Float4A,
 * Vector4Loop: lanes by index, a constructor from four floats, set()). The
 * dot product of two, lane by lane. */
template <typename T> inline float dotLanes(const T &a, const T &b) /* derived name */
{
    float r = 0.0f;
    for (int i = 0; i < 4; ++i)
        r += a[i] * b[i];
    return r;
}

/* derived name: `from` moved toward `to` by the weight, lane by lane */
template <typename T> inline T lerp(const T &from, const T &to, float weight) /* derived name */
{
    T r;
    for (int i = 0; i < 4; ++i)
        r[i] = from[i] + (to[i] - from[i]) * weight;
    return r;
}

/* derived name: the dot product of two vectors, lane by lane */
static inline float dot4(const Vec4 &a, const Vec4 &b) /* derived name */
{
    float r = 0.0f;
    for (int k = 0; k < 4; ++k)
        r += lane(a, k) * lane(b, k);
    return r;
}

/* derived name: the rotation `from` turned toward `to` by the weight along
 * the straight line, `to` negated first when the dot product is negative,
 * then normalised; VECTOR_W when the blend is too short to normalise (its
 * squared length at most VECTOR_EPSILON_SQ_VALUE) */
template <typename T>
static inline T nlerp(const T &from, const T &to, float weight) /* derived name */
{
    T target(to[0], to[1], to[2], to[3]);
    if (dotLanes(target, from) < 0.0f)
        target = T(-target[0], -target[1], -target[2], -target[3]);
    const T r = lerp(from, target, weight);
    const float length2 = dotLanes(r, r);
    if (length2 > VECTOR_EPSILON_SQ_VALUE) {
        const float scale = 1.0f / sqrtf(length2);
        return T(r[0] * scale, r[1] * scale, r[2] * scale, r[3] * scale);
    }
    const Float4 w(VECTOR_W);
    return T(w.x, w.y, w.z, w.w);
}

/* derived name: the rotation `from` turned toward `to` by the weight, the
 * shorter way (`to` negated when the dot product is negative): along the arc
 * (the arc cosine of the dot product, each sine over the arc's sine) when the
 * two are more than a little apart (FUN_00f6ee70 and its inline copies), else
 * nlerp. The two are read as four floats each, `from`'s four ahead of `to`'s:
 * beside a unit rotation's two words the products of z and w alone have
 * `from` first at 0x60f968 to 0x60f983, all four at 0x136b2f6 to 0x136b318,
 * where a weight is read between; and at 0xf40043 to 0xf4007c each lane is a
 * load of its own. The arc reads `from` again after the sines, by lanes too
 * (0xf401b5 to 0xf40211, one by one; one `vmulps` of memory at 0xf6efa4). */
template <typename T, typename U>
static FORCEINLINE T slerp(const T &from, const U &to, float weight) /* derived name */
{
    const Float4Data &start = from; /* derived name */
    const Float4Data &end = to;     /* derived name */
    const T source(start.x, start.y, start.z, start.w);
    const float d = end.x * source[0] + end.y * source[1] + end.z * source[2] + end.w * source[3];
    T target(end.x, end.y, end.z, end.w);
    if (d < 0.0f)
        target.set(-target[0], -target[1], -target[2], -target[3]);
    const float cosine = d < 0.0f ? -d : d;
    if (cosine >= 0.95f)
        return nlerp(source, target, weight);
    const float angle = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f));
    const float sine = sqrtf(1.0f - cosine * cosine);
    const float a = sinf((1.0f - weight) * angle) / sine;
    const float b = sinf(weight * angle) / sine;
    return T(start.x * a + target[0] * b, start.y * a + target[1] * b, start.z * a + target[2] * b,
             start.w * a + target[3] * b);
}

/* derived name: a lane mask, four 32-bit integer lanes, all ones where a
 * lane is chosen. Built as one vector (each initializer stores it with the
 * other constants, 16 bytes from the pool) and read as integers: the base
 * reads a mask only as two 8-byte loads, `mov r8, [mask]`, `mov rdx, [mask +
 * 8]`, then `test edx, edx` or `shr rdx, 32` per lane (FUN_00fc6e40 at
 * 0xfc6f2d, FUN_013e4c20, FUN_00615920 and five more): a 16-byte object of
 * integer class passed by value in its two eightbytes, or lanes 0 and 1 and
 * lanes 2 and 3 of one passed by reference, each pair read in one load. */
union VectorMask /* derived name */
{
    VectorMask(u32 x, u32 y, u32 z, u32 w) : v(_mm_castsi128_ps(_mm_setr_epi32(x, y, z, w))) {}

    Vec4 v;
    u32 lanes[4];
};

static const VectorMask VECTOR_MASK_W(0u, 0u, 0u, ~0u);   /* derived name */
static const VectorMask VECTOR_MASK_Z(0u, 0u, ~0u, 0u);   /* derived name */
static const VectorMask VECTOR_MASK_Y(0u, ~0u, 0u, 0u);   /* derived name */
static const VectorMask VECTOR_MASK_X(~0u, 0u, 0u, 0u);   /* derived name */
static const VectorMask VECTOR_MASK_XY(~0u, ~0u, 0u, 0u); /* derived name */
static const VectorMask VECTOR_MASK_XZ(~0u, 0u, ~0u, 0u); /* derived name */
static const VectorMask VECTOR_MASK_XW(~0u, 0u, 0u, ~0u); /* derived name */

/* derived name: lane by lane, b's lane where the mask's is set, else a's
 * (the order of `vblendvps`); each lane an lvalue of one vector or the
 * other, read through the address chosen (`cmove` of the two addresses, `or`
 * 4, 8, 12, then the load). The mask is taken by value. */
static inline Vec4 select(const Vec4 &a, const Vec4 &b, VectorMask mask) /* derived name */
{
    Vec4 result;
    for (int i = 0; i < 4; ++i)
        lane(result, i) = lane(mask.lanes[i] == 0 ? a : b, i);
    return result;
}

/* derived name: the same over four floats in memory: each lane copied from
 * the object chosen, the four read before the four are stored (`cmove` of
 * the two addresses, four 32-bit integer loads, then the stores: FUN_013e4c20
 * at 0x13e4dc3, FUN_00615920 at 0x615aba, FUN_00f541c0 at 0xf54278,
 * FUN_013d99f0 at 0x13d9ac0, FUN_013f3850 at 0x13f3ac5). The mask is taken
 * by reference: its second half is read at lane 2, behind lane 0's load
 * (FUN_00f541c0, 0xf5427b behind 0xf54278). */
static inline Float4A select(const Float4A &a, const Float4A &b,
                             const VectorMask &mask) /* derived name */
{
    return Float4A((mask.lanes[0] == 0 ? a : b).x, (mask.lanes[1] == 0 ? a : b).y,
                   (mask.lanes[2] == 0 ? a : b).z, (mask.lanes[3] == 0 ? a : b).w);
}

/* derived name: the same by four answers already made: b's lane where the
 * lane's answer is true, else a's (normalized()'s two choices below) */
static inline Float4A select(const Float4A &a, const Float4A &b,
                             const bool (&second)[4]) /* derived name */
{
    return Float4A((second[0] ? b : a).x, (second[1] ? b : a).y, (second[2] ? b : a).z,
                   (second[3] ? b : a).w);
}

/* derived name: lane by lane, a's lane where x's is under limit's, else
 * b's; each lane an lvalue of one vector or the other, read through the
 * address chosen (`cmovb` of the two addresses, then the load) */
static inline Vec4 selectLess(const Vec4 &x, const Vec4 &limit, const Vec4 &a, const Vec4 &b)
{
    Vec4 result;
    for (int i = 0; i < 4; ++i)
        lane(result, i) = lane(lane(x, i) < lane(limit, i) ? a : b, i);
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
 * quotient's lanes. The length is compared with the four limits once, before
 * it is spread over a vector, and both choices use the answers, as
 * normalizeRotation() does (tlg_game_fade013d2490.h): the base holds the
 * limits of lanes 0, 1 and 2 in registers together (xmm6, xmm5 and xmm4 at
 * 0x43c379 to 0x43c3f7, xmm4, xmm3 and xmm0 at 0x2a4f7a to 0x2a4fa6) while
 * lane 0's divisor is chosen. The lengths and the quotient are temporaries of
 * the two choices: FUN_002a4cd0 reads its vector's four lanes as one
 * (0x2a4d21) and folds lane 3's divisor into the vector of divisors
 * (0x2a4e27), and a named local's lifetime would begin between the reads. */
template <class V> static inline Float4A normalized(const V &v) /* derived name */
{
    const float length = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    bool shorter[4]; /* derived name */
    for (int i = 0; i < 4; ++i)
        shorter[i] = length < lane(VECTOR_EPSILON.v, i);
    const Float4A divisor =
        select(Float4A(length, length, length, length), VECTOR_ONE.floats(), shorter);
    return select(Float4A(v[0] / divisor.x, v[1] / divisor.y, v[2] / divisor.z, v[3] / divisor.w),
                  Float4A(0.0f, 0.0f, 0.0f, 0.0f), shorter);
}

#endif
