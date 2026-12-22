/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_bhvnode.h"

/* slot 7 of 0x16b7938: the reference at +0x60 set to the
 * Object016b7a40 FUN_00be0220 finds for the name at +0x28 (an object of a
 * class over the reference's: the argument compared first, `cmp rcx, rbx`) */
void AnimationClip::slot7()
{
    dataBind.set(FUN_00be0220(this, animName, 0));
}

/* slot 9 of 0x16b7938: nothing done (0) when the object held at +0x60 is
 * above zero at +0x8c and there is no argument or the name at +0x2c is
 * already the one at +0x28, nor when the name at +0x28 is empty; else the
 * object for the name found again (FUN_00be0220) and handed to slot 10, or
 * the name emptied when there is none, the object held at +0x60 (or none)
 * and the name at +0x2c made the one at +0x28 (1). The
 * first test is CustomAnimationClip::slot9's: the names compared before it
 * (both addresses formed at entry, 0xbe0c58) */
// NONMATCHING: 113/133, 471 bytes as the base (round 2222B). Left: the name at +0x28 is loaded
// beside the held object's count here; the base loads it after the test of `node` (0xbe0c79) and
// in one block for the two ways the held object's test fails (0xbe0c85).
int AnimationClip::slot9(Object016b85e0 *node)
{
    Object016c7fb0 *bound = dataBind.get();
    const int uses = bound ? bound->unknown8c : 0;
    const bool same = boundName == animName;
    if (uses > 0) {
        const bool rebind = node && !same;
        if (!rebind)
            return 0;
    }
    if (animName == Name())
        return 0;
    Object016b7a40 *found = FUN_00be0220(this, animName, node);
    if (found)
        slot10(node, found);
    else
        animName = Name();
    dataBind.set(found);
    boundName = animName;
    return 1;
}

/* derived name: what the clip's data bind holds */
Object016c7fb0 *AnimationClip::getDataBind() const
{
    return dataBind.get();
}
