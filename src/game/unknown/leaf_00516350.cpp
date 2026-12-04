/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_part00516350.h"

void FUN_005154c0(Part00516350 *part); /* derived name */

/* derived name: the part reset: its values cleared, FUN_005154c0 run over
 * it and its child taken out under the world's write lock, held by a
 * WorldWriteLock05938c40 (the unlock at the end is a call the function
 * returns from, 0x516427) */
void FUN_00516350(Part00516350 *part) /* derived name */
{
    part->unknown270 = 0;
    part->unknown278 = 0;
    part->unknown348 = 0;
    part->unknown34c = 0;
    part->unknown2a0 = 0;
    FUN_005154c0(part);
    Object016b9108 *child = part->child290;
    WorldWriteLock05938c40 lock;
    part->removeChild(child);
}
