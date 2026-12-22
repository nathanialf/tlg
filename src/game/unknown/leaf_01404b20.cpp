/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d4d28.h"
#include "tlg_game_placeframe.h"

/* derived name: slot 0 of the class whose vtable is at 0x16d57d0, its key
 * function: the frame kept at +0x60 (as slot 0 of its base does), then the
 * first key's frame `unknown114` placed under it, kept at +0x160, and the x
 * axis of its rotation at +0x180 */
void Object016d57d0::FUN_013e7660(const Frame016c1128 &frame)
{
    frame60 = frame;
    place(frame160, frame, sets28.at(0).frames.at(unknown114));
    const AxisValue01353470 axis = axisX(frame160.unknown10.xyzw);
    axis180.set(axis.x, axis.y, axis.z, axis.w);
}
