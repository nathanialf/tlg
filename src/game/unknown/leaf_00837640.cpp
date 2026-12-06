/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aec68.h"
#include "tlg_game_target004ad600.h"

/* FUN_00837640, the complete destructor (tlg_game_object016aec68.h): when
 * the object holds the manager's counts, the count at +0xc8 lowered (its
 * reference at +0x88 cleared when it runs out) and the count at +0xc4
 * lowered if it is not zero (FUN_004aebc0 called), the manager found again
 * each time (the chain read twice), and the flag cleared; then the members
 * released, last first, and Object0082f900's destructor. FUN_00838080,
 * slot 1, is the deleting one. */
Object016aec68::~Object016aec68()
{
    if (managerHeld) {
        Manager004ae010 *manager = D_57c9390->unknown38->unknown900->unknown88;
        if (--manager->unknownC8 <= 0)
            manager->held88.clear();
        manager = D_57c9390->unknown38->unknown900->unknown88;
        if (manager->unknownC4) {
            --manager->unknownC4;
            FUN_004aebc0(manager);
        }
        managerHeld = 0;
    }
}
