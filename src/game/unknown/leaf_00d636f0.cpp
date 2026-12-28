/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01343880.h"
#include "tlg_game_object016ba7f8.h"

/* derived name: a sound emitter given up: FUN_00d5c810 on it, its listener (+0x50) emptied by
 * compare-and-swap once more, then FUN_00c5a160 (a tail call); called at 0xd5fdfb,
 * 0xd5ff9b and 0xd60161 */
void FUN_00d636f0(Object016ba7f8 *self)
{
    FUN_00d5c810(self);
    self->SoundListenerExt.clear();
    FUN_00c5a160(self);
}
