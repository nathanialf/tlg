/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_bhvnode.h"
#include "tlg_game_block.h"
#include "tlg_game_object016ab238.h"

/* derived name: a character's animation stopped, under the lock at +0x94:
 * the block of transforms released where it is the object's own, slot 11 of
 * each clip of the graph at +0x68, then the member at +0x46a0 and the base's
 * part (FUN_00be81e0) reset. Called by the destructor (0x52653f); slot 11 of
 * the vtable at 0x16ab238 (0x16ab2a0). */
void FUN_005267a0(Object016ab238 *object)
{
    object->lock94.lock();
    if (object->transforms4db0 && object->unknown4db8)
        releaseBlock(object->transforms4db0);
    object->transforms4db0 = 0;
    if (const AnimationGraph *graph = object->graph68.get()) {
        const unsigned count = graph->nodes.size();
        for (unsigned i = 0; i < count; ++i) {
            BhvNode *node = graph->nodes.at(i).get();
            if (node && node->isKindOf(D_58b62f8))
                static_cast<AnimationClip *>(node)->slot11();
        }
    }
    object->member46a0.FUN_01356e90();
    FUN_00be81e0(object);
    object->lock94.unlock();
}
