/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ba0e8.h"

Object016ba0e8::~Object016ba0e8()
{
    if (elements) {
        delete[] elements;
        elements = 0;
    }
}
