/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_object016abd90.h"
#include "tlg_game_words00c90d90.h"

Object016abd90::~Object016abd90() {}

int Object016abd90::slot2(const char *text)
{
    Words00c90d90 words(text);
    return words.size() > 1;
}
