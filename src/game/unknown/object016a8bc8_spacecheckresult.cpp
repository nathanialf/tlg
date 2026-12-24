/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8bc8.h"

/* A function of its own, called by FUN_003352f0 and taken in line by the
 * link: the base holds the whole body twice there, for a controller (0x3353e8
 * to 0x33550a) and for none (0x33545b to 0x3355a2, the array read at 0x100 of
 * no object), which is one call copied to the two ways the reference's null
 * test leaves. The copy of the name is this body's local: its count is raised
 * and given back in each of the two (0x335408 and 0x3354ee, 0x335481 and
 * 0x335594). */
int Object016a8bc8::spaceCheckResult(const Name &key, int *state,
                                     int *result) const /* derived name */
{
    const Name name(key);
    for (unsigned i = 0; i < slots.slots.size(); ++i) {
        const Slot00370c20 &slot = slots.slots.at(i);
        if (slot.name == name) {
            *result = slot.result;
            *state = slot.state;
            return 1;
        }
    }
    return 0;
}
