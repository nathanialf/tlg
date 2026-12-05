/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013d3040.h"

Object013d3040::~Object013d3040() {}

void Object013d3040::reset()
{
    values18.resize(112);
    for (unsigned i = 0; i < values18.size(); ++i)
        values18[i] = 0;
}
