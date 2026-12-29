/* src/include/tlg_game_rotatedaxis.h: a vector turned by a rotation, lane by lane
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ROTATEDAXIS_H
#define TLG_GAME_ROTATEDAXIS_H

#include "tlg_game_rotationlanes.h"
#include "tlg_math.h"

/* derived name: a vector turned by a unit rotation: the rotation times the vector (0x97a33a to
 * 0x97a3ca), then times the conjugate, the last lane worked out too (to 0x97a465); the same for
 * the second (0x97a46a to 0x97a52b), and in FUN_0097c020 (0x97c049 to 0x97c134) */
static inline Float4A rotatedAxis(const Float4A &rotation, const Float4A &v)
{
    const Float4A r(rotation);
    return rotationProduct(
        Float4A(r.w * v.x - r.z * v.y + r.y * v.z, r.z * v.x - r.x * v.z + r.w * v.y,
                r.w * v.z + (r.x * v.y - r.y * v.x), -(r.x * v.x) - r.y * v.y - r.z * v.z),
        Float4A(-r.x, -r.y, -r.z, r.w));
}

#endif
