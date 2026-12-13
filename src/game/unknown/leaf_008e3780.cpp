/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry008e3780.h"

/* FUN_008e3780 appends a copy of an entry to the array (tlg_game_array.h's
 * push). Called from 4 sites in 2 functions (FUN_008e1020, FUN_008ee0f0). */
void FUN_008e3780(Array05943280<Entry008e3780> *array,
                  const Entry008e3780 &entry) /* derived name */
{
    array->push(entry);
}
