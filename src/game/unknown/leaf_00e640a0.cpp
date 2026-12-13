/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bde80.h"

Object016bde80::~Object016bde80()
{
    delete[] data2a0;
    for (int i = 0; i < 3; ++i)
        FUN_00ebf3f0(buffers248[i].block);
}
