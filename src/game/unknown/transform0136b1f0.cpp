/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_transform0136b1f0.h"

Vector0136b1d0::Vector0136b1d0(float x, float y, float z) : x(x), y(y), z(z) {}

void transformVector(Vector0136b1d0 *out, const Matrix01343890 &matrix, const Vector0136b1d0 &v)
{
    const Float4A *rows = matrix.rows;
    out->x = v.x * rows[0][0] + v.y * rows[1][0] + v.z * rows[2][0] + rows[3][0];
    out->y = v.x * rows[0][1] + v.y * rows[1][1] + v.z * rows[2][1] + rows[3][1];
    out->z = v.x * rows[0][2] + v.y * rows[1][2] + v.z * rows[2][2] + rows[3][2];
}
