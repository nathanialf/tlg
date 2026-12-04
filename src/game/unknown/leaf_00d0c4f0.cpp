/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"
#include "tlg_libc.h"

/* derived names: the six planes of a view volume */
struct Frustum00d0c4f0 { /* derived name */
    Float4A planes[6];
};

/* derived name: a plane scaled to a normal of unit length */
static inline void normalize(Float4A &plane) /* derived name */
{
    const float scale = 1.0f / sqrtf(plane.x * plane.x + plane.y * plane.y + plane.z * plane.z);
    plane.x *= scale;
    plane.y *= scale;
    plane.z *= scale;
    plane.w *= scale;
}

/* derived name: the planes of the volume a projection matrix maps to the
 * unit box (near, far, left, right, bottom, top), each normalized */
// NONMATCHING: 157/160: the first three planes, reloaded after their stores (past GVN's scan), are read with `vmovapd` where the base reads them with `vmovupd` (a load the base's IR knows only 4- or 8-byte aligned; the stores are aligned in both); a float pointer for the reads loses the loop's shape (1/161)
void FUN_00d0c4f0(Frustum00d0c4f0 *frustum, const Matrix01343890 *matrix)
{
    const Float4A *m = matrix->rows;
    Float4A *p = frustum->planes;
    p[0].set(-m[0].z, -m[1].z, -m[2].z, -m[3].z);
    p[1].set(m[0].z - m[0].w, m[1].z - m[1].w, m[2].z - m[2].w, m[3].z - m[3].w);
    p[2].set(-m[0].w - m[0].x, -m[1].w - m[1].x, -m[2].w - m[2].x, -m[3].w - m[3].x);
    p[3].set(m[0].x - m[0].w, m[1].x - m[1].w, m[2].x - m[2].w, m[3].x - m[3].w);
    p[4].set(m[0].y - m[0].w, m[1].y - m[1].w, m[2].y - m[2].w, m[3].y - m[3].w);
    p[5].set(-m[0].w - m[0].y, -m[1].w - m[1].y, -m[2].w - m[2].y, -m[3].w - m[3].y);
    for (int i = 0; i < 6; i++)
        normalize(p[i]);
}
