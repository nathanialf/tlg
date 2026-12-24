/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_frame.h"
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

/* derived names: when enabled, the frame's up axis and four points about it
 * (x 0.25 and -0.15, z 0.075 and -0.075, 0x14dc6b8..0x14dc6c8) turned by
 * the frame's rotation and moved to its position; the results are not used
 * (the use is compiled out). Called by FUN_01039fe0 at 0x1041660 and
 * 0x10417bf with the second argument 1 */
// NONMATCHING: 20/110, 246 bytes for 485 (round 2030S): every add after a turn is dead here and gone,
// and each point is a constant stored whole. In the base the sums behind calls 1 to 3 stand in the
// point's slot (0x10473e2..0x10473fc, 0x1047468..0x1047472, 0x10474a8..0x10474c2), none follows call 4
// (0x10474f6), the position is read once for all of them (0x10473af..0x10473b9), and points 2 and 4 are
// made in a register from scalar constants (0x14dc6b8..0x14dc6c8) and stored by words. Lead (round
// 2478B, read in the link's passes, not a match): the use that is compiled out reads the slot whole and
// is still a call when the link removes dead stores; a draw of twelve lines to the empty debug draws
// is taken in line before that, and the sums go with it. The position is an object of its own.
// Twin: FUN_0128e3b0.
void FUN_01047330(Record01047330 *self, int first, int enabled) /* derived name */
{
    if (!enabled)
        return;
    const Frame016c1128 frame = first ? self->frameb0 : self->framed0;
    const AxisValue01353470 up = axisY(frame.unknown10.xyzw);
    Float4A point(0.25f, 0.0f, 0.075f, 1.0f);
    FUN_0134b990(&frame.unknown10.xyzw, &point);
    point.x += frame.unknown0.x;
    point.y += frame.unknown0.y;
    point.z += frame.unknown0.z;
    point = Float4A(0.25f, 0.0f, -0.075f, 1.0f);
    FUN_0134b990(&frame.unknown10.xyzw, &point);
    point.x += frame.unknown0.x;
    point.y += frame.unknown0.y;
    point.z += frame.unknown0.z;
    point = Float4A(-0.15f, 0.0f, -0.075f, 1.0f);
    FUN_0134b990(&frame.unknown10.xyzw, &point);
    point.x += frame.unknown0.x;
    point.y += frame.unknown0.y;
    point.z += frame.unknown0.z;
    point = Float4A(-0.15f, 0.0f, 0.075f, 1.0f);
    FUN_0134b990(&frame.unknown10.xyzw, &point);
    point.x += frame.unknown0.x;
    point.y += frame.unknown0.y;
    point.z += frame.unknown0.z;
}
