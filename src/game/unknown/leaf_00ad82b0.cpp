/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b3ae8.h"

/* derived name: the destructor (tlg_game_object016b3ae8.h) */
Object016b3ae8::~Object016b3ae8()
{
    if (Target00ad82b0 *target = held80.get())
        target->flags24 |= 0x80;
    held80.clear();
}
