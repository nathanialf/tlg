/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c2e58.h"
#include "tlg_game_framepoints.h"

/* derived names: FUN_01047330's twin (leaf_01047330.cpp): the same statements.
 * Called by FUN_01282210 at 0x1285163, 0x1285243 and 0x1285399: each call makes the debug
 * palette ahead of its last argument's read (0x128508d, 0x1285153), a colour not drawn here */
// NONMATCHING: 4 of 110 instructions equal at their own places (round 3068F, in a mini's link).
// Left (round 2488B): points 2 and 4 are two quadwords here; the base makes them in a
// register from three loaded constants and stores it by halves (0x128e46c..0x128e4ad, 0x128e532..0x128e573). The
// code generator gives that for the upper half of a constant of eight lanes: two points side by side.
// Two saved registers more than the base's follow from it.
void FUN_0128e3b0(const Foot016c2ed8 *self, int first, const Float4A &,
                  int enabled) /* derived name */
{
    if (!enabled)
        return;
    const Frame016c1128 frame(first ? self->frames[0] : self->frames[1]);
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
