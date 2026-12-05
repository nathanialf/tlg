/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object014068b0.h"

/* derived names: FUN_012cef10 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad98e0(D_15cb5dd, false);
Name D_5ad98e4(D_15cb5e6, false);

/* FUN_0148c070: Object014068b0's constructor in this unit's copy of the
 * class (tlg_game_object014068b0.h) */
Object0148c070::Object0148c070(int size) : owner(0), count(size)
{
    indices.resize(count);
    frames30.resize(count);
    frames48.resize(count);
}

/* slot 0 of this unit's copy, the key function (this unit emits the
 * vtable): Object014068b0::FUN_0140b680 (leaf_01408ad0.cpp) again, which
 * the linker folded this body onto */
void Object0148c070::FUN_0140b680()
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

/* slot 1 of this unit's copy: Object014068b0::FUN_01408ad0 again, folded
 * onto it by the linker */
void Object0148c070::FUN_01408ad0()
{
    for (unsigned i = 0; i < count; i++) {
        Frame016c1128 &to = frames30.at(i);
        const Frame016c1128 &from = frames48.at(i);
        reinterpret_cast<Float4A &>(to.unknown0) = reinterpret_cast<const Float4A &>(from.unknown0);
        reinterpret_cast<Float4A &>(to.unknown10) =
            reinterpret_cast<const Float4A &>(from.unknown10);
    }
}
