/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_matrix01343890.h"

/* derived names: the quaternion of the rotation in a 4x4 float matrix, from
 * the trace plus one when that exceeds 1e-5, otherwise from the largest
 * diagonal entry, built in a local and stored once */
// NONMATCHING: the third case's multiplier lanes sit in other registers, so its tail (insert, vmulps, store, ret) is duplicated instead of joining the others' (125 instructions, 128 here)
void FUN_01343600(Quaternion *out, const Matrix01343890 *matrix) /* derived name */
{
    const Float4A *m = matrix->rows;
    Quaternion q;
    float trace = 1.0f + m[0].x + m[1].y + m[2].z;
    if (trace > 1e-5f) {
        float s = sqrtf(trace);
        float k = 0.5f / s;
        q.xyzw.x = (m[1].z - m[2].y) * k;
        q.xyzw.y = (m[2].x - m[0].z) * k;
        q.xyzw.z = (m[0].y - m[1].x) * k;
        q.xyzw.w = s * 0.5f;
    } else if (m[0].x > m[1].y && m[0].x > m[2].z) {
        float s = sqrtf(1.0f + m[0].x - m[1].y - m[2].z);
        float k = 0.5f / s;
        q.xyzw.x = s * 0.5f;
        q.xyzw.y = (m[1].x + m[0].y) * k;
        q.xyzw.z = (m[2].x + m[0].z) * k;
        q.xyzw.w = (m[1].z - m[2].y) * k;
    } else if (m[1].y > m[2].z) {
        float s = sqrtf(1.0f - m[0].x + m[1].y - m[2].z);
        float k = 0.5f / s;
        q.xyzw.x = (m[1].x + m[0].y) * k;
        q.xyzw.y = s * 0.5f;
        q.xyzw.z = (m[2].y + m[1].z) * k;
        q.xyzw.w = (m[2].x - m[0].z) * k;
    } else {
        float s = sqrtf(1.0f - m[0].x - m[1].y + m[2].z);
        float k = 0.5f / s;
        q.xyzw.x = (m[2].x + m[0].z) * k;
        q.xyzw.y = (m[2].y + m[1].z) * k;
        q.xyzw.z = s * 0.5f;
        q.xyzw.w = (m[0].y - m[1].x) * k;
    }
    *out = q;
}

/* derived names: passes its arguments on to FUN_01343600, which writes the
 * quaternion of the rotation in a 4x4 float matrix (the trace from +0x0, +0x14
 * and +0x28) as a 16-byte store at its first argument. Called directly from 41
 * sites; no value returned. */
NOINLINE void FUN_013435f0(Quaternion *out, const Matrix01343890 *matrix) /* derived name */
{
    FUN_01343600(out, matrix);
}
