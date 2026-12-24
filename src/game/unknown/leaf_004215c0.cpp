/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component002a45c0.h"
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern const Name D_57cb0d8;    /* derived name: the key of the node's record */
extern const Name D_57d4168;    /* derived name: the message's first name */

/* derived names: the object at +0x28 of FUN_004215c0's argument, whose
 * object at +0x28 names the message's sender (not traced) */
struct Link004215c0 { /* derived name */
    u8 unknown0[0x28];
    Object016b9108 *object28; /* +0x28 */
};

struct Holder004215c0 { /* derived name */
    u8 unknown0[0x28];
    Link004215c0 *link28; /* +0x28 */
};

/* derived name: the node of the record under the key D_57cb0d8 of the node
 * or of the nearest above it that has one, null for none. The node is tested
 * on every turn and its parent again behind the call (0x421670 and 0x42168e;
 * the walk stands in line at fifteen places of the base: eleven in
 * FUN_002e38f0, the first at 0x2e3be0, 0x2e6738 in FUN_002e6470, 0x41cb80 and
 * 0x41e5eb in FUN_0041c7c0) */
static inline Object016b85e0 *recordNode(Object016b85e0 *node)
{
    while (node) {
        if (GameObjectExt *record = FUN_002a45c0(node, &D_57cb0d8, 1))
            return record->node;
        if (!node->parent)
            break;
        node = node->parent;
    }
    return 0;
}

/* derived names: the owner of the record under the key at 0x57cb0d8 of the
 * node the name names (of the type D_5939080 points to) or of the nearest
 * of its parents that has one; the three names (the one at 0x57d4168, the
 * name of the holder's object, the owner's name or the empty one) posted
 * to the world's links */
// NONMATCHING: 637 bytes for 635: every instruction the base's but for registers. The base holds
// the type in r14, the holder in r15 and the owner's name's index in r12 (0x4215d1, 0x4215d8,
// 0x4216a0), here r15, r14 and r15; the name table at 0x4216dc is in rdx there, in rsi here
void FUN_004215c0(const Holder004215c0 *holder, const Name &name) /* derived name */
{
    Object016b85e0 *owner = 0;
    if (Object016b85e0 *node = findNamed<Object016b85e0>(name, D_5939080))
        owner = recordNode(node);
    Dispatcher00c644d0 *links = D_5938c40->links;
    const Object016b9108 *sender = holder->link28->object28;
    const Name ownerName = owner ? owner->name : Name();
    links->post(D_57d4168, sender->name, ownerName);
}
