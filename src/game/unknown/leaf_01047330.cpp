/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_frame.h"
#include "tlg_game_debug_draw.h"
#include "tlg_game_vector.h"
#include "tlg_game_rotation.h"
#include "tlg_math.h"

/* derived names: the element FUN_01039fe0 hands over (`lea r15, [rax +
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

/* derived names: when enabled, the frame's up axis and four points about it
 * (x 0.25 and -0.15, z 0.075 and -0.075, 0x14dc6b8..0x14dc6c8) turned by
 * the frame's rotation and moved to its position, each for a draw that is
 * empty in the retail build. The frame is a copy: its two vectors stand side
 * by side in the function's own frame, copied one after the other (0x104736d
 * to 0x1047380), and the position is read out of memory by lanes behind the
 * first point's turn (0x10473af to 0x10473b9). The four turns are one loop:
 * the turned point is one object, its address formed once and kept over the
 * four calls (0x104738a). The point is one object too: each result stands in
 * the slot where a next point is set over it by lanes (0x10473e2, 0x1047468,
 * 0x10474a8) and not behind the last (0x10474f6). The table of x and z is
 * inferred, no byte shows it, nor which draw it is. Called by FUN_01039fe0
 * at 0x1041660 and 0x10417be */
// NONMATCHING: left (round 2486B): points 2 and 4 are two quadwords here; the base makes them in a
// register from three loaded constants and stores it by halves (0x10473ec..0x104742d,
// 0x10474b2..0x10474f3). Two saved registers more than the base's follow from it (the constants shared
// by points 2 and 3 and by 3 and 4). Twin: FUN_0128e3b0, the same instructions.
void FUN_01047330(Record01047330 *self, int first, int enabled) /* derived name */
{
    if (!enabled)
        return;
    const Frame016c1128 frame(first ? self->frameb0 : self->framed0);
    debugDrawVector(axisY(frame.unknown10.xyzw));
    /* derived name: x and z of the four points */
    static const float corners[4][2] = {
        {0.25f, 0.075f}, {0.25f, -0.075f}, {-0.15f, -0.075f}, {-0.15f, 0.075f}};
    Vector4 point;
    for (int i = 0; i < 4; ++i) {
        point.floats().set(corners[i][0], 0.0f, corners[i][1], 1.0f);
        point = pointOutOf(frame.unknown0, frame.unknown10.xyzw, point.floats());
        debugDrawPoint(point.floats(), i);
    }
}
