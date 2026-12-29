/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_node.h"

/* derived name: appends an entry, the count raised first, then the key and
 * the reference stored (no bound test); called from 0x4473f2, 0xac0cf1 and
 * ten more sites */
void FUN_00abc5b0(Object00abc3b0 *list, int key, SoldierTargetInfo *value)
{
    Entry00abc5b0 &entry = list->entries[list->count++];
    entry.key = key;
    entry.value.set(value);
}
