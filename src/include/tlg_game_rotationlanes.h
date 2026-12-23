/* src/include/tlg_game_rotationlanes.h: the product of two rotations by value,
 * the second kept as an array of four floats (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_ROTATIONLANES_H
#define TLG_GAME_ROTATIONLANES_H

#include "tlg_game_rotationproduct.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_math.h"

/* derived name: the product of two rotations (FUN_013439c0) by value, as
 * tlg_game_rotation.h's: the value returned is a class without an array (its
 * slot is among the frame's last, 0xff4941, not beside the guard where the
 * stack protector puts Vector4Loop's; 0x77b741 and 0x77b745 in FUN_0077b4f0) */
static inline Float4A product(const Float4A &first, const Vector4Loop &second)
{
    Float4A result;
    FUN_013439c0(&result, &first, &second);
    return result;
}

/* derived name: the same with both kept so (0x7a0283 and 0x7a0287 in
 * FUN_007a01e0) */
static inline Float4A product(const Vector4Loop &first, const Vector4Loop &second)
{
    Float4A result;
    FUN_013439c0(&result, &first, &second);
    return result;
}

#endif
