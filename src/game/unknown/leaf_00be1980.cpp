/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7fb0.h"

/* derived name: the complete destructor: the body is empty; the members are
 * released, last first, then the base's destructor
 * is inlined (its vptr store, then the two names).
 * FUN_00be1c10, slot 1, is the deleting one. The destructor is the class's key
 * function, so this file emits the vtable. */
Object016c7fb0::~Object016c7fb0() {}

/* derived name: the channel a group's name has in the animation, or negative:
 * under the lock, the group's place among the groups' names, then the name's
 * among the group's own channels */
// NONMATCHING: 111/126, 489 bytes as the base (round 2188E, two compiles): the registers of the first
// search alone (the base's index in eax and count in edx, 0xbe3f0d to 0xbe3f77; here the other way round)
int Object016c7fb0::FUN_00be3e10(const Name &group, const Name &name)
{
    int found = -1;
    if (channels) {
        lock.lock();
        const int index = groupNames.indexOf(group);
        if (index >= 0) {
            const ClipGroup00be3e10 &entry = channels->group(index);
            for (int i = 0; i < entry.count; ++i) {
                if (name == channelNames[entry.first + i]) {
                    found = entry.first + i;
                    break;
                }
            }
        }
        lock.unlock();
    }
    return found;
}
