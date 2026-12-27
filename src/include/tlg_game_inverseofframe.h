/* src/include/tlg_game_inverseofframe.h: the inverse of a turned frame's matrix, as func_00ebf1f0.cpp and
 * func_00f909f0.cpp take it (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_INVERSEOFFRAME_H
#define TLG_GAME_INVERSEOFFRAME_H

#include "tlg_game_vector.h"

/* derived name: a turned frame's inverse by cofactors, the unit's axes where the determinant's size
 * is not over 1e-5. A text of its own beside inverse() of tlg_game_vector.h, by the base's bytes: the
 * first row's four cofactors are made once, for the determinant and for the result (0xeb8095,
 * 0xeb80b9, 0xeb80ee, 0xeb8115), where FUN_01343ce0 makes one again; and the product with the first
 * row's element is added last in the second to fourth of them (0xeb80b9, 0xeb80ee, 0xeb8115) and in
 * the result's third and fourth rows (0xeb828f to 0xeb8394). The
 * size is taken by a comparison (0xeb811d to 0xeb812f), not by fabsf() as inverseOf()'s is. The
 * executable has the same cofactors, comparison and bound a second time at 0xd4fa51 (FUN_00d4f420) and a
 * third time at 0xf9166f to 0xf91a36 (FUN_00f91500) */
static inline Matrix01343ce0 inverseOfFrame(const Matrix01343ce0 &matrix)
{
    const Float4A *m = matrix.rows;
    Matrix01343ce0 result;
    const float zw01 = m[0][2] * m[1][3] - m[0][3] * m[1][2];
    const float zw02 = m[0][2] * m[2][3] - m[0][3] * m[2][2];
    const float zw03 = m[0][2] * m[3][3] - m[0][3] * m[3][2];
    const float zw12 = m[1][2] * m[2][3] - m[1][3] * m[2][2];
    const float zw13 = m[1][2] * m[3][3] - m[1][3] * m[3][2];
    const float zw23 = m[2][2] * m[3][3] - m[2][3] * m[3][2];
    /* the determinant takes each cofactor's product as the cofactor is made (0xeb80bd, 0xeb80dd,
     * 0xeb8104, 0xeb811d) */
    const float cofactor0 = m[1][1] * zw23 - m[2][1] * zw13 + m[3][1] * zw12;
    float determinant = m[0][0] * cofactor0;
    const float cofactor1 = m[3][1] * zw02 - m[2][1] * zw03 + m[0][1] * zw23;
    determinant -= m[1][0] * cofactor1;
    const float cofactor2 = m[3][1] * zw01 - m[1][1] * zw03 + m[0][1] * zw13;
    determinant += m[2][0] * cofactor2;
    const float cofactor3 = m[2][1] * zw01 - m[1][1] * zw02 + m[0][1] * zw12;
    determinant -= m[3][0] * cofactor3;
    if ((determinant > 0.0f ? determinant : -determinant) > 1e-5f) {
        const float xy01 = m[0][0] * m[1][1] - m[0][1] * m[1][0];
        const float xy02 = m[0][0] * m[2][1] - m[0][1] * m[2][0];
        const float xy03 = m[0][0] * m[3][1] - m[0][1] * m[3][0];
        const float xy12 = m[1][0] * m[2][1] - m[1][1] * m[2][0];
        const float xy13 = m[1][0] * m[3][1] - m[1][1] * m[3][0];
        const float xy23 = m[2][0] * m[3][1] - m[2][1] * m[3][0];
        const float scale = 1.0f / determinant;
        const float negatedScale = -scale;
        result.rows[0][0] = cofactor0 * scale;
        result.rows[0][1] = cofactor1 * negatedScale;
        result.rows[0][2] = cofactor2 * scale;
        result.rows[0][3] = cofactor3 * negatedScale;
        result.rows[1][0] = (m[1][0] * zw23 - m[2][0] * zw13 + m[3][0] * zw12) * negatedScale;
        result.rows[1][1] = (m[0][0] * zw23 - m[2][0] * zw03 + m[3][0] * zw02) * scale;
        result.rows[1][2] = (m[0][0] * zw13 - m[1][0] * zw03 + m[3][0] * zw01) * negatedScale;
        result.rows[1][3] = (m[0][0] * zw12 - m[1][0] * zw02 + m[2][0] * zw01) * scale;
        result.rows[2][0] = (m[3][3] * xy12 - m[2][3] * xy13 + m[1][3] * xy23) * scale;
        result.rows[2][1] = (m[3][3] * xy02 - m[2][3] * xy03 + m[0][3] * xy23) * negatedScale;
        result.rows[2][2] = (m[3][3] * xy01 - m[1][3] * xy03 + m[0][3] * xy13) * scale;
        result.rows[2][3] = (m[2][3] * xy01 - m[1][3] * xy02 + m[0][3] * xy12) * negatedScale;
        result.rows[3][0] = (m[1][2] * xy23 - m[2][2] * xy13 + m[3][2] * xy12) * negatedScale;
        result.rows[3][1] = (m[3][2] * xy02 - m[2][2] * xy03 + m[0][2] * xy23) * scale;
        result.rows[3][2] = (m[3][2] * xy01 - m[1][2] * xy03 + m[0][2] * xy13) * negatedScale;
        result.rows[3][3] = (m[2][2] * xy01 - m[1][2] * xy02 + m[0][2] * xy12) * scale;
    } else {
        result.rows[0] = VECTOR_X.floats();
        result.rows[1] = VECTOR_Y.floats();
        result.rows[2] = VECTOR_Z.floats();
        result.rows[3] = VECTOR_W.floats();
    }
    return result;
}

#endif
