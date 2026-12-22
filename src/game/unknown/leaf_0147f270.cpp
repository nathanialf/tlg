/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debugcolor013e8e90.h"

/* derived name: FUN_013e8e90's body (leaf_013e8e90.cpp) in another unit */
void FUN_0147f270(JointDraw013e8e90 *self)
{
    if (!self->shown)
        return;
    const AxisValue01353470 axis = axisX(self->rotation);
    if (self->firstLimit) {
        const Float4A &color = self->firstState == 1 ? debugColor(0) : debugColor(2);
        drawAxis(axisX(self->rotation), color);
    }
    if (self->lastLimit) {
        const Float4A &color = self->lastState == 1 ? debugColor(0) : debugColor(2);
        drawAxis(axisX(self->rotation), color);
    }
}
