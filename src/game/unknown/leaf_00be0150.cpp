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
 * (both addresses formed at entry, 0xbe0c58). The clip's name is taken by
 * reference once (its address in r14 from entry to the end, 0xbe0c58 to
 * 0xbe0e00) and read again at the test for the empty one, with one load for
 * the two ways the held object's test fails (0xbe0c85) */
int AnimationClip::slot9(Object016b85e0 *node)
{
    const Name &name = animName;
    const int uses = dataBindUses();
    const bool same = boundName == name;
    if (uses > 0) {
        const bool rebind = node && !same;
        if (!rebind)
            return 0;
    }
    if (Name() == name)
        return 0;
    Object016b7a40 *found = FUN_00be0220(this, name, node);
    if (found)
        slot10(node, found);
    else
        animName = Name();
    dataBind.set(found);
    boundName = name;
    return 1;
}

/* derived name: what the clip's data bind holds */
Object016c7fb0 *AnimationClip::getDataBind() const
{
    return dataBind.get();
}
