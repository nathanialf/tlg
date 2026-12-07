/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00ccd4f0: 78/248 in the module, the instructions and the length the base's; the release of the reference at +0x80 after the second child is taken out: the base keeps the pointer its test read on the path that took no lock (`mov r15, [r14+0x80]` at 0xccd5bc, used at 0xccd693; the two ends of the registry's unlock meet in one block at 0xccd67c first), the module reads it again where the three paths meet. Not the reference held as an array of five, nor the unlock out of line (the link inlines it: further off). */
#include "tlg_game_object016b92a0.h"
#include "tlg_game_object01388080.h"

inline void Object016b92a0::removeLocked(Object016b85e0 *parent, Child016b92a0 *child)
{
    D_5938c40->world->lockWrite();
    parent->removeChild(child);
    D_5938c40->world->unlockWrite();
}

inline void Object016b92a0::detach(const AtomicRef0045c470<Child016b92a0> &child)
{
    if (child.get()->parent28 != 0) {
        child.get()->unknown38 = 0;
        removeLocked(child.get()->parent28, child.get());
    }
}

Object016b92a0::~Object016b92a0()
{
    detach(targets[0]);
    detach(targets[1]);
}
