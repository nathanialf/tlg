/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_characteranimationext.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* the type "SceneRoot" (0xe18f38: size 0x280, parent "Entity") registers */
extern Type00503fb0 *D_5948b00;

/* derived name: the transforms of the component's node, under the world's
 * reader lock: a model's are its skeleton's; a scene root's are made from
 * the heap at +0x180, one for each child, from the child's position,
 * rotation and scale with its asset name's index; null for any other node.
 * FUN_005269a0 keeps them at +0x4db0 of its CharacterAnimationExt */
Transforms00beee10 *FUN_00be8770(AnimationExt *self) /* derived name */
{
    D_5938c40->world->lockRead();
    Transforms00beee10 *transforms = 0;
    if (Object016b85e0 *node = self->node) {
        Object016b9108 *model = asModel(node);
        Object016b85e0 *root = isKindOf(node->type, D_5948b00) ? node : 0;
        if (model) {
            if (Model0148a5e0 *skeleton = FUN_00ca2f80(model))
                transforms = skeleton->transforms;
        } else if (root) {
            transforms = FUN_00beee10(self->heap, root->children.size(), 0);
            for (unsigned i = 0; i < transforms->count; i++) {
                Object016b85e0 *child = root->childAt(i);
                Entry00c14000 &entry = transforms->entries[i];
                entry.transform.position = child->position;
                entry.transform.rotation = child->rotation;
                entry.transform.scale = child->scale;
                entry.unknown30 = 0;
                entry.unknown34 = child->name210.index;
            }
        }
    }
    D_5938c40->world->unlockRead();
    return transforms;
}
