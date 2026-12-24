#ifndef TLG_GAME_FRAMEPOINTS_H
#define TLG_GAME_FRAMEPOINTS_H

#include "tlg_game_axis01353470.h"
#include "tlg_game_frame.h"
#include "tlg_game_debug_draw.h"
#include "tlg_game_vector.h"
#include "tlg_game_rotation.h"
#include "tlg_math.h"

/* What FUN_01047330 and its twin FUN_0128e3b0 share. The two hold the same
 * instructions, each over a constant pool of its own (0x14dc6b8 to 0x14dc6c8,
 * 0x14e232c to 0x14e233c). */

/* derived names: the element FUN_01039fe0 hands to
 * FUN_01047330 (`lea r15, [rax +
 * r12 - 0x104]` at 0x104158a): two frames, the one at +0xb0 taken when the
 * second argument is set (0x1047353..0x1047367) */
struct Record01047330 { /* derived name */
    u8 unknown0[0xb0];
    Frame016c1128 frameb0; /* +0xb0 */
    Frame016c1128 framed0; /* +0xd0 */
};

/* derived name: a point of the frame moved out of it: turned by the rotation,
 * then the position added to x, y and z, w kept: the three sums made ahead of
 * the three stores (0x10473ce to 0x10473fc). The point is copied from an
 * aligned vector by reference: two halves of 64 bits (0x1047411 with 0x1047420,
 * 0x10474d7 with 0x10474e6), where the helper of this name in
 * tlg_game_aimslot00fef530.h reads four lanes. That it is a helper is
 * inferred: the turned point has the axis's slot (0x104737c, 0x104738a) */
static inline Vector4 pointOutOf(const Float4A &position, const Float4A &rotation,
                                 const Float4A &point) /* derived name */
{
    Float4A moved(point);
    FUN_0134b990(&rotation, &moved);
    const float x = moved.x + position.x;
    const float y = moved.y + position.y;
    const float z = moved.z + position.z;
    moved.x = x;
    moved.y = y;
    moved.z = z;
    return Vector4(moved);
}

#endif
