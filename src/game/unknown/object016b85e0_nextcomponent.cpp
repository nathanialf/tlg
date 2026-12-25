/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_581b510; /* derived name: GameObjectExt's type */

/* the first component of the type: nextComponent's search from the first one
 * on, its cursor not kept. No address of its own either */
Object01343880 *Object016b85e0::component(const Type00503fb0 *type)
{
    unsigned next = 0;
    return nextComponent(type, next);
}

/* where the node stands, by value (+0x120, beside the registered worldScale and worldRotation). No
 * address of its own: a body's centre is read through it at 0x722431 to 0x72243d in FUN_007204d0 and
 * at 0x75025d to 0x750269 in FUN_00742080, three ints one by one, where the other arm of the same
 * choice, that file's VECTOR_W, is read as eight bytes and four. INFERRED: so the file that chooses did
 * not see this body, and the link puts it in line */
Float4 Object016b85e0::worldPosition() const
{
    return unknown120.unaligned();
}

/* the scan of tlg_game_object016b85e0.h. It has no address of its own: the
 * link inlines it at every call; out of line, `next` escapes in its caller,
 * whose later calls are then no tail calls (0xb4a510: slot 47 called, then
 * `ret`) */
Object01343880 *Object016b85e0::nextComponent(const Type00503fb0 *type, unsigned &next)
{
    lockRead();
    Object01343880 *found = 0;
    for (unsigned i = next; i < components.size(); ++i) {
        if (::isKindOf(componentAt(i)->type, type)) {
            found = componentAt(i);
            next = i + 1;
            break;
        }
    }
    unlockRead();
    return found;
}

/* derived names: in the tree under `node`, each node's first component of
 * the type D_581b510 points to ("GameObjectExt") named `name` appended to
 * `found` (a reference to it); the children are walked under the world's
 * reader lock */
void FUN_0075d2f0(Object016b85e0 *node, const Name &name,
                  RefArray0134f620<GameObjectExt> *found) /* derived name */
{
    if (node) {
        unsigned next = 0;
        for (GameObjectExt *component =
                 static_cast<GameObjectExt *>(node->nextComponent(D_581b510, next));
             component;
             component = static_cast<GameObjectExt *>(node->nextComponent(D_581b510, next))) {
            if (component->name == name) {
                found->push(Ref00503fb0<Object016b9108>(component));
                break;
            }
        }
    }
    D_5938c40->world->lockRead();
    for (const Ref00503fb0<Object016b9108> *child = node->children.begin(),
                                           *end = child + node->children.size();
         child != end; ++child)
        FUN_0075d2f0(static_cast<Object016b85e0 *>(child->get()), name, found);
    D_5938c40->world->unlockRead();
}
