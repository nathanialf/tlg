/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_sound00e7d320.h"

/* derived name: the started sound at the index emptied, its name first, then
 * its reference (the calls at 0xd634ba and 0xebd79a) */
void FUN_00d63610(SoundEntry00d62fe0 *entries, unsigned index)
{
    SoundEntry00d62fe0 &entry = entries[index];
    entry.other.release();
    entry.resource.release();
}
