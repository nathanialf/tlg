/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016b20d0.h"

/* derived name: slot 9 of the sound volume, FUN_00a53ac0: what slot 8 did undone: once the volume is on
 * the sound manager's volumes its debug geometry is shut down and it is taken off them under their lock;
 * then slot 47 with 0, as the base's slot 9 */
void Object016b20d0::slot9()
{
    if (unknown590) {
        held598.shutdown();
        if (Member057c9390_78 *sounds = D_57c9390->sounds()) {
            sounds->removeVolume(this);
            unknown590 = false;
        }
    }
    slot47(0);
}
