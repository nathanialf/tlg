/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bad40.h"

/* derived names: an object FUN_00d85ad0 gathers that Object016bad40's slot
 * 7 hands a reference to: its key at +0x458 (matched against the class's
 * keys at +0x50), bit 0 of +0x45c set once it has one, the reference at
 * +0x478; its class is not known */
struct Item00d85230 : Object016b9108 { /* derived name */
    u8 unknown24[0x434];
    u32 key458;  /* +0x458 */
    u8 flags45c; /* +0x45c */
    u8 unknown45d[0x1b];
    AtomicRef0045c470<Object016b9108> held478; /* +0x478 */
};

void FUN_00d85ad0(Object016b85e0 *node, Array05943280<Object016b9108 *> *objects,
                  bool skip); /* derived name */

/* slot 7, FUN_00d85230 (derived description): the objects under the node's
 * parent gathered (the node's own passed over), then for each of the
 * class's references the object whose key is the reference's key given the
 * reference, and the state at +0x68 set to 2 */
void Object016bad40::FUN_001af750()
{
    Array01343a80<Object016b9108 *> objects;
    Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28);
    if (node && node->parent)
        FUN_00d85ad0(node->parent, &objects, true);
    if (objects.size() != 0) {
        for (unsigned i = 0; i < record38.size(); ++i) {
            const u32 key = array50.at(i);
            Item00d85230 *found = 0;
            for (unsigned j = 0; j < objects.size(); ++j) {
                Item00d85230 *item = static_cast<Item00d85230 *>(objects.at(j));
                if (item->key458 == key) {
                    found = item;
                    break;
                }
            }
            if (found) {
                found->key458 = key;
                found->held478.set(Ref00503fb0<Object016b9108>(record38.at(i).get()).get());
                found->flags45c |= 1;
            }
        }
    }
    unknown68 = 2;
}
