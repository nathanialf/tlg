/* src/include/tlg_game_transform00c587f0.h: a scene node's transform and
 * the functions that bring it up to date and set it (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TRANSFORM00C587F0_H
#define TLG_GAME_TRANSFORM00C587F0_H

#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

/* derived name: a node's 4x4 transform, four rows of four floats (+0x70 of
 * Object016b85e0, read by FUN_0082abe0 as one: its copy is two 32-byte
 * moves, `vmovups ymm0, [r12+0x70]` and `[r12+0x90]` at 0x82b1c1) */
struct Matrix0082abe0 { /* derived name */
    float m[4][4];
};

/* the node's transform at +0x70 (Object016b85e0's header names only its
 * first row there) */
inline const Matrix0082abe0 &localTransform(const Object016b85e0 *node) /* derived name */
{
    return *reinterpret_cast<const Matrix0082abe0 *>(&node->unknown70);
}

/* derived names: the node and its parents brought up to date
 * (leaf_00c59ef0.cpp) */
/* derived name: a point through the matrix (its rows scaled by the point's
 * coordinates, the fourth added) and divided by the fourth component it gets
 * (FUN_00e6bc60: the fourth column's sum at 0xe6c0e4 to 0xe6c110, `vdivss` of
 * 1.0 by it at 0xe6c160) */
inline Float4A projected(const Matrix0082abe0 &matrix, float x, float y, float z)
{
    const float w = x * matrix.m[0][3] + y * matrix.m[1][3] + z * matrix.m[2][3] + matrix.m[3][3];
    return Float4A(
        (x * matrix.m[0][0] + y * matrix.m[1][0] + z * matrix.m[2][0] + matrix.m[3][0]) / w,
        (x * matrix.m[0][1] + y * matrix.m[1][1] + z * matrix.m[2][1] + matrix.m[3][1]) / w,
        (x * matrix.m[0][2] + y * matrix.m[1][2] + z * matrix.m[2][2] + matrix.m[3][2]) / w, 1.0f);
}

/* derived name: the matrix's inverse by cofactors over the 2x2 minors of
 * its last two and its first two columns, the identity when the
 * determinant's size is not over 1e-5 (FUN_00e6bc60: `vandps; vucomiss
 * [0x14d9f80]; jbe` at 0xe6c332, the four identity rows from 0x1557390 at
 * 0xe6c596; leaf_008f3160.cpp holds the fourth row's form in line) */
inline Matrix0082abe0 inverse(const Matrix0082abe0 &matrix)
{
    const float (*m)[4] = matrix.m;
    Matrix0082abe0 result;
    const float zw01 = m[0][2] * m[1][3] - m[0][3] * m[1][2];
    const float zw02 = m[0][2] * m[2][3] - m[0][3] * m[2][2];
    const float zw03 = m[0][2] * m[3][3] - m[0][3] * m[3][2];
    const float zw12 = m[1][2] * m[2][3] - m[1][3] * m[2][2];
    const float zw13 = m[1][2] * m[3][3] - m[1][3] * m[3][2];
    const float zw23 = m[2][2] * m[3][3] - m[2][3] * m[3][2];
    const float xy01 = m[0][0] * m[1][1] - m[0][1] * m[1][0];
    const float xy02 = m[0][0] * m[2][1] - m[0][1] * m[2][0];
    const float xy03 = m[0][0] * m[3][1] - m[0][1] * m[3][0];
    const float xy12 = m[1][0] * m[2][1] - m[1][1] * m[2][0];
    const float xy13 = m[1][0] * m[3][1] - m[1][1] * m[3][0];
    const float xy23 = m[2][0] * m[3][1] - m[2][1] * m[3][0];
    const float determinant =
        xy01 * zw23 - xy02 * zw13 + xy03 * zw12 + xy12 * zw03 - xy13 * zw02 + xy23 * zw01;
    if (fabsf(determinant) > 1e-5f) {
        const float scale = 1.0f / determinant;
        result.m[0][0] = (m[1][1] * zw23 - m[2][1] * zw13 + m[3][1] * zw12) * scale;
        result.m[0][1] = (m[2][1] * zw03 - m[0][1] * zw23 - m[3][1] * zw02) * scale;
        result.m[0][2] = (m[0][1] * zw13 - m[1][1] * zw03 + m[3][1] * zw01) * scale;
        result.m[0][3] = (m[1][1] * zw02 - m[0][1] * zw12 - m[2][1] * zw01) * scale;
        result.m[1][0] = (m[2][0] * zw13 - m[1][0] * zw23 - m[3][0] * zw12) * scale;
        result.m[1][1] = (m[0][0] * zw23 - m[2][0] * zw03 + m[3][0] * zw02) * scale;
        result.m[1][2] = (m[1][0] * zw03 - m[0][0] * zw13 - m[3][0] * zw01) * scale;
        result.m[1][3] = (m[0][0] * zw12 - m[1][0] * zw02 + m[2][0] * zw01) * scale;
        result.m[2][0] = (m[1][3] * xy23 - m[2][3] * xy13 + m[3][3] * xy12) * scale;
        result.m[2][1] = (m[2][3] * xy03 - m[0][3] * xy23 - m[3][3] * xy02) * scale;
        result.m[2][2] = (m[0][3] * xy13 - m[1][3] * xy03 + m[3][3] * xy01) * scale;
        result.m[2][3] = (m[1][3] * xy02 - m[0][3] * xy12 - m[2][3] * xy01) * scale;
        result.m[3][0] = (m[2][2] * xy13 - m[1][2] * xy23 - m[3][2] * xy12) * scale;
        result.m[3][1] = (m[0][2] * xy23 - m[2][2] * xy03 + m[3][2] * xy02) * scale;
        result.m[3][2] = (m[1][2] * xy03 - m[0][2] * xy13 - m[3][2] * xy01) * scale;
        result.m[3][3] = (m[0][2] * xy12 - m[1][2] * xy02 + m[2][2] * xy01) * scale;
    } else {
        result.m[0][0] = 1.0f;
        result.m[0][1] = 0.0f;
        result.m[0][2] = 0.0f;
        result.m[0][3] = 0.0f;
        result.m[1][0] = 0.0f;
        result.m[1][1] = 1.0f;
        result.m[1][2] = 0.0f;
        result.m[1][3] = 0.0f;
        result.m[2][0] = 0.0f;
        result.m[2][1] = 0.0f;
        result.m[2][2] = 1.0f;
        result.m[2][3] = 0.0f;
        result.m[3][0] = 0.0f;
        result.m[3][1] = 0.0f;
        result.m[3][2] = 0.0f;
        result.m[3][3] = 1.0f;
    }
    return result;
}

void FUN_00c59ef0(Object016b85e0 *node);
/* derived name: the node's transform set from the one given (flags 0 from
 * FUN_0082abe0, 1 from FUN_008d9380); not traced */
void FUN_00c587f0(Object016b85e0 *node, const Matrix0082abe0 *transform, int flags);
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
