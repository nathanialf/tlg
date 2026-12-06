/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"

/* derived names: the matrix of a rotation, a scale for each axis and a
 * position: the rotation of the quaternion q, normalized by its squared
 * length, each row times its axis's scale, with a zero fourth lane, and the
 * position as the fourth row (FUN_01343890's with the scales; called at
 * 0x2c98fd). The products and the sums are in the base's own order. */
// NONMATCHING: 344 bytes against 303 (three compiles): the base doubles each axis's scale once
// (`vaddss xmm0, xmm0, xmm0` at 0x2069e4, after the diagonal's product with the plain one) and
// multiplies the row's two sums by it; the build doubles each sum (`2.0f * x * sum` and a named
// `2.0f * x` both rebuild as (sum + sum) * x; `x + x` becomes scale * (inverse + inverse) with the
// diagonal (scale * term) * inverse). The squared length's (yy + xx) + (zz + ww) with zz + ww
// read again by the third diagonal (`-xx - yy + [zz + ww]`) is the base's.
void FUN_00206960(Matrix01343890 *out, const Float4A &q, float scaleX, float scaleY, float scaleZ,
                  const Float4A &position) /* derived name */
{
    const float xx = q.x * q.x;
    const float yy = q.y * q.y;
    const float zz = q.z * q.z;
    const float ww = q.w * q.w;
    const float zx = q.z * q.x;
    const float wy = q.w * q.y;
    const float inverse = 1.0f / (zz + ww + yy + xx);
    const float z = inverse * scaleZ;
    const float wz = q.w * q.z;
    const float x = inverse * scaleX;
    const float y = inverse * scaleY;
    const float yx = q.y * q.x;
    const float zy = q.z * q.y;
    const float wx = q.w * q.x;
    out->rows[0].set(x * (xx - yy - zz + ww), 2.0f * x * (wz + yx), 2.0f * x * (zx - wy), 0.0f);
    out->rows[1].set(2.0f * y * (yx - wz), y * (yy - xx - zz + ww), 2.0f * y * (wx + zy), 0.0f);
    out->rows[2].set(2.0f * z * (wy + zx), 2.0f * z * (zy - wx), z * (zz + ww - xx - yy), 0.0f);
    out->rows[3] = position;
}
