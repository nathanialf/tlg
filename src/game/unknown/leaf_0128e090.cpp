/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_object016c2e58.h"
#include "tlg_game_object016d7a28.h"

static inline float length3(const Float4A &v) /* derived name */
{
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

/* each key's kept frame laid from the rest pose of its bone, and the reach made the sum of the
 * lengths of the second key and the third: Object016d5458's FUN_01047010 (leaf_01047010.cpp), the
 * same bytes. Called on each leg by FUN_01287fd0 (0x1289622, 0x128997c) */
void Object016d79e8::FUN_0128e090()
{
    const int index = unknowna4;
    for (unsigned i = 0; i < size(); ++i) {
        Object016c2e58 *const rest = posed();
        Frame016c1128 &frame = kept(i, index);
        const int k = bone(i);
        frame.unknown10 = rest->model->transforms->at(k).rotation;
        frame.unknown0 = rest->model->transforms->at(k).position;
    }
    const int at = unknowna4;
    longestReach = length3(kept(1, at).unknown0);
    longestReach += length3(kept(2, at).unknown0);
}
