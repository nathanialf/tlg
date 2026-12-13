/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object00ccfd00.h"
#include "tlg_game_objectlist.h"

/* derived names: the object at +0xb0 of the one at 0x5938c40 (its record
 * at +0x378, leaf_00ce22e0.cpp), as far as FUN_00ce2900 reads it: the list
 * of the Object00ccfd00 at +0x1f0 */
struct List00ce22e0 { /* derived name */
    u8 unknown0[0x1f0];
    ObjectList00ce2900<Object00ccfd00> objects1f0; /* +0x1f0 */
};

/* derived name: the object put in its class's list, which takes a
 * reference of its own (raised with no null test, `mov rcx, [rsi]; cmp
 * dword [rcx+8], 0xdeadc0de` at 0xce291f); Object00ccfd00's constructor
 * passes itself */
// NONMATCHING: 13/96 by the count, 348 bytes against 370 (round 1832D): the barrier and the list's add (the
// link, the head stored as the link less 0x28) are the base's; left: the base spills the object and the
// list's address ([rbp-0x88], [rbp-0x90]) right after the reference is raised and reads both back after
// the lock, the build keeps the object in r14 (register assignment, as FUN_013b0db0)
void FUN_00ce2900(List00ce22e0 *list, AtomicRef0045c470<Object016b9108> object)
{
    Object00ccfd00 *item = static_cast<Object00ccfd00 *>(object.get());
    addReference(item);
    list->objects1f0.add(item);
}
