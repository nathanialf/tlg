/* src/include/tlg_game_vector00fdab40.h: the four-float vector of the walk
 * toward a target that FUN_00fdab40 and its eleven copies take (the vector
 * form of FUN_00fbcff0's walk), read from their bytes. Every name here is
 * derived. */
#ifndef TLG_GAME_VECTOR00FDAB40_H
#define TLG_GAME_VECTOR00FDAB40_H

#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: four floats, 16-byte aligned, every operation a loop over
 * the four of them. A loop's reads carry the alignment of a float, so the
 * four reads a vector read is made of are one unaligned load (`vmovups`);
 * a whole vector assigned is an aligned copy (`vmovaps` stores, and the
 * `vmovaps` load of the snap to the target). Copied element by element, so
 * a vector returned by value travels through the hidden pointer and stays
 * one vector, not two halves in two registers. */
struct alignas(16) Vector4Loop { /* derived name */
    float v[4];

    Vector4Loop() {}

    /* from its four floats: the four values are made before the four
     * stores (FUN_013cee80's negation, four `vxorps` at 0x13cf15b and then
     * four `vmovss` into the 16-byte aligned slot at 0x13cf16b) */
    Vector4Loop(float x, float y, float z, float w)
    {
        v[0] = x;
        v[1] = y;
        v[2] = z;
        v[3] = w;
    }

    /* from one vector, stored whole and aligned: a foot whose zeros are made so keeps the place's and
     * the last place's as one `vmovaps` each (0x1036403, 0x10364d0; Foot016c0f58) */
    explicit Vector4Loop(Vec4 value)
    {
        _mm_store_ps(v, value);
    }

    /* its four floats set at once: the four values are made first and the
     * four stores, each with a float's alignment, are one unaligned store
     * (`vmovups [rdi]`, FUN_013cee80 at 0x13cf003) */
    void set(float x, float y, float z, float w)
    {
        v[0] = x;
        v[1] = y;
        v[2] = z;
        v[3] = w;
    }

    Vector4Loop(const Vector4Loop &o)
    {
        for (int i = 0; i < 4; ++i)
            v[i] = o.v[i];
    }

    /* from a rotation held as a Float4A: one aligned vector copied whole
     * (FUN_00ff5660 keeps a joint's frame so: `vmovaps` at 0xff5ae0 and
     * 0xff5ae8; FUN_00ff4510's product at 0xff49a4) */
    Vector4Loop &operator=(const Float4A &o)
    {
        _mm_store_ps(v, o.vector());
        return *this;
    }

    /* lane `index` of the four */
    float operator[](int index) const
    {
        return v[index];
    }

    float &operator[](int index)
    {
        return v[index];
    }

    /* the four read whole into the vector register: with a float's
     * alignment, one unaligned load (`vmovups xmm7, [rdx]` at 0xf6ee7e) */
    Vec4 vector() const
    {
        return _mm_loadu_ps(v);
    }

    /* the same four as the aligned floats FUN_0134b990 turns in place, as
     * Vector4::floats() (tlg_game_vector.h): one object is handed to it
     * (0x10467d0, 0x10467fb) and to the walk FUN_01047230 (0x1046a1c) */
    Float4A &floats() /* derived name */
    {
        return *reinterpret_cast<Float4A *>(v);
    }

    /* the four floats as plain data (tlg_math.h): the same lanes in order */
    operator const Float4Data &() const
    {
        return *reinterpret_cast<const Float4Data *>(v);
    }
};

inline Vector4Loop operator-(const Vector4Loop &a, const Vector4Loop &b)
{
    Vector4Loop r;
    for (int i = 0; i < 4; ++i)
        r.v[i] = a.v[i] - b.v[i];
    return r;
}

inline Vector4Loop operator-(const Vector4Loop &a)
{
    Vector4Loop r;
    for (int i = 0; i < 4; ++i)
        r.v[i] = -a.v[i];
    return r;
}

inline Vector4Loop operator+(const Vector4Loop &a, const Vector4Loop &b)
{
    Vector4Loop r;
    for (int i = 0; i < 4; ++i)
        r.v[i] = a.v[i] + b.v[i];
    return r;
}

inline Vector4Loop operator*(float s, const Vector4Loop &a)
{
    Vector4Loop r;
    for (int i = 0; i < 4; ++i)
        r.v[i] = s * a.v[i];
    return r;
}

inline Vector4Loop operator*(const Vector4Loop &a, float s)
{
    Vector4Loop r;
    for (int i = 0; i < 4; ++i)
        r.v[i] = a.v[i] * s;
    return r;
}

inline Vector4Loop operator/(const Vector4Loop &a, float s)
{
    const float inv = 1.0f / s;
    Vector4Loop r;
    for (int i = 0; i < 4; ++i)
        r.v[i] = a.v[i] * inv;
    return r;
}

inline float dot(const Vector4Loop &a, const Vector4Loop &b)
{
    float r = 0.0f;
    for (int i = 0; i < 4; ++i)
        r += a.v[i] * b.v[i];
    return r;
}

#endif
