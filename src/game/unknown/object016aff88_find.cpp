/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016aff88.h"

/* derived name: the type of Object016aff88, left by its creator (FUN_008b2700) */
extern Type00503fb0 *D_581f030;

/* derived name: the usable object of Object016aff88's type (or one derived
 * from it) a name names, else null. It has no address of its own: the link
 * takes it in line in FUN_008bfc30, whose calls after it are all plain calls
 * (the name's address went to a function of another unit) */
Object016aff88 *findBreakable(const Name &name)
{
    return findNamed<Object016aff88>(name, D_581f030);
}
