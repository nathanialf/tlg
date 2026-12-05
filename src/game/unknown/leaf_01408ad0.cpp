/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object014068b0.h"

/* slot 1 of Object014068b0 (tlg_game_object014068b0.h; the vtables at
 * 0x16d5850, 0x16d5878 and the other unit's 0x16d7c30, 0x16d7c58): copies
 * each frame of the array at +0x48 to the array at +0x30 (two vectors
 * each, one at a time), as many as the count at +0x60 (an unsigned
 * counter, the arrays' accessor taking an int index: sign-extended each
 * pass; both blocks read again each pass) */
void Object014068b0::FUN_01408ad0()
{
    for (unsigned i = 0; i < count; i++) {
        Frame016c1128 &to = frames30.at(i);
        const Frame016c1128 &from = frames48.at(i);
        reinterpret_cast<Float4A &>(to.unknown0) = reinterpret_cast<const Float4A &>(from.unknown0);
        reinterpret_cast<Float4A &>(to.unknown10) =
            reinterpret_cast<const Float4A &>(from.unknown10);
    }
}

/* slot 0, the key function (this unit emits the vtable): each frame of the
 * array at +0x48 takes the vector at +0x20 and the rotation of the
 * skeleton's pose of its index, then is copied to the array at +0x30.
 * The pose is reached as `poses + index`: the poses' pointer read before
 * the index is extended (a subscript emits its index first); the vectors
 * are Float4A, copied whole (memcpy) as FUN_00fda8d0's are. */
void Object014068b0::FUN_0140b680()
{
    for (unsigned i = 0; i < count; i++) {
        const Model014068b0 *model = owner->model;
        Frame016c1128 &frame = frames48.at(i);
        const int index = indices.at(i);
        reinterpret_cast<Float4A &>(frame.unknown10) = (model->skeleton->poses + index)->unknown20;
        reinterpret_cast<Float4A &>(frame.unknown0) = (model->skeleton->poses + index)->rotation;
        Frame016c1128 &to = frames30.at(i);
        const Frame016c1128 &from = frames48.at(i);
        to.unknown0 = from.unknown0;
        to.unknown10 = from.unknown10;
    }
}
