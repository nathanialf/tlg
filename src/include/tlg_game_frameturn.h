/* src/include/tlg_game_frameturn.h: a camera's rod set from its direction
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FRAMETURN_H
#define TLG_GAME_FRAMETURN_H

#include "tlg_game_direction.h"
#include "tlg_game_frame0063399a.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_libc.h"

/* derived name: the two angles in radians of a rod's direction, that of the
 * file's VECTOR_Z where the rod has no length. In line in FUN_0061ca10
 * (0x61cad6 to 0x61ccd5) and in FUN_006996b0 (0x699851 to 0x699a39) */
static inline Float4A anglesOf(const Float4A &rod)
{
    const Float4A direction = normalizedOr(rod, Float4A(VECTOR_Z));
    const float sine = -direction.y;
    const float pitch = asinf(sine < -1.0f ? -1.0f : (sine < 1.0f ? sine : 1.0f));
    const float yaw = atan2f(direction.x, direction.z);
    return Float4A(pitch, yaw, 0.0f, 1.0f);
}

/* derived name: the frame turned along the rod from its root and as long as
 * it. The root is kept over the two calls in a frame of the function's own
 * and set again with the angles and the length (0x61cb27 to 0x61ccef in
 * FUN_0061ca10, 0x699858 to 0x699a4f in FUN_006996b0) */
static inline void turnAlong(Frame0063399a &frame, const Float4A &rod)
{
    Frame0063399a turned;
    turned.unknown10 = frame.unknown10;
    turned.unknown0 = anglesOf(rod);
    turned.unknown20 = lengthOf(rod);
    frame = turned;
}

/* derived name: the frame from a root to a place: the root set, then read
 * again for the difference (0x61cab3 to 0x61cb06 in FUN_0061ca10, 0x6997f2 to
 * 0x699835 in FUN_006996b0) */
static inline void aimFrame(Frame0063399a &frame, const Float4A &root, const Float4A &place)
{
    frame.unknown10 = root;
    turnAlong(frame, place - frame.unknown10);
}

#endif
