/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mutex.h"
#include "tlg_game_bhvnode.h"

/* derived names: the object at 0x5938c40 as slot 9 sees it: the record at
 * +0xb8 whose mutex at +0x18 the slot holds */
struct Record05938c40_b8 { /* derived name */
    u8 unknown0[0x18];
    Mutex013847e0 mutex; /* +0x18 */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0xb8];
    Record05938c40_b8 *unknownb8; /* +0xb8 */
};

extern Object05938c40 *D_5938c40;

/* derived name: FUN_0057def0, the key function (FUN_0057e540 the deleting
 * one): the references at +0xa8 released, the block kept; then the
 * members, last first, and the base */
CustomAnimationClip::~CustomAnimationClip()
{
    animationAssociationDatas.removeAll();
}

/* FUN_0057dd80: slot 8 of the vtable at 0x16ab758 (its pointer at
 * 0x16ab7a8): the name at +0xa0 made the empty one, the influences at +0x120
 * dropped and their block given back (FUN_0057e570), then the base class's
 * slot 8 (FUN_00be09c0) */
void CustomAnimationClip::slot8()
{
    namea0 = Name();
    animationPaInfluences.clear();
    AnimationClip::slot8();
}

/* derived names: slot 9 of the vtable at 0x16ab758 (its pointer at
 * 0x16ab7b0): with the object at +0x60 counting more than 0, nothing (0)
 * unless there is an argument and the names at +0x28 and +0x2c differ;
 * otherwise, under the mutex of the record at +0xb8 of the object at
 * 0x5938c40, the base class's slot 9 (FUN_00be0c40), and when it succeeds
 * with the names differing, FUN_0057d360; returns whether it succeeded.
 * The names are compared before anything is called. Class and method
 * unknown. */
int CustomAnimationClip::slot9(Object016b85e0 *node)
{
    Object016c7fb0 *bound = dataBind.get();
    const int uses = bound ? bound->unknown8c : 0;
    const bool same = boundName == animName;
    if (uses > 0) {
        const bool rebind = node && !same;
        if (!rebind)
            return 0;
    }
    MutexLock013847e0 lock(D_5938c40->unknownb8->mutex);
    if (!AnimationClip::slot9(node))
        return 0;
    if (!same)
        FUN_0057d360(this);
    return 1;
}
