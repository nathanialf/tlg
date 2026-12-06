/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013d2ee0.h"

/* derived name: the complete destructor: it stores the vtable and releases
 * the array at +0x18. The class's key function, so this file emits the
 * vtable. */
Object013d2ee0::~Object013d2ee0() {}

void Object013d2ee0::reset()
{
    values18.resize(84);
    for (unsigned i = 0; i < values18.size(); ++i)
        values18[i] = 0;
}
