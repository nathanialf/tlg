/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder0139d9f0.h"

void FUN_0139d9f0(Holder0139d9f0 *holder, void *object) /* derived name */
{
    holder->released.lock.lock();
    holder->released.push(object);
    holder->released.lock.unlock();
}
