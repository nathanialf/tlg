/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"
#include "tlg_libc.h"

/* derived name: the matrix of a rotation by three angles (the sines and
 * cosines of x, y and z, in that order), the position as the fourth row; a
 * sibling of FUN_01343890 (its one caller is at 0xe59b23). The kernel is
 * called through the sin and cos overloads: the base reloads each angle
 * after the sine's call, which a readnone sinf call would not. */
// NONMATCHING: 59/84, 345 bytes as the base: calls, spills and stores equal; after the last call the base computes
// cz*cy, sz*cy, -sy, sy*sx, sy*cx before the first store, the build sy*sx and sy*cx first (scheduling and the registers
// that follow); with the two products after the first row the size drops to 339 (round 1021S)
void FUN_013c9ca0(Matrix01343890 *out, const Float4 &angles, const Float4A &position)
{
    float sx = sin(angles.x);
    float cx = cos(angles.x);
    float sy = sin(angles.y);
    float cy = cos(angles.y);
    float sz = sin(angles.z);
    float cz = cos(angles.z);
    float sysx = sy * sx;
    float sycx = sy * cx;
    out->rows[0] = Float4A(cz * cy, sz * cy, -sy, 0.0f);
    out->rows[1] = Float4A(cz * sysx - sz * cx, cz * cx + sz * sysx, cy * sx, 0.0f);
    out->rows[2] = Float4A(cz * sycx + sz * sx, sz * sycx - cz * sx, cy * cx, 0.0f);
    out->rows[3] = position;
}
