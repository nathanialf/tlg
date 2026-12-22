/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_item00d85230.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bad40.h"

/* slot 7, FUN_00d85230 (derived description): the objects under the node's
 * parent gathered (the node's own passed over), then for each of the
 * class's references the object whose key is the reference's key given the
 * reference, and the state at +0x68 set to 2 */
// NONMATCHING: 724 bytes for 711 (round 2160C, 1 compile): the head, the key's load before the search and the search
// are the base's. Left: the base reads the array's count (0xd852d0) and data (0xd852e2) again for each reference, this
// build holds both in registers over the outer loop: its link sees that FUN_00d85ad0 does not keep the array's address,
// so the releases' calls cannot change them. FUN_00d85680 (leaf_00d85680.cpp) is the other way round: the base holds
// both in registers over its loop (0xd85710, 0xd8573b). Nothing captures the array: the loads are clobbered by alias.
// Round 2164C, one compile: with AtomicRef0045c470::set holding the exchanged pointer as an s64, the count and the data
// are read again where the base reads them and every register of the loop is the base's but two (the data in rdi, the
// index in ebx; the base rbx and edi): a pointer made from an integer is no load to BasicAA (isEscapeSource), so the
// old object's count may be the array. That is not set()'s own form (FUN_01430ce0 loses its row with it): the
// assignment used here is another member, not found.
void Object016bad40::FUN_001af750()
{
    Array01343a80<Object016b9108 *> objects;
    Object016b85e0 *node = this->node;
    if (node && node->parent)
        FUN_00d85ad0(node->parent, &objects, true);
    if (objects.size() != 0) {
        for (unsigned i = 0; i < record38.size(); ++i) {
            Item00d85230 *found = 0;
            for (unsigned j = 0; j < objects.size(); ++j) {
                Item00d85230 *item = static_cast<Item00d85230 *>(objects.at(j));
                if (item->key458 == array50.at(i)) {
                    found = item;
                    break;
                }
            }
            if (found) {
                found->key458 = array50.at(i);
                found->held478.set(Ref00503fb0<Object016b9108>(record38.at(i).get()).get());
                found->flags45c |= 1;
            }
        }
    }
    unknown68 = 2;
}
