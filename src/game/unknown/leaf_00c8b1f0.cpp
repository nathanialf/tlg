/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder00c8b1f0.h"

/* derived name: the value put into the holder's reference and the int at
 * +0x10 set, nothing done for a null holder (the value first, the holder
 * second) */
void FUN_00c8b1f0(Value00c8b1f0 *value, Holder00c8b1f0 *holder)
{
    if (holder) {
        holder->unknown8.set(value);
        holder->unknown10 = 1;
    }
}
