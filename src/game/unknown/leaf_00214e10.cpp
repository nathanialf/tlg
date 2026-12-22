/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_collection00214e10.h"
#include "tlg_libc.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived name: the object put back: the reference at +0x30 let go, the
 * frames the identity (the one at +0x2a0 a copy of the first), the node
 * taken out of its parent and put back to no turn at the origin, the member
 * at +0x70 cleared whole, the held object emptied, the three records and the
 * two points after them */
void FUN_00214e10(Object00214e10 *self)
{
    self->unknown8 = 0;
    self->held30.clear();
    self->frame10.unknown0.set(0.0f, 0.0f, 0.0f, 1.0f);
    self->frame10.unknown10.xyzw.set(0.0f, 0.0f, 0.0f, 1.0f);
    self->frame2a0 = self->frame10;
    self->frame40.unknown0.set(0.0f, 0.0f, 0.0f, 1.0f);
    self->frame40.unknown10.xyzw.set(0.0f, 0.0f, 0.0f, 1.0f);
    self->unknown60 = 0;
    FUN_00c57220(self->node38.get());
    self->node38.get()->setRotation(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
    self->node38.get()->setPosition(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
    memset(&self->member70, 0, sizeof(self->member70));
    FUN_01345750(self->held120.get());
    for (int i = 0; i < 3; ++i)
        self->records130[i].reset();
    self->unknown280.set(0.0f, 0.0f, 0.0f, 1.0f);
    self->unknown290.set(0.0f, 0.0f, 0.0f, 1.0f);
}
