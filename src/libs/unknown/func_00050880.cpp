/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"
#include "tlg_hk_thread.h"
#include "tlg_lib_unknown.h"

/* The collide tasks built into arrays on the stack and, when they hold
 * entries or dependencies, built and handed to the owner's slot 7 outside
 * the "Physics" timer, then given back to it. derived name. */
void hknpWorld::FUN_00050880(void *argument, RefArraysOwner *owner)
{
    ThreadBuffer &stream = *D_16dc078;
    stream.timerBegin("TtPhysics");
    RefArrays1698f80 arrays;
    FUN_00050480(argument, arrays);
    if (arrays.array10.getSize() || arrays.array20.getSize()) {
        void *built = arrays.FUN_00092650(owner, 12);
        stream.timerEnd("Et");
        owner->unknownVirtual7(built);
        stream.timerBegin("TtPhysics");
        arrays.FUN_00092e70(owner);
    }
    stream.timerEnd("EtPhysics");
}

/* The collide tasks built into the arrays under the timer "BuildCollideTasks":
 * the arrays given room, the world's step prepared, the object at +0x1d0
 * adding the collide tasks; then the post-collide task after them when there
 * are any (0x50506), else its stage run here. derived name. */
void hknpWorld::FUN_00050480(void *argument, RefArrays1698f80 &arrays)
{
    ThreadBuffer &stream = *D_16dc078;
    stream.timerBegin("TtBuildCollideTasks");
    arrays.FUN_00092510(32, 32);
    FUN_0004fe00(argument);
    arrays.entry50 = 0xffff;
    object1d0->unknownVirtual2(contextPool, &arrays);
    if (arrays.array10.getSize() || arrays.array20.getSize()) {
        postCollideTask->world = this;
        postCollideTask->unknown20 = object1d0;
        const RefArrays::EntryId postCollide = arrays.FUN_000922f0(postCollideTask, 1, 0);
        arrays.entry58 = postCollide.value;
        arrays.addDependency(arrays.entry56, postCollide.value);
    } else {
        simulationStage = 8;
        FUN_000505f0();
    }
    stream.timerEnd("EtBuildCollideTasks");
}
