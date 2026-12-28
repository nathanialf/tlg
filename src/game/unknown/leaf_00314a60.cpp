/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2930.h"
#include "tlg_game_component002a45c0.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016a7c38.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_57cb0a8; /* derived name: Object016a7c38's type (leaf_002a2300.cpp) */
extern Type00503fb0 *D_57d35a8; /* derived name: the type of the world's list at +0x858 */
extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_5946a58; /* derived name */

/* derived name: Object016a7c38 started (1,816 bytes, not traced) */
void FUN_002a2db0(Object016a7c38 *object); /* derived name */

/* derived names: the node's component of Object016a7c38's type (D_57cb0a8),
 * made by its type (FUN_00cbc5a0) and added to the node under the world's
 * write lock when the node has none. When its state is 1: the first object
 * of the world's list at +0x858, of the type D_57d35a8 points to, gives a
 * node whose children of the node's type are searched for a component named
 * "CharacterProxyRigidBody" (FUN_002a45c0) whose own node has a component of
 * the type D_5946a58 points to; that component's node goes into the
 * reference at +0x38, the two names into +0x40 and +0x44, the number into
 * +0x70, +0xd4 is cleared and FUN_002a2db0 starts it. The node and the
 * component are held by counted references throughout. Called by the
 * script C functions FUN_00314820 ("CondorPlayerCatchStart") and
 * FUN_003150d0 ("CondorPlayerCatchStartByTime"); the time is the first
 * parameter, so their calls read it before the node (0x3149a9, 0x315259). */
// NONMATCHING: a mini with func_00503fb0.cpp and leaf_00cbc5a0.cpp (the link sees FUN_00cbc5a0
// leave the empty name alone, so its release folds away): 1633 bytes as the base's, the code but
// the register assignment of the first name. The base spills the first name whole at the entry
// (slot -0x50, before the time's -0x54 and the second name's -0x60) and keeps the stack guard's
// pointer in r13 after the search (reloaded at both exits of the loop, 0x314e35 and 0x314e45);
// the build keeps the first name in r13 after the search (reloaded beside the second at 0x314e74)
// and reloads the guard's pointer at the end, its slots in the order time, second, first.
void FUN_00314a60(float value, Object016b85e0 *node, const Name &first,
                  const Name &second) /* derived name */
{
    Ref00503fb0<Object016b85e0> held(node);
    Ref00503fb0<Object016a7c38> catcher(
        static_cast<Object016a7c38 *>(static_cast<Object016b9108 *>(node->component(D_57cb0a8))));
    if (!catcher.get()) {
        catcher.set(static_cast<Object016a7c38 *>(FUN_00cbc5a0(D_5945a38, D_57cb0a8, Name(), 0)));
        Object016a7c38 *made = catcher.get();
        D_5938c40->world->lockWrite();
        node->addChild(made);
        D_5938c40->world->unlockWrite();
    }
    if (catcher.get()->state() != 1)
        return;
    static const Name D_57cd100("CharacterProxyRigidBody", false);
    World057c9390 *world = D_57c9390->world38;
    if (world->entries858.size() == 0)
        return;
    Object01343880 *entry =
        static_cast<Object01343880 *>(kindOf(world->entries858.at(0), D_57d35a8));
    if (!entry)
        return;
    Object016b85e0 *owner = entry->node;
    if (!owner)
        return;
    int cursor = 0;
    Object01343880 *found = 0;
    for (Object016b85e0 *child = FUN_00c57870(owner, D_5939080, &cursor); child;
         child = FUN_00c57870(owner, D_5939080, &cursor)) {
        GameObjectExt *body = FUN_002a45c0(child, &D_57cd100, 0);
        if (body) {
            found = body->node->component(D_5946a58);
            if (found)
                break;
        }
    }
    if (!found)
        return;
    Object016b85e0 *target = found->node;
    if (!target)
        return;
    catcher.get()->held38.set(target);
    catcher.get()->name40 = first;
    catcher.get()->name44 = second;
    catcher.get()->unknown70 = value;
    catcher.get()->unknownd4 = 0;
    FUN_002a2db0(catcher.get());
}
