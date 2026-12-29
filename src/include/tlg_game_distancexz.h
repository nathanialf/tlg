#ifndef TLG_GAME_DISTANCEXZ_H
#define TLG_GAME_DISTANCEXZ_H

#include "tlg_libc.h"
#include "tlg_math.h"

/* the distance of two points over the ground (the script function
 * "Ai2GetDistanceXZ", FUN_002a50a0, works out the same) */
static inline float distanceXZ(const Float4A &a, const Float4A &b) /* derived name */
{
    const float x = a.x - b.x;
    const float z = a.z - b.z;
    return sqrtf(x * x + z * z);
}

#endif
