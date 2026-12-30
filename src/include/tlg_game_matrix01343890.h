/* src/include/tlg_game_matrix01343890.h: the 4x4 matrix FUN_01343890 and its
 * siblings build from a rotation and a position, read from their stores
 * (three rows of a rotation with a zero fourth lane, then the position as
 * the fourth row, copied with aligned moves). Every name here is derived. */
#ifndef TLG_GAME_MATRIX01343890_H
#define TLG_GAME_MATRIX01343890_H

#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived name: a row of the node's matrices, four floats as plain data
 * aligned 16, with no constructor: the constructor copies each row from a
 * constant (the identity's), and a copy from a constant initialiser is one
 * 16-byte load of a merged read-only constant (0x15573a0, 0x1557390,
 * 0x15573b0, 0x15573c0: `vmovaps` loads at 0xc553e8, 0xc5548c, 0xc5547c,
 * 0xc553f0, the same four in FUN_00c1e120), where four floats or a vector
 * constant would make the first a `vmovss` */
struct alignas(16) Row016b85e0 { /* derived name */
    float x;
    float y;
    float z;
    float w;
};

struct Matrix01343890 { /* derived name */

    Matrix01343890() {}

    /* copied float by float: two 32-byte moves, each stored before the next
     * is read (0x82b1c1 to 0x82b1de) */
    Matrix01343890(const Matrix01343890 &o)
    {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                rows[i][j] = o.rows[i][j];
    }

    /* from its sixteen floats, row by row: a product's sixteen sums are all
     * made before the first is stored (0xc55fec to 0xc562e3 reads each of
     * b's floats once; the same run at 0xc58a04, 0xc593cb, 0x1333d8e and
     * 0x82ae0b) */
    Matrix01343890(float m00, float m01, float m02, float m03, float m10, float m11, float m12,
                   float m13, float m20, float m21, float m22, float m23, float m30, float m31,
                   float m32, float m33)
    {
        rows[0].set(m00, m01, m02, m03);
        rows[1].set(m10, m11, m12, m13);
        rows[2].set(m20, m21, m22, m23);
        rows[3].set(m30, m31, m32, m33);
    }

    /* the position, the fourth row, its floats read by subscript: from a
     * matrix given by address they are one unaligned load (`vmovups` at
     * 0xc58e70), from a product just made its sums (0xc562ec, 0xc596b3) */
    Float4A position() const /* derived name */
    {
        return Float4A(rows[3][0], rows[3][1], rows[3][2], rows[3][3]);
    }

    /* a row copied whole from a constant (the identity's, 0xc553e8) */
    void setRow(int index, const Row016b85e0 &row) /* derived name */
    {
        memcpy(&rows[index], &row, sizeof(row));
    }

    Float4A rows[4];
};

/* derived name: the inverse of four rows by cofactors, false where the determinant's size is
 * not over 1e-5 and nothing is stored. The text is inverse()'s of tlg_game_transform00c587f0.h,
 * moved here whole: the same test and the same cofactors stand in FUN_01343ce0 (the test at
 * 0x1343f0c, the cofactors 0x1343f1a to 0x134420c) and in FUN_00208ba0 (0x209399) ahead of an
 * arm that is not inverse()'s. INFERRED to be one function for both: no byte shows the
 * boundary; the rows of inverse()'s users are its measure. FORCEINLINE as tlg_game_vector.h's
 * inverse() is: leaf_00208ba0.cpp's unit holds a call of each inverse() (FUN_01343ce0's stands
 * at 0x1343d60 to 0x13442a0, FUN_00208ba0's and FUN_013398d0's beside it), so this function
 * has two call sites in that unit and the base has no call there */
static FORCEINLINE bool invertRows(const Float4A *m, Float4A *result) /* derived name */
{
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
        result[0][0] = (m[1][1] * zw23 - m[2][1] * zw13 + m[3][1] * zw12) * scale;
        result[0][1] = (m[0][1] * zw23 - m[2][1] * zw03 + m[3][1] * zw02) * negatedScale;
        result[0][2] = (m[0][1] * zw13 - m[1][1] * zw03 + m[3][1] * zw01) * scale;
        result[0][3] = (m[0][1] * zw12 - m[1][1] * zw02 + m[2][1] * zw01) * negatedScale;
        result[1][0] = (m[1][0] * zw23 - m[2][0] * zw13 + m[3][0] * zw12) * negatedScale;
        result[1][1] = (m[0][0] * zw23 - m[2][0] * zw03 + m[3][0] * zw02) * scale;
        result[1][2] = (m[0][0] * zw13 - m[1][0] * zw03 + m[3][0] * zw01) * negatedScale;
        result[1][3] = (m[0][0] * zw12 - m[1][0] * zw02 + m[2][0] * zw01) * scale;
        result[2][0] = (m[1][3] * xy23 - m[2][3] * xy13 + m[3][3] * xy12) * scale;
        result[2][1] = (m[0][3] * xy23 - m[2][3] * xy03 + m[3][3] * xy02) * negatedScale;
        result[2][2] = (m[0][3] * xy13 - m[1][3] * xy03 + m[3][3] * xy01) * scale;
        result[2][3] = (m[0][3] * xy12 - m[1][3] * xy02 + m[2][3] * xy01) * negatedScale;
        result[3][0] = (m[1][2] * xy23 - m[2][2] * xy13 + m[3][2] * xy12) * negatedScale;
        result[3][1] = (m[0][2] * xy23 - m[2][2] * xy03 + m[3][2] * xy02) * scale;
        result[3][2] = (m[0][2] * xy13 - m[1][2] * xy03 + m[3][2] * xy01) * negatedScale;
        result[3][3] = (m[0][2] * xy12 - m[1][2] * xy02 + m[2][2] * xy01) * scale;
        return true;
    }
    return false;
}

/* derived name: the matrix's inverse, the identity where the determinant's size is not over 1e-5.
 * In line at four sites of the base: FUN_00776bd0's two (the tests at 0x776fd0 and 0x7770d0) and
 * FUN_00791820's two (0x792089, 0x792159); a second matrix is inverted twice there in the same way
 * (0x792499, 0x792588). The two of a pair share one determinant and one size. FORCEINLINE: the
 * compiler's own cost of the body is 690 against its limit of 325, and the base has no call at
 * these sites. Another computation than invertRows(): the size has its sign cleared (`vandps` at
 * 0x776fc0, 0x792075) where FUN_01343ce0 chooses between the determinant and its opposite
 * (0x1343f01 to 0x1343f06), each cofactor carries its own sign, one scale (0x777099, 0x792125)
 * serves every lane where that function turns the scale as well (0x134410c), and a matrix is
 * returned whichever way the test goes. THE ORDER OF A COFACTOR'S THREE PRODUCTS, P1, P2 and P3
 * by their rows, as the base sums them for its three matrices (the two sites of a pair share the
 * sums). The first row's first lane: (P3 - P2) + P1 for FUN_00776bd0's (0x776f32, 0x776f43) and
 * for FUN_00791820's first (0x791fcb, 0x791fdb), (P1 - P2) + P3 for its second (0x7923e5,
 * 0x7923f2). The text is written as the second has it; in FUN_00776bd0 the compiler makes the
 * other order from it. The other three lanes of that row have one order each for all three: the
 * second lane at 0x776f5a and 0x776f70, 0x791fe9 and 0x791ff9, 0x792405 and 0x79241a; the third
 * at 0x776f7c and 0x776f89, 0x79200b and 0x792024, 0x792423 and 0x792430; the fourth at 0x776f51
 * and 0x776f78, 0x79201c and 0x79202d, 0x792439 and 0x792446. The determinant reads all four. Of
 * the other rows the third lanes are read at two matrices (0x777033 to 0x77708d, 0x7920d3 to
 * 0x792119) and the first lanes at the third (0x7924ee to 0x792546); no site reads their second
 * and fourth lanes, whose order is INFERRED from these */
static FORCEINLINE Matrix01343890 inverted(const Matrix01343890 &matrix) /* derived name */
{
    const Float4A *m = matrix.rows;
    Matrix01343890 result(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                          0.0f, 0.0f, 0.0f, 1.0f);
    const float m00 = m[0][0];
    const float m01 = m[0][1];
    const float m02 = m[0][2];
    const float m03 = m[0][3];
    const float m10 = m[1][0];
    const float m11 = m[1][1];
    const float m12 = m[1][2];
    const float m13 = m[1][3];
    const float m20 = m[2][0];
    const float m21 = m[2][1];
    const float m22 = m[2][2];
    const float m23 = m[2][3];
    const float m30 = m[3][0];
    const float m31 = m[3][1];
    const float m32 = m[3][2];
    const float m33 = m[3][3];
    const float zw01 = m02 * m13 - m03 * m12;
    const float zw02 = m02 * m23 - m03 * m22;
    const float zw03 = m02 * m33 - m03 * m32;
    const float zw12 = m12 * m23 - m13 * m22;
    const float zw13 = m12 * m33 - m13 * m32;
    const float zw23 = m22 * m33 - m23 * m32;
    /* derived names: the first row of the inverse, not yet scaled */
    const float first = m11 * zw23 - m21 * zw13 + m31 * zw12;
    const float second = m21 * zw03 - m31 * zw02 - m01 * zw23;
    const float third = m31 * zw01 - m11 * zw03 + m01 * zw13;
    const float fourth = m11 * zw02 - m21 * zw01 - m01 * zw12;
    const float determinant = m00 * first + m10 * second + m20 * third + m30 * fourth;
    if (fabsf(determinant) > 1e-5f) {
        const float xy01 = m00 * m11 - m01 * m10;
        const float xy02 = m00 * m21 - m01 * m20;
        const float xy03 = m00 * m31 - m01 * m30;
        const float xy12 = m10 * m21 - m11 * m20;
        const float xy13 = m10 * m31 - m11 * m30;
        const float xy23 = m20 * m31 - m21 * m30;
        const float scale = 1.0f / determinant;
        result.rows[0][0] = first * scale;
        result.rows[0][1] = second * scale;
        result.rows[0][2] = third * scale;
        result.rows[0][3] = fourth * scale;
        result.rows[1][0] = (m20 * zw13 - m30 * zw12 - m10 * zw23) * scale;
        result.rows[1][1] = (m30 * zw02 - m20 * zw03 + m00 * zw23) * scale;
        result.rows[1][2] = (m10 * zw03 - m30 * zw01 - m00 * zw13) * scale;
        result.rows[1][3] = (m20 * zw01 - m10 * zw02 + m00 * zw12) * scale;
        result.rows[2][0] = (m33 * xy12 - m23 * xy13 + m13 * xy23) * scale;
        result.rows[2][1] = (m23 * xy03 - m33 * xy02 - m03 * xy23) * scale;
        result.rows[2][2] = (m33 * xy01 - m13 * xy03 + m03 * xy13) * scale;
        result.rows[2][3] = (m13 * xy02 - m23 * xy01 - m03 * xy12) * scale;
        result.rows[3][0] = (m22 * xy13 - m32 * xy12 - m12 * xy23) * scale;
        result.rows[3][1] = (m32 * xy02 - m22 * xy03 + m02 * xy23) * scale;
        result.rows[3][2] = (m12 * xy03 - m32 * xy01 - m02 * xy13) * scale;
        result.rows[3][3] = (m22 * xy01 - m12 * xy02 + m02 * xy12) * scale;
    }
    return result;
}

/* derived name: a point through the matrix, its rows scaled by the point's lanes and the fourth row
 * added. INFERRED to make the whole point: each of its six sites reads the third lane alone, which
 * is all the base makes (0x7770dc to 0x7770ec with 0x7771b5, and 0x7771a0 to 0x7771c6, in
 * FUN_00776bd0; two ends at each of FUN_00791820's two sites) */
inline Float4A carried(const Float4A &point, const Matrix01343890 &matrix) /* derived name */
{
    return Float4A(point.x * matrix.rows[0][0] + point.y * matrix.rows[1][0] +
                       point.z * matrix.rows[2][0] + matrix.rows[3][0],
                   point.x * matrix.rows[0][1] + point.y * matrix.rows[1][1] +
                       point.z * matrix.rows[2][1] + matrix.rows[3][1],
                   point.x * matrix.rows[0][2] + point.y * matrix.rows[1][2] +
                       point.z * matrix.rows[2][2] + matrix.rows[3][2],
                   1.0f);
}

/* the product a * b: each row of a carried through b. Local to its unit: in
 * line before the unit's vectoriser at 0xc55fec and 0xc593cb (the position
 * read after each is its sums: `vmovss; vextractps` at 0xc562f2, 0xc596b9),
 * and nowhere a function of its own. The row of a goes by its lanes: the
 * loads at 0xa0ae30, 0xa0ae7c and 0xa0aed0 (`[r12 + rdi + 0x24]` and on)
 * are addressed from the array's entry, not from the row */
static inline Matrix01343890 operator*(const Matrix01343890 &a, const Matrix01343890 &b)
{
    const Float4A *m = a.rows;
    const Float4A *n = b.rows;
    return Matrix01343890(m[0].x * n[0][0] + m[0].y * n[1][0] + m[0].z * n[2][0] + m[0].w * n[3][0],
                          m[0].x * n[0][1] + m[0].y * n[1][1] + m[0].z * n[2][1] + m[0].w * n[3][1],
                          m[0].x * n[0][2] + m[0].y * n[1][2] + m[0].z * n[2][2] + m[0].w * n[3][2],
                          m[0].x * n[0][3] + m[0].y * n[1][3] + m[0].z * n[2][3] + m[0].w * n[3][3],
                          m[1].x * n[0][0] + m[1].y * n[1][0] + m[1].z * n[2][0] + m[1].w * n[3][0],
                          m[1].x * n[0][1] + m[1].y * n[1][1] + m[1].z * n[2][1] + m[1].w * n[3][1],
                          m[1].x * n[0][2] + m[1].y * n[1][2] + m[1].z * n[2][2] + m[1].w * n[3][2],
                          m[1].x * n[0][3] + m[1].y * n[1][3] + m[1].z * n[2][3] + m[1].w * n[3][3],
                          m[2].x * n[0][0] + m[2].y * n[1][0] + m[2].z * n[2][0] + m[2].w * n[3][0],
                          m[2].x * n[0][1] + m[2].y * n[1][1] + m[2].z * n[2][1] + m[2].w * n[3][1],
                          m[2].x * n[0][2] + m[2].y * n[1][2] + m[2].z * n[2][2] + m[2].w * n[3][2],
                          m[2].x * n[0][3] + m[2].y * n[1][3] + m[2].z * n[2][3] + m[2].w * n[3][3],
                          m[3].x * n[0][0] + m[3].y * n[1][0] + m[3].z * n[2][0] + m[3].w * n[3][0],
                          m[3].x * n[0][1] + m[3].y * n[1][1] + m[3].z * n[2][1] + m[3].w * n[3][1],
                          m[3].x * n[0][2] + m[3].y * n[1][2] + m[3].z * n[2][2] + m[3].w * n[3][2],
                          m[3].x * n[0][3] + m[3].y * n[1][3] + m[3].z * n[2][3] +
                              m[3].w * n[3][3]);
}

/* derived name: the rotation of the quaternion q (normalized by its squared
 * length) with the position as the fourth row (44 call sites). */
void FUN_01343890(Matrix01343890 *out, const Float4A &q, const Float4A &position);

/* derived name: FUN_01343890's matrix by value. That function returns nothing (it never writes
 * rax, 0x1343890 to 0x13439bf), so the value is made here. In FUN_00776bd0 the matrix made at
 * 0x776e57 shares its cells (rbp-0x70) with no other object of the function: the two rotations
 * made in line behind it have cells of their own (rbp-0xf0 at 0x7774d4 and 0x77777a). In
 * FUN_00791820 the two matrices made at 0x791ee3 (rbp-0xb0, last read at 0x792055) and 0x79231c
 * (rbp-0x70) do not share theirs. INFERRED from that: each is the returned value held by
 * reference, not a local */
inline Matrix01343890 matrixOf(const Float4A &q, const Float4A &position) /* derived name */
{
    Matrix01343890 matrix;
    FUN_01343890(&matrix, q, position);
    return matrix;
}

#endif
