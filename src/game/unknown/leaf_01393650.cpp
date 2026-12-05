/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object00b32f80.h"

/* FUN_01393650: the block freed when there is one */
Object01393650::~Object01393650()
{
    if (block8)
        D_17ac730(block8);
}
