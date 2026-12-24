/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013f7070.h"

Object013f7070::~Object013f7070()
{
    if (HomingHandTarget *object = target.get()) {
        object->unknowna0 = 0;
        target.clear();
    }
}
