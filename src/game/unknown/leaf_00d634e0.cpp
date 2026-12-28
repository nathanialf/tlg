/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_sound00e7d320.h"

/* derived name: a started sound copied over another, member by member: the
 * reference replaced by compare-and-swap, the name assigned, the 16 bytes from
 * the volume to the id moved unaligned */
void FUN_00d634e0(SoundEntry00d62fe0 *to, const SoundEntry00d62fe0 *from)
{
    *to = *from;
}
