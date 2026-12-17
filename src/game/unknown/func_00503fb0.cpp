/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include <functional>
#include "tlg_game_object016b85e0.h"
#include "tlg_game_smallanimalgeneratorext.h"

/* derived names: FUN_00503fb0 (0x1440 bytes) searches a tree of nodes with
 * one of two recursive lambdas, each held by a std::function on its frame
 * (rbp-0x60, built in place: the vtables 0x16aabe0 and 0x16aac30, the `lea`s
 * at 0x504257 and 0x504354) and capturing that std::function by reference.
 * When the int at +0x88 of its owner is 3 the first runs from the owner's
 * node (+0x28): it returns the node that has a component of the type
 * D_581b510 points to whose name is "barrelBox", searching the node's
 * children (an array of counted references at +0x40, their count at +0x48)
 * when it has none; its body (0x5065f0) is called directly at 0x504275 and
 * from the implementation's slot 2. Otherwise the second runs (inlined into
 * the creating function at 0x504370): it returns the node's first component
 * of the type D_57d9e90 points to if that component's int at +0x88 is 3,
 * else asks the node's parent (+0x38). A node's components (+0x58, count
 * +0x60) are scanned under the reader count at +0x30 (FUN_01331c10 takes it,
 * an atomic decrement drops it); a component's type is a chain of types
 * linked by their first field. The rest of the creating function is not
 * traced. */
extern Type00503fb0 *D_581b510; /* derived name */
extern Type00503fb0 *D_57d9e90; /* derived name */

struct Owner00503fb0 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *node; /* +0x28 */
    u8 unknown30[0x58];
    int kind; /* +0x88 */
};

void FUN_00503fb0_rest(Object016b85e0 *node,
                       Object01343880 *component); /* derived name: the rest, not traced */

// NONMATCHING: not written beyond the lambdas. The first lambda's body
// (0x5065f0) walks the children from a begin and an end taken once (`lea
// rax, [r14+rax*8]` kept at rbp-0x40 at 0x506724), each held by a reference
// made from its pointer (the raise in line behind the null test, 0x506733).
// The second's call slot (0x506830) searches with component(), the drop's
// address formed from the node again (`lock dec dword ptr [r12+0x30]`).
// FUN_00503fb0_rest stands for the code that follows, which uses the node
// and the component apart.
void FUN_00503fb0(Owner00503fb0 *owner) /* derived name */
{
    Object016b85e0 *node = owner->node;
    Object01343880 *component = 0;
    if (owner->kind == 3) {
        std::function<Object016b85e0 *(Object016b85e0 *)> find =
            [&find](Object016b85e0 *node) -> Object016b85e0 * {
            unsigned next = 0;
            while (Object01343880 *component = node->findComponent(D_581b510, next)) {
                if (static_cast<GameObjectExt *>(component)->name == Name("barrelBox", false))
                    return node;
            }
            Object016b85e0 *found = 0;
            for (Ref00503fb0<Object016b9108> *child = node->children.begin(),
                                             *end = child + node->children.size();
                 child != end; ++child) {
                Ref00503fb0<Object016b85e0> held(static_cast<Object016b85e0 *>(child->get()));
                found = find(held.get());
                if (found)
                    break;
            }
            return found;
        };
        node = find(node);
    } else {
        std::function<Object01343880 *(Object016b85e0 *)> find =
            [&find](Object016b85e0 *node) -> Object01343880 * {
            SmallAnimalGeneratorExt *component =
                static_cast<SmallAnimalGeneratorExt *>(node->component(D_57d9e90));
            if (component && component->specialType == 3)
                return component;
            if (Object016b85e0 *parent = node->parent)
                return find(parent);
            return 0;
        };
        component = find(node);
    }
    FUN_00503fb0_rest(node, component);
}

/* the object when its type is `type` or derives from it, else null
 * (tlg_game_object016b9108.h) */
Object016b9108 *kindOf(Object016b9108 *object, const Type00503fb0 *type) /* derived name */
{
    const Type00503fb0 *t = object->type;
    if (t == type)
        return object;
    do {
        t = t->parent;
        if (t == type)
            return object;
    } while (t);
    return 0;
}

/* whether one of the type's parents is `type`: the walk of isKindOf below without the
 * type's own compare, which the caller makes in line (leaf_00a089f0.cpp's isA) */
bool derivesFrom(const Type00503fb0 *t, const Type00503fb0 *type) /* derived name */
{
    do {
        t = t->parent;
        if (t == type)
            return true;
    } while (t);
    return false;
}

/* the type itself or one it derives from (tlg_game_type.h) */
bool isKindOf(const Type00503fb0 *t, const Type00503fb0 *type) /* derived name */
{
    if (t == type)
        return true;
    do {
        t = t->parent;
        if (t == type)
            return true;
    } while (t);
    return false;
}
