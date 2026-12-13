/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_objectlist.h"
#include "tlg_game_object016b9330.h"

/* derived names: the object at +0xb0 of the one at 0x5938c40 (its record
 * at +0x378, leaf_00ce22e0.cpp), as far as FUN_00ce2780 reads it: the list
 * of the Object016b9330 at +0x1b8 */
struct List00ce22e0 { /* derived name */
    u8 unknown0[0x1b8];
    ObjectList00ce2900<Object016b9330> objects1b8; /* +0x1b8 */
};

/* derived name: the object put in its class's list, which takes a
 * reference of its own (raised with no null test, as FUN_00ce2900 does,
 * leaf_00ce2900.cpp); Object016b9330's constructor passes itself */
// NONMATCHING: 13/96 by the count, 348 bytes against 370 (round 1832D): the barrier and the list's add (the
// link, the head stored as the link less 0x28) are the base's; left: the base spills the object and the
// list's address ([rbp-0x88], [rbp-0x90]) right after the reference is raised and reads both back after
// the lock, the build keeps the object in r14 (register assignment, as FUN_013b0db0)
void FUN_00ce2780(List00ce22e0 *list, AtomicRef0045c470<Object016b9108> object)
{
    Object016b9330 *item = static_cast<Object016b9330 *>(object.get());
    addReference(item);
    list->objects1b8.add(item);
}
