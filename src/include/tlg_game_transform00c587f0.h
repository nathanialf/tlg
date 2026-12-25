/* src/include/tlg_game_transform00c587f0.h: a scene node's transform and
 * the functions that bring it up to date and set it (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TRANSFORM00C587F0_H
#define TLG_GAME_TRANSFORM00C587F0_H

#include "tlg_game_matrix01343890.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_quaternion.h"
#include "tlg_math.h"

/* the node's 4x4 transform: four aligned rows (Matrix01343890), the matrix
 * FUN_01343890 writes: FUN_009ff690 hands FUN_00c587f0 the one it built
 * (rdi = r13 at 0x9ffd69, rsi = r13 at 0x9ffd94); Object016b85e0 holds it
 * at +0x70, read by FUN_0082abe0 as one (two 32-byte moves, `vmovups ymm0,
 * [r12+0x70]` and `[r12+0x90]` at 0x82b1c1) */
/* the node's transform at +0x70 */
inline const Matrix01343890 &localTransform(const Object016b85e0 *node) /* derived name */
{
    return node->localMatrix;
}

/* derived names: the node and its parents brought up to date
 * (leaf_00c59ef0.cpp) */
/* derived name: a point through the matrix (its rows scaled by the point's
 * coordinates, the fourth added) and scaled by one over the fourth component
 * it gets (FUN_00e6bc60: the fourth column's sum at 0xe6c0b5 to 0xe6c0fd, one
 * `vdivss` of 1.0 by it at 0xe6c160, x and y by it as a pair at 0xe6c187, z at
 * 0xe6c1c1; the second point's at 0xe6c204, 0xe6c23b and 0xe6c248). INFERRED
 * from the registers of Object016aed28's slot 45: the point is read in place,
 * a lane as its term is made (z takes xmm4 at 0x83ff6f, behind the products of
 * x and y in xmm2 and xmm3, 0x83ff84 and 0x83ff94) */
inline Float4A projected(const Matrix01343890 &matrix, const Float4A &point)
{
    const float w = point.x * matrix.rows[0][3] + point.y * matrix.rows[1][3] +
                    point.z * matrix.rows[2][3] + matrix.rows[3][3];
    const float scale = 1.0f / w;
    return Float4A((point.x * matrix.rows[0][0] + point.y * matrix.rows[1][0] +
                    point.z * matrix.rows[2][0] + matrix.rows[3][0]) *
                       scale,
                   (point.x * matrix.rows[0][1] + point.y * matrix.rows[1][1] +
                    point.z * matrix.rows[2][1] + matrix.rows[3][1]) *
                       scale,
                   (point.x * matrix.rows[0][2] + point.y * matrix.rows[1][2] +
                    point.z * matrix.rows[2][2] + matrix.rows[3][2]) *
                       scale,
                   1.0f);
}

/* derived name: the matrix's inverse by cofactors over the 2x2 minors of its last two and its first
 * two columns, the identity when the determinant's size is not over 1e-5 (FUN_00e6bc60: `vandps;
 * vucomiss [0x14d9f80]; jbe` at 0xe6c332, the four identity rows from 0x1557390 at 0xe6c596). The
 * determinant goes down the first column over the first row's minors with the signs in turn (+ - + -:
 * 0xf917d0, 0xd4fb05, 0x8f4a1f, 0x97f2cc and 0x97c822, each the size's test), each minor
 * made once; the second and the fourth of the row take the negated scale, as in the other rows (the
 * second at 0xf9193a, 0xd4fca3, 0x8f4bd8, 0x97f429, 0x97c9d5 and 0x133c009). FUN_00e6bc60 holds the
 * second turned, under the plain scale (0xe6c3c7 to 0xe6c441): its side vector has no y, so the minor
 * is not in the determinant there and has that one use. Local to its unit: the argument's zeros are
 * folded and the first three rows stored lane by lane (0xe6c439 to 0xe6c52e), so it was in line
 * before the unit's vectoriser. The minors of the first two columns are
 * made behind the test: the base keeps the sign of up.x over 0xe6c3cf and 0xe6c3f4, which this build
 * folds away when they stand ahead of it. The determinant is written whole, each element of the first
 * column ahead of its minor: FUN_007563b0 multiplies m[1][1] by the minor and not the minor by
 * m[1][1] (0x756515, 0x7564ff), and the third and fourth minors by their elements (0x756569, 0x75659b),
 * the order of a load made after the element's. INFERRED: the size as a choice of two (one `vandps` either way);
 * a sum under fabsf() gives the vectoriser no pair, and the base has one. */
static inline Matrix01343890 inverse(const Matrix01343890 &matrix)
{
    const Float4A *m = matrix.rows;
    Matrix01343890 result;
    const float zw01 = m[0][2] * m[1][3] - m[0][3] * m[1][2];
    const float zw02 = m[0][2] * m[2][3] - m[0][3] * m[2][2];
    const float zw03 = m[0][2] * m[3][3] - m[0][3] * m[3][2];
    const float zw12 = m[1][2] * m[2][3] - m[1][3] * m[2][2];
    const float zw13 = m[1][2] * m[3][3] - m[1][3] * m[3][2];
    const float zw23 = m[2][2] * m[3][3] - m[2][3] * m[3][2];
    const float determinant = m[0][0] * (m[1][1] * zw23 - m[2][1] * zw13 + m[3][1] * zw12) -
                              m[1][0] * (m[0][1] * zw23 - m[2][1] * zw03 + m[3][1] * zw02) +
                              m[2][0] * (m[0][1] * zw13 - m[1][1] * zw03 + m[3][1] * zw01) -
                              m[3][0] * (m[0][1] * zw12 - m[1][1] * zw02 + m[2][1] * zw01);
    if ((determinant > 0.0f ? determinant : -determinant) > 1e-5f) {
        const float xy01 = m[0][0] * m[1][1] - m[0][1] * m[1][0];
        const float xy02 = m[0][0] * m[2][1] - m[0][1] * m[2][0];
        const float xy03 = m[0][0] * m[3][1] - m[0][1] * m[3][0];
        const float xy12 = m[1][0] * m[2][1] - m[1][1] * m[2][0];
        const float xy13 = m[1][0] * m[3][1] - m[1][1] * m[3][0];
        const float xy23 = m[2][0] * m[3][1] - m[2][1] * m[3][0];
        const float scale = 1.0f / determinant;
        const float negatedScale = -scale;
        result.rows[0][0] = (m[1][1] * zw23 - m[2][1] * zw13 + m[3][1] * zw12) * scale;
        result.rows[0][1] = (m[0][1] * zw23 - m[2][1] * zw03 + m[3][1] * zw02) * negatedScale;
        result.rows[0][2] = (m[0][1] * zw13 - m[1][1] * zw03 + m[3][1] * zw01) * scale;
        result.rows[0][3] = (m[0][1] * zw12 - m[1][1] * zw02 + m[2][1] * zw01) * negatedScale;
        result.rows[1][0] = (m[1][0] * zw23 - m[2][0] * zw13 + m[3][0] * zw12) * negatedScale;
        result.rows[1][1] = (m[0][0] * zw23 - m[2][0] * zw03 + m[3][0] * zw02) * scale;
        result.rows[1][2] = (m[0][0] * zw13 - m[1][0] * zw03 + m[3][0] * zw01) * negatedScale;
        result.rows[1][3] = (m[0][0] * zw12 - m[1][0] * zw02 + m[2][0] * zw01) * scale;
        result.rows[2][0] = (m[1][3] * xy23 - m[2][3] * xy13 + m[3][3] * xy12) * scale;
        result.rows[2][1] = (m[0][3] * xy23 - m[2][3] * xy03 + m[3][3] * xy02) * negatedScale;
        result.rows[2][2] = (m[0][3] * xy13 - m[1][3] * xy03 + m[3][3] * xy01) * scale;
        result.rows[2][3] = (m[0][3] * xy12 - m[1][3] * xy02 + m[2][3] * xy01) * negatedScale;
        result.rows[3][0] = (m[1][2] * xy23 - m[2][2] * xy13 + m[3][2] * xy12) * negatedScale;
        result.rows[3][1] = (m[0][2] * xy23 - m[2][2] * xy03 + m[3][2] * xy02) * scale;
        result.rows[3][2] = (m[0][2] * xy13 - m[1][2] * xy03 + m[3][2] * xy01) * negatedScale;
        result.rows[3][3] = (m[0][2] * xy12 - m[1][2] * xy02 + m[2][2] * xy01) * scale;
    } else {
        const Row016b85e0 axisX = {1.0f, 0.0f, 0.0f, 0.0f};
        const Row016b85e0 axisY = {0.0f, 1.0f, 0.0f, 0.0f};
        const Row016b85e0 axisZ = {0.0f, 0.0f, 1.0f, 0.0f};
        const Row016b85e0 axisW = {0.0f, 0.0f, 0.0f, 1.0f};
        result.setRow(0, axisX);
        result.setRow(1, axisY);
        result.setRow(2, axisZ);
        result.setRow(3, axisW);
    }
    return result;
}

void FUN_013435f0(Quaternion *out, const Matrix01343890 *matrix); /* derived name */

/* derived name: the length of a row's first three lanes */
static inline float lengthOf(const Float4A &row)
{
    return sqrtf(row.x * row.x + row.y * row.y + row.z * row.z);
}

/* derived name: a node's position, rotation and scale made again from a
 * transform: the fourth row, the quaternion of the rotation and the three
 * rows' lengths. In line at three sites (0xc562ec, 0xc58cd8, 0xc58e70); its
 * rotation lies in FUN_00c55dd0's frame before that function's own
 * temporary ([rsp+0x50] at 0xc55ff5, [rsp+0x48] at 0xc55e90), where the
 * inliner puts a callee's locals */
static inline void setTransform(Object016b85e0 *node, const Matrix01343890 &transform)
{
    node->position = transform.position();
    Quaternion rotation;
    FUN_013435f0(&rotation, &transform);
    node->rotation.xyzw =
        Float4A(rotation.xyzw.x, rotation.xyzw.y, rotation.xyzw.z, rotation.xyzw.w);
    node->scale = Float4A(lengthOf(transform.rows[0]), lengthOf(transform.rows[1]),
                          lengthOf(transform.rows[2]), 1.0f);
}

void FUN_00c59ef0(Object016b85e0 *node);
/* derived name: the node's transform set from the one given (flags 0 from
 * FUN_0082abe0, 1 from FUN_008d9380); not traced */
void FUN_00c587f0(Object016b85e0 *node, const Matrix01343890 *transform, int flags);
/* derived name: the node's scale at +0x130 set (FUN_008d9380 sets ones,
 * then puts the old one back); not traced */
void FUN_00c581c0(Object016b85e0 *node, const Float4A *scale);

/* the node and its parents brought up to date (FUN_00c59ef0) under the
 * world's reader lock (as leaf_00e6d420.cpp's) */
static inline void updateTransform(Object016b85e0 *node) /* derived name */
{
    D_5938c40->world->lockRead();
    FUN_00c59ef0(node);
    D_5938c40->world->unlockRead();
}

#endif
