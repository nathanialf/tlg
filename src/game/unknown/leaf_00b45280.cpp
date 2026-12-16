/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b60b0.h"

Object016b60b0::~Object016b60b0()
{
    type = 0;
    child250.get()->flags38 |= 0x10;
    child250.get()->unknown48 = 0x10;
    child258.get()->flags38 |= 0x10;
    child258.get()->unknown48 = 0xf;
    removeLocked(child250.get());
    removeLocked(child258.get());
}
