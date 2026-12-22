/* src/include/tlg_game_axes_data.h: constants of four floats as plain data
 * that each unit sees, as tlg_math.h's FLOAT4_Z (game region;
 * docs/TARGETS.md). Every name here is derived: the executable is stripped
 * and no string names them. A Float4 copied from one is integer constants
 * before the unit's vectoriser. */
#ifndef TLG_GAME_AXES_DATA_H
#define TLG_GAME_AXES_DATA_H

#include "tlg_math.h"

/* derived name: the y axis (FloatBodyExt's axes, 0xb78fb0: the int before each axis in its
 * vector; ConstraintRagdoll's twist axes, 0xcd3af4) */
static const Float4Data FLOAT4_Y = {0.0f, 1.0f, 0.0f, 0.0f}; /* derived name */

/* derived name: no rotation (ConstraintRagdoll's motor angle: the zeros at
 * +0xa0 and +0xa4 one 8-byte store, 0xcd3a85) */
static const Float4Data FLOAT4_IDENTITY = {0.0f, 0.0f, 0.0f, 1.0f}; /* derived name */

/* derived names: an axis the other way, its w kept (the ragdoll node
 * constraints' axes: -0, -0, -1 and a plain 0 stored lane by lane, 0x7a9ed4) */
inline Float4A operator-(const Float4Data &axis)
{
    return Float4A(-axis.x, -axis.y, -axis.z, axis.w);
}

#endif
