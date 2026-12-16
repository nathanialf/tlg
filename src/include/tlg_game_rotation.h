/* src/include/tlg_game_rotation.h: a rotation held in a four-lane vector
 * (x, y, z, then w) and the steps the game region applies to one in place
 * (docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ROTATION_H
#define TLG_GAME_ROTATION_H

#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_game_vector.h"
#include "tlg_game_vector00fdab40.h"

/* derived name: the product of two rotations, written to its first
 * argument (1,442 calls) */
void FUN_013439c0(void *product, const void *first, const void *second); /* derived name */

/* derived name: a point turned in place by a rotation and returned
 * (leaf_0134b990.cpp; 1,111 calls, never inlined in the base) */
Float4A *FUN_0134b990(const Float4A *rotation, Float4A *point); /* derived name */

/* derived name: a vector turned by a rotation and handed back by value: the
 * vector copied into an aligned local of the helper's own (inlined, its slot
 * is the frame's first: FUN_01401a00's -0x40 above the caller's locals at
 * -0x50 to -0x80), turned in place by FUN_0134b990 and read back lane by
 * lane, each a float, through the pointer it returns (0x1401c8e: x, y and z
 * `vmovss`, w a 4-byte integer move) */
inline Float4A turned(const Float4A &rotation, const Float4 &vector) /* derived name */
{
    Float4A point(vector.x, vector.y, vector.z, vector.w);
    const Float4A &moved = *FUN_0134b990(&rotation, &point);
    return Float4A(moved[0], moved[1], moved[2], moved[3]);
}

/* derived name: a rotation followed by another in place: the product made in
 * a local of the helper's own and copied back (FUN_00c09610: the inlined
 * local's slot is the frame's first, `lea rdi, [rbp-0x30]` above the
 * operands' -0x40 and -0x50, and `vmovaps` copies it back before the push) */
inline void rotateBy(Float4A &rotation, const Float4A &by)
{
    Float4A product;
    FUN_013439c0(&product, &rotation, &by);
    rotation = product;
}

/* derived name: the product of two rotations handed back by value: the
 * call's temporary is a slot of its own with no lifetime end, so two calls
 * in the arms of a choice stay two calls with two slots (FUN_01435930:
 * -0x70 and -0x80 beside the axis at -0x40) */
inline Float4A product(const Float4A &first, const Float4A &second) /* derived name */
{
    Float4A result;
    FUN_013439c0(&result, &first, &second);
    return result;
}

/* derived name: the rotation turned to the half where w is not negative,
 * lane by lane against the including unit's VECTOR_ZERO: the lanes read
 * once into a plain copy (one unaligned vector load, w its lane 3 by
 * `vpermilps 0xe7`), each lane's test before the negation (the three zero
 * lanes loaded before the negation's `vxorps` is stored, the first folded
 * into `vucomiss`), the negation in memory, and each lane picked from it
 * or from the rotation (an address picked, then an integer load), all four
 * read before the four stores (FUN_013d4610 and its copies) */
inline void makeWPositive(Vec4 &q) /* derived name */
{
    const Float4Data v = {lane(q, 0), lane(q, 1), lane(q, 2), lane(q, 3)};
    const float w = v.w;
    bool below[4];
    for (int k = 0; k < 4; ++k)
        below[k] = w < lane(VECTOR_ZERO.v, k);
    Vec4 neg;
    for (int k = 0; k < 4; ++k)
        lane(neg, k) = -(&v.x)[k];
    Vec4 r;
    for (int k = 0; k < 4; ++k)
        lane(r, k) = below[k] ? lane(neg, k) : lane(q, k);
    for (int k = 0; k < 4; ++k)
        lane(q, k) = lane(r, k);
}

/* derived name: the same with the negation a plain record of four floats and
 * each lane read from the record picked, the negation or the rotation seen
 * as one: outside a loop the negation's address is made once at the
 * function's entry (the record takes its vector type from the one store and
 * the picks keep the record's, InstCombine's cast of the allocation), where
 * the form above makes it after the first copy (FUN_013e5c50) */
inline void makeWPositiveRecord(Float4A &q) /* derived name */
{
    const Float4Data &value = q;
    const Float4Data v = {value.x, value.y, value.z, value.w};
    const float w = v.w;
    bool below[4];
    for (int k = 0; k < 4; ++k)
        below[k] = w < lane(VECTOR_ZERO.v, k);
    Float4Data neg;
    for (int k = 0; k < 4; ++k)
        (&neg.x)[k] = -(&v.x)[k];
    Vec4 r;
    for (int k = 0; k < 4; ++k)
        lane(r, k) = (&(below[k] ? neg : value).x)[k];
    q.x = lane(r, 0);
    q.y = lane(r, 1);
    q.z = lane(r, 2);
    q.w = lane(r, 3);
}

/* derived name: the same for a rotation held as four floats (Float4A): the
 * negation is a rotation of its own built from the four negated lanes, the
 * four negations before its four stores (one aligned vector store once the
 * lanes are vectorised, which also gives it its vector type and leaves its
 * address made once at the function's entry; four `vxorps` and then four
 * `vmovss` into a 16-byte aligned slot where the lanes come from four
 * registers: FUN_013cee80's tail at 0x13cf15b), and each lane is read from
 * the one picked, the negation or the rotation (FUN_010c25d0, FUN_013eb0a0
 * and their copies) */
inline void makeWPositive(Float4A &q) /* derived name */
{
    const Float4Data &value = q;
    const Float4Data v = {value.x, value.y, value.z, value.w};
    const float w = v.w;
    bool below[4];
    for (int k = 0; k < 4; ++k)
        below[k] = w < lane(VECTOR_ZERO.v, k);
    Float4A neg(-v.x, -v.y, -v.z, -v.w);
    Float4Data r;
    for (int k = 0; k < 4; ++k)
        (&r.x)[k] = (&(below[k] ? neg : q).x)[k];
    q = r;
}

/* derived name: the same for a rotation held as the four-float vector whose
 * lanes carry a float's alignment (Vector4Loop): the rotation copied lane by
 * lane, the negation a vector of its own built from the four negated lanes
 * (four `vxorps`, then four `vmovss`: FUN_013cee80's tail at 0x13cf15b), each
 * lane read from the one picked, the negation or the rotation (an address
 * picked, then an integer load, 0x13cf17f), all four read before the four
 * stores (0x13cf1b0) */
inline void makeWPositive(Vector4Loop &q) /* derived name */
{
    const Vector4Loop v(q);
    const float w = v.v[3];
    bool below[4];
    for (int k = 0; k < 4; ++k)
        below[k] = w < lane(VECTOR_ZERO.v, k);
    const Vector4Loop neg(-v.v[0], -v.v[1], -v.v[2], -v.v[3]);
    float r[4];
    for (int k = 0; k < 4; ++k)
        r[k] = (below[k] ? neg : q).v[k];
    q = Vector4Loop(r[0], r[1], r[2], r[3]);
}

/* derived name: a vector set lane by lane from a constant first copied
 * into four plain floats (two 64-bit loads, then four 32-bit stores: the
 * copy reaches the lanes as integers, FUN_013cf950 at 0x13cfa4b) */
inline void setLanes(Vec4 &dst, const Vector4 &src) /* derived name */
{
    const Float4A value(src);
    lane(dst, 0) = value.x;
    lane(dst, 1) = value.y;
    lane(dst, 2) = value.z;
    lane(dst, 3) = value.w;
}

/* derived name: a vector constant's four lanes as plain floats, by value
 * (cookbook 18022). The value is built in the caller's storage, which the
 * function knows no other pointer reaches, so the lane stores cannot change
 * the constant and each 64-bit half of it is read once, right before its two
 * 32-bit stores (`mov rax, [W]; mov [rbx+0x4b0], eax; shr rax, 0x20;
 * mov [rbx+0x4b4], eax; mov rax, [W+8]; ...` at 0x1215ee4); a copy straight
 * into a member reads four 32-bit lanes, and setLanes reads both halves
 * first. The form is in 50 functions of the game at 164 sites, the first
 * destination through a pointer in 19 and on the stack in 31 */
inline Float4 lanes(const Vector4 &src) /* derived name */
{
    return Float4(reinterpret_cast<const Float4Data &>(src));
}

#endif
