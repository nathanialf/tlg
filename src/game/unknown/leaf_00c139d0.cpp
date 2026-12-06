/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the type a joint's parent must be of to count as a joint
 * (leaf_00d49bb0.cpp's `up`, leaf_004b63e0.cpp) */
extern const Type00503fb0 *D_5948eb8;

/* derived names: the index of each joint's parent among the model's joints,
 * found by the parent's name (jointIndex, inlined by the link), -1 for a
 * joint without a parent or whose parent is not of the type D_5948eb8
 * points to; the array emptied, then sized to the joints */
// NONMATCHING: module-only (a mini with func_00503fb0.cpp and joints.cpp: 105 of 109,
// 422 bytes of 422; single-unit isKindOf and jointIndex are calls): registers only, in
// jointIndex's walk of the joints: the base holds the name in ebx and each joint in rdx,
// this build the other way round (2 compiles)
void FUN_00c139d0(Model0148a5e0 *model, Array05943280<int> &parents) /* derived name */
{
    parents.removeAll();
    parents.resize(model->joints.size());
    const Skeleton0148a5e0 skeleton = {model};
    for (unsigned i = 0; i < model->joints.size(); ++i) {
        const Object016b85e0 *parent = model->joints.at(i)->parent;
        int index = -1;
        if (parent && parent->isKindOf(D_5948eb8))
            index = skeleton.jointIndex(parent->name210);
        parents.at(i) = index;
    }
}
