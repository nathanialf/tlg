/* src/include/tlg_game_quaternion.h: a rotation as a quaternion (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_QUATERNION_H
#define TLG_GAME_QUATERNION_H

#include "tlg_math.h"

/* derived names: a rotation as a quaternion, x, y, z and w: written as a
 * 16-byte store by FUN_01343600 (leaf_013435f0.cpp), read lane by lane by
 * FUN_0134b910 (func_00315310.cpp) and FUN_00790530. 16-byte aligned: a
 * local one is read as two quadwords (0xaec4fa, 0xaec518), which the
 * compiler makes of the four lanes only when the alignment allows it */
struct alignas(16) Quaternion { /* derived name */
    float x, y, z, w;

    Quaternion() {}

    /* returned through the hidden pointer: a caller keeps one temporary for
     * each rotation it makes (0x3f60e0, 0x3f6110, 0x3f613b) */
    Quaternion(const Quaternion &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}

    /* as four floats, copied lane by lane */
    operator Float4A() const
    {
        Float4A lanes;
        lanes.x = x;
        lanes.y = y;
        lanes.z = z;
        lanes.w = w;
        return lanes;
    }
};

void FUN_0134b900(Quaternion *out, float degrees); /* derived name; leaf_0134b900.cpp */

/* the rotation about Y by an angle in degrees */
inline Quaternion rotationY(float degrees) /* derived name */
{
    Quaternion rotation;
    FUN_0134b900(&rotation, degrees);
    return rotation;
}

/* the same as four floats, a function of leaf_0134b900.cpp: the link puts it
 * in line in its callers */
Float4A rotationAboutY(float degrees); /* derived name */

#endif
