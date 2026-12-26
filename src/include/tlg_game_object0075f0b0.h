/* src/include/tlg_game_object0075f0b0.h: the tolerance and the distance by
 * which a physics shape is kept in step with another of its kind or with a
 * source (game region; docs/TARGETS.md). The shapes are
 * tlg_game_physicsshape.h's: the objects FUN_00a05e80 makes for a kind are
 * the registered PhysicsShape's (the types at 0x5946d70, 0x5946cb0,
 * 0x5946cc8 and 0x5946d10 are the sphere's, the box's, the capsule's and
 * the cylinder's registrations), so no class is written here. */
#ifndef TLG_GAME_OBJECT0075F0B0_H
#define TLG_GAME_OBJECT0075F0B0_H

#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_physicsshape.h"

static const float kTolerance = 0.0001f; /* derived name */

/* the distance between two floats, as leaf_00a67e40.cpp's */
static inline float difference(float a, float b) /* derived name */
{
    return a - b > 0.0f ? a - b : b - a;
}

#endif
