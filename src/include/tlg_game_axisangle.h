/* src/include/tlg_game_axisangle.h: a rotation as an axis and an angle
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_AXISANGLE_H
#define TLG_GAME_AXISANGLE_H

#include "tlg_math.h"

/* derived name: a rotation's axis and angle in degrees (leaf_0134bb20.cpp) */
float FUN_0134bb20(const Float4A &rotation, Float4A &axis); /* derived name */

/* derived names: a rotation of `angle` degrees about the axis (x, y, z)
 * (FUN_00206950, leaf_00206950.cpp; its body FUN_00206a90 normalizes the
 * axis and stores the four lanes) */
struct Object00206a90;
void FUN_00206950(Object00206a90 *self, float x, float y, float z, float angle); /* derived name */

struct Object00206a90 {
    Object00206a90() {}

    explicit Object00206a90(const Float4A &lanes) : rotation(lanes) {}

    Object00206a90(float x, float y, float z, float angle)
    {
        set(x, y, z, angle);
    }

    /* made over in place (FUN_005a5b90: the address the rotation was read
     * at, `mov rdi, r14` at 0x5a5f1f, is the one written at 0x5a5f8d) */
    void set(float x, float y, float z, float angle) /* derived name */
    {
        FUN_00206950(this, x, y, z, angle);
    }

    Float4A rotation;
};

#endif
