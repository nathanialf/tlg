/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_joint_chain.h"

/* derived names: slot 0 of the vtable at 0x16c2ed8 (config/vtables.base.txt,
 * stored by FUN_01287fd0; slot 1 is FUN_0128d040, the update): the object
 * is set from a frame (a position and a rotation), its rotation's y axis kept
 * at +0x30; with kind 4 the position's height is taken from the target's
 * height at +0x24 less the axis's y scaled by the float at +0x1d8 of the
 * owner's record. */
struct Record0128cf70 { /* derived name */
    u8 unknown0[0x1d8];
    float unknown1d8; /* +0x1d8 */
};

struct Owner0128cf70 { /* derived name */
    u8 unknown0[0x8];
    Record0128cf70 *record; /* +0x8 */
};

struct Target0128cf70 { /* derived name */
    u8 unknown0[0x24];
    float height; /* +0x24 */
};

class Object016c2ed8 /* derived name */
{
  public:
    virtual void slot0(); /* derived name: FUN_0128cf70, written below as a function */
    virtual void slot1(); /* derived name: FUN_0128d040, not traced */

    Owner0128cf70 *owner; /* +0x8 */
    JointFrame frame;     /* +0x10 */
    Float4 axis;          /* +0x30: the rotation's y axis */
};

// NONMATCHING: 51/56, same size (3 compiles): the axis temporary sits at [rbp-0x40] in the base (a
// 16-byte aligned slot, 8 bytes below the canary at -0x28) and at -0x38 in the build
// (AxisValue01353470 is 4-aligned); its two reads as qwords and four dword stores are the base's.
// The frame is built by assignment (Float4A's trivial assignment, two `vmovaps`); a copy
// construction copies it as integers.
void FUN_0128cf70(Object016c2ed8 *self, const JointFrame &source, const Target0128cf70 *target,
                  int kind) /* derived name */
{
    JointFrame frame;
    frame = source;
    if (kind == 4) {
        AxisValue01353470 up = axisY(source.unknown10);
        frame.position.y = target->height - up.f[1] * self->owner->record->unknown1d8;
    }
    self->frame = frame;
    setAxis(self->axis, axisY(frame.unknown10));
}
