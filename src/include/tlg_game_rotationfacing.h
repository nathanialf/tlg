/* src/include/tlg_game_rotationfacing.h: the rotation that faces along a direction
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ROTATIONFACING_H
#define TLG_GAME_ROTATIONFACING_H

#include "tlg_game_matrix01343890.h"
#include "tlg_game_object016ad3b8.h"
#include "tlg_game_unitdirection.h"

/* derived name: the rotation that faces along a direction laid flat: its frame is the up axis across
 * the direction, made of unit length, up, and the two across each other. In line in FUN_00756a10
 * (0x756c68 to 0x756d2d) and twice in FUN_00797500 (0x7976c6 to 0x797772, 0x797819 to 0x7978c3),
 * each with the frame at rbp-0x70 and the rotation at rbp-0x80 */
inline Float4A rotationFacing(const Float4 &direction) /* derived name */
{
    const Float4A side = unitDirection(Float4A(direction.z, 0.0f, -direction.x, 0.0f));
    Matrix01343890 frame;
    frame.rows[0] = Float4A(side.x, 0.0f, side.z, 0.0f);
    frame.rows[1] = Float4A(0.0f, 1.0f, 0.0f, 0.0f);
    frame.rows[2] = Float4A(-side.z, 0.0f, side.x, 0.0f);
    frame.rows[3] = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    return rotationOf(frame).xyzw;
}

/* derived name: the rotation that faces along a direction with an up of its own: its frame is the
 * up across the direction, made of unit length, the up whole, and the two across each other. Both
 * are taken by value. In line in FUN_007762c0 (0x776549 to 0x776677) and FUN_00776bd0 (0x77741c to
 * 0x777560): in both the products have the up's lanes first and the third row's products stand
 * ahead of the first row's store */
inline Float4A rotationFacing(Float4 direction, Float4A up) /* derived name */
{
    const Float4A side = unitDirection(Float4A(up.y * direction.z - up.z * direction.y,
                                               up.z * direction.x - up.x * direction.z,
                                               up.x * direction.y - up.y * direction.x, 0.0f));
    const Float4A front(side.y * up.z - side.z * up.y, side.z * up.x - side.x * up.z,
                        side.x * up.y - side.y * up.x, 0.0f);
    Matrix01343890 frame;
    frame.rows[0] = side;
    frame.rows[1] = up;
    frame.rows[2] = front;
    frame.rows[3] = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    return rotationOf(frame).xyzw;
}

#endif
