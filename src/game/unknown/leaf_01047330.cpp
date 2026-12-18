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
// NONMATCHING: 20/110, 246 bytes for 485 (round 2030S, one compile): here every add after a turn is
// dead and gone and each point a constant stored whole; the base keeps the adds' stores to the point
// (0x10473e2..0x10473fc) and builds the second and fourth points in a register from scalar constants
// (0x14dc6b8..0x14dc6c8, `vunpcklps; vunpcklpd`, then four dword stores through rax): the points are
// read after the adds in the base's source (a use the compile does not see as dead: lead, the use
// compiled out as a call to an empty function of another unit, inlined only in the link stage).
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
