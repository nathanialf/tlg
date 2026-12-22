/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf260.h"

/* derived names: the levels taken from a swing set (slot 7, FUN_01395df0,
 * passes the set, or null when the object it holds is not one). Nothing for
 * no set or an empty one. The first swing, when there is one, gives the
 * level at +0x6c, and the set's linked object its scale (+0xc4); the other swings
 * give the array at +0xd0 its levels (made the size first, each level made
 * new, then copied in turn), and the int at +0x68 says whether there were
 * any. */
void Object016cf260::FUN_00b3e370(TricoParticleSwingSetNormal *set)
{
    if (!set || set->swings.size() == 0)
        return;
    const Level01395e80 *first = static_cast<ParticlePositionSwing *>(set->swings[0].get());
    if (first) {
        level6c = *first;
        unknownc4 = static_cast<Object016b5860 *>(set->linked)->wholeScale;
    }
    const unsigned count = set->swings.size();
    if (count > 1) {
        levels.setSize(count - 1);
        const unsigned size = levels.size();
        for (unsigned i = 0; i < size; ++i)
            levels.at(i) = *static_cast<const Level01395e80 *>(
                static_cast<ParticlePositionSwing *>(set->swings.at(i + 1).get()));
        unknown68 = 1;
    } else {
        unknown68 = 0;
    }
}
