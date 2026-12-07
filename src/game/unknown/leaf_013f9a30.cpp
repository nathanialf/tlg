/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013f9a30.h"

Object013f9a30::~Object013f9a30() {}

void Object013f9a30::reset()
{
    values18.resize(472);
    for (unsigned i = 0; i < values18.size(); ++i)
        values18[i] = 0;
}
