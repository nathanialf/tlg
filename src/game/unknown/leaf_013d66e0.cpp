/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d3b98.h"

Object016d3b98::~Object016d3b98() {}

void Object016d3b98::reset()
{
    values18.resize(64);
    for (unsigned i = 0; i < values18.size(); ++i)
        values18[i] = 0;
    unknown30.reset();
}

/* 0x13d35e0: the base object destructor of the class of the vtable at
 * 0x16d3b48 (its row named for it, D15): too large to be inlined into the
 * complete one, which is a jump to it (0x13d68f0, slot 0), so the classes
 * holding one call it directly (0x1216120, 0xf59820). The members'
 * destructors in line, the last first. */
Object016d3b48::~Object016d3b48() {}
