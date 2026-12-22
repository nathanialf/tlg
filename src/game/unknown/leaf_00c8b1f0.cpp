/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder00c8b1f0.h"

/* derived name: the value put into the request's reference and the int at
 * +0x10 set, nothing done for a null request. The loader's function type
 * (called with three arguments at 0xe964eb), the name not read */
void FUN_00c8b1f0(void *value, void *argument, const Name &)
{
    if (Holder00c8b1f0 *holder = static_cast<Holder00c8b1f0 *>(argument)) {
        holder->unknown8.set(static_cast<Object016b9108 *>(value));
        holder->unknown10 = 1;
    }
}
