/* src/include/tlg_game_item00d85230.h: the objects Object016bad40 hands its
 * references to (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_ITEM00D85230_H
#define TLG_GAME_ITEM00D85230_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: an object FUN_00d85ad0 gathers that Object016bad40's slot
 * 7 hands a reference to: its key at +0x458 (matched against the class's
 * keys at +0x50; the hash of its name's string, FUN_00d85680), the name of
 * the object at +0x470 at +0x454, bit 0 of +0x45c set once it has one, the
 * reference at +0x478; its class is not known */
struct Item00d85230 : Object016b9108 { /* derived name */
    u8 unknown24[0x430];
    Name name454; /* +0x454 */
    u32 key458;   /* +0x458 */
    u8 flags45c;  /* +0x45c */
    u8 unknown45d[0x13];
    Object016b9108 *object470;                 /* +0x470: renamed with name454 */
    AtomicRef0045c470<Object016b9108> held478; /* +0x478 */
};

/* the objects of the components under a node (leaf_00d85ad0.cpp) */
void FUN_00d85ad0(Object016b85e0 *node, Array05943280<Object016b9108 *> *objects,
                  bool skip); /* derived name */

/* derived name: the object of a key among the gathered ones, null for none (two sites: slot 7 of
 * Object016bad40, 0xd852f0, and the hook of its type, 0xd85770) */
inline Item00d85230 *itemOfKey(const Array05943280<Object016b9108 *> &objects, u32 key)
{
    for (unsigned i = 0; i < objects.size(); ++i) {
        Item00d85230 *item = static_cast<Item00d85230 *>(objects.at(i));
        if (item->key458 == key)
            return item;
    }
    return 0;
}

#endif
