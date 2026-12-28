/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_5939080; /* derived name: the scene node's type */
extern Type00503fb0 *D_5948b00; /* derived name: the type of a node that scopes its names */

/* derived names: the object a name names seen from a node: the empty name
 * gives the node itself; without a node, the usable scene node the name
 * names (D_5939080's type or one derived from it). Else, under the world's
 * reader lock, from the node (with `up`, from the nearest of it and its
 * parents of D_5948b00's type; the node itself when there is none): an
 * object of D_59453d8's type itself gives the joint of its model with the
 * name, a node the child with the name; when none has it, the named scene
 * node, else the scope (the node for a child). */
// NONMATCHING: 603 bytes, the base's size, in a mini with func_00503fb0.cpp, func_00c14bc0.cpp,
// leaf_0139e0d0.cpp and src/game/joints.cpp (round 2118S, 3 compiles): left: after a match of the
// parents' walk the base tests the scope for null again and reads its type again (0x869d87, 0x869d90),
// the build makes that test inside the walk; the registers follow (the base's named node rbx, scope
// r12). The walk by isKindOf, or as a function of another unit: 611 bytes, the test threaded away
Object016b9108 *FUN_00869c60(Object016b85e0 *node, const Name &name, int up)
{
    if (!name.index)
        return node;
    Object016b85e0 *named = findNamed<Object016b85e0>(name, D_5939080);
    if (!node)
        return named;
    D_5938c40->world->lockRead();
    Object016b9108 *found;
    Object016b85e0 *scope = node;
    if (up) {
        for (; scope; scope = scope->parent) {
            if (Object016b9108 *root = kindOf(scope, D_5948b00)) {
                scope = static_cast<Object016b85e0 *>(root);
                break;
            }
        }
    }
    if (!scope) {
        found = node;
    } else if (scope->type == D_59453d8) {
        Skeleton0148a5e0 skeleton = {FUN_00ca2f80(scope)};
        const s16 index = skeleton.jointIndex(name);
        if (index < 0)
            found = named ? named : scope;
        else
            found = skeleton.model->joints.at(index).get();
    } else {
        found = named ? named : node;
        for (unsigned i = 0; i < scope->children.size(); ++i) {
            if (scope->childAt(i)->name210 == name) {
                found = scope->childAt(i);
                break;
            }
        }
    }
    D_5938c40->world->unlockRead();
    return found;
}
