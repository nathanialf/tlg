/* Math value types with user-provided copy constructors: a Float4 returned
 * by value travels through a hidden pointer, as the executable shows at
 * FUN_004ba630. Four-byte aligned, unlike the 16-byte Vec4 rows of
 * tlg_simd.h. derived names. */
#ifndef TLG_MATH_H
#define TLG_MATH_H

#include "tlg_simd.h"

/* derived name: four floats as constant data, with no constructor, so a
 * constant of it is initialised at compile time (no initializer runs for
 * the engine's points below). Float4 and Float4A are built from it lane by
 * lane: a copy of a constant is four loads and four stores, as a
 * constructor's list or an assignment in its body writes it. */
struct Float4Data { /* derived name */
    float x;
    float y;
    float z;
    float w;

    /* the four read whole into the vector register with a float's
     * alignment, one unaligned load (`vmovups xmm4, [rsi]` at 0x13f3690,
     * FUN_013f3670's rotation) */
    Vec4 vector() const
    {
        return _mm_loadu_ps(&x);
    }
};

class Vector4; /* derived name (tlg_game_vector.h) */

struct Float4 {
    float x;
    float y;
    float z;
    float w;

    Float4() {}

    Float4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}

    Float4(const Float4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}

    Float4(const Float4Data &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}

    /* from the game's vector, its four lanes in turn (defined with Vector4
     * in tlg_game_vector.h): FUN_0036c540 copies VECTOR_W and VECTOR_Z so */
    Float4(const Vector4 &o);

    Float4 &operator=(const Float4Data &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

/* derived names: three points (w 1): the lowest and the highest a box can
 * hold and the origin, defined once with constant initialisers
 * (float4_points.cpp). A unit that copies one sees only this declaration:
 * a Float4 built or assigned from one is four loads and four stores (its
 * constructor and its assignment from Float4Data, lane by lane; Float4's own
 * copy assignment stays the plain 16-byte copy other rows need), which the unit's own
 * optimiser turns into integer moves, and the link folds the values in: the
 * constant-pool vectors of FUN_007ae5c0's family, built as integers
 * (`vmovaps` of 0x1536f60, 0x1536f70, 0x1536f80 stored at +0x50 to +0x70). */
extern const Float4Data FLOAT4_POINT_MIN;    /* derived name */
extern const Float4Data FLOAT4_POINT_MAX;    /* derived name */
extern const Float4Data FLOAT4_POINT_ORIGIN; /* derived name */

/* derived names: ones, defined the same way: copied at +0x6c and +0x7c by
 * FUN_005a8340 and FUN_00d10e60 (the four a 16-byte integer vector of
 * 0x3f800000, the float an integer store of it, neither merged with the
 * float stores around them) */
extern const Float4Data FLOAT4_ONE; /* derived name */
extern const float FLOAT_ONE;       /* derived name */

/* Float4 with 16-byte alignment: returned by value through the hidden
 * pointer, its copy moved with aligned vector moves (FUN_013d01e0 and its
 * three siblings, slots 1 to 4 of the vtable at 0x16d3798); set by its four
 * floats, which the stores merge into vector stores (FUN_00e903a0). */
struct alignas(16) Float4A { /* derived name */
    float x;
    float y;
    float z;
    float w;

    Float4A() {}

    Float4A(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}

    /* the zero as a value (the position of a Frame016c1128) */
    static Float4A zero() /* derived name */
    {
        return Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    /* the four lanes one value, set through the subscript, whose stores
     * carry a float's alignment: BoundingVolume's "size", all ones, is one
     * `vmovups` at the aligned +0x240 (0xe989df), and "aiLclDemoPos", all
     * zeros, one at the aligned +0x120 (0x2dbbda), where four values given
     * one by one are a `vmovaps` */
    explicit Float4A(float value) /* derived name */
    {
        for (int i = 0; i < 4; ++i)
            (*this)[i] = value;
    }

    Float4A(const Float4A &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}

    Float4A(const Float4Data &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}

    /* from a four-byte aligned Float4, lane by lane: FUN_00339780 copies a
     * joint's position so, each lane a 4-byte load and store in turn */
    Float4A(const Float4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}

    /* from the game's vector, its four lanes in turn (defined with Vector4
     * in tlg_game_vector.h): a copy of a unit constant into a Float4A, two
     * 64-bit loads and four dword stores (FUN_002d8800 at 0x2d88f9) */
    Float4A(const Vector4 &o);

    Float4A &operator=(const Float4Data &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }

    void set(float x_, float y_, float z_, float w_)
    {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }

    /* lane `index` of the four (FUN_002a49d0 reads them at a signed index) */
    float operator[](int index) const
    {
        return (&x)[index];
    }

    float &operator[](int index)
    {
        return (&x)[index];
    }

    /* the four read whole into the vector register, an aligned load
     * (`vmovaps xmm0, [rax + 0x2f0]`
     * at 0x100e43b, the pointing camera's rotation in FUN_0100e3e0) */
    Vec4 vector() const
    {
        return _mm_load_ps(&x);
    }

    /* the four floats as plain data: the same lanes without the vector's
     * alignment. A reader that takes an aligned vector as four floats copies
     * it with an unaligned move: a joint's +0x120 at 0x4d1be6 and 0x757fd1,
     * its +0x140 at 0xd1084b, a bone's +0x240 and +0x250 at 0xd49975 and
     * 0xd49982 (`vmovups`). The one cast between the two layouts lives here:
     * both are four floats in order, only the alignment differs. */
    operator const Float4Data &() const
    {
        return *reinterpret_cast<const Float4Data *>(this);
    }

    /* the same lanes to write, x, y and z summed on the plain data
     * (tlg_game_object014068b0.h's add). A named member, as Vector4::data() */
    Float4Data &data() /* derived name */
    {
        return *reinterpret_cast<Float4Data *>(this);
    }

    /* derived name: the same four floats as the engine's four-byte aligned
     * vector, for a function that takes a point or a direction by reference
     * whatever its alignment: FUN_01401f60's last argument, this type's
     * locals in FUN_01447490 (0x14477d2, 0x1447d61: each copied whole by
     * aligned moves) and Float4's in its other rowed callers
     * (leaf_01403320.cpp) */
    const Float4 &unaligned() const
    {
        return *reinterpret_cast<const Float4 *>(this);
    }

    /* derived name: the same for a function that writes one: FUN_01352bb0
     * stores its value unaligned (0x1352cb5) into this type's locals
     * (FUN_004ad190 and the four beside it) */
    Float4 &unaligned()
    {
        return *reinterpret_cast<Float4 *>(this);
    }
};

void FUN_0020c3b0(Float4A *rotation, float x, float y, float z); /* derived name */

/* a rotation: its lanes x, y, z, then w, held in one aligned vector. A class
 * of its own beside the vector: a property's array of four floats has two
 * readers, the flag 0x20 choosing between them, where every other element
 * type has one (FUN_0047bf70, 0x47c638). Named after the executable's own
 * name for the kind, beside "Vector4" in the curves' type table (0xbf9780);
 * its members' names are derived. Handed whole by its address: the frame's
 * is an argument of the product and the source of the frame's copy through
 * one address (0x13da5d6). */
struct Quaternion {
    Quaternion() {}

    Quaternion(float x, float y, float z, float w) : xyzw(x, y, z, w) {}

    /* the rotation of three angles in degrees (FUN_0034e690: made at -0xf0 by
     * the call at 0x34ebcb, copied to -0xe0) */
    Quaternion(float x, float y, float z)
    {
        FUN_0020c3b0(&xyzw, x, y, z);
    }

    explicit Quaternion(const Float4A &o) : xyzw(o) {}

    explicit Quaternion(const Float4Data &o) : xyzw(o) {}

    explicit Quaternion(const Vector4 &o) : xyzw(o) {}

    Float4A xyzw; /* derived name */
};

/* derived name: the x axis, defined with the points (float4_points.cpp):
 * assigned to a Float4A at +0x90 and to a Float4 at +0xb4 by FUN_00e90cb0
 * and FUN_00e91f20 (`mov edx, 0x3f800000; vmovd xmm0, edx`: the value
 * reaches the link as integers) */
extern const Float4Data FLOAT4_X; /* derived name */

/* derived name: the z axis, a constant each unit sees: copied to +0x70 and
 * +0x80 by FUN_0042d4e0 (`mov eax, 0x3f800000; vmovd xmm1, eax` stored at
 * +0x78, the 1 at +0x88 a 64-bit integer store) and by SimpleAi2Ext's
 * constructor, whose creator FUN_0042c640 keeps the constructor's own
 * vectors (`mov ecx, 0x3f800000; vmovd xmm1, ecx` at 0x42c75c: the copies
 * integer constants before the unit's vectoriser) */
static const Float4Data FLOAT4_Z = {0.0f, 0.0f, 1.0f, 0.0f}; /* derived name */

/* derived names: three floats constant-initialised the same way, -90, 90 and
 * 90: copied to +0x54 by FUN_005aa770 (the 8-byte store of the first two at
 * 0x5aa8c8, then the third at 0x5aa8cc: the values reach the link as integers) */
struct Float3Data { /* derived name */
    float x;
    float y;
    float z;
};

extern const Float3Data FLOAT3_LIMITS_90; /* derived name */

/* derived names: the vector FUN_00f541c0 makes of the three floats about the
 * axis it is given (the axis read as two lanes and a third, `vmovq` and
 * `vmovss` at 0xf541d6), returned through the hidden pointer; called by
 * FUN_013d0100 with an object's axis and by FUN_0140c010 and FUN_01436020
 * with their units' VECTOR_X and VECTOR_Z. Its body is not written. */
Float4A FUN_00f541c0(const Float4Data &axis, float x, float y, float z); /* derived name */

#endif
