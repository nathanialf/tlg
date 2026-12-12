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

/* derived name: four rows, as FUN_00f52470 writes them and FUN_013cee80
 * reads its diagonal (+0x0, +0x14, +0x28) */
struct Matrix010c25d0 { /* derived name */
    Vec4 rows[4];

    /* derived name: the matrix's rotation as a quaternion, w not negative */
    void getRotation(Vector4Loop &rotation) const;
};

/* derived name: a rotation looking from a point toward another, its up
 * toward a third, as four rows; 0 when the points are too close */
int FUN_00f52470(Matrix010c25d0 *out, const Float4A *upPoint, int axes, float fromX, float fromY,
                 float fromZ, float toX, float toY, float toZ); /* derived name */
/* derived name: a rotation's quaternion from its matrix */
void FUN_013cee80(Vector4Loop *rotation, const Matrix010c25d0 *matrix); /* derived name */

inline void Matrix010c25d0::getRotation(Vector4Loop &rotation) const
{
    Vector4Loop q;
    FUN_013cee80(&q, this);
    makeWPositive(q);
    rotation = q;
}

#endif
