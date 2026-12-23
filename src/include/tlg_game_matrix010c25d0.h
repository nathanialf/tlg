/* src/include/tlg_game_matrix010c25d0.h: a rotation as four rows, built by
 * FUN_00f52470 from three points and read back as a quaternion by
 * FUN_013cee80. Every name here is derived. */
#ifndef TLG_GAME_MATRIX010C25D0_H
#define TLG_GAME_MATRIX010C25D0_H

#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_game_rotation.h"

/* derived name: a vector's squared length from its three floats. A function
 * of its own: FUN_00f52470's third sum (0xf5258a) adds y's square to x's
 * where its three squares rank alike, the order the function's own body gets
 * from its parameters' ranks before it is inlined (Reassociate.cpp getRank,
 * LinearizeExprTree). */
inline float lengthSquared(float x, float y, float z) /* derived name */
{
    return x * x + y * y + z * z;
}

/* derived name: the dot product of two vectors from their floats, a function
 * of its own for the same reason: FUN_00f85680 and its two copies add x's
 * product to y's in all three of theirs (0xf85768, 0xf857c2, 0xf857c6). */
inline float dot(float ax, float ay, float az, float bx, float by, float bz) /* derived name */
{
    return ax * bx + ay * by + az * bz;
}

/* derived name: a point less a position given as three floats, the point's
 * w kept. Out of line (func_00f509e0.cpp): the link inlines it into
 * FUN_011b0780 and its twins after their units have paired the squares of
 * the two differences, so the base subtracts lane by lane (`vsubss`) and
 * pairs the results (`vinsertps`, 0x11b07e9). */
Float4A relativeTo(const Float4A &point, float x, float y, float z); /* derived name */

/* derived name: a vector's x, y and z made a unit, its w left alone. Out of
 * line beside relativeTo: inlined by the link, its scale is the first
 * operand of the three products (0x11b08e4) and the vector's four stores
 * before it leave only the w (0x11b08bc) */
void makeUnit(Float4A &v); /* derived name */

/* derived name: four rows, as FUN_00f52470 writes them and FUN_013cee80
 * reads its diagonal (+0x0, +0x14, +0x28) */
struct Matrix010c25d0 { /* derived name */
    Vec4 rows[4];

    /* derived name: the matrix's rotation as a quaternion, w not negative */
    void getRotation(Vector4Loop &rotation) const;
};

/* derived name: a rotation looking from a point toward another, its up
 * toward a third, as four rows; 0 when the points are too close */
int FUN_00f52470(Matrix010c25d0 *out, const Float4A *upPoint, float fromX, float fromY, float fromZ,
                 float toX, float toY, float toZ, int axes); /* derived name */
/* derived name: a rotation's quaternion from its matrix, into its four floats:
 * the callers hand it two classes, one that holds an array (its slot beside
 * the matrix's: 0xff3dab, 0x11b0a52) and one that does not (its slot below
 * the other vectors': 0x13df9d1, 0xf6ae79) */
void FUN_013cee80(float *rotation, const Matrix010c25d0 *matrix); /* derived name */

inline void Matrix010c25d0::getRotation(Vector4Loop &rotation) const
{
    Vector4Loop q;
    FUN_013cee80(q.v, this);
    makeWPositive(q);
    rotation = q;
}

#endif
