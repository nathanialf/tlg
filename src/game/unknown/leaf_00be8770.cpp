/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_characteranimationext.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* the types "Model" (0xe47e25: size 0x2c0, parent "SceneRoot") and
 * "SceneRoot" (0xe18f38: size 0x280, parent "Entity") register */
extern Type00503fb0 *D_59453d8;
extern Type00503fb0 *D_5948b00;

/* derived name: the node when it is a model, else null */
static inline Object016b85e0 *asModel(Object016b85e0 *node)
{
    return isA(node, D_59453d8) ? node : 0;
}

/* derived name: the transforms of the component's node, under the world's
 * reader lock: a model's are its skeleton's; a scene root's are made from
 * the heap at +0x180, one for each child, from the child's position,
 * rotation and scale with its asset name's index; null for any other node.
 * FUN_005269a0 keeps them at +0x4db0 of its CharacterAnimationExt */
// NONMATCHING: 21/105 in a mini with func_00503fb0.cpp, 393 bytes for 393 (round 1573C; was 377): the model
// test is now an inline helper over isA (`asModel`), the type's own compare's equal edge straight to the
// node as in the base, and the scene root's ::isKindOf walk is the base's; left: the model's parent
// walk ends in two pointer arms (`mov rdi, r15` on the hit) where the base keeps the walk's flag and
// makes the choice after it (`xor edi, edi; test sil, sil; cmove rdi, r15`), and rax/rcx swapped in
// the first walk. Lead: the helper returns a pointer of the model's own class (a static_cast to a
// class over Object016b85e0), so the cast's bitcast sits in the select's block and InstCombine keeps
// the select (cookbook 16860, 16862): compiled in round 1577C, 377 bytes, 17/105: the model's select is gone
// (its walk's found flag kept and tested after the root's walk, `test al, al`); the same helper over
// node->isKindOf: 377, 16/105, the same class. isA for both / kindOf both / the null test inside each were
// measured in round 1564C (two object walks, a flag tested late).
Transforms00beee10 *FUN_00be8770(AnimationExt *self) /* derived name */
{
    D_5938c40->world->lockRead();
    Transforms00beee10 *transforms = 0;
    if (Object016b85e0 *node = self->node) {
        Object016b85e0 *model = asModel(node);
        Object016b85e0 *root = isKindOf(node->type, D_5948b00) ? node : 0;
        if (model) {
            if (Model0148a5e0 *skeleton = FUN_00ca2f80(model))
                transforms = skeleton->transforms;
        } else if (root) {
            transforms = FUN_00beee10(self->heap, root->childCount, 0);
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
