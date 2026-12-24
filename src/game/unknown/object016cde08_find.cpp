/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016cde08.h"

extern Type00503fb0 *D_5822430; /* derived name: the type "BirdHeadPivotSet" (leaf_009b6a60.cpp) */

/* derived name: the pivot set a name names, its own type alone (0x112c9d2 to 0x112ca3d). It has no address of its own.
 * INFERRED as a function of another unit that hands a reference back, from its one call in FUN_0112bcd0: the reference is
 * tested for null again behind each change of a count (0x112ca40, 0x112ca66, 0x112cb2f) though it is null on none of the
 * ways that lead there, as where its slot has been out of the caller's sight and is read anew */
AtomicRef0045c470<Object016cde08> Object016cde08::find(const Name &name)
{
    return AtomicRef0045c470<Object016cde08>(findNamedOf<Object016cde08>(name, D_5822430));
}
