/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c1300.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name; leaf_00c57120.cpp */

/* derived name: one scene node of the object: stopped, handed to
 * FUN_00c57220 and the reference emptied (each a call on the node read
 * again from the reference) */
static inline void stopNode(AtomicRef0045c470<Object016ab1d8> &node) /* derived name */
{
    FUN_00516350(node.get());
    FUN_00c57220(node.get());
    node.clear();
}

/* derived name: the complete destructor: the object takes itself out of the
 * array it is entered in; where it is active, its scene nodes and the two of
 * the object at +0x208 are stopped and emptied and the int at +0x1d8 cleared;
 * the reference at +0x1f0 is emptied; then the members are released, last
 * first, and the base's destructor FUN_00c1b7f0 runs as a tail call.
 * FUN_0108eea0, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016c1300::~Object016c1300()
{
    if (registry)
        registry->remove(this);
    if (active1d8 != 0) {
        stopNode(node218);
        stopNode(node220);
        stopNode(node228);
        stopNode(node230);
        stopNode(node238);
        stopNode(node248);
        stopNode(node240);
        stopNode(node250);
        stopNode(node260);
        stopNode(node258);
        stopNode(linked208->node250);
        stopNode(linked208->node258);
        active1d8 = 0;
    }
    held.clear();
}
