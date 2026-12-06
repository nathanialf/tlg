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

/* derived names: the owner of the record under the key at 0x57cb0d8 of the
 * node the name names (of the type D_5939080 points to) or of the nearest
 * of its parents that has one; the three names (the one at 0x57d4168, the
 * name of the holder's object, the owner's name or the empty one) posted
 * to the world's links */
// NONMATCHING: mini with func_00503fb0.cpp 605 bytes against 635, 12/172 (round 1117E): the
// order of the loads and the four copies is the base's; left the parent walk: the base tests the
// node at the loop's head and again after `mov rbx, [rbx+0x38]` (the head not rotated, the owner
// zeroed on each way out, `xor r13d, r13d`), here the loop is rotated into findNamed's test and
// the owner is ecx; the frame is 0x28 against 0x18 (a third spill slot). The same output with
// the walk as a tail-recursive static helper.
void FUN_004215c0(const Holder004215c0 *holder, const Name &name) /* derived name */
{
    Object016b85e0 *owner = 0;
    for (Object016b85e0 *node = findNamed<Object016b85e0>(name, D_5939080); node;
         node = node->parent) {
        if (Component00503fb0 *record = FUN_002a45c0(node, &D_57cb0d8, 1)) {
            owner = record->node;
            break;
        }
    }
    Dispatcher00c644d0 *links = D_5938c40->links;
    const Object016b9108 *sender = holder->link28->object28;
    const Name ownerName = owner ? owner->name : Name();
    links->post(D_57d4168, sender->name, ownerName);
}
