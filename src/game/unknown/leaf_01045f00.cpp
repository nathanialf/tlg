/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_axis01353470.h"
#include "tlg_game_joint_chain.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: the object FUN_01045f00 is called on (its address is
 * stored at 0x16c4f68 and 0x5824fc8), as far as it writes it: the layout of
 * Object016c2ed8 (leaf_0128cf70.cpp), a frame at +0x10 and its rotation's y
 * axis at +0x30 */
struct Object01045f00 /* derived name */
{
    u8 unknown0[0x10];
    JointFrame frame; /* +0x10 */
    Float4 axis;      /* +0x30: the rotation's y axis */
};

/* derived name: the frame set from a copy of the argument, and its
 * rotation's y axis (FUN_013533f0) kept beside it, as FUN_0128cf70 does */
void FUN_01045f00(Object01045f00 *self, const JointFrame &source) /* derived name */
{
    JointFrame frame;
    frame = source;
    self->frame = frame;
    setAxis(self->axis, axisY(frame.unknown10));
}
