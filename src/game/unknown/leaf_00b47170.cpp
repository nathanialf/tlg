/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b46c90.h"

/* derived name: a constraint put behind every one of a depth not above its
 * own, as FUN_00b45600 puts a pusher. It has no address of its own:
 * FUN_00a092d0 calls it once and the link puts it in line there (0xa0feda to
 * 0xa10279), where the constraint is tested for null (0xa0ff15, 0xa10017)
 * though its depth was stored just before: the unit that tests did not see
 * the store. FUN_00b47170 is the array's append, called from three sites in
 * it (0xa0ff40, 0xa10049, 0xa10179) */
void addConstraint(Object00b46c90 *list, Object016b6dc8 *constraint)
{
    unsigned index = 0;
    while (index < list->components.size() &&
           list->components.at(index)->depth <= constraint->depth)
        ++index;
    if (index == list->components.size())
        list->components.push(Ref00503fb0<Object016b9108>(constraint));
    else
        list->components.insertOwned(index, Ref00503fb0<Object016b9108>(constraint));
}
