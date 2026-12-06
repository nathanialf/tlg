/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"
#include "tlg_libc.h"

/* derived name: FUN_013c9ca0's matrix with each rotation row scaled by its
 * lane of the scale (the sines and cosines of x, y and z, in that order),
 * the position as the fourth row (its one caller is at 0x95db99). */
// NONMATCHING: 49/96, 400 bytes against 397: calls and spills equal (two spill slots swapped: cos y and sin z); the base
// loads scale.y and scale.z before the first store (out may alias scale, so the source reads them first: here the
// three lanes in locals) and also forms y*cx, y*sx, z*cx, z*sx, then y*sx*sy and z*cx*sy before it, where the build
// forms each row's products between the stores. Lead: those products as named values before the rows (round 1021S)
void FUN_0137df60(Matrix01343890 *out, const Float4 &scale, const Float4 &angles,
                  const Float4A &position)
{
    float sx = sin(angles.x);
    float cx = cos(angles.x);
    float sy = sin(angles.y);
    float cy = cos(angles.y);
    float sz = sin(angles.z);
    float cz = cos(angles.z);
    float x = scale.x;
    float y = scale.y;
    float z = scale.z;
    out->rows[0] = Float4A(x * cy * cz, x * cy * sz, -(x * sy), 0.0f);
    out->rows[1] =
        Float4A(y * sx * sy * cz - y * cx * sz, y * sx * sy * sz + y * cx * cz, y * sx * cy, 0.0f);
    out->rows[2] =
        Float4A(z * cx * sy * cz + z * sx * sz, z * cx * sy * sz - z * sx * cz, z * cx * cy, 0.0f);
    out->rows[3] = position;
}
