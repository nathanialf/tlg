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

/* derived name: the node as an object when it is a model, else null: the type's own match
 * answers at once (`mov rdi, r15; jmp` at 0xbe87e2) and only a parent's match is a choice (the
 * walk's flag, `xor edi, edi; test sil, sil; cmove rdi, r15` at 0xbe87e9: the conversion to the
 * root class sits in the choice's block, so the link keeps the select: cookbook 16860) */
static inline Object016b9108 *asModel(Object016b85e0 *node)
{
    if (node->type == D_59453d8)
        return node;
    return derivesFrom(node->type, D_59453d8) ? node : 0;
}

/* derived name: the transforms of the component's node, under the world's
 * reader lock: a model's are its skeleton's; a scene root's are made from
 * the heap at +0x180, one for each child, from the child's position,
 * rotation and scale with its asset name's index; null for any other node.
 * FUN_005269a0 keeps them at +0x4db0 of its CharacterAnimationExt */
// NONMATCHING: 103/105 in a mini with func_00503fb0.cpp, 393 bytes for 393 (round 1661E; 21/105 before):
// one pair left: the base reads the model's type before the node's (`mov rcx, [D_59453d8]; mov rax,
// [r15+0x18]` at 0xbe87b9), the build the node's first. Measured: the helper taking the wanted type as
// an argument (asKind(node, D_59453d8)) gives the base's load order but 409 bytes: the unit's GVN
// then holds the wanted type the older value and puts it for the node's type on the match edge of
// the phi its load PRE makes for the second walk (isKindOf(node->type, ...) rereads the type after
// derivesFrom's call): `mov rax, rcx` on that edge. The base has the wanted type first AND no such
// phi: its second walk did not reread the node's type behind a call at the unit stage.
// Round 1662E, two diagnostics (a function in a second unit of the mini, removed after): asModel as
// written above but DEFINED IN ANOTHER UNIT (declared here, `Object016b9108 *asModel(Object016b85e0
// *node)`, its body `asKind(node, D_59453d8)` over an inline helper taking the type) is EQUAL, 105/105:
// at the unit stage the cast is one call, the second walk's read of the node's type is the only one
// (no PRE phi), and the link's inlining puts the wanted type's load (the helper's argument) before
// the node's type's. The same as a generic function of the root class, (Object016b9108 *, const
// Type00503fb0 *), is 22/105: with no conversion in the choice's block the select folds into the walk
// (cookbook 16860). So the base's cast is a function of another unit, typed on the node and
// answering the root class, that the link inlines; none exists in the tree and one is not made for
// this one call site (the other users of D_59453d8 are where to look for a second).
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
